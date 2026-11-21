#!/usr/bin/env python3
"""Links the matching build's objects with VS.NET 2002's LINK.EXE 7.0 instead of GNU ld, and says how far that is from
the original (ROADMAP.md, Phase 2; docs/decompiling.md#linking-with-link-70).

usage: link7.py [--emulate-order] [--order-file] [--compare]

It's a measurement, not a build: run tools/build.py first (it has to end in `matches`), as this takes its objects and
its link's results. What LINK is given is what the original's linker was given, as far as the tree has it:

- **Objects, unchanged**, on the command line in the original's order: cl's objects of src/ as cl wrote them (not
  build.py's readied copies, whose sections are renamed for the script), the hand-written asm of src/ as ML writes it
  (not split), what's left of asm/ (HASP4, the data files) as ML's objects, libjpeg's objects (the original has them
  among the game's), and the resources as rc.exe's .res. An object's place is where its first function of its own is
  in the original (an inline copy can be another object's, as LINK keeps a COMDAT from the first object that has it);
  one with no code goes after the object whose data comes just before its own. LINK orders the output sections by
  their first object, code first, so HASP4's _TEXT_HA (data) going ahead of RenderWare's baprocfp.asm gives the
  original's .text, _rwcseg, .rdata, .data, _TEXT_HA, _rwdseg, .rsrc.
- **Libraries as archives**, which LINK pulls members out of as it resolves names: the C runtime (by the objects'
  /DEFAULTLIB), DELAYIMP, D3DX, DirectInput, QuickTime and the GUID libraries from deps/, and the import libraries
  (the Platform SDK's, DirectX 9's, and LIB /DEF of config/imports/). libpng and zlib, which the original has among
  RenderWare's libraries, are given as objects at their place, as RenderWare is: the tree has no RenderWare .lib.
- **No import thunks, import tables or IAT from asm/**: LINK writes them from the import libraries and /DELAYLOAD.
- **The names only config/aliases/ joins**: where an object asks for a name nothing defines (a C function declared
  as C++, a global declared under another name), the reference link's map gives the address the script sent it to,
  and a name defined there by the inputs, and a COFF object of weak externals (each the name, defaulting to that one:
  what ML's ALIAS writes) joins them. LINK 7.0 has no /ALTERNATENAME. A name sent into the middle of another
  object's data has no defined name at its address: it gets an absolute symbol at its address, which only a link at
  the original's addresses can use, so each of those is a source fix still to make.

The flags are the original's as far as its image says: /FIXED (no .reloc), /OPT:NOREF (it keeps functions nothing
calls), /FILEALIGN:0x200, /BASE:0x400000, /SUBSYSTEM:WINDOWS,4.0, /STACK and /HEAP of 0x200000,0x1000, and
/DELAYLOAD of d3d9, DINPUT8, DSOUND and DDRAW. /NODEFAULTLIB:LIBC is ours: libsource.py compiles zlib and libpng
without /MT, so their objects ask for LIBC.

--emulate-order gives every cl object its sections in the original's order first (the order build.py places them in,
and for a COMDAT the first object has, where the original has another object's copy), which stands in for sources
that define their functions and data so that cl emits them as the original's did. Nothing's bytes change, only the
section table's order, so what's left different is what LINK itself does differently and what the sources still emit
that the original's didn't (inline copies in another object).

--order-file writes build/link7/order.txt, an /ORDER file of every function's COMDAT in the original's order, and
links with it: LINK puts what it names first, in that order, and everything else after, and it won't take a static
function (LNK4037), so it can't give the original's order (the measurement is in the docs).

--compare prints, against build/gta_sa_original.exe and the reference link's map: each section's share of equal
bytes, how many objects' symbols are where the original has them relative to each other, the library members' order,
and what the sources would need for LINK (source_order): the objects whose own functions cl emits in another order
than the original's, and the COMDATs LINK would take from another object than the original's. It all goes to build/link7/: link.rsp (the command line), objects.txt (the order), aliases.obj, gta_sa.exe and
its map.
"""
import bisect
import collections
import difflib
import glob
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402
import coff  # noqa: E402
import imports  # noqa: E402
import libraries  # noqa: E402
import vc7  # noqa: E402

ROOT = build.ROOT
OUT = os.path.join(build.BUILD, "link7")
MAP = build.REFERENCE_LINK[:-4] + ".map"
OUTPUT = os.path.join(OUT, "gta_sa.exe")
SECTION = re.compile(r"^(\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)")
ONE = re.compile(r"^ (\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+\.obj)$")
NAME = re.compile(r"^ (\S+)$")
TAIL = re.compile(r"^\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+\.obj)$")
SYMBOL = re.compile(r"^\s+0x([0-9a-f]{8})\s+(\S.*)$")
PLACED = re.compile(r"^\.[fxd]([0-9a-f]{6})$")
CODE = (".text", "_rwcseg")
# where the game's funclets start: an inline copy's first owner is looked for in .text proper only
FUNCLETS = 0x837000
ASM_SOURCES = sorted(os.path.relpath(p, ROOT).replace(os.sep, "/") for p in glob.glob(os.path.join(ROOT, "src", "**", "*.asm"), recursive=True))
FLAGS = [
    "/NOLOGO", "/OUT:gta_sa.exe", "/MAP:gta_sa.map", "/FIXED", "/OPT:NOREF", "/INCREMENTAL:NO", "/FILEALIGN:0x200",
    "/BASE:0x400000", "/SUBSYSTEM:WINDOWS,4.0", "/STACK:0x200000,0x1000", "/HEAP:0x200000,0x1000",
    "/DELAYLOAD:d3d9.dll", "/DELAYLOAD:DINPUT8.dll", "/DELAYLOAD:DSOUND.dll", "/DELAYLOAD:DDRAW.dll",
    "/NODEFAULTLIB:LIBC",
]
# the asm/ files LINK writes itself: the IAT (the dumped one, asm/imports), and what imports.py and thunks.py write
SKIPPED = ("build/obj/import-thunks.obj",)
WEAK_EXTERNAL, SEARCH_ALIAS, ABSOLUTE = 105, 3, -1


def reference_map():
    """The reference link's map: its input sections as (output section, address, size, object), and its symbols' and
    the script's names by address."""
    found, names, by_address = [], {}, collections.defaultdict(list)
    out = None
    with open(MAP, errors="replace") as f:
        lines = f.read().split("\n")
    i = 0
    while i < len(lines):
        line = lines[i]
        m = SECTION.match(line)
        if m and not line.startswith(" "):
            out = m[1]
        m = ONE.match(line)
        if m:
            found.append((out, int(m[2], 16), int(m[3], 16), m[4]))
        elif NAME.match(line) and i + 1 < len(lines) and TAIL.match(lines[i + 1]):
            t = TAIL.match(lines[i + 1])
            found.append((out, int(t[1], 16), int(t[2], 16), t[3]))
            i += 1
        else:
            m = SYMBOL.match(line)
            if m:
                name = m[2].strip().split(" = ")[0].strip()
                if " " not in name:
                    names.setdefault(name, int(m[1], 16))
                    by_address[int(m[1], 16)].append(name)
        i += 1
    return [c for c in found if c[2]], names, by_address


def section_names(data):
    count = struct.unpack_from("<H", data, 2)[0]
    table, symbols = struct.unpack_from("<II", data, 8)
    strings = table + symbols * coff.SYMBOL_SIZE
    names = []
    for i in range(count):
        raw = data[20 + i * 40:28 + i * 40]
        if raw[:1] == b"/":
            offset = strings + int(raw[1:].rstrip(b"\0"))
            names.append(data[offset:data.index(b"\0", offset)].decode("latin-1"))
        else:
            names.append(raw.rstrip(b"\0").decode("latin-1"))
    return names


def section_symbols(data):
    """Each section's definition (its aux: COMDAT selection, associated section) and the external a COMDAT defines at
    its start, as ({section: selection}, {section: name})."""
    count = struct.unpack_from("<H", data, 2)[0]
    table, symbols = struct.unpack_from("<II", data, 8)
    strings = table + symbols * coff.SYMBOL_SIZE
    flags = [struct.unpack_from("<I", data, 20 + i * 40 + 36)[0] for i in range(count)]
    selection, defines = {}, {}
    i = 0
    while i < symbols:
        offset = table + i * coff.SYMBOL_SIZE
        value, section = struct.unpack_from("<Ih", data, offset + 8)
        storage, aux = data[offset + 16], data[offset + 17]
        if storage == coff.STATIC and aux and section > 0:
            selection.setdefault(section - 1, data[offset + coff.SYMBOL_SIZE + 14])
        elif storage == coff.EXTERNAL and section > 0 and not value and flags[section - 1] & coff.LNK_COMDAT:
            raw = data[offset:offset + 8]
            if raw[:4] == b"\0\0\0\0":
                start = strings + struct.unpack_from("<I", raw, 4)[0]
                name = data[start:data.index(b"\0", start)].decode("latin-1")
            else:
                name = raw.rstrip(b"\0").decode("latin-1")
            defines.setdefault(section - 1, name)
        i += 1 + aux
    return selection, defines


def own_addresses(ready):
    """Where the reference link put a readied object's functions that are its own, not inline copies (COMDAT
    selection 2, any one)."""
    with open(ready, "rb") as f:
        data = f.read()
    selection, _ = section_symbols(data)
    found = []
    for index, name in enumerate(section_names(data)):
        m = PLACED.match(name)
        if m and name.startswith(".f") and selection.get(index) != 2 and int(m[1], 16) < FUNCLETS:
            found.append(int(m[1], 16))
    return found


def object_order(contributions):
    """The objects in the original's order: by their first function of their own in its code, else by their first
    contribution; one with no code right after the object whose data comes just before its own."""
    first = {}
    for section, address, _, path in contributions:
        if section in CODE:
            first[path] = min(first.get(path, 1 << 40), address)
    for path in list(first):
        if path.startswith("build/src/"):
            own = own_addresses(os.path.join(ROOT, path))
            if own:
                first[path] = min(own)
    rank = dict(first)
    by_section = collections.defaultdict(list)
    for section, address, _, path in contributions:
        by_section[section].append((address, path))
    for items in by_section.values():
        last = 0
        for _, path in sorted(items):
            if path in first:
                last = first[path]
            elif path not in rank:
                rank[path] = last + 0.5
    return sorted(rank, key=lambda path: (rank[path], path))


def permute(raw, ready, output, extra):
    """The object with its section table in the order of the addresses the reference link put its sections at (those
    of ready, build.py's readied copy, whose sections are renamed .f/.x/.d<address>), and for a COMDAT of extra's at
    the address the original has the copy at. The rest keep their order, after those. Symbols and associative
    COMDATs are renumbered; no section's bytes change."""
    with open(raw, "rb") as f:
        data = bytearray(f.read())
    with open(ready, "rb") as f:
        names = section_names(f.read())
    count = struct.unpack_from("<H", data, 2)[0]
    keys = []
    for i, name in enumerate(names):
        m = PLACED.match(name)
        keys.append((0, int(m[1], 16), i) if m else (0, extra[i], i) if i in extra else (1, 0, i))
    order = [i for _, _, i in sorted(keys)]
    position = {old: new for new, old in enumerate(order)}
    headers = bytes(data[20:20 + count * 40])
    for new, old in enumerate(order):
        data[20 + new * 40:60 + new * 40] = headers[old * 40:old * 40 + 40]
    table, symbols = struct.unpack_from("<II", data, 8)
    i = 0
    while i < symbols:
        offset = table + i * coff.SYMBOL_SIZE
        section = struct.unpack_from("<h", data, offset + 12)[0]
        storage, aux = data[offset + 16], data[offset + 17]
        if section > 0:
            struct.pack_into("<h", data, offset + 12, position[section - 1] + 1)
            if storage == coff.STATIC and aux and data[offset + coff.SYMBOL_SIZE + 14] == coff.ASSOCIATIVE:
                number = struct.unpack_from("<H", data, offset + coff.SYMBOL_SIZE + 12)[0]
                struct.pack_into("<H", data, offset + coff.SYMBOL_SIZE + 12, position[number - 1] + 1)
        i += 1 + aux
    with open(output, "wb") as f:
        f.write(data)


def write_weak(path, aliases, absolutes):
    """A COFF object with no sections: a weak external per alias (searched as an alias, as ML's ALIAS writes it) and
    an absolute symbol per (name, address)."""
    symbols, strings = bytearray(), bytearray(4)
    count = 0

    def name(text):
        raw = text.encode("latin-1")
        if len(raw) <= 8:
            return raw.ljust(8, b"\0")
        strings.extend(raw + b"\0")
        return b"\0\0\0\0" + struct.pack("<I", len(strings) - len(raw) - 1)

    def symbol(text, value, section, storage, aux=0):
        nonlocal count
        symbols.extend(name(text) + struct.pack("<IhHBB", value, section, 0, storage, aux))
        count += 1
        return count - 1

    for alias, target in aliases:
        index = symbol(target, 0, 0, coff.EXTERNAL)
        symbol(alias, 0, 0, WEAK_EXTERNAL, 1)
        symbols.extend(struct.pack("<II", index, SEARCH_ALIAS) + bytes(10))
        count += 1
    for text, value in absolutes:
        symbol(text, value, ABSOLUTE, coff.EXTERNAL)
    struct.pack_into("<I", strings, 0, len(strings))
    with open(path, "wb") as f:
        f.write(struct.pack("<HHIIIHH", 0x14c, 0, 0, 20, count, 0, 0) + symbols + strings)


def raw_object(path, emulate, owned, addresses):
    """What LINK is given for an input of the reference link."""
    base = os.path.basename(path)
    if path == os.path.relpath(build.RESOURCE_OBJECT, ROOT).replace(os.sep, "/"):
        return os.path.join(build.RESOURCE_FOLDER, "gta_sa.res")
    if not path.startswith("build/src/"):
        return os.path.join(ROOT, path)
    stem = base.split(".")[0]
    for source in ASM_SOURCES:
        if source.replace("/", "_")[:-4] == stem:
            folder = os.path.join(OUT, "asm")
            os.makedirs(folder, exist_ok=True)
            result = vc7.run("ML.EXE", vc7.ML_FLAGS + [f"/Fo{stem}.obj", vc7.winpath(os.path.join(ROOT, source))], folder)
            if result.returncode:
                sys.exit(result.stdout)
            return os.path.join(folder, stem + ".obj")
    raw = next((p for p in (os.path.join(build.SRC_OBJ, stem + ".obj"), os.path.join(build.DRAFT_OBJ, stem + ".obj"))
                if os.path.exists(p)), None)
    if raw is None:
        sys.exit(f"no object of cl's for {path}: run tools/build.py first")
    if not emulate:
        return raw
    with open(raw, "rb") as f:
        _, defines = section_symbols(f.read())
    extra = {}
    for index, name in defines.items():
        if name not in owned:
            owned.add(name)
            if name in addresses:
                extra[index] = addresses[name]
    folder = os.path.join(OUT, "emulated")
    os.makedirs(folder, exist_ok=True)
    output = os.path.join(folder, stem + ".obj")
    permute(raw, os.path.join(ROOT, path), output, extra)
    return output


def library_inputs(objects):
    """The archives of deps/ LINK searches, in the order their members first come in the original, and the objects
    of the libraries built from thirdparty/ (libsource.py), each where its members are."""
    found = libraries.libraries()
    archives, inputs = [], {}
    wanted = collections.defaultdict(set)
    for path in objects:
        if path.startswith("build/obj/libraries/"):
            wanted[path.split("/")[3]].add(path)
    for library, paths in wanted.items():
        row = found[library]
        if row["path"] == libraries.GENERATED:
            continue
        if not row["path"].startswith("thirdparty/"):
            archive = os.path.join(ROOT, "deps", *row["path"].split("/"))
            for path in paths:
                inputs[path] = archive
            continue
        rows = libraries.read()
        members = sorted({member for library_, member, *_ in libraries.slots(rows).values() if library_ == library})
        folder = os.path.join(OUT, "members", library)
        os.makedirs(folder, exist_ok=True)
        for name, data in libraries.library_members(row, {m: {} for m in members}):
            target = os.path.join(folder, f"{members.index(name):03d}-{name.replace(chr(92), '/').rsplit('/', 1)[-1]}")
            with open(target, "wb") as f:
                f.write(data)
        for path in paths:
            inputs[path] = os.path.join(folder, os.path.basename(path))
    for path in objects:
        if inputs.get(path, "").endswith((".lib", ".LIB", ".Lib")) and inputs[path] not in archives:
            archives.append(inputs[path])
    return inputs, archives


def import_libraries():
    found = [os.path.join(ROOT, "deps", folder, name) for folder, names in imports.LIBRARIES for name in names]
    for path in sorted(glob.glob(os.path.join(ROOT, "config", "imports", "*.def"))):
        library = os.path.join(OUT, os.path.basename(path)[:-4] + ".lib")
        vc7.run("LIB.EXE", ["/NOLOGO", "/MACHINE:X86", f"/DEF:{vc7.winpath(path)}", f"/OUT:{vc7.winpath(library)}"], OUT)
        found.append(library)
    return found


def run_link(inputs, flags):
    rsp = os.path.join(OUT, "link.rsp")
    with open(rsp, "w") as f:
        f.write("\n".join(flags + [f'"{vc7.winpath(p)}"' for p in inputs]) + "\n")
    result = vc7.run("LINK.EXE", ["@" + vc7.winpath(rsp)], OUT)
    return result.returncode, result.stdout + result.stderr


def unresolved(log):
    return sorted({m[1] or m[2] for m in re.finditer(r"unresolved external symbol (?:\"[^\"]*\" \((\S+)\)|(\S+))", log)})


def aliases_for(names, inputs, symbols, by_address):
    """For each name nothing defines: the name the inputs define at the address the reference link sent it to, or
    that address."""
    defined = set()
    for path in inputs:
        if path.lower().endswith((".lib", ".res")):
            continue
        obj = coff.Object(path)
        for s in obj.symbols.values():
            if s["storage"] == coff.EXTERNAL and (s["section"] > 0 or s["value"]):
                defined.add(s["name"])
    contested = collections.defaultdict(list)
    for row in build.read_rows(build.ALIASES):
        contested[row["name"]].append(row["label"])
    # what asm/ calls an import's thunk (GetProcAddress), which LINK names by the import library (_GetProcAddress@8)
    thunk = {address: row["import"][len("__imp_"):] for address, row in build.thunks.read().items() if row["kind"] == "jmp"}
    weak, absolute = [], []
    for name in names:
        address = symbols.get(name)
        if address is None:
            address = next((symbols[label] for label in contested.get(name, ()) if label in symbols), None)
        if address is None:
            print(f"{name}: the reference link has no address for it")
            continue
        here = by_address[address]
        target = (next((n for n in here if n in defined and n != name), None)
                  or next(("_" + n for n in here if "_" + n in defined and "_" + n != name), None)
                  or next((n for n in here if n != name and n.startswith(build.CONSTANTS)), None)
                  or thunk.get(address))
        if target:
            weak.append((name, target))
        else:
            absolute.append((name, address))
    return weak, absolute


def link(emulate=False, order_file=False):
    os.makedirs(OUT, exist_ok=True)
    contributions, symbols, by_address = reference_map()
    objects = object_order(contributions)
    with open(os.path.join(OUT, "objects.txt"), "w") as f:
        f.write("\n".join(objects) + "\n")
    library_paths, archives = library_inputs(objects)
    inputs, owned = [], set()
    for path in objects:
        if path in SKIPPED or path.startswith("build/obj/libraries/imports/") or "_imp__" in path:
            continue
        if path in library_paths:
            if not library_paths[path].lower().endswith(".lib"):
                inputs.append(library_paths[path])
            continue
        inputs.append(raw_object(path, emulate, owned, symbols))
    # the C runtime's are the objects' /DEFAULTLIB
    archives = [a for a in archives if os.path.basename(a).upper() not in ("LIBCMT.LIB", "LIBCPMT.LIB")]
    flags = list(FLAGS)
    if order_file:
        flags.append("/ORDER:@order.txt")
        # every function placed from src/ by its own name, in the original's order; /ORDER takes a C name without
        # its underscore. An initialiser's key isn't a name an object has
        rows = sorted((int(row["address"], 16), row["symbol"]) for row in build.read_rows(build.MATCHED))
        functions = [name for address, name in rows if address < FUNCLETS and not coff.KEY.match(name)]
        with open(os.path.join(OUT, "order.txt"), "w") as f:
            f.write("\n".join(n if n.startswith("?") else n[1:] for n in functions) + "\n")
    libs = archives + import_libraries()
    aliases = os.path.join(OUT, "aliases.obj")
    write_weak(aliases, [], [])
    code, log = run_link(inputs + [aliases] + libs, flags)
    names = unresolved(log)
    if names:
        weak, absolute = aliases_for(names, inputs, symbols, by_address)
        write_weak(aliases, weak, absolute)
        print(f"{len(weak)} names joined by weak externals, {len(absolute)} only by absolute symbols:")
        for name, address in absolute:
            print(f"  {name} {address:x}")
        code, log = run_link(inputs + [aliases] + libs, flags)
    with open(os.path.join(OUT, "link.log"), "w") as f:
        f.write(log)
    print(log[-3000:], end="")
    if code:
        sys.exit("LINK failed")
    print(f"linked {os.path.relpath(OUTPUT, ROOT)}")


def image(path):
    with open(path, "rb") as f:
        data = f.read()
    pe = struct.unpack_from("<I", data, 0x3c)[0]
    count, optional = struct.unpack_from("<H", data, pe + 6)[0], struct.unpack_from("<H", data, pe + 20)[0]
    base = struct.unpack_from("<I", data, pe + 24 + 28)[0]
    sections = []
    for i in range(count):
        at = pe + 24 + optional + 40 * i
        name = data[at:at + 8].rstrip(b"\0").decode()
        size, address, raw_size, raw = struct.unpack_from("<IIII", data, at + 8)
        sections.append((name, base + address, size, raw_size, raw))
    return data, sections


def read_at(data, sections, address, size):
    for _, start, virtual, raw_size, raw in sections:
        if start <= address < start + max(virtual, raw_size):
            chunk = data[raw + address - start:raw + min(address - start + size, raw_size)]
            return chunk + bytes(size - len(chunk))
    return None


def compare():
    new, new_sections = image(OUTPUT)
    old, old_sections = image(build.REFERENCE)
    print("sections, LINK's: " + ", ".join(f"{n} {a:x}+{s:x}" for n, a, s, _, _ in new_sections))
    for name, address, size, _, _ in old_sections:
        a, b = read_at(new, new_sections, address, size), read_at(old, old_sections, address, size)
        if a is None:
            print(f"  {name} {address:x}: nothing of LINK's there")
            continue
        equal = sum(x == y for x, y in zip(a, b))
        print(f"  {name} {address:x}+{size:x}: {equal / size:.2%} of the bytes equal")
    _, theirs, _ = reference_map()
    line = re.compile(r"^ (000[0-9a-f]):[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) f? ?i? *(\S+)$")
    per = collections.defaultdict(list)
    members = []
    with open(OUTPUT[:-4] + ".map", errors="replace") as f:
        for text in f:
            m = line.match(text.rstrip())
            if not m:
                continue
            name, address, obj = m[2], int(m[3], 16), m[4]
            original = theirs.get(name, theirs.get(name[1:]) if name.startswith("_") else None)
            if original is not None:
                per[obj, m[1]].append((address, original))
            if ":" in obj and m[1] == "0001" and address < FUNCLETS:
                members.append((address, obj.split(":", 1)[0].upper(), obj.split(":", 1)[1].lower()))
    total, kept, placed = collections.Counter(), collections.Counter(), collections.Counter()
    for (obj, section), found in per.items():
        found.sort()
        total[section] += 1
        if all(a - found[0][0] == b - found[0][1] for a, b in found):
            kept[section] += 1
            placed[section] += found[0][0] == found[0][1]
    print("objects whose public symbols are laid out as the original's, by section of LINK's: " + ", ".join(
        f"{s}: {kept[s]} of {total[s]} ({placed[s]} at the original's address)" for s in sorted(total)))
    # the original's library members' order, from where build.py placed them
    theirs_members = []
    rows = libraries.read()
    for start, (library, member, *_rest) in sorted(libraries.slots(rows).items()):
        if start < FUNCLETS and rows[start]["kind"] == libraries.CODE:
            theirs_members.append((start, library.upper(), member.replace(chr(92), "/").rsplit("/", 1)[-1].lower()))

    def unique(items):
        seen, out = set(), []
        for x in items:
            if x not in seen:
                seen.add(x)
                out.append(x)
        return out

    for library in sorted({l for _, l, _ in theirs_members}):
        a = unique(m for _, l, m in sorted(theirs_members) if l == library)
        b = unique(m for _, l, m in sorted(members) if l == library)
        if not b:
            continue
        matcher = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
        common = sum(block.size for block in matcher.get_matching_blocks())
        print(f"  {library}: the original has {len(a)} members' code, LINK pulled {len(b)}, {common} in the original's order")


def source_order():
    """What LINK needs of the sources that ld doesn't: for each object of cl's, whether it emits its own functions (not
    inline copies) in the original's order, and how many would have to move (the count less the longest run already
    in order); and how many inline copies LINK would take from another object than the one the original has them
    among (it keeps a COMDAT from the first object that has it)."""
    contributions, symbols, _ = reference_map()
    objects = [p for p in object_order(contributions) if p.startswith("build/src/")]
    rows = collections.defaultdict(list)
    for row in build.read_rows(build.MATCHED):
        rows[row["source"]].append(row)
    out_of_order = moved = total = 0
    spans, first_owner = {}, {}
    for path in objects:
        own = own_addresses(os.path.join(ROOT, path))
        if own:
            spans[path] = (min(own), max(own))
        stem = os.path.basename(path).split(".")[0]
        raw = os.path.join(build.SRC_OBJ, stem + ".obj")
        if not os.path.exists(raw):
            continue
        with open(raw, "rb") as f:
            selection, defines = section_symbols(f.read())
        for name in defines.values():
            first_owner.setdefault(name, path)
        obj = coff.Object(raw)
        functions = obj.functions()
        source = next((s for s in rows if s.replace("/", "_").rsplit(".", 1)[0] == stem), None)
        sequence = [address for _, address in sorted(
            (functions[row["symbol"]], int(row["address"], 16)) for row in rows.get(source, ())
            if row["symbol"] in functions and selection.get(functions[row["symbol"]]) != 2
            and obj.sections[functions[row["symbol"]]]["name"] == ".text")]
        tails = []
        for address in sequence:
            i = bisect.bisect_left(tails, address)
            tails[i:i + 1] = [address]
        total += len(sequence)
        moved += len(sequence) - len(tails)
        out_of_order += len(sequence) != len(tails)
    print(f"objects of cl's whose own functions come out in another order than the original's: {out_of_order} of "
          f"{len(objects)}, {moved} of their {total} functions out of place")
    ordered = [p for p in objects if p in spans]
    wrong = total_copies = 0
    for name, owner in first_owner.items():
        address = symbols.get(name)
        if address is None or not 0x401000 <= address < FUNCLETS or owner not in spans:
            continue
        total_copies += 1
        k = ordered.index(owner)
        low = spans[ordered[k - 1]][1] if k else 0
        high = spans[ordered[k + 1]][0] if k + 1 < len(ordered) else 1 << 32
        wrong += not low < address < high
    print(f"COMDATs of .text LINK would take from an object whose run of code isn't where the original has them: "
          f"{wrong} of {total_copies}")


def main():
    if not os.path.exists(MAP) or os.path.exists(build.DOESNT_MATCH):
        sys.exit("run tools/build.py first: this links its objects, and it has to match")
    link("--emulate-order" in sys.argv, "--order-file" in sys.argv)
    if "--compare" in sys.argv:
        compare()
        source_order()


if __name__ == "__main__":
    main()
