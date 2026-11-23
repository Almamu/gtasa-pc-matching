#!/usr/bin/env python3
"""The passes that make a linked executable the game's, in order, on any link: ld's (build.py) or LINK 7.0's (#3737).

usage: postlink.py IN_EXE MAP OUT_EXE [--patched] [--objects DIR]... [--compact] [--keep-going]

What no linker gives, each by its own tool; this only runs them in order:

1. **iat** (iat.py): the dump's IAT, asm/imports' values, over the linker's, each slot checked to be the same import.
   ld's matching link has asm/imports' IAT already, so it changes nothing there.
2. **securom** (securom.py): SecuROM's re-encoding of the dual and equivalent functions config/securom.csv passes
   (all of them, or with --patched those config/dual-patch.csv has no bytes for, as build.py's patched exe takes the
   others from src/ as cl gives them). It needs each one's address and how much of its slot is cl's code. ld's map
   has its `.f<address>` section. LINK's map only has its symbol and object, so the size is its COMDAT's code
   (coff.code_size) in that object, found in the --objects folders by the map's name for it: build.py's stem
   (src_Game_..._File.obj), the file's own (File.obj, as an IDE names it), or a library member's name
   (game:File.obj). A public function is taken from whichever object LINK kept its COMDAT from, another file's
   inline copy too. Where the map has a function elsewhere than its original address, the pass rewrites it there, as
   for check-relocation.py's moved link. It reads the linker's own section table, so it runs before the header.
3. **header** (fix-pe-header.py): the game's headers, config/pe-header.bin, which the dump has and no linker writes.
   They describe the original's layout: where the link's sections aren't at the same addresses, it says so, as the
   result can't be the game's.
4. **truncate**: the file ends where the game's headers say its last section does, which drops the uninitialised data
   ld writes into the file. LINK doesn't write it.

--compact compares each rewritten slot with deps/compact/gta_sa_compact.exe's, when it's there, so a wrong one is
named (build.py does this; it means nothing where functions moved). The result is compared with config/gta_sa.sha256,
or config/gta_sa_patched.sha256 with --patched, and the exit status is 1 if it isn't that or a pass failed. A pass
that refuses the link (iat.py, where its IAT isn't the original's imports in their order) stops it, or with
--keep-going is left out, said so, and the rest run: for measuring a link that doesn't match yet.

tools/build.py runs the same passes through run() twice on its one link, once for each exe. Python only, so it runs as a Visual
Studio post-build step on Windows as it does here (ide/README.md).
"""
import argparse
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


def run(linked, path_map, output, rewritten, compact=None, folders=(), log=print, keep_going=False):
    """The passes, from linked (with its map) to output. rewritten has the SecuROM pass's rows by address (empty, or
    None, for none). Returns why the pass couldn't rewrite a function, for those it couldn't. A pass that refuses the
    link stops it, or with keep_going is left out and said so."""
    import securom

    try:
        iat.apply(linked, output)
    except SystemExit as e:
        if not keep_going:
            raise
        log(f"iat: {e.code}")
        shutil.copyfile(linked, output)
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
    differences = layout_differences(output)
    if differences:
        log("the game's headers don't describe this link's layout: " + "; ".join(differences))
    subprocess.run([sys.executable, os.path.join(ROOT, "tools", "fix-pe-header.py"), output, build.HEADER, output],
                   check=True)
    truncate(output)
    return failed


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("linked")
    parser.add_argument("map")
    parser.add_argument("output")
    parser.add_argument("--patched", action="store_true")
    parser.add_argument("--objects", action="append", default=[])
    parser.add_argument("--compact", action="store_true")
    parser.add_argument("--keep-going", action="store_true")
    options = parser.parse_args()
    import securom

    rewritten = securom.linked(securom.read_table())
    if options.patched:
        rewritten = securom.not_patched(rewritten, build.read_patch())
    failed = run(options.linked, options.map, options.output, rewritten,
                 build.read_original() if options.compact else None, options.objects, keep_going=options.keep_going)
    for address, why in sorted(failed.items()):
        print(f"the SecuROM pass can't rewrite {address:x}: {why}")
    print(f"the SecuROM pass rewrote {len(rewritten) - len(failed)} of {len(rewritten)} functions")
    target = build.PATCHED_TARGET if options.patched else build.TARGET
    with open(options.output, "rb") as f:
        digest = hashlib.sha256(f.read()).hexdigest()
    if digest != build.wanted(target):
        sys.exit(f"{options.output} isn't {os.path.relpath(target, ROOT)}'s: sha256 {digest}")
    print(f"{options.output} matches {os.path.relpath(target, ROOT)}")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
