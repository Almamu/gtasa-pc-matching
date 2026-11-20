#!/usr/bin/env python3
"""Measures how much of the data still linked from asm/ our compiled objects already define, and whether it would land
where the original has it (#2746).

usage: data-coverage.py [--list <kind> [--differ]] [--left <n>] [--show <section key>]

Reads the matching build's map (build/obj/gta_sa.map) and the compact exe it matches (build/gta_sa_original.exe), so
build.py has to have ended in "matches" first. No game exe is read but that one, which the build itself made.

Every data section of the objects the build links from src/ (.data, .rdata, .bss, .xdata$x and .CRT$XCU, COMDATs too,
and C's commons) is looked for where the build already sends its symbols: a symbol's name, a static's __local_ name or
the name the readied object gives it (a funclet's table is _eh_funcinfo_<function>) goes through the file's
config/aliases/ row or the map to the asm's label, and the section's start is the address most of them agree on. One
nothing aliases is looked for by its bytes in what asm/ has, its relocations filled in where they go outside it, and
taken where they're found once (a .CRT$XCU entry by its initialiser), or, found more than once (a string that ends
another, GUIDs of the same value), where its object's section before it of the same name ends, if they're there. Then its bytes are compared with the original's,
each relocation's target worked out as the link would (a placed function's section from the map, another data
section's start, an alias or a label), and a .bss section only has to fall inside the asm's .bss. A section with a
symbol the build sends elsewhere than the rest differs (its order isn't the original's), and two found on the same bytes
both count as on another's. A COMDAT many objects have (a string, a __real@, a vtable) is one section, and so is a
function's EH table, with its function's.

What's printed: the compiled sections by kind, found with the original's bytes, found but different (a header's
constants in another order, a table whose source isn't right yet), found on another's bytes, found where asm/ no
longer is (placed already), or
not found (what the original doesn't have where the source has it: a header constant block no file's row places); then,
per output section, how many of the bytes asm/ still has they define, what's left by the kind of label the asm has
there (imports for asm/imports, the linker's), and the order: of the sections found, how many would be in the
original's order if the linker put them in link order, each object where the middle of its functions is in .text and a
COMDAT with the first object that has it, for each section name on its own as the linker groups them, measured as the
longest run in order. Jump tables aren't data here: cl 13 puts them in the function's own section, after its code.

--list prints the sections of one kind (bss, comdat, common, constant, eh, global, initialisers, rtti, string, vtable)
that weren't found or differ, --differ only those that differ; --left the n largest runs left, by label; --show the
dwords that differ of the sections whose key has the text, as ('src_Game_Control_pickups', 3) or ??_7CVehicle@@6B@.
"""
import bisect
import collections
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import coff

ROOT = build.ROOT
MAP = build.REFERENCE_LINK[:-4] + ".map"
EXE = build.REFERENCE
IMAGE_BASE = 0x400000
DIR32, DIR32NB = 6, 7
DATA_SECTIONS = (".rdata", ".data", ".bss", "_rwdseg", ".rsrc")
COMPILED_DATA = (".data", ".rdata", ".bss", ".xdata$x", ".CRT$XCU")
OUTPUT_SECTION = re.compile(r"^(\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)$")
INPUT_SECTION = re.compile(r"^ (\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+)$")
WRAPPED_NAME = re.compile(r"^ (\S+)$")
WRAPPED_REST = re.compile(r"^\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+)$")
SYMBOL = re.compile(r"^\s+0x([0-9a-f]+)\s+(\S+)(?: = .*)?$")
# what IDA's label says the asm's bytes are, for what's left
LEFT_KINDS = [
    (re.compile(r"^(__imp_|imp_)|_import_table$|_dint$|_dbiat$"), "imports"),
    (re.compile(r"^eh_(funcinfo|frames)|^(unwind|tryblock|catch)"), "eh"),
    (re.compile(r"^(vt_|_ZTV|\?\?_7|vtbl)"), "vtable"),
    (re.compile(r"^(flt_|dbl_|__real)"), "constant"),
    (re.compile(r"^(a[A-Z0-9_]|asc_|\?\?_C)"), "string"),
    (re.compile(r"^(off_|jpt_|funcs_)"), "pointers"),
    (re.compile(r"^(unk_|byte_|word_|dword_|qword_|xmmword_|stru_|L_)"), "unnamed"),
]


def read_map(path):
    """The output sections, the input sections by (object, section name) and in address order, and every name's
    address."""
    outputs, inputs, placed, names, labels = {}, {}, [], {}, []
    current = None
    pending = None
    owner = None
    with open(path) as f:
        for line in f:
            line = line.rstrip("\n")
            m = OUTPUT_SECTION.match(line)
            if m and not line.startswith(" "):
                current = m[1]
                outputs[current] = (int(m[2], 16), int(m[3], 16))
                continue
            m = INPUT_SECTION.match(line)
            if not m and pending:
                rest = WRAPPED_REST.match(line)
                if rest:
                    m = (None, pending, rest[1], rest[2], rest[3])
                pending = None
            if m:
                name, address, size, obj = m[1], int(m[2], 16), int(m[3], 16), m[4]
                if address:
                    inputs[obj, name] = address
                if size and address:
                    placed.append((address, size, obj, current))
                owner = obj
                continue
            m = WRAPPED_NAME.match(line)
            if m:
                pending = m[1]
                continue
            m = SYMBOL.match(line)
            if m:
                address = int(m[1], 16)
                name = m[2]
                if " = " in line:
                    names[name] = address
                else:
                    # the map leaves out a name's first underscore, and only the object can tell if it had one
                    names.setdefault(name, address)
                    names.setdefault("_" + name, address)
                if owner and owner.startswith("build/obj/") and current in DATA_SECTIONS and " = " not in line:
                    labels.append((address, name))
    placed.sort()
    labels.sort()
    return outputs, inputs, placed, names, labels


def read_exe(path):
    with open(path, "rb") as f:
        data = f.read()
    pe = struct.unpack_from("<I", data, 0x3c)[0]
    count = struct.unpack_from("<H", data, pe + 6)[0]
    table = pe + 24 + struct.unpack_from("<H", data, pe + 20)[0]
    sections = []
    for i in range(count):
        virtual, va, raw_size, raw = struct.unpack_from("<IIII", data, table + i * 40 + 8)
        sections.append((IMAGE_BASE + va, virtual, data[raw:raw + min(raw_size, virtual)]))

    def read(address, size):
        for start, virtual, raw in sections:
            if start <= address and address + size <= start + virtual:
                piece = raw[address - start:address - start + size]
                return piece + bytes(size - len(piece))
        return None

    # a section's zeros at the end of its raw data aren't initialised: Microsoft's linker puts .bss in .data, and the
    # file has .bss's first bytes up to its file alignment (IplStore.cpp's and eecdstream_osw.cpp's, below 8e4000)
    ends = [(start, start + len(raw.rstrip(b"\0"))) for start, _, raw in sections]

    def initialised(address):
        return any(start <= address < end for start, end in ends)

    return read, initialised


def kind_of(section, obj, index):
    name = section["name"]
    if name == ".xdata$x":
        return "eh"
    if name == ".CRT$XCU":
        return "initialisers"
    if name == ".bss":
        return "bss"
    comdat = section["flags"] & coff.LNK_COMDAT
    symbols = [s["name"] for s in obj.symbols.values() if s["section"] == index + 1 and s["name"] != name]
    if comdat and symbols:
        if symbols[0].startswith("??_C@"):
            return "string"
        if symbols[0].startswith("__real@"):
            return "constant"
        if symbols[0].startswith("??_7"):
            return "vtable"
        if symbols[0].startswith("??_R"):
            return "rtti"
        return "comdat"
    return "global"


def section_key(obj, stem, index):
    """What a section is the same as in other objects: a COMDAT by its symbol, a function's table by its function's,
    as the linker keeps one copy; anything else is the object's own."""
    section = obj.sections[index]
    if section["name"] == coff.TABLE and section["parent"] is not None:
        functions = [s for s in obj.symbols.values() if s["section"] == section["parent"] + 1
                     and s["type"] & coff.FUNCTION_TYPE and s["storage"] == coff.EXTERNAL]
        if functions:
            return (coff.TABLE, functions[0]["name"])
    symbols = [s for s in obj.symbols.values() if s["section"] == index + 1 and s["name"] != section["name"]]
    if section["flags"] & coff.LNK_COMDAT and symbols and symbols[0]["storage"] == coff.EXTERNAL:
        return (section["name"], symbols[0]["name"])
    return (stem, index)


def left_kind(label):
    for pattern, kind in LEFT_KINDS:
        if pattern.search(label):
            return kind
    return "named"


def longest_in_order(values):
    """The longest increasing run of a sequence, not necessarily contiguous."""
    tails = []
    for value in values:
        i = bisect.bisect_left(tails, value)
        if i == len(tails):
            tails.append(value)
        else:
            tails[i] = value
    return len(tails)


def measure(show=None):
    """Every compiled data section found, and how: results by section key, (status, base, how, bytes differing[,
    relocations not worked out]), with sections, each key's copies, and what asm/ has (asm_ranges, labels, read)."""
    if os.path.exists(build.DOESNT_MATCH) or not os.path.exists(MAP):
        sys.exit("run build.py first: it has to end in matches")
    outputs, inputs, placed, names, labels = read_map(MAP)
    read, initialised = read_exe(EXE)
    # what asm/ still has, by address, and in which output section
    asm_ranges = [(a, s, o, out) for a, s, o, out in placed if out in DATA_SECTIONS and o.startswith("build/obj/")
                  and re.match(r"build/obj/[0-9a-f]{8}", o)]
    starts = [a for a, *_ in asm_ranges]

    def asm_range(address):
        i = bisect.bisect_right(starts, address) - 1
        if i >= 0 and address < asm_ranges[i][0] + asm_ranges[i][1]:
            return asm_ranges[i]
        return None

    def in_asm(address, size):
        """Whether all of a range is the asm's, across files: gen-asm.py cut them where it liked."""
        while size > 0:
            where = asm_range(address)
            if where is None:
                return False
            size -= where[0] + where[1] - address
            address = where[0] + where[1]
        return True

    rows = build.read_rows(build.MATCHED)
    source_of = {}
    text_start = {}
    for row in rows:
        stem = row["source"].replace("/", "_").rsplit(".", 1)[0]
        source_of[stem] = row["source"]
        if row["status"] == build.MATCHING and not row["symbol"].startswith("_$E"):
            text_start.setdefault(stem, []).append(int(row["address"], 16))
    # a unit with only data has no function (build.data_sources)
    for source in build.data_sources():
        source_of.setdefault(source.replace("/", "_").rsplit(".", 1)[0], source)
    # where an object is in link order: the middle of its functions, as inline copies can be anywhere
    text_start = {stem: sorted(found)[len(found) // 2] for stem, found in text_start.items()}
    # the readied objects the matching link loaded, as its map says (another link may have written the .rsp since)
    with open(MAP) as f:
        readies = [line.split()[1] for line in f if line.startswith("LOAD ") and line.strip().endswith(".ready.obj")]

    # every compiled data section: (key, obj path, index) with what's needed to find and compare it
    sections = {}
    order = []
    for ready_path in readies:
        stem = os.path.basename(ready_path).split(".")[0]
        compiled = os.path.join(ROOT, os.path.dirname(ready_path), stem + ".obj")
        if not os.path.exists(compiled) or stem not in source_of:
            continue
        obj = coff.Object(compiled)
        ready = coff.Object(os.path.join(ROOT, ready_path))
        own = {row["name"]: row["label"] for row in build.read_file(build.list_file(build.ALIASES, source_of[stem]))}
        order.append(stem)
        # C's uninitialised globals are commons, which the linker gives room in .bss: each is given a section of its
        # own here, as if it were one
        commons = {}
        for index, symbol in obj.symbols.items():
            if symbol["section"] == 0 and symbol["storage"] == coff.EXTERNAL and symbol["value"]:
                obj.sections.append({"name": ".bss", "flags": coff.UNINITIALIZED, "data": bytes(symbol["value"]),
                                     "relocations": [], "parent": None, "header": None})
                commons[len(obj.sections) - 1] = symbol["name"]
                symbol.update(section=len(obj.sections), value=0)
        for i, section in enumerate(obj.sections):
            if section["name"] not in COMPILED_DATA or not section["data"]:
                continue
            comdat = section["flags"] & coff.LNK_COMDAT
            symbols = [s for s in obj.symbols.values() if s["section"] == i + 1 and s["name"] != section["name"]]
            key = ("COMMON", commons[i]) if i in commons else section_key(obj, stem, i)
            entry = {"stem": stem, "obj": obj, "ready": ready, "ready_path": ready_path, "index": i, "own": own,
                     "kind": "common" if i in commons else kind_of(section, obj, i), "size": len(section["data"]),
                     "comdat": bool(comdat)}
            sections.setdefault(key, []).append(entry)
    order_of = {stem: (text_start.get(stem, 1 << 32), stem) for stem in order}

    def label_address(label):
        name, _, offset = label.partition(" + ")
        if name not in names:
            return None
        return names[name] + (int(offset) if offset else 0)

    def name_address(entry, name):
        if name in entry["own"]:
            return label_address(entry["own"][name])
        return names.get(name)

    bases = {}
    elsewhere = {}

    def symbol_address(entry, index):
        """Where the link sends a symbol: by the name the readied object gives it (a funclet's table is
        _eh_funcinfo_<function>), its __local_ name if it's static, else its own."""
        obj = entry["obj"]
        symbol = obj.symbols[index]
        ready_name = entry["ready"].symbols[index]["name"]
        for name in (ready_name, obj.local_name(symbol["name"]) if symbol["storage"] == coff.STATIC else None,
                     symbol["name"]):
            if name:
                address = name_address(entry, name)
                if address is not None:
                    return address
        return None

    # first pass: where the build already sends each section's symbols, or puts it, a section config/data/ places
    for key, entries in sections.items():
        placed_here = [entry for entry in entries
                       if entry["index"] < len(entry["ready"].sections)
                       and re.match(r"^\.d[0-9a-f]{6}$", entry["ready"].sections[entry["index"]]["name"])]
        if placed_here:
            bases[key] = (int(placed_here[0]["ready"].sections[placed_here[0]["index"]]["name"][2:], 16), "placed")
            elsewhere[key] = 0
            entries.sort(key=lambda entry: entry is not placed_here[0])
            continue
        votes = collections.Counter()
        voters = collections.Counter()
        for entry in entries:
            obj = entry["obj"]
            for index, s in obj.symbols.items():
                if s["section"] != entry["index"] + 1 or s["name"] == obj.sections[entry["index"]]["name"]:
                    continue
                if s["storage"] not in (coff.EXTERNAL, coff.STATIC):
                    continue
                address = symbol_address(entry, index)
                if address is not None:
                    votes[address - s["value"]] += 1
                    voters[id(entry)] += 1
        if votes:
            bases[key] = (votes.most_common(1)[0][0], "aliased")
            # a symbol the build sends elsewhere than the rest says the section's order isn't the original's
            elsewhere[key] = sum(votes.values()) - votes.most_common(1)[0][1]
            # the copy compared is one the build sends somewhere, as only that one's names are the link's
            entries.sort(key=lambda entry: -voters[id(entry)])
    def target(entry, index):
        obj = entry["obj"]
        s = obj.symbols[index]
        if s["storage"] == coff.WEAK_EXTERNAL and "default" in s and name_address(entry, s["name"]) is None:
            return target(entry, s["default"])
        if s["section"] > 0:
            home = s["section"] - 1
            if obj.sections[home]["flags"] & coff.EXECUTE:
                placed_at = inputs.get((entry["ready_path"], entry["ready"].sections[home]["name"]))
                if placed_at is not None:
                    return placed_at + s["value"]
            elif section_key(entry["obj"], entry["stem"], home) in bases:
                return bases[section_key(entry["obj"], entry["stem"], home)][0] + s["value"]
            if s["name"] == obj.sections[home]["name"]:
                return None
        return symbol_address(entry, index)

    # then by bytes alone, for what nothing aliases, relocations filled in where they don't point into the section
    asm_bytes = {}
    ambiguous = {}
    for address, size, _, out in asm_ranges:
        if initialised(address):
            asm_bytes[address] = read(address, size)
    for key, entries in sections.items():
        if key in bases:
            continue
        entry = entries[0]
        section = entry["obj"].sections[entry["index"]]
        if section["flags"] & coff.UNINITIALIZED or len(section["data"]) < 4:
            continue
        want = bytearray(section["data"])
        for offset, index, kind in section["relocations"]:
            symbol = entry["obj"].symbols[index]
            address = None if symbol["section"] == entry["index"] + 1 or kind not in (DIR32, DIR32NB) \
                else target(entry, index)
            if address is None:
                want = None
                break
            addend = struct.unpack_from("<I", want, offset)[0]
            struct.pack_into("<I", want, offset,
                             (addend + address - (IMAGE_BASE if kind == DIR32NB else 0)) & 0xffffffff)
        if want is None:
            continue
        want = bytes(want)
        found = []
        for start, data in asm_bytes.items():
            at = data.find(want)
            while at >= 0 and len(found) < 2:
                found.append(start + at)
                at = data.find(want, at + 1)
            if len(found) > 1:
                break
        if len(found) == 1:
            bases[key] = (found[0], "by bytes")
        elif found:
            ambiguous[key] = want

    # bytes found more than once (a string that ends another, GUIDs with the same value): taken where the object's
    # section before it, in section order and of the same name, ends, if they're there, as the linker lays a file's
    # sections out in that order
    if ambiguous:
        by_object = collections.defaultdict(list)
        for key, entries in sections.items():
            for entry in entries:
                by_object[entry["stem"], entry["obj"].sections[entry["index"]]["name"]].append((entry["index"], key))
        for found_in in by_object.values():
            found_in.sort()
            for (_, before), (_, key) in zip(found_in, found_in[1:]):
                if key not in ambiguous or before not in bases:
                    continue
                section = sections[key][0]["obj"].sections[sections[key][0]["index"]]
                n = section["flags"] >> 20 & 0xf
                align = 1 << (n - 1) if n else 16
                at = -(-(bases[before][0] + sections[before][0]["size"]) // align) * align
                want = ambiguous[key]
                if in_asm(at, len(want)) and read(at, len(want)) == want:
                    bases[key] = (at, "by order")

    # second pass: compare
    results = {}
    for key, (base, how) in bases.items():
        entry = sections[key][0]
        section = entry["obj"].sections[entry["index"]]
        size = len(section["data"])
        where = asm_range(base)
        if not in_asm(base, size):
            # partly or wholly outside what asm/ has: placed already, or a wrong vote
            inside = asm_range(base) or asm_range(base + size - 1)
            results[key] = ("outside" if inside is None else "straddles", base, how, 0)
            continue
        if elsewhere.get(key):
            results[key] = ("differ", base, how, 0, f"{elsewhere[key]} of its symbols go elsewhere")
            continue
        if section["flags"] & coff.UNINITIALIZED:
            results[key] = ("match" if not initialised(base) else "differ", base, how, 0 if not initialised(base) else size)
            continue
        want = bytearray(section["data"])
        mask = bytearray(size)
        unresolved = 0
        for offset, index, kind in section["relocations"]:
            if kind not in (DIR32, DIR32NB) or offset + 4 > size:
                mask[offset:offset + 4] = b"\1" * 4
                continue
            address = target(entry, index)
            if address is None:
                unresolved += 1
                mask[offset:offset + 4] = b"\1" * 4
                continue
            addend = struct.unpack_from("<I", want, offset)[0]
            value = (addend + address - (IMAGE_BASE if kind == DIR32NB else 0)) & 0xffffffff
            struct.pack_into("<I", want, offset, value)
        got = read(base, size)
        differ = sum(1 for i in range(size) if not mask[i] and want[i] != got[i])
        if show and show in str(key):
            names_at = {offset: entry["obj"].symbols[index]["name"] for offset, index, _ in section["relocations"]}
            for i in range(0, size, 4):
                if want[i:i + 4] != got[i:i + 4]:
                    print(f"{base + i:x}: ours {want[i:i + 4].hex()} original {got[i:i + 4].hex()} {names_at.get(i, '')}")
        status = "match" if not differ else "differ"
        results[key] = (status, base, how, differ, unresolved) if unresolved else (status, base, how, differ)

    # two sections found on the same bytes can't both be right (a .bss section is only checked for where it is)
    found = sorted((result[1], key) for key, result in results.items() if result[0] == "match")
    end, last = 0, None
    for base, key in found:
        size = sections[key][0]["size"]
        if base < end:
            results[key] = ("overlaps",) + results[key][1:]
            results[last] = ("overlaps",) + results[last][1:]
        if base + size > end:
            end, last = base + size, key

    return {"results": results, "sections": sections, "asm_ranges": asm_ranges, "labels": labels, "read": read,
            "initialised": initialised, "asm_range": asm_range, "order_of": order_of, "names": names,
            "inputs": inputs, "target": target}


def main():
    listing = sys.argv[sys.argv.index("--list") + 1] if "--list" in sys.argv else None
    only_differ = "--differ" in sys.argv
    show = sys.argv[sys.argv.index("--show") + 1] if "--show" in sys.argv else None
    largest = int(sys.argv[sys.argv.index("--left") + 1]) if "--left" in sys.argv else 0
    found = measure(show)
    results, sections, asm_ranges, labels = found["results"], found["sections"], found["asm_ranges"], found["labels"]
    read, initialised, asm_range, order_of = found["read"], found["initialised"], found["asm_range"], found["order_of"]
    # coverage, by output section and kind
    covered = {}
    by_kind = collections.defaultdict(lambda: collections.Counter())
    counts = collections.defaultdict(lambda: collections.Counter())
    for key, result in results.items():
        entry = sections[key][0]
        where = asm_range(result[1])
        out = where[3] if where else "elsewhere"
        counts[entry["kind"]][result[0]] += 1
        if result[0] != "match":
            continue
        for address in range(result[1], result[1] + entry["size"]):
            if address not in covered:
                covered[address] = entry["kind"]
                by_kind[out][entry["kind"]] += 1
    for key, entries in sections.items():
        if key not in results:
            counts[entries[0]["kind"]]["unlocated"] += 1

    label_starts = [a for a, _ in labels]
    print("compiled data sections, by kind: found and the same / differ / on another's bytes / outside asm/ / not found")
    for kind in sorted(counts):
        c = counts[kind]
        print(f"  {kind:13} {c['match']:6} {c['differ']:6} {c['overlaps']:6} {c['outside'] + c['straddles']:6} "
              f"{c['unlocated']:6}")
    print()
    total_asm = total_covered = 0
    for out in DATA_SECTIONS:
        ranges = [(a, s, o) for a, s, o, section in asm_ranges if section == out]
        size = sum(s for _, s, _ in ranges)
        if not size:
            continue
        have = sum(by_kind[out].values())
        total_asm += size
        total_covered += have
        print(f"{out}: asm/ has {size:#x} bytes in {len(ranges)} files, compiled sections define {have:#x} "
              f"({100 * have / size:.1f}%)")
        for kind, n in by_kind[out].most_common():
            print(f"    {kind:13} {n:#9x}")
        left = collections.Counter()
        padding = 0
        by_label = collections.Counter()
        for n, (start, length, path) in enumerate(ranges):
            data = read(start, length) if initialised(start) else None
            # the import tables of asm/imports are the linker's, whatever IDA's labels say
            imports = os.path.exists(os.path.join(ROOT, "asm", "imports", os.path.basename(path)[:-4] + ".asm"))
            # the section's last file runs to its file alignment: zeros after what's covered there are the linker's
            end = start + length
            if n == len(ranges) - 1 and data is not None:
                while end > start and data[end - start - 1] == 0 and end - 1 not in covered:
                    end -= 1
                padding += start + length - end
            for address in range(start, end):
                if address in covered:
                    continue
                i = bisect.bisect_right(label_starts, address) - 1
                label = labels[i][1] if i >= 0 and labels[i][0] >= start else "L_"
                if data is not None and data[address - start] == 0 and label == "L_":
                    padding += 1
                    continue
                left["imports" if imports else left_kind(label) if out != ".bss" else "bss"] += 1
                by_label[out, labels[i][0] if i >= 0 and labels[i][0] >= start else start, label] += 1
        print(f"  left: {sum(left.values()):#x}" + (f" (and {padding:#x} zeros before any label or at the end)" if padding else ""))
        for kind, n in left.most_common():
            print(f"    {kind:13} {n:#9x}")
        if largest:
            print("  the largest left, by the asm's label:")
            for (_, address, label), n in by_label.most_common(largest):
                print(f"    {address:x} {label} {n:#x}")
        # order: sections found, by where link order would put them
        found = []
        for key, result in results.items():
            if result[0] != "match" or not asm_range(result[1]) or asm_range(result[1])[3] != out:
                continue
            owners = sorted(order_of[entry["stem"]] + (entry["index"],) for entry in sections[key])
            name = sections[key][0]["obj"].sections[sections[key][0]["index"]]["name"]
            found.append((owners[0], result[1], key[0] in order_of, name))
        found.sort()
        # the linker groups sections by their whole name, so each name is in order on its own
        for name in sorted({f[3] for f in found}):
            line = []
            for what, which in (("own", [f for f in found if f[2] and f[3] == name]),
                                ("with COMDATs", [f for f in found if f[3] == name])):
                if which:
                    in_order = longest_in_order([f[1] for f in which])
                    line.append(f"{what} {in_order} of {len(which)} ({100 * in_order / len(which):.1f}%)")
            print(f"  in link order, {name}: " + ", ".join(line))
        print()
    print(f"all: {total_covered:#x} of {total_asm:#x} bytes ({100 * total_covered / max(total_asm, 1):.1f}%)")
    if listing:
        print()
        for key, entries in sorted(sections.items(), key=lambda item: str(item[0])):
            entry = entries[0]
            if entry["kind"] != listing:
                continue
            result = results.get(key, ("unlocated",))
            if result[0] == "match" or (only_differ and result[0] != "differ"):
                continue
            where = f" at {result[1]:x} ({result[2]})" if len(result) > 1 else ""
            extra = f", {result[3]} bytes differ" if result[0] == "differ" and not isinstance(result[-1], str) else \
                f", {result[-1]}" if isinstance(result[-1], str) else ""
            print(f"{result[0]}{where}{extra}: {entry['stem']} section {entry['index'] + 1} {key[1] if key[0] != entry['stem'] else ''}")


if __name__ == "__main__":
    main()
