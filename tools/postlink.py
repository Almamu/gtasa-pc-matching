#!/usr/bin/env python3
"""The passes that make a linked executable the game's, in order, on any link: LINK 7.0's (build.py, #3737) or ld's.

usage: postlink.py IN_EXE MAP OUT_EXE [--normal COMPACT_EXE] [--objects DIR]... [--compact] [--keep-going]
       postlink.py --regenerate
       postlink.py --check [LINKED_EXE]

What no linker gives, as two programs (#4822, form B, the user's of 2026-12-03): the patcher, tools/postlink/postlink.c,
a small C program cl 13 builds from deps/ (build_patcher, into build/postlink/; VS.NET 2002's postlink project builds
it with its own cl 13), and the SecuROM pass, securom.py, the one Python post-build step. The patcher reads only what's
checked in, config/postlink/ (iat.txt, delay-names.txt) and config/pe-header.bin, and runs:

1. **iat**: the dump's IAT, config/import-tables.csv's `dumped` values, over the linker's, each slot checked to be the
   same import (iat.py's check). ld's matching link has imports.py's IAT, those values, already.
2. **delay names**: the padding of the delay-load hint/name table, the two bytes after the odd-length names, which
   are what was in the original's linker's buffer (LINK 7.0 writes `R` or `*`), as
   config/libraries/imports-padding.csv has them. ld's link has imports.py's table, with them, already.
3. **debug records**: LINK 7.0's /DEBUG records, the debug directory and the CodeView record, zeroed as the original's
   are. ld's link has none.
4. **header**: the game's headers, config/pe-header.bin, which the dump has and no linker writes. They describe the
   original's layout: where the link's sections aren't at the same addresses, it says so, as the result can't be
   the game's.
5. **truncate**: the file ends where the game's headers say its last section does, which drops the uninitialised data
   ld writes into the file. LINK doesn't write it.

Then **securom** (securom.py): SecuROM's re-encoding of the dual and equivalent functions config/securom.csv passes,
for the compact exe only. It needs each one's address and how much of its slot is cl's code. ld's map has its
`.f<address>` section. LINK's map only has its symbol and object, so the size is its COMDAT's code (coff.code_size) in
that object, found in the --objects folders by the map's name for it: build.py's stem (src_Game_..._File.obj), the
file's own (File.obj, as an IDE names it), or a library member's name (game:File.obj). A public function is taken from
whichever object LINK kept its COMDAT from, another file's inline copy too. Where the map has a function elsewhere than
its original address, the pass rewrites it there, as for check-relocation.py's moved link. It runs on the patcher's
output, whose game headers map the file as the link's own did, the layout being the original's.

The patcher's passes are also here in Python (iat.py, delay_names, debug_records, fix-pe-header.py, truncate):
--regenerate writes config/postlink/ from import-tables.csv, imports-padding.csv and the import libraries
(data_files), --check says whether those files are up to date and whether the patcher's output of LINKED_EXE (LINK's
link, build/link7/gta_sa.exe by default) is the Python passes' byte for byte (check_patcher), and --keep-going (or
run(header=False), link7.py --compare's) runs the Python passes, with the SecuROM pass before the header, for
measuring a link that doesn't match yet.

--compact compares each rewritten slot with deps/compact/gta_sa_compact.exe's, when it's there, so a wrong one is
named (build.py does this; it means nothing where functions moved). The result is compared with config/gta_sa.sha256,
and the exit status is 1 if it isn't that or a pass failed. A pass that refuses the link (the iat, where its IAT isn't
the original's imports in their order) stops it, or with --keep-going is left out, said so, and the rest run.

The normal exe (--normal COMPACT_EXE) is the same link with every pass but the SecuROM one: each dual and equivalent
function is cl's code as the link has it, padded to its slot as the linker pads it, with none of SecuROM's sequences or
tails from asm/securom/. It's only for ld's link (build.py --ld), which isn't an exe without the passes: LINK's link
is the normal exe as it is, with no pass (the user's ruling of 2026-12-02, #4822). Its check (check_normal) is that
it's COMPACT_EXE's bytes everywhere outside the slots the SecuROM pass writes in the compact exe (each function's
config/functions.csv size, where the link has it). The exit status is 1 on any other byte that differs.

tools/build.py runs the passes through run() on its link for the compact exe, and with --ld for the normal one too. The
patcher runs natively on Windows and through wine elsewhere, so this runs as a Visual Studio post-build step on Windows
as it does here (ide/README.md).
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
import vc7  # noqa: E402

ROOT = build.ROOT
# the patcher (#4822, form B): the iat, delay names, debug records, header and truncate passes in C, from config/'s data
PATCHER_SOURCE = os.path.join(ROOT, "tools", "postlink", "postlink.c")
PATCHER_FOLDER = os.path.join(ROOT, "build", "postlink")
PATCHER = os.path.join(PATCHER_FOLDER, "postlink.exe")
# its data files, written by --regenerate from import-tables.csv and the import libraries, as imports.py reads them
DATA = os.path.join(ROOT, "config", "postlink")
IAT_DATA = os.path.join(DATA, "iat.txt")
DELAY_DATA = os.path.join(DATA, "delay-names.txt")
# cl 13's flags for it: plain C, its C runtime (LIBC) as cl's default, nothing else
PATCHER_CL_FLAGS = ["/nologo", "/O2", "/W4", "/c"]
PATCHER_LINK_FLAGS = ["/NOLOGO", "/SUBSYSTEM:CONSOLE"]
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


def data_files():
    """{path: text} of the patcher's data files as --regenerate writes them: the dump's IAT, a slot a line with the
    import the dump has there (its name as the import library gives it, #ordinal, or - for a DLL's end), which the
    patcher checks a slot that isn't the dump's value against (iat.py's check), and the delay-load hint/name table with
    its padding bytes (imports.py's, delay_names)."""
    data, labels = imports.iat()
    known = imports.library_imports()
    lines = ["# the dump's IAT, which tools/postlink/postlink.c writes over the linker's (#4822): offset, the dump's value",
             "# and the import the slot is (its name, #ordinal or - for a DLL's end). Written by tools/postlink.py",
             "# --regenerate from config/import-tables.csv and the import libraries (imports.iat)"]
    for offset in range(0, len(data), 4):
        label = labels.get(offset)
        wanted = known.get(label[len("__imp_"):]) if label else None
        if label and wanted is None:
            sys.exit(f"the IAT's +{offset:x} is {label}, which no import library has")
        name = "-" if not label else f"#{wanted.hint}" if wanted.name is None else wanted.name
        lines.append(f"{offset:03x} {struct.unpack_from('<I', data, offset)[0]:08x} {name}")
    names, pads = imports.delay_names()
    delay = ["# the delay-load hint/name table as the dump has it, which tools/postlink/postlink.c writes over the",
             "# linker's (#4822): the padding bytes (pad <offset>) are what was in the original's linker's buffer, the",
             "# rest is found in the link as it is. Written by tools/postlink.py --regenerate (imports.delay_names)"]
    delay += [f"pad {pad:x}" for pad in pads]
    delay += [names[i:i + 16].hex(" ") for i in range(0, len(names), 16)]
    return {IAT_DATA: "\n".join(lines) + "\n", DELAY_DATA: "\n".join(delay) + "\n"}


def regenerate(write):
    """Writes the patcher's data files (write), or says which aren't what they'd be written as. Whether they are."""
    current = True
    for path, text in data_files().items():
        try:
            with open(path, newline="") as f:
                same = f.read() == text
        except FileNotFoundError:
            same = False
        if same:
            continue
        current = False
        if write:
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, "w", newline="") as f:
                f.write(text)
            print(f"wrote {os.path.relpath(path, ROOT)}")
        else:
            print(f"{os.path.relpath(path, ROOT)} isn't up to date: run tools/postlink.py --regenerate")
    return current or write


def build_patcher():
    """Builds the patcher with cl 13 and LINK 7.0 from deps/ (through wine on Linux) into build/postlink/, unless it's
    there from the same source already. Returns its path."""
    with open(PATCHER_SOURCE, "rb") as f:
        digest = hashlib.sha256(f.read() + " ".join(PATCHER_CL_FLAGS + PATCHER_LINK_FLAGS).encode()).hexdigest()
    stamp = PATCHER + ".sha256"
    if os.path.exists(PATCHER) and os.path.exists(stamp) and open(stamp).read() == digest:
        return PATCHER
    os.makedirs(PATCHER_FOLDER, exist_ok=True)
    # a folder of the process's own, then renamed: two builds at once don't write one file
    work = os.path.join(PATCHER_FOLDER, f"work-{os.getpid()}")
    shutil.rmtree(work, ignore_errors=True)
    os.makedirs(work)
    try:
        result = vc7.run("CL.EXE", PATCHER_CL_FLAGS + [vc7.winpath(PATCHER_SOURCE)], work)
        if result.returncode or not os.path.exists(os.path.join(work, "postlink.obj")):
            sys.exit(f"cl couldn't compile tools/postlink/postlink.c:\n{result.stdout}{result.stderr}")
        result = vc7.run("LINK.EXE", PATCHER_LINK_FLAGS + ["/OUT:postlink.exe", "postlink.obj"], work)
        if result.returncode or not os.path.exists(os.path.join(work, "postlink.exe")):
            sys.exit(f"LINK couldn't link the patcher:\n{result.stdout}{result.stderr}")
        os.replace(os.path.join(work, "postlink.exe"), PATCHER)
        with open(stamp, "w") as f:
            f.write(digest)
    finally:
        shutil.rmtree(work, ignore_errors=True)
    return PATCHER


def run_patcher(linked, output, patcher=None, log=print):
    """The patcher's passes, from linked to output: the iat, delay names, debug records, header and truncate.
    patcher: an exe built elsewhere (the IDE's project), else build_patcher's. Exits if it refuses the link."""
    patcher = patcher or build_patcher()
    vc7.keep_server()
    command = [patcher, vc7.winpath(linked), vc7.winpath(output), vc7.winpath(os.path.join(ROOT, "config"))]
    if not vc7.WINDOWS:
        command.insert(0, "wine")
    result = subprocess.run(command, env=vc7.env(), capture_output=True, text=True, errors="replace")
    for line in result.stdout.splitlines():
        log(line)
    if result.returncode:
        sys.exit(result.stderr.strip() or f"the patcher failed ({result.returncode})")


def python_passes(linked, output, log=print, keep_going=False):
    """The patcher's passes before the header in Python (iat.py, delay_names, debug_records), for --check and the
    measurements of links that don't match yet (link7.py --compare), which want --keep-going or the link's own
    headers."""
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


def python_header(output, log=print):
    """The patcher's header and truncate passes in Python (fix-pe-header.py, truncate), in place."""
    differences = layout_differences(output)
    if differences:
        log("the game's headers don't describe this link's layout: " + "; ".join(differences))
    subprocess.run([sys.executable, os.path.join(ROOT, "tools", "fix-pe-header.py"), output, build.HEADER, output],
                   check=True)
    truncate(output)


def securom_pass(output, path_map, rewritten, compact, folders, log):
    """The SecuROM pass over output in place (securom.py). Returns why it couldn't rewrite a function, for those."""
    import securom

    if not rewritten:
        return {}
    if is_link_map(path_map):
        at, sizes = link_layout(path_map, rewritten, folders)
        moved = sum(at[address] != address for address in at)
        if moved:
            log(f"{moved} of the SecuROM pass's {len(rewritten)} functions are elsewhere than the original's "
                "address: the pass rewrites them there")
        return securom.apply(output, None, rewritten, securom.function_sizes(), compact, moves=at.get, sizes=sizes)
    return securom.apply(output, path_map, rewritten, securom.function_sizes(), compact)


def run(linked, path_map, output, rewritten, compact=None, folders=(), log=print, keep_going=False, header=True,
        patcher=None):
    """The passes, from linked (with its map) to output. rewritten has the SecuROM pass's rows by address (empty, or
    None, for none). Returns why the pass couldn't rewrite a function, for those it couldn't.

    The build's: the patcher (tools/postlink/postlink.c, cl-built: the iat, delay names, debug records, header and
    truncate), then the SecuROM pass on its output, which the game's headers describe as they do the link when it
    has the original's layout. patcher: the IDE's build of it, else build_patcher's.

    With keep_going (a pass that refuses the link is left out and said so) or without header (the link keeps its own
    headers and length, so a link with another layout can be compared by address: link7.py --compare), the Python
    passes run instead, the SecuROM pass before the header as it reads the linker's own section table."""
    if keep_going or not header:
        python_passes(linked, output, log, keep_going)
        failed = securom_pass(output, path_map, rewritten, compact, folders, log)
        if header:
            python_header(output, log)
        return failed
    run_patcher(linked, output, patcher, log)
    return securom_pass(output, path_map, rewritten, compact, folders, log)


def check_patcher(linked):
    """--check: the patcher's output equals the Python passes' byte for byte on linked (LINK's link, before any pass).
    Whether it does."""
    work = os.path.join(PATCHER_FOLDER, f"check-{os.getpid()}")
    os.makedirs(work, exist_ok=True)
    try:
        ours, theirs = os.path.join(work, "patcher.exe"), os.path.join(work, "python.exe")
        run_patcher(linked, ours)
        python_passes(linked, theirs, log=lambda line: None)
        python_header(theirs, log=lambda line: None)
        with open(ours, "rb") as f:
            a = f.read()
        with open(theirs, "rb") as f:
            b = f.read()
    finally:
        shutil.rmtree(work, ignore_errors=True)
    if a == b:
        print(f"the patcher's output of {os.path.relpath(linked, ROOT)} is the Python passes' byte for byte "
              f"({len(a)} bytes, sha256 {hashlib.sha256(a).hexdigest()[:16]})")
        return True
    differ = [i for i in range(min(len(a), len(b))) if a[i] != b[i]]
    print(f"the patcher's output of {os.path.relpath(linked, ROOT)} isn't the Python passes': {len(a)} and {len(b)} "
          f"bytes, {len(differ)} differ, the first at {[hex(i) for i in differ[:8]]}")
    return False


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
    if "--regenerate" in sys.argv[1:2]:
        regenerate(True)
        return
    if "--check" in sys.argv[1:2]:
        # the data files as --regenerate writes them, and the patcher as the Python passes on LINK's link
        linked = sys.argv[2] if len(sys.argv) > 2 else os.path.join(ROOT, "build", "link7", "gta_sa.exe")
        current = regenerate(False)
        if not os.path.exists(linked):
            sys.exit(f"{os.path.relpath(linked, ROOT)} is missing: run tools/build.py first")
        if not check_patcher(linked) or not current:
            sys.exit(1)
        return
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
