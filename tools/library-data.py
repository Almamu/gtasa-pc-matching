#!/usr/bin/env python3
"""Places a library's data from its own objects (libraries.py), as library-rows.py does its code: writes
config/libraries/<library>-data.csv, brings <library>-references.csv up to date and takes the data out of asm/.

usage: library-data.py <library> <map> <start>-<end> [<start>-<end> ...] [--check | --runs]

Each range is a run of the library's data in the compact exe, between the game's: from the first byte of its first
section to the last of its last. The map is of a build that still has that data in asm/. Every data section (.data,
.rdata, .bss, and the COMDATs of strings and constants) of the members the library's code rows name is looked for:
where a references row says its symbol is, or else where its bytes alone are, relocations masked, once inside the
ranges. Two members' copies of the same COMDAT at the same place (the linker kept one) are one section: the one of the
member before it, else the first member's. Every byte of a range then has to be a section's or padding, zeros of less
than 16 bytes with no label of the asm's, and each relocation of a placed section has to go where its symbol is.

The rows: one per section, at its start, and one per label of the asm inside it, as the rest of the build still calls
the data by those (each section's last row runs to the next section, its padding the fill). Symbol is the library's
name at that offset, if it has one. The references then are what the placed code and data still read outside what's
placed: a row that's no longer needed goes, and one comes in for each of the data's relocations that needs one.

The asm files the ranges are in are cut at the ranges' ends, by the line, and the ranges' parts removed; what's left
after a range is a file of its own, named after its first address and label as gen-asm.py names them, with the
externs and publics it needs, and config/link.txt has it after the removed one. --check only says what it would do;
--runs, given wide ranges, says what runs the sections found there make, to choose the ranges by.
"""
import bisect
import collections
import csv
import importlib
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coff
import libsource
import libraries
import thunks

rows_tool = importlib.import_module("library-rows")
ROOT = libraries.ROOT
LINK = os.path.join(ROOT, "config", "link.txt")
DATA_FOLDERS = ("imports", "rdata", "data", "bss")
# what's dropped at the link, or never loaded
NOT_LOADED = 0x800 | 0x200 | 0x02000000
PADDING = 16
# the most a hole between sections found can be, for one whose bytes alone say where it is
HOLE = 0x100
LABEL_LINE = re.compile(r"^([^\s:]+):$")
DUP = re.compile(r"^db (\d+) dup \(\?\)$")
OFFSET = re.compile(r"^dd offset ([^\s+-]+)([+-]\w+)?$")
EXTERN = re.compile(r"^extern ([^:\s]+):(\S+)$")
ALIGNED = 16
# an RVA, the import tables' (imports.py)
DIR32NB = 7
IMAGE_BASE = 0x400000
# a delay-loaded import's thunk, which isn't an import of its own but thunks.py's code
LOAD_THUNK = "__imp_load_"


class AsmFile:
    """A data file of asm/: its header lines, externs, publics, segment and the lines of its body by address."""

    def __init__(self, folder, name):
        self.folder, self.name = folder, name
        self.start = int(name[:8], 16)
        with open(os.path.join(ROOT, "asm", folder, name)) as f:
            lines = f.read().split("\n")
        self.head, self.externs, self.publics, self.body = [], {}, [], []
        self.segment = None
        address = self.start
        for line in lines:
            if self.segment is None:
                m = EXTERN.match(line)
                if m:
                    self.externs[m[1]] = m[2]
                elif line.startswith("public "):
                    self.publics.append(line[7:])
                elif " segment " in line:
                    self.segment = line
                elif line:
                    self.head.append(line)
                continue
            if line.endswith(" ends") or line in ("end", ""):
                continue
            m = LABEL_LINE.match(line)
            if m:
                self.body.append((address, 0, line, m[1]))
                continue
            self.body.append((address, size_of(line), line, None))
            address += size_of(line)
        self.end = address

    def labels(self):
        return [(a, label) for a, _, _, label in self.body if label]

    def cut(self, lo, hi):
        """The body's lines from lo to hi, a line of bytes split where one of them is."""
        out = []
        for address, size, line, label in self.body:
            end = address + size
            if label:
                if lo <= address < hi:
                    out.append((address, 0, line, label))
                continue
            if end <= lo or address >= hi:
                continue
            if lo <= address and end <= hi:
                out.append((address, size, line, None))
                continue
            a, b = max(lo, address), min(hi, end)
            dup = DUP.match(line)
            if dup:
                out.append((a, b - a, f"db {b - a} dup (?)", None))
            elif line.startswith("db "):
                values = line[3:].split(",")
                out.append((a, b - a, "db " + ",".join(values[a - address:b - address]), None))
            else:
                sys.exit(f"{self.name}: {lo:x}-{hi:x} cuts {line} at {address:x}")
        return out

    def write(self, lo, hi, publics):
        """A file of the body from lo to hi, under the name gen-asm.py would give it."""
        body = self.cut(lo, hi)
        defined = {label for _, _, _, label in body if label}
        used = set()
        for _, _, line, _ in body:
            m = OFFSET.match(line)
            if m:
                used.add(m[1])
        head = list(self.head)
        for name in sorted(used - defined):
            head.append(f"extern {name}:{self.externs.get(name, 'byte')}")
        head += [f"public {label}" for _, _, _, label in body if label and label in publics]
        kind = self.segment.split(" segment ")[0]
        attributes = self.segment.split(" segment ")[1].split(" ", 1)[1]
        head.append(f"{kind} segment {'para' if lo % ALIGNED == 0 else 'byte'} {attributes}")
        first = next((label for a, _, _, label in body if label and a == lo), "")
        stem = re.sub(r"[^A-Za-z0-9_]", "_", first)[:60].strip("_")
        name = f"{lo:08x}_{stem}.asm" if stem else f"{lo:08x}.asm"
        text = "\n".join(head + [line for _, _, line, _ in body] + [f"{kind} ends", "end", ""])
        return name, text


def size_of(line):
    dup = DUP.match(line)
    if dup:
        return int(dup[1])
    if line.startswith("db "):
        return line.count(",") + 1
    if line.startswith("dd "):
        return 4
    sys.exit(f"a data line that can't be sized: {line}")


def asm_data():
    """Every data file of asm/, and every label of theirs by address."""
    files = []
    for folder in DATA_FOLDERS:
        # a folder whose last file went is gone too (asm/bss since #4224)
        if not os.path.isdir(os.path.join(ROOT, "asm", folder)):
            continue
        for name in sorted(os.listdir(os.path.join(ROOT, "asm", folder))):
            if name.endswith(".asm"):
                files.append(AsmFile(folder, name))
    at = collections.defaultdict(list)
    for f in files:
        for a, label in f.labels():
            at[a].append(label)
    return files, at


def data_members(objects, members):
    """The members with no code that define, other than as a COMDAT, a name the members or these need, or that need
    a name the members define (charmax.obj, which the game's /J code takes in, has a .CRT$XIC entry for
    lcnvinit.obj's ___lconv_init)."""
    defines = {}
    for name, obj in objects.items():
        for x in obj.symbols.values():
            if x["section"] > 0 and x["storage"] == coff.EXTERNAL \
                    and not obj.sections[x["section"] - 1]["flags"] & coff.LNK_COMDAT:
                defines.setdefault(x["name"], name)
    data_only = lambda obj: not any(s["flags"] & coff.EXECUTE and s["data"] for s in obj.sections)
    needs = lambda obj: {x["name"] for x in obj.symbols.values() if x["section"] == 0 and x["storage"] == coff.EXTERNAL}
    found, pending = [], list(members)
    while pending:
        for other in needs(objects[pending.pop()]):
            other = defines.get(other)
            if other and other not in members and other not in found and data_only(objects[other]):
                found.append(other)
                pending.append(other)
    named = {x["name"] for name in members for x in objects[name].symbols.values()
             if x["section"] > 0 and x["storage"] == coff.EXTERNAL}
    for name, obj in sorted(objects.items()):
        if name not in members and name not in found and data_only(obj) and needs(obj) & named:
            found.append(name)
    return sorted(found)


def cut_asm(cuts, label_at):
    """Takes the ranges (file, lo, hi) out of the asm files they're in, by the line: what's left after a range is a file
    of its own, named after its first address and label, with the externs and publics it needs, and config/link.txt has
    it after the removed one. A removed part keeps an entry where it starts in the file, named after label_at's label
    there, as the script places what replaces it from there."""
    link = open(LINK).read().split("\n")
    by_file = collections.defaultdict(list)
    for f, lo, hi in cuts:
        by_file[f].append((lo, hi))
    for f, ranges in by_file.items():
        keep, p = [], f.start
        for lo, hi in sorted(ranges):
            if lo > p:
                keep.append((p, lo))
            p = max(p, hi)
        if p < f.end:
            keep.append((p, f.end))
        entry = f"{f.folder}/{f.name}"
        index = link.index(entry)
        new_entries = []
        os.remove(os.path.join(ROOT, "asm", f.folder, f.name))
        # a label one part uses of another is public
        crossing = set(f.publics) | {m[1] for _, _, line, _ in f.body for m in [OFFSET.match(line)] if m}
        for lo, hi in keep:
            name, text = f.write(lo, hi, crossing)
            if lo == f.start:
                name = f.name
            with open(os.path.join(ROOT, "asm", f.folder, name), "w", newline="\n") as w:
                w.write(text)
            new_entries.append((lo, f"{f.folder}/{name}"))
        # a removed part keeps an entry where it starts in the file, as the script places the slots from there
        for lo, hi in ranges:
            if lo == f.start:
                new_entries.append((lo, entry))
            elif lo > f.start:
                label = label_at.get(lo, "")
                stem = re.sub(r"[^A-Za-z0-9_]", "_", label)[:60].strip("_")
                new_entries.append((lo, f"{f.folder}/{lo:08x}_{stem}.asm" if stem else f"{f.folder}/{lo:08x}.asm"))
        link[index:index + 1] = [e for _, e in sorted(new_entries)]
    with open(LINK, "w", newline="\n") as w:
        w.write("\n".join(link))


def main():
    args = sys.argv[1:]
    check, runs = "--check" in args, "--runs" in args
    args = [a for a in args if a not in ("--check", "--runs")]
    library, map_path = args[0], args[1]
    spans = [tuple(int(x, 16) for x in a.split("-")) for a in args[2:]]
    row = libraries.libraries()[library]
    read = rows_tool.image()
    files, asm_at = asm_data()
    asm_label = {label: a for a, found in asm_at.items() for label in found}
    publics = {p for f in files for p in f.publics}

    # every label of the build at an address, from the map, as library-rows.py reads it
    names, aliases = rows_tool.known_names()
    labels_at = collections.defaultdict(list)
    for line in open(map_path):
        m = rows_tool.MAP_LINE.match(line)
        if m:
            found = [n for n in ("_" + m[2], m[2]) if n in names] or [n for n in ("_" + m[2], m[2]) if n in aliases]
            if len(found) == 1:
                labels_at[int(m[1], 16)].append(found[0])
    # and the ones the script defines, which the map doesn't list by name: compiled code's (config/labels/, by the
    # address its section is placed at) and the other libraries' rows (vtables of LIBCPMT's point at the game's
    # ??_Glogic_error@std@@UAEPAXI@Z, sub_4f3d60, and at LIBCMT's exception::what)
    for folder, _, names_here in os.walk(os.path.join(ROOT, "config", "labels")):
        for name in names_here:
            for r in libraries.read_file(os.path.join(folder, name)):
                base = re.match(r"^__placed_f([0-9a-f]{6})$", r["base"])
                if base:
                    labels_at[int(base[1], 16) + int(r["offset"])].append(r["label"])
    for a, r in libraries.read().items():
        if r["library"] != library and r["label"]:
            labels_at[a].append(r["label"])
    # and the import thunks' (thunks.py), which a delay-loaded import's IAT entry starts out at
    for a, r in thunks.read().items():
        labels_at[a].append(r["label"])

    code_rows = libraries.read_file(os.path.join(libraries.FOLDER, library + ".csv"))
    code_at = {}
    for r in sorted(code_rows, key=lambda r: int(r["address"], 16)):
        code_at.setdefault((r["member"], int(r["section"]) - 1), int(r["address"], 16))
    members = sorted({r["member"] for r in code_rows})
    references_path = os.path.join(libraries.FOLDER, library + "-references.csv")
    old_references = {(r["member"], r["symbol"]): r["label"] for r in libraries.read_file(references_path)}
    objects = {}
    # an archive's members that are only data (the C runtime's timeset.obj, crt0init.obj) come in too, where they
    # define a name the others need
    every = not libsource.is_source(row["path"])
    for name, data in libraries.library_members(row, set(members)):
        if (every or name in members) and name not in objects:
            temporary = os.path.join(ROOT, "build", f"library-data.{os.getpid()}.obj")
            with open(temporary, "wb") as f:
                f.write(data)
            objects[name] = coff.Object(temporary)
            os.remove(temporary)
    members += data_members(objects, members)
    if not code_rows:
        # a library of data alone (dxguid.lib's GUIDs): every member of it
        members = sorted(objects)
    objects = {name: objects[name] for name in members}

    def where(label):
        base, _, offset = label.partition(" ")
        a = asm_label.get(base)
        if a is None:
            a = next((x for x, found in labels_at.items() if base in found), None)
        if a is None:
            return None
        if offset:
            sign, n = offset.split(" ")
            a += int(n) if sign == "+" else -int(n)
        return a

    inside = lambda a: any(lo <= a < hi for lo, hi in spans)

    def loaded(a):
        try:
            read(a, 1)
            return True
        except ValueError:
            return False
    problems = []

    # where each data section is: where the references rows say its symbols are, then where the relocations of the
    # code and of the data found so far go, until that finds nothing more, and then where its bytes alone are
    data_sections = [(m, s) for m in members for s, section in enumerate(objects[m].sections)
                     if not section["flags"] & (coff.EXECUTE | NOT_LOADED) and section["data"]]
    data_set = set(data_sections)
    # an external is one name to every member, so each copy of a COMDAT is where any member's relocation says
    copies = collections.defaultdict(list)
    for m, s in data_sections:
        for x in objects[m].symbols.values():
            if x["section"] == s + 1 and x["storage"] == coff.EXTERNAL:
                copies[x["name"]].append((m, s, x["value"]))
    votes = collections.defaultdict(collections.Counter)
    for m, s in data_sections:
        for x in objects[m].symbols.values():
            if x["section"] == s + 1:
                label = old_references.get((m, x["name"])) or old_references.get(("", x["name"]))
                a = label and where(label)
                if a is not None:
                    votes[m, s][a - x["value"]] += 1
        # else where the asm has a label of a symbol's own name (IDA's for RTTI: ??_R4logic_error@std@@6B@), but only
        # for a section the references say nothing of, as IDA's names can be others' (__wctype is on __ctype)
        if not votes[m, s]:
            for x in objects[m].symbols.values():
                if x["section"] == s + 1 and x["storage"] == coff.EXTERNAL and x["name"] in asm_label:
                    votes[m, s][asm_label[x["name"]] - x["value"]] += 1

    def relocation_targets(m, s, a):
        """(symbol, target) of each relocation of a section placed at a, read out of the exe."""
        section = objects[m].sections[s]
        for offset, index, kind in section["relocations"]:
            field = struct.unpack_from("<I", section["data"], offset)[0]
            value = struct.unpack_from("<I", read(a + offset, 4))[0]
            if kind == rows_tool.DIR32:
                yield objects[m].symbols[index], (value - field) & 0xffffffff
            elif kind == DIR32NB:
                yield objects[m].symbols[index], (value + IMAGE_BASE - field) & 0xffffffff
            elif kind == rows_tool.REL32:
                yield objects[m].symbols[index], (value + a + offset + 4 - field) & 0xffffffff

    known = dict(code_at)
    done = set()
    while True:
        for (m, s), counter in votes.items():
            if (m, s) not in known and len(counter) == 1:
                a = next(iter(counter))
                if loaded(a) or objects[m].sections[s]["flags"] & coff.UNINITIALIZED:
                    known[m, s] = a
        new = [c for c in known if c not in done and not objects[c[0]].sections[c[1]]["flags"] & coff.UNINITIALIZED]
        if not new:
            break
        for m, s in new:
            done.add((m, s))
            for x, target in relocation_targets(m, s, known[m, s]):
                if x["section"] > 0 and (m, x["section"] - 1) in data_set:
                    votes[m, x["section"] - 1][target - x["value"]] += 1
                if x["storage"] == coff.EXTERNAL:
                    for n, t, value in copies.get(x["name"], ()):
                        votes[n, t][target - value] += 1

    # where each name of what's found so far is, for the bytes of a section that's only pointers to them
    known_names = {}
    for (m, s), a in known.items():
        for x in objects[m].symbols.values():
            if x["section"] == s + 1 and x["storage"] == coff.EXTERNAL:
                known_names.setdefault(x["name"], a + x["value"])

    def filled(m, s):
        """A section's bytes with its relocations masked, but for those to something found, which are filled in (the
        C runtime's .CRT$XIC entries are a pointer and nothing else)."""
        section = objects[m].sections[s]
        data, mask = bytearray(section["data"]), bytearray(rows_tool.masked(section)[1])
        for offset, index, kind in section["relocations"]:
            x = objects[m].symbols[index]
            if x["section"] > 0 and (m, x["section"] - 1) in known:
                target = known[m, x["section"] - 1] + x["value"]
            else:
                target = known_names.get(x["name"]) if x["storage"] == coff.EXTERNAL else None
            if kind in (rows_tool.DIR32, DIR32NB) and target is not None:
                field = struct.unpack_from("<I", data, offset)[0]
                base = IMAGE_BASE if kind == DIR32NB else 0
                struct.pack_into("<I", data, offset, (target + field - base) & 0xffffffff)
                mask[offset:offset + 4] = bytes(4)
        return bytes(data), bytes(mask)

    found = collections.defaultdict(list)
    for m, s in data_sections:
        section = objects[m].sections[s]
        counter = votes.get((m, s), collections.Counter())
        at = [a for a in counter if inside(a)]
        if len(counter) > 1 and at:
            problems.append(f"{m} section {s + 1}: its symbols are said to be at {sorted(hex(a) for a in counter)}")
            continue
        if not at and not section["flags"] & coff.UNINITIALIZED and not counter:
            data, mask = filled(m, s)
            at = [a for lo, hi in spans if loaded(lo) for a in rows_tool.hits(data, mask, read(lo, hi - lo), lo)]
            if len(at) > 1:
                # zeros, or a string that's the end of others: if it's in a range, the range has a gap there
                continue
        for a in at:
            if a + len(section["data"]) > max(hi for lo, hi in spans if lo <= a):
                problems.append(f"{m} section {s + 1} at {a:x} runs past its range")
                continue
            if not section["flags"] & coff.UNINITIALIZED:
                data, mask = rows_tool.masked(section)
                if any(not k and read(a + i, 1)[0] != c for i, (c, k) in enumerate(zip(data, mask))):
                    problems.append(f"{m} section {s + 1}: its bytes aren't at {a:x}, where its rows say it is")
                    continue
            found[a].append((m, s))

    # then a section nothing says the place of, by its bytes in the holes left between the ones found, once
    taken = {c for cs in found.values() for c in cs}
    holes = []
    for lo, hi in spans:
        if not loaded(lo):
            continue
        p = lo
        for a in sorted(x for x in found if lo <= x < hi):
            if a - p > 0:
                holes.append((p, a))
            p = max(p, a + max(len(objects[m].sections[s]["data"]) for m, s in found[a]))
        if hi > p:
            holes.append((p, hi))
    holes = [(p, a) for p, a in holes if a - p < HOLE]
    for m, s in data_sections:
        section = objects[m].sections[s]
        data, mask = filled(m, s)
        # one whose symbols are said to be somewhere is there or nowhere (imports.py's IAT, which the exe has bound)
        if (m, s) in taken or section["flags"] & coff.UNINITIALIZED or not data.strip(b"\0") or votes.get((m, s)):
            continue
        at = [a for p, q in holes for a in rows_tool.hits(data, mask, read(p, q - p), p)]
        if len(at) == 1:
            found[at[0]].append((m, s))

    def alignment(c):
        """A section's alignment, from its flags."""
        n = objects[c[0]].sections[c[1]]["flags"] >> 20 & 0xf
        return 1 << (n - 1) if n else PADDING

    def padding(p, a, c):
        """Whether p to a is padding before section c at a: zeros, no label of the asm's, and less than its
        alignment (or 16 bytes)."""
        if [x for x in range(p, a) if x in asm_at]:
            return False
        return a - p < max(PADDING, alignment(c)) and not (read(p, a - p) if loaded(p) else b"").strip(b"\0")

    # one section per place, the member before's copy in its range, else the member after's, else the first member's
    placed, before = {}, None
    order = sorted(found)
    for i, a in enumerate(order):
        sizes = {len(objects[m].sections[s]["data"]) for m, s in found[a]}
        if len(sizes) > 1:
            problems.append(f"{a:x}: sections of different sizes, {found[a]}")
            continue
        if any(lo == a for lo, hi in spans):
            before = None
        after = next((found[b][0][0] for b in order[i + 1:] if len({m for m, _ in found[b]}) == 1), None)
        choice = min(found[a], key=lambda c: (c[0] != before, c[0] != after, members.index(c[0]), c[1]))
        placed[a] = choice
        before = choice[0]
    size = lambda c: len(objects[c[0]].sections[c[1]]["data"])

    if runs:
        if check:
            # and each section, with the copies there are of it
            for a in sorted(placed):
                m, s = placed[a]
                copies_here = " ".join(f"{n}:{t + 1}" for n, t in found[a] if (n, t) != (m, s))
                print(f"  {a:x} {size(placed[a]):5x} {m} {s + 1} {objects[m].sections[s]['name']} {copies_here}")
        # the runs the sections found make, each with what ends it
        run = None
        for a in sorted(placed):
            if run and run[1] <= a and padding(run[1], a, placed[a]):
                run[1], run[2] = max(run[1], a + size(placed[a])), run[2] + 1
                continue
            if run and a < run[1]:
                run[1] = max(run[1], a + size(placed[a]))
                continue
            if run:
                print(f"{run[0]:x}-{run[1]:x} {run[2]} sections, then {a:x}")
            run = [a, a + size(placed[a]), 1]
        if run:
            print(f"{run[0]:x}-{run[1]:x} {run[2]} sections")
        return

    # every byte of a range is a section's, or padding
    starts = sorted(placed)
    # where the other libraries' data is placed already, which ends a range's padding as a label does
    other_slots = [a for a, r in libraries.read().items() if r["library"] != library]
    ends = {}
    for lo, hi in spans:
        here = [a for a in starts if lo <= a < hi]
        if not here or here[0] != lo:
            problems.append(f"{lo:x}-{hi:x}: no section starts at {lo:x}")
            continue
        p = lo
        for a in here:
            if a < p:
                problems.append(f"{a:x}: {placed[a]} overlaps the section before it")
            elif a > p:
                gap_labels = [label for x in range(p, a) for label in asm_at.get(x, ())]
                if not padding(p, a, placed[a]):
                    problems.append(f"{p:x}-{a:x} is in no section of {library} ({gap_labels})")
            p = max(p, a + size(placed[a]))
        if p != hi:
            problems.append(f"{lo:x}-{hi:x}: the last section ends at {p:x}")
        # the padding after the range, up to the next label, is the last section's
        nxt = min([x for x in asm_at if x >= hi] + [x for x in other_slots if x >= hi], default=hi)
        if nxt - hi < PADDING and not (read(hi, nxt - hi) if loaded(lo) else b"").strip(b"\0"):
            ends[(lo, hi)] = nxt
        else:
            ends[(lo, hi)] = hi

    # what the placed data's relocations go to
    data_sections = {c: a for a, c in placed.items()}
    home_of = {**{c: a for c, a in code_at.items()}, **data_sections}

    def symbol_at(m, s, value):
        found = [x for x in objects[m].symbols.values() if x["section"] == s + 1 and x["value"] == value
                 and x["storage"] in (coff.EXTERNAL, coff.STATIC) and not x["name"].startswith(".")
                 and not x["name"].startswith("$")]
        found.sort(key=lambda x: (x["storage"] != coff.EXTERNAL, x["name"]))
        return found[0]["name"] if found else ""

    defined = {}
    for (m, s), a in home_of.items():
        for x in objects[m].symbols.values():
            if x["section"] == s + 1 and x["storage"] == coff.EXTERNAL:
                defined[x["name"]] = a + x["value"]
    # a name the game calls its own copy by goes to the asm's label, not to the name (libraries.ready)
    aliased = libraries.aliased_names()
    placed_names = collections.defaultdict(list)
    for name, a in sorted(defined.items()):
        placed_names[a].append(name)
    new_references = {}
    for a, (m, s) in placed.items():
        section = objects[m].sections[s]
        if section["flags"] & coff.UNINITIALIZED:
            continue
        for offset, index, kind in section["relocations"]:
            field = struct.unpack_from("<I", section["data"], offset)[0]
            value = struct.unpack_from("<I", read(a + offset, 4))[0]
            if kind not in (rows_tool.DIR32, DIR32NB):
                problems.append(f"{m} section {s + 1}: relocation type {kind}")
                continue
            target = (value - field + (IMAGE_BASE if kind == DIR32NB else 0)) & 0xffffffff
            x = objects[m].symbols[index]
            if x["section"] > 0 and (m, x["section"] - 1) in home_of:
                if home_of[m, x["section"] - 1] + x["value"] != target:
                    problems.append(f"{m}: {x['name']} is placed at {home_of[m, x['section'] - 1] + x['value']:x}, and "
                                    f"{a:x}+{offset:x} goes to {target:x}")
                continue
            if x["name"].startswith(rows_tool.IMPORT) and not x["name"].startswith(LOAD_THUNK):
                continue
            if x["storage"] == coff.EXTERNAL and x["name"] in defined and x["name"] not in aliased:
                if defined[x["name"]] != target:
                    problems.append(f"{x['name']} is placed at {defined[x['name']]:x}, and {a:x}+{offset:x} goes to {target:x}")
                elif x["section"] > 0:
                    new_references[("", x["name"])] = x["name"]
                continue
            key = ("" if x["storage"] == coff.EXTERNAL else m, x["name"])
            if key in old_references and where(old_references[key]) == target:
                new_references[key] = old_references[key]
                continue
            # the linker folded identical functions (a vtable's ??_E is the ??_G placed there): the placed one's name
            label = (asm_at.get(target) or labels_at.get(target) or placed_names.get(target) or [None])[0]
            if label is None:
                near = max((y for y in asm_at if target - rows_tool.NEAR < y <= target), default=None)
                label = near is not None and f"{asm_at[near][0]} + {target - near}"
                if not label:
                    # or the code's: a scope table of a member whose code is the asm's (setmode.obj's at 88def8
                    # goes to 836acb, inside _setmode)
                    near = max((y for y in labels_at if target - rows_tool.NEAR < y <= target), default=None)
                    label = near is not None and f"{labels_at[near][0]} + {target - near}"
            if not label:
                problems.append(f"{m}: {x['name']} goes to {target:x}, which has no label")
            elif label != x["name"] or x["section"] > 0:
                if key in new_references and new_references[key] != label:
                    problems.append(f"{key}: {new_references[key]} and {label}")
                new_references[key] = label

    # the code's references: what's in a placed section now needs none
    placed_set = set(home_of)
    for m in members:
        obj = objects[m]
        used = {i for (mm, s) in code_at if mm == m for _, i, _ in obj.sections[s]["relocations"]}
        for index in used:
            x = obj.symbols[index]
            if x["section"] > 0 and (m, x["section"] - 1) in placed_set:
                continue
            for key in ((m, x["name"]), ("", x["name"])):
                if key in old_references:
                    if x["section"] == 0 and x["storage"] == coff.EXTERNAL and x["name"] in defined \
                            and x["name"] not in aliased:
                        break
                    new_references.setdefault(key, old_references[key])
                    break

    # the rows
    out = []
    for lo, hi in spans:
        if (lo, hi) not in ends:
            # a problem said why already
            continue
        here = [a for a in starts if lo <= a < hi]
        for i, a in enumerate(here):
            m, s = placed[a]
            end = here[i + 1] if i + 1 < len(here) else ends[(lo, hi)]
            marks = sorted({a} | {x for x in asm_at if a < x < a + size(placed[a])})
            for j, x in enumerate(marks):
                nxt = marks[j + 1] if j + 1 < len(marks) else end
                label = next((l for l in asm_at.get(x, ()) if l in publics), (asm_at.get(x) or [""])[0])
                out.append((x, label, m, s + 1, symbol_at(m, s, x - a), nxt - x, "00"))
        for x in asm_at:
            if lo <= x < ends.get((lo, hi), hi) and x not in {r[0] for r in out}:
                problems.append(f"{asm_at[x]} ({x:x}) is in {lo:x}-{hi:x} and in no section")
    labelled = {r[1] for r in out}
    for x, found_labels in asm_at.items():
        for label in found_labels:
            if label in publics and label not in labelled and any(lo <= x < ends.get((lo, hi), hi) for lo, hi in spans):
                problems.append(f"{label} ({x:x}) is a second label of its address, which the rows can't give")

    # the asm files, cut
    cuts = []
    for lo, hi in spans:
        e = ends.get((lo, hi), hi)
        for f in files:
            if f.start < e and lo < f.end:
                cuts.append((f, lo, e))
    print(f"{len(placed)} sections, {len(out)} rows, {len(new_references)} references "
          f"(from {len(old_references)}), {len(cuts)} asm files cut")
    if problems:
        print("\n".join(problems))
        sys.exit(f"{len(problems)} problems: nothing written")
    if check:
        for a in sorted(placed):
            m, s = placed[a]
            print(f"{a:x} {size(placed[a]):5x} {m} {s + 1} {objects[m].sections[s]['name']} {symbol_at(m, s, 0)}")
        return

    cut_asm(cuts, {r[0]: r[1] for r in reversed(out)})

    with open(os.path.join(libraries.FOLDER, library + "-data.csv"), "w", newline="") as w:
        writer = csv.writer(w, lineterminator="\n")
        writer.writerow(["address", "label", "member", "section", "symbol", "size", "fill"])
        for x, label, m, s, symbol, n, fill in sorted(out):
            writer.writerow([f"{x:x}", label, m, s, symbol, n, fill])
    with open(references_path, "w", newline="") as w:
        writer = csv.writer(w, lineterminator="\n")
        writer.writerow(["member", "symbol", "label"])
        for (m, symbol), label in sorted(new_references.items()):
            writer.writerow([m, symbol, label])


if __name__ == "__main__":
    main()
