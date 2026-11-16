#!/usr/bin/env python3
"""Writes config/libraries/<library>.csv and <library>-references.csv for a library linked from its own objects
(libraries.py), from the compact exe and a map of a build that still has the library's asm.

usage: library-rows.py <library> <map> <start>-<end> [<start>-<end> ...] [--only <start>-<end>]

Each code section of every member of the library's file is looked for in the ranges, its relocations masked. The code is
then walked from each range's start, taking at each address a section that matches there, with what's left between
them fill. Where several match (D3DX's dispatch stubs, its empty constructors), one whose relocations disagree with
what the sections that match once say is where goes last, as does one that defines a name the rest of the build has
(the exe has some inline functions twice); then the one whose name is the asm's label there goes first, then the one
whose relocations agree the most, the longest, and the one of the member before. The walk is done again with what the
last one placed says is where, until it changes nothing. A section takes every row of functions.csv that starts in it;
one of those rows that has no symbol of the library's at its offset has no row here, and its label isn't anyone's. A
label inside a section that other asm files use (an unwind action an exception table names) gets a row of its own.

Every relocation of the placed sections is read back out of the exe. One to a placed section has to go where that
section is placed; any other is given the asm's label at its target, found in the map (one that the asm file declares
first), or for data IDA gave no label, the nearest label and how far it is (unk_8793c8 - 8), and the build makes the
symbol an undefined one of that name. An external goes to one label for every member, a static to its member's.
--only writes the rows of those ranges alone, and the references they need, for a batch. Prints what doesn't agree,
and writes nothing if anything doesn't.
"""
import bisect
import collections
import csv
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coff
import libraries

ROOT = libraries.ROOT
ORIGINAL = os.path.join(ROOT, "deps", "compact", "gta_sa_compact.exe")
DIR32, REL32 = 6, 20
FILLS = (0xcc, 0x90, 0x00)
MAP_LINE = re.compile(r"^\s+0x([0-9a-f]{8})\s+(\S+)\s*$")
IMPORT = "__imp_"
LABEL = 6
# how far from a label data with none of its own can be
NEAR = 0x100
# what build.py's script defines itself
SCRIPT_NAMES = ("__except_list", "__fltused")


def image():
    with open(ORIGINAL, "rb") as f:
        exe = f.read()
    pe = struct.unpack_from("<I", exe, 0x3c)[0]
    count = struct.unpack_from("<H", exe, pe + 6)[0]
    optional = struct.unpack_from("<H", exe, pe + 20)[0]
    base = struct.unpack_from("<I", exe, pe + 52)[0]
    ranges = []
    for i in range(count):
        size, address, raw_size, raw = struct.unpack_from("<IIII", exe, pe + 24 + optional + i * 40 + 8)
        ranges.append((base + address, base + address + min(size, raw_size), raw))

    def read(address, size):
        for start, end, raw in ranges:
            if start <= address < end:
                return exe[raw + address - start:raw + address - start + size]
        raise ValueError(f"{address:x} isn't in the file")
    return read


def masked(section):
    data = section["data"]
    mask = bytearray(len(data))
    for offset, _, _ in section["relocations"]:
        mask[offset:offset + 4] = b"\1\1\1\1"
    return data, mask


def hits(data, mask, hay, start):
    """Where a section's bytes are in hay, its relocations masked, by the longest run of bytes it has unmasked."""
    best, run = (0, 0), None
    for p in range(len(data) + 1):
        if p < len(data) and not mask[p]:
            run = p if run is None else run
        else:
            if run is not None and p - run > best[1] - best[0]:
                best = (run, p)
            run = None
    anchor = data[best[0]:best[1]]
    if not anchor:
        return []
    found = []
    q = hay.find(anchor)
    while q >= 0:
        at = q - best[0]
        if at >= 0 and at + len(data) <= len(hay) and all(m or hay[at + i] == c for i, (c, m) in enumerate(zip(data, mask))):
            found.append(start + at)
        q = hay.find(anchor, q + 1)
    return found


def plain(name):
    """A name with what IDA and the decoration differ by taken away: ?init_X@@YG... is init_X__YG..."""
    return re.sub(r"[^0-9A-Za-z]", "", name)


def asm_file(address):
    folder = os.path.join(ROOT, "asm", "text")
    for name in os.listdir(folder):
        if name.startswith(f"{address:08x}_"):
            return os.path.join(folder, name)
    return None


def known_names():
    """Every name the build defines that isn't compiled code's: asm/'s public labels, the libraries' rows' labels and
    config/labels/'s, then config/aliases/'s names."""
    names, aliases = set(), set()
    for folder, _, files in os.walk(os.path.join(ROOT, "asm")):
        for name in files:
            with open(os.path.join(folder, name), errors="replace") as f:
                names.update(re.findall(r"^public (\S+)", f.read(), re.M))
    for library in libraries.libraries():
        for suffix in (".csv", libraries.DATA_SUFFIX):
            names.update(r["label"] for r in libraries.read_file(os.path.join(libraries.FOLDER, library + suffix)))
    for kind, column, into in (("labels", "label", names), ("aliases", "name", aliases)):
        for folder, _, files in os.walk(os.path.join(ROOT, "config", kind)):
            for name in files:
                with open(os.path.join(folder, name)) as f:
                    into.update(r[column] for r in csv.DictReader(f))
    return names, aliases


def main():
    args = sys.argv[1:]
    only = []
    if "--only" in args:
        i = args.index("--only")
        only = [tuple(int(x, 16) for x in a.split("-")) for a in args[i + 1:]]
        args = args[:i]
    library, map_path, spans = args[0], args[1], [tuple(int(x, 16) for x in a.split("-")) for a in args[2:]]
    row = libraries.libraries()[library]
    read = image()

    # ld's map gives a name with one leading underscore less, so the names are the ones the build has of those
    # (a label before an alias's name, as the alias is that label's: _IID_IUnknown is IID_IUnknown)
    labels, aliases = known_names()
    labels_at = collections.defaultdict(list)
    for line in open(map_path):
        m = MAP_LINE.match(line)
        if m:
            found = [name for name in ("_" + m[2], m[2]) if name in labels] or \
                    [name for name in ("_" + m[2], m[2]) if name in aliases]
            if len(found) == 1:
                labels_at[int(m[1], 16)].append(found[0])
    functions = {}
    with open(os.path.join(ROOT, "config", "functions.csv")) as f:
        for r in csv.DictReader(f):
            functions[int(r["address"], 16)] = r
    starts = sorted(functions)

    objects = []
    temporary = os.path.join(ROOT, "build", f"library-rows.{os.getpid()}.obj")
    for name, body in libraries.members(libraries.library_file(row)):
        with open(temporary, "wb") as f:
            f.write(body)
        objects.append((name, coff.Object(temporary)))
    os.remove(temporary)

    candidates = collections.defaultdict(list)
    for span in spans:
        hay = read(span[0], span[1] - span[0])
        for m, (_, obj) in enumerate(objects):
            for s, section in enumerate(obj.sections):
                if section["flags"] & coff.EXECUTE and section["data"]:
                    for at in hits(*masked(section), hay, span[0]):
                        candidates[at].append((m, s))

    def symbol_at(m, s, value, label=False):
        """The library's name for a function at an offset of a section, or with label, for any place there."""
        obj = objects[m][1]
        found = [x for x in obj.symbols.values() if x["section"] == s + 1 and x["value"] == value
                 and x["storage"] in (coff.EXTERNAL, coff.STATIC) + ((LABEL,) if label else ()) and not x["name"].startswith(".")
                 and (x["type"] & coff.FUNCTION_TYPE or x["storage"] == coff.EXTERNAL or label)]
        found.sort(key=lambda x: (x["storage"] != coff.EXTERNAL, x["name"]))
        return found[0]["name"] if found else None

    def key(m, symbol):
        return symbol["name"] if symbol["storage"] == coff.EXTERNAL else (m, symbol["name"])

    def targets(m, s, at):
        """(relocation's symbol index, the address it goes to) of a section placed at an address."""
        section = objects[m][1].sections[s]
        for offset, index, kind in section["relocations"]:
            field = struct.unpack_from("<I", section["data"], offset)[0]
            value = struct.unpack_from("<I", read(at + offset, 4))[0]
            if kind == DIR32:
                yield index, (value - field) & 0xffffffff
            elif kind == REL32:
                yield index, (value + at + offset + 4 - field) & 0xffffffff
            else:
                sys.exit(f"{objects[m][0]} section {s + 1}: relocation type {kind}")

    def evidence(sections):
        """Where the relocations of sections, {address: (member, section)}, say each symbol is: the most of them."""
        votes = collections.defaultdict(collections.Counter)
        for at, (m, s) in sections.items():
            for index, target in targets(m, s, at):
                votes[key(m, objects[m][1].symbols[index])][target] += 1
        return {k: v.most_common(1)[0][0] for k, v in votes.items()}

    def agreement(m, s, at, said):
        good = bad = 0
        obj = objects[m][1]
        for index, target in targets(m, s, at):
            k = key(m, obj.symbols[index])
            if k in said:
                good += said[k] == target
                bad += said[k] != target
        for x in obj.symbols.values():
            if x["section"] == s + 1 and x["storage"] == coff.EXTERNAL and x["name"] in said:
                good += said[x["name"]] == at + x["value"]
                bad += said[x["name"]] != at + x["value"]
        return good, bad

    def size(c):
        return len(objects[c[0]][1].sections[c[1]]["data"])

    def externals(c):
        return {x["name"] for x in objects[c[0]][1].symbols.values() if x["section"] == c[1] + 1 and x["storage"] == coff.EXTERNAL}

    # what the rest of the build defines, which a placed section can't define too: compiled code's names (drafts' too,
    # for the non-matching build), and the asm's and the aliases' outside the ranges
    address_of = {label: a for a, found in labels_at.items() for label in found}
    inside = lambda a: a is not None and any(lo <= a < hi for lo, hi in spans)
    elsewhere = {r["symbol"] for folder, _, files in os.walk(os.path.join(ROOT, "config", "matched")) for name in files
                 for r in csv.DictReader(open(os.path.join(folder, name)))}
    for folder, _, files in os.walk(os.path.join(ROOT, "config", "aliases")):
        for name in files:
            for r in csv.DictReader(open(os.path.join(folder, name))):
                if not inside(address_of.get(r["label"])):
                    elsewhere.add(r["name"])
    elsewhere |= {label for label in labels if not inside(address_of.get(label))}

    def walk(said):
        placed, problems, used, names = {}, [], set(), set()
        for span in spans:
            p, before = span[0], None
            while p < span[1]:
                found = [c for c in candidates.get(p, ()) if c not in used]
                if not found:
                    q = p + 1
                    while q < span[1] and not candidates.get(q):
                        q += 1
                    if not any(set(read(p, q - p)) <= {fill} for fill in FILLS):
                        problems.append(f"{p:x}-{q:x} is in no section of {library}")
                    p = q
                    continue
                label = {plain(x) for x in labels_at.get(p, ())}

                def rank(c):
                    good, bad = agreement(c[0], c[1], p, said)
                    named = plain(symbol_at(c[0], c[1], 0) or "") in label
                    # an external is in one place: two copies of the same bytes are two sections of different names
                    twice = bool(externals(c) & (names | elsewhere))
                    return (bad > 0, twice, not named, -good, -size(c), c[0] != before, c)
                c = min(found, key=rank)
                placed[p] = c
                used.add(c)
                names.update(externals(c))
                before = c[0]
                p += size(c)
        return placed, problems

    # first by what the sections that match in one place alone say is where, then by what the last walk's do, until
    # a walk changes nothing
    placed = {at: found[0] for at, found in candidates.items() if len(found) == 1}
    for _ in range(8):
        before = placed
        placed, problems = walk(evidence(placed))
        if placed == before:
            break

    code_starts = sorted(placed)

    def wanted(address):
        return not only or any(lo <= address < hi for lo, hi in only)

    # labels of the asm inside its functions that other files use, as an exception table's for an unwind action
    replaced = []
    for name in os.listdir(os.path.join(ROOT, "asm", "text")):
        a = int(name[:8], 16)
        i = bisect.bisect_right(code_starts, a) - 1
        if i >= 0 and a < code_starts[i] + size(placed[code_starts[i]]) and wanted(a):
            replaced.append(name)
    public = {}
    for name in replaced:
        text = open(os.path.join(ROOT, "asm", "text", name)).read()
        first = re.search(r"segment .*\n(\S+):", text)
        for label in re.findall(r"^public (\S+)", text, re.M):
            # a file's first label is its row's
            if not first or label != first[1]:
                public[label] = name
    used = set()
    skip = set(replaced)
    for folder, _, names in os.walk(os.path.join(ROOT, "asm")):
        for name in names:
            if name not in skip:
                used.update(re.findall(r"^extern (\S+?):", open(os.path.join(folder, name), errors="replace").read(), re.M))
    for kind in ("aliases", "labels"):
        for folder, _, names in os.walk(os.path.join(ROOT, "config", kind)):
            for name in names:
                for r in csv.reader(open(os.path.join(folder, name))):
                    used.update(r)
    address_of = {label: a for a, labels in labels_at.items() for label in labels}
    inner = {}
    for label in sorted(public):
        if label in used:
            if label not in address_of:
                problems.append(f"{label} of {public[label]} is used elsewhere, and the map doesn't have it")
            elif address_of[label] not in functions:
                inner[address_of[label]] = label

    # the rows
    rows = []
    for at in sorted(placed):
        m, s = placed[at]
        end = at + len(objects[m][1].sections[s]["data"])
        inside = sorted(set(starts[bisect.bisect_left(starts, at):bisect.bisect_left(starts, end)])
                        | {a for a in inner if at <= a < end})
        if at not in functions:
            problems.append(f"{at:x}: {objects[m][0]} section {s + 1} starts in no row of functions.csv")
        for a in inside:
            if a in inner:
                symbol = symbol_at(m, s, a - at, True)
                if symbol is None:
                    problems.append(f"{inner[a]} ({a:x}) is used by {public[inner[a]]}'s users, and {objects[m][0]} "
                                    f"section {s + 1} has no symbol at {a - at:#x}")
                    continue
                rows.append([a, inner[a], objects[m][0], s + 1, symbol, at])
                continue
            symbol = symbol_at(m, s, a - at)
            if a == at and symbol is None:
                # an exception handler's, which is a static of no type
                symbol = symbol_at(m, s, 0, True)
            if a != at and symbol is None:
                print(f"{a:x} ({functions[a]['name']}) is in {objects[m][0]} section {s + 1} at {a - at:#x}, with no "
                      "symbol of the library's there: it gets no row")
                continue
            rows.append([a, functions[a]["name"], objects[m][0], s + 1, symbol, at])
    for i, r in enumerate(rows):
        r.append((rows[i + 1][0] if i + 1 < len(rows) else None))
    out_rows = []
    for i, (a, label, member, number, symbol, start, following) in enumerate(rows):
        m, s = placed[start]
        end = start + len(objects[m][1].sections[s]["data"])
        if following is not None and following < end:
            size, fill = following - a, "cc"
        else:
            # to the next section's start, or the end of the range
            gap_end = min([x for x in code_starts if x >= end] + [e for _, e in spans if e >= end])
            pad = set(read(end, gap_end - end))
            if len(pad) > 1:
                problems.append(f"{end:x}: padding of {sorted(pad)}")
            size, fill = gap_end - a, f"{pad.pop():02x}" if pad else "cc"
        # what the rest of the build calls it: the asm's label, which functions.csv has without the decoration
        path = a in functions and asm_file(a)
        first = path and re.search(r"segment .*\n(\S+):", open(path).read())
        if first:
            label = first[1]
        out_rows.append((a, label, member, number, symbol, size, fill))

    # a batch places its own sections alone, and the rest is still the asm's
    placed = {a: v for a, v in placed.items() if wanted(a)}
    placed_code = {a: a + len(objects[m][1].sections[s]["data"]) for a, (m, s) in placed.items()}
    batch_starts = sorted(placed_code)

    def in_placed(address):
        i = bisect.bisect_right(batch_starts, address) - 1
        return i >= 0 and address < placed_code[batch_starts[i]]

    # what the placed sections define
    for at, c in placed.items():
        for name in externals(c) & elsewhere:
            problems.append(f"{at:x}: {objects[c[0]][0]} section {c[1] + 1} defines {name}, which the build has elsewhere")
    defined = {}
    for at, (m, s) in placed.items():
        for x in objects[m][1].symbols.values():
            if x["section"] == s + 1 and x["storage"] == coff.EXTERNAL:
                if x["name"] in defined and defined[x["name"]] != at + x["value"]:
                    problems.append(f"{x['name']} is placed at both {defined[x['name']]:x} and {at + x['value']:x}")
                defined[x["name"]] = at + x["value"]
    # the references
    placed_sections = set(placed.values())
    section_at = {v: a for a, v in placed.items()}
    references = {}
    for at in sorted(placed):
        if not wanted(at):
            continue
        m, s = placed[at]
        obj = objects[m][1]
        declared = set()
        path = asm_file(at)
        if path:
            declared = set(re.findall(r"^extern (\S+?):", open(path).read(), re.M))
        for index, target in targets(m, s, at):
            x = obj.symbols[index]
            k = key(m, x)
            home = x["section"] - 1
            if x["section"] > 0 and (m, home) in placed_sections:
                # a symbol of a placed section, a case label or the section's own
                if section_at[m, home] + x["value"] != target:
                    problems.append(f"{objects[m][0]}: {x['name']} is placed at {section_at[m, home] + x['value']:x}, "
                                    f"and {at:x}'s relocation goes to {target:x}")
                continue
            if x["name"] in SCRIPT_NAMES:
                continue
            if x["name"].startswith(IMPORT):
                # ld's map has them with one underscore less
                if x["name"] not in labels_at.get(target, ()):
                    problems.append(f"{x['name']} goes to {target:x}, where the map has {labels_at.get(target)}")
                continue
            if x["storage"] == coff.EXTERNAL and x["name"] in defined:
                if defined[x["name"]] != target:
                    problems.append(f"{x['name']} is placed at {defined[x['name']]:x}, and {at:x} goes to {target:x}")
                elif x["section"] > 0:
                    # this member's own copy isn't the one placed
                    references[("", x["name"])] = (x["name"], target)
                continue
            found = [label for label in labels_at.get(target, ()) if label in declared] or labels_at.get(target, [])
            if in_placed(target):
                found = [r[1] for r in out_rows if r[0] == target] or found
            if not found:
                # data IDA gave no label of its own: the nearest label's, and how far it is
                near = min((a for a in labels_at if abs(a - target) < NEAR), key=lambda a: abs(a - target), default=None)
                if near is not None:
                    found = [f"{labels_at[near][0]} {'+' if target > near else '-'} {abs(target - near)}"]
            if not found:
                problems.append(f"{objects[m][0]}: {x['name']} goes to {target:x}, which has no label")
                continue
            rkey = ("" if x["storage"] == coff.EXTERNAL else objects[m][0], x["name"])
            if references.setdefault(rkey, (found[0], target))[1] != target:
                problems.append(f"{rkey}: {references[rkey]} and {found[0]} at {target:x}")

    covered = {a for a, *_ in out_rows}
    for a, r in functions.items():
        if wanted(a) and a not in covered and not in_placed(a) and any(lo <= a < hi for lo, hi in spans):
            problems.append(f"{a:x} ({r['name']}) is in no section")
    print(f"{len(placed)} sections, {len(out_rows)} rows, {len(references)} references")
    if problems:
        print("\n".join(problems))
        sys.exit(f"{len(problems)} problems: nothing written")
    folder = libraries.FOLDER
    os.makedirs(folder, exist_ok=True)
    with open(os.path.join(folder, library + ".csv"), "w", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["address", "label", "member", "section", "symbol", "size", "fill"])
        for a, label, member, number, symbol, size, fill in out_rows:
            if wanted(a):
                w.writerow([f"{a:x}", label, member, number, symbol, size, fill])
    with open(os.path.join(folder, library + "-references.csv"), "w", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["member", "symbol", "label"])
        for (member, symbol), (label, _) in sorted(references.items()):
            w.writerow([member, symbol, label])


if __name__ == "__main__":
    main()
