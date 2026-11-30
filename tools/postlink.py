#!/usr/bin/env python3
"""The passes that make a linked executable the game's, in order, on any link: ld's (build.py) or LINK 7.0's (#3737).

usage: postlink.py IN_EXE MAP OUT_EXE [--normal COMPACT_EXE] [--objects DIR]... [--compact] [--keep-going]

What no linker gives, each by its own tool; this only runs them in order:

1. **iat** (iat.py): the dump's IAT, config/import-tables.csv's `dumped` values, over the linker's, each slot checked
   to be the same import. ld's matching link has imports.py's IAT, those values, already, so it changes nothing there.
2. **delay names** (delay_names): the padding of the delay-load hint/name table, the two bytes after the odd-length
   names, which are what was in the original's linker's buffer (LINK 7.0 writes `R` or `*`), as
   config/libraries/imports-padding.csv has them. ld's link has imports.py's table, with them, already, so it changes
   nothing there.
3. **debug records** (debug_records): LINK 7.0's /DEBUG records, the debug directory and the CodeView record, zeroed
   as the original's are. ld's link has none, so it changes nothing there.
4. **securom** (securom.py): SecuROM's re-encoding of the dual and equivalent functions config/securom.csv passes,
   for the compact exe only: the normal exe has none of it (below). It needs each one's address and how much of its slot is cl's code. ld's map
   has its `.f<address>` section. LINK's map only has its symbol and object, so the size is its COMDAT's code
   (coff.code_size) in that object, found in the --objects folders by the map's name for it: build.py's stem
   (src_Game_..._File.obj), the file's own (File.obj, as an IDE names it), or a library member's name
   (game:File.obj). A public function is taken from whichever object LINK kept its COMDAT from, another file's
   inline copy too. Where the map has a function elsewhere than its original address, the pass rewrites it there, as
   for check-relocation.py's moved link. It reads the linker's own section table, so it runs before the header.
5. **header** (fix-pe-header.py): the game's headers, config/pe-header.bin, which the dump has and no linker writes.
   They describe the original's layout: where the link's sections aren't at the same addresses, it says so, as the
   result can't be the game's.
6. **truncate**: the file ends where the game's headers say its last section does, which drops the uninitialised data
   ld writes into the file. LINK doesn't write it.

--compact compares each rewritten slot with deps/compact/gta_sa_compact.exe's, when it's there, so a wrong one is
named (build.py does this; it means nothing where functions moved). The result is compared with config/gta_sa.sha256,
and the exit status is 1 if it isn't that or a pass failed. A pass that refuses the link (iat.py, where its IAT isn't
the original's imports in their order) stops it, or with --keep-going is left out, said so, and the rest run: for
measuring a link that doesn't match yet.

The normal exe (--normal COMPACT_EXE) is the same link with every pass but the SecuROM one: each dual and equivalent
function is cl's code as the link has it, padded to its slot as the linker pads it, with none of SecuROM's sequences or
tails from asm/securom/. No exe of the game's is that: it's held to config/gta_sa_normal.sha256, our own, and its
check (check_normal), which vouches for that sha256, is that it's COMPACT_EXE's bytes everywhere outside the slots the
SecuROM pass writes in the compact exe (each function's config/functions.csv size, where the link has it). The exit
status is 1 on any other byte that differs, or if its sha256 isn't that.

tools/build.py runs the same passes through run() twice on its one link, once for each exe. Python only, so it runs as a
Visual Studio post-build step on Windows as it does here (ide/README.md).
"""
import argparse
import bisect
import hashlib
import os
import re
import shutil
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402
import coff  # noqa: E402
import iat  # noqa: E402
import imports  # noqa: E402

ROOT = build.ROOT
# a symbol of LINK's map: section:offset, name, address, f for a function, and the object (or lib:member)
LINK_SYMBOL = re.compile(r"^ [0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) (?:f )?(?:i )?\s*(\S+)$")


def is_link_map(path):
    """Whether a map is LINK's (it starts with the image's name and its timestamp), not ld's."""
    with open(path, errors="replace") as f:
        return any(line.startswith(" Timestamp is") for line, _ in zip(f, range(8)))


def link_functions(path):
    """LINK's map's symbols as {name: (object, address)} for a public one and {(name, object): (object, address)} for
    a static one, the object as the map spells it (lib:member.obj for a library's member), lowercased."""
    found, static = {}, False
    with open(path, errors="replace") as f:
        for line in f:
            if line.startswith(" Static symbols"):
                static = True
            m = LINK_SYMBOL.match(line.rstrip())
            if m:
                found.setdefault((m[1], m[3].lower()) if static else m[1], (m[3].lower(), int(m[2], 16)))
    return found


def object_names(source):
    """What LINK's map calls the object of a file of src/: build.py's stem, or the file's own name (an IDE's)."""
    return [source.replace("/", "_").rsplit(".", 1)[0].lower() + ".obj",
            os.path.basename(source).rsplit(".", 1)[0].lower() + ".obj"]


def link_layout(path_map, table, folders):
    """For LINK's map: where each function of the table is linked, by its original address, and how much of it is cl's
    code, by that address: its COMDAT's code (coff.code_size), from the object the map has it from. A public one can
    be another object's inline copy (LINK keeps the first object's), a static one is its own file's."""
    symbols = link_functions(path_map)
    rows = {int(row["address"], 16): row for row in build.read_rows(build.MATCHED)}
    files = {}
    for folder in folders:
        for name in os.listdir(folder):
            files.setdefault(name.lower(), os.path.join(folder, name))
    objects, at, sizes = {}, {}, {}
    for address in table:
        name = rows[address]["symbol"]
        found = symbols.get(name) or next(
            (symbols[name, obj] for obj in object_names(rows[address]["source"]) if (name, obj) in symbols), None)
        # a library's member is lib:member.obj in the map, and its object is in a folder by its own name
        if found is None or found[0].split(":")[-1] not in files:
            continue
        obj, linked = found
        if obj not in objects:
            objects[obj] = coff.Object(files[obj.split(":")[-1]])
        section = next((s["section"] for s in objects[obj].symbols.values() if s["name"] == name and s["section"] > 0),
                       None)
        if section is not None:
            at[address] = linked
            sizes[linked] = objects[obj].code_size(section - 1)
    return at, sizes


def sections(data):
    """{name: virtual address} of an executable's section table."""
    pe = struct.unpack_from("<I", data, 0x3c)[0]
    count = struct.unpack_from("<H", data, pe + 6)[0]
    table = pe + 24 + struct.unpack_from("<H", data, pe + 20)[0]
    return {data[table + i * 40 : table + i * 40 + 8].rstrip(b"\0").decode("latin-1"):
            struct.unpack_from("<I", data, table + i * 40 + 12)[0] for i in range(count)}


def layout_differences(linked):
    """The game's sections the link has elsewhere, or not at all. A section of the link's that the game's headers
    haven't is ld's .bss and .reloc, which the game's .data takes in and the file doesn't have."""
    with open(linked, "rb") as f:
        ours = sections(f.read(0x1000))
    with open(build.HEADER, "rb") as f:
        theirs = sections(f.read())
    return [f"{name} at {ours[name]:x}, the game's at {address:x}" if name in ours else f"no {name}"
            for name, address in theirs.items() if ours.get(name) != address]


def truncate(output):
    """Ends the file where the game's headers say its last section does."""
    pe = struct.unpack_from("<I", open(build.HEADER, "rb").read(), 0x3c)[0]
    with open(output, "rb+") as f:
        header = f.read(0x1000)
        count = struct.unpack_from("<H", header, pe + 6)[0]
        table = pe + 24 + struct.unpack_from("<H", header, pe + 20)[0]
        ends = []
        for i in range(count):
            size, raw = struct.unpack_from("<II", header, table + i * 40 + 16)
            ends.append(raw + size)
        f.truncate(max(ends))


def delay_names(output):
    """Writes the delay-load hint/name table's padding over the link's (#3736). The table (d3d9's, DINPUT8's and
    DDRAW's names; DSOUND's are by ordinal) pads each odd-length entry to an even length with one byte the linker
    doesn't set: the original has `d` and `l` there, LINK 7.0 `R` in one link and `*` in another, so it's what was in
    the linker's buffer, not anything an input says, and config/libraries/imports-padding.csv has it. ld's link has
    imports.py's table, with those bytes, and is left as it is.
    Returns what it did; exits if the link's table isn't imports.py's but for those bytes, or isn't there once."""
    data, pads = imports.delay_names()
    with open(output, "rb") as f:
        image = bytearray(f.read())
    pattern = re.compile(b"".join(b"." if i in pads else re.escape(data[i:i + 1]) for i in range(len(data))), re.S)
    found = [m.start() for m in pattern.finditer(image)]
    if len(found) != 1:
        sys.exit(f"delay names: the delay-load hint/name table is in the link {len(found)} times, not once")
    at = found[0]
    if image[at:at + len(data)] == data:
        return "the delay-load names' padding is the dump's already"
    image[at:at + len(data)] = data
    with open(output, "wb") as f:
        f.write(image)
    return f"wrote the dump's padding of the delay-load names at file offset {at:#x} ({len(pads)} bytes)"


def debug_records(output):
    """Zeroes the link's /DEBUG records, as the original's are (#3736): the debug directory, which LINK 7.0 puts first
    in the .rdata group (858380, 0x1c bytes), and what its entries point to, the CodeView record (RSDS, the GUID, the
    age and the PDB's path, 88df44, 0x6c with its padding). The header pass gives the game's data directory, which has
    no debug directory. ld's link has none, so it changes nothing there. Returns what it did."""
    with open(output, "rb") as f:
        image = bytearray(f.read())
    pe = struct.unpack_from("<I", image, 0x3c)[0]
    count = struct.unpack_from("<H", image, pe + 6)[0]
    optional = pe + 24
    table = optional + struct.unpack_from("<H", image, pe + 20)[0]
    rva, size = struct.unpack_from("<II", image, optional + 96 + 8 * 6)
    if not size:
        return "no debug directory"

    def offset(address):
        for i in range(count):
            virtual_size, virtual, raw_size, raw = struct.unpack_from("<IIII", image, table + i * 40 + 8)
            if virtual <= address < virtual + max(virtual_size, raw_size):
                return address - virtual + raw
        sys.exit(f"debug records: {address:#x} isn't in any section")

    at = offset(rva)
    records = 0
    for entry in range(at, at + size, 28):
        length, _, pointer = struct.unpack_from("<III", image, entry + 16)
        image[pointer : pointer + length] = bytes(length)
        records += length
    image[at : at + size] = bytes(size)
    with open(output, "wb") as f:
        f.write(image)
    return f"zeroed the debug directory ({size:#x} bytes) and its records ({records:#x} bytes)"


def run(linked, path_map, output, rewritten, compact=None, folders=(), log=print, keep_going=False, header=True):
    """The passes, from linked (with its map) to output. rewritten has the SecuROM pass's rows by address (empty, or
    None, for none). Returns why the pass couldn't rewrite a function, for those it couldn't. A pass that refuses the
    link stops it, or with keep_going is left out and said so. Without header, the link keeps its own headers and
    length (the header and truncate passes are left out), so a link with another layout can be compared by address:
    link7.py --compare does that."""
    import securom

    try:
        iat.apply(linked, output)
    except SystemExit as e:
        if not keep_going:
            raise
        log(f"iat: {e.code}")
        shutil.copyfile(linked, output)
    result = delay_names(output)
    if not result.endswith("already"):
        log(result)
    result = debug_records(output)
    if not result.startswith("no "):
        log(result)
    failed = {}
    if rewritten:
        if is_link_map(path_map):
            at, sizes = link_layout(path_map, rewritten, folders)
            moved = sum(at[address] != address for address in at)
            if moved:
                log(f"{moved} of the SecuROM pass's {len(rewritten)} functions are elsewhere than the original's "
                    "address: the pass rewrites them there")
            failed = securom.apply(output, None, rewritten, securom.function_sizes(), compact, moves=at.get,
                                   sizes=sizes)
        else:
            failed = securom.apply(output, path_map, rewritten, securom.function_sizes(), compact)
    if not header:
        return failed
    differences = layout_differences(output)
    if differences:
        log("the game's headers don't describe this link's layout: " + "; ".join(differences))
    subprocess.run([sys.executable, os.path.join(ROOT, "tools", "fix-pe-header.py"), output, build.HEADER, output],
                   check=True)
    truncate(output)
    return failed


def securom_slots(path_map, rewritten, folders=()):
    """Where the SecuROM pass writes in the compact exe: each of rewritten's functions' slot, its config/functions.csv
    size, at the address the link has it (link_layout's for LINK's map, the original's for ld's), as sorted
    (start, end, original address). A function LINK's map doesn't place has none."""
    import securom

    sizes = securom.function_sizes()
    at = link_layout(path_map, rewritten, folders)[0] if is_link_map(path_map) else {a: a for a in rewritten}
    return sorted((at[a], at[a] + sizes[a], a) for a in rewritten if a in at)


def check_normal(normal, compact, slots):
    """The normal exe's check: it's the compact exe's bytes but inside slots (securom_slots), by design, as nothing
    else of the two differs. Returns the problems (empty if it passes), the number of bytes that differ inside the slots
    and how many of the slots they're in."""
    with open(normal, "rb") as f:
        ours = f.read()
    with open(compact, "rb") as f:
        theirs = f.read()
    if len(ours) != len(theirs):
        return [f"it's {len(ours)} bytes, and {os.path.relpath(compact, ROOT)} {len(theirs)}"], 0, 0
    ranges = build.file_ranges(theirs)
    starts = [start for start, _, _ in slots]
    inside, touched, outside = 0, set(), []
    block = 1 << 12
    for base in range(0, len(ours), block):
        if ours[base:base + block] == theirs[base:base + block]:
            continue
        for offset in range(base, min(base + block, len(ours))):
            if ours[offset] == theirs[offset]:
                continue
            address = next((start + offset - raw for start, end, raw in ranges if raw <= offset < raw + end - start),
                           None)
            i = bisect.bisect_right(starts, address) - 1 if address is not None else -1
            if i >= 0 and address < slots[i][1]:
                inside += 1
                touched.add(slots[i][2])
            else:
                outside.append(offset)
    if not outside:
        return [], inside, len(touched)
    problems = [f"{len(outside)} bytes differ from {os.path.relpath(compact, ROOT)} outside the SecuROM pass's "
                f"{len(slots)} slots, the first at file offsets {[hex(i) for i in outside[:8]]}"]
    problems += [f"  {where}" for where in build.describe_offsets(ours, outside)]
    return problems, inside, len(touched)


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("linked")
    parser.add_argument("map")
    parser.add_argument("output")
    parser.add_argument("--normal", metavar="COMPACT_EXE")
    parser.add_argument("--objects", action="append", default=[])
    parser.add_argument("--compact", action="store_true")
    parser.add_argument("--keep-going", action="store_true")
    options = parser.parse_args()
    import securom

    rewritten = securom.linked(securom.read_table())
    if options.normal:
        run(options.linked, options.map, options.output, None, keep_going=options.keep_going)
        problems, inside, touched = check_normal(options.output, options.normal,
                                                 securom_slots(options.map, rewritten, options.objects))
        for problem in problems:
            print(problem)
        if problems:
            sys.exit(f"{options.output} isn't {options.normal}'s bytes outside the SecuROM pass's slots")
        print(f"{options.output} is {options.normal}'s bytes but in {touched} of the SecuROM pass's {len(rewritten)} "
              f"slots ({inside} bytes)")
        with open(options.output, "rb") as f:
            digest = hashlib.sha256(f.read()).hexdigest()
        if digest != build.wanted(build.NORMAL_TARGET):
            sys.exit(f"{options.output} isn't {os.path.relpath(build.NORMAL_TARGET, ROOT)}'s: sha256 {digest}")
        print(f"{options.output} matches {os.path.relpath(build.NORMAL_TARGET, ROOT)}")
        return
    failed = run(options.linked, options.map, options.output, rewritten,
                 build.read_original() if options.compact else None, options.objects, keep_going=options.keep_going)
    for address, why in sorted(failed.items()):
        print(f"the SecuROM pass can't rewrite {address:x}: {why}")
    print(f"the SecuROM pass rewrote {len(rewritten) - len(failed)} of {len(rewritten)} functions")
    with open(options.output, "rb") as f:
        digest = hashlib.sha256(f.read()).hexdigest()
    if digest != build.wanted(build.TARGET):
        sys.exit(f"{options.output} isn't {os.path.relpath(build.TARGET, ROOT)}'s: sha256 {digest}")
    print(f"{options.output} matches {os.path.relpath(build.TARGET, ROOT)}")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
