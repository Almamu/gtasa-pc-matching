#!/usr/bin/env python3
"""Builds the game and compares it against the original.

usage: build.py [--link-only] [--nonmatching]

asm/ is what's linked until a function is in config/matched/, and then it's what cl makes of src/. GNU ld does the
linking, as a linker script can put a function anywhere and give it any name, which Microsoft's linker can't, and what
it's given is the same either way: the code generation is all ML's and cl's.

--nonmatching links everything in src/, matching or not, with NONMATCHING defined, wherever it ends up, so what moves
things around has to work: the import tables come from import libraries instead of asm/imports, the header is the linker's own, and there's nothing
to compare against.
"""
import collections
import csv
import glob
import hashlib
import os
import re
import shutil
import struct
import subprocess
import sys
import threading

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coff
import vc7

ROOT = vc7.ROOT
ORIGINAL = os.path.join(ROOT, "deps", "compact", "gta_sa_compact.exe")
BUILD = os.path.join(ROOT, "build")
OBJ = os.path.join(BUILD, "obj")
OUTPUT = os.path.join(BUILD, "gta_sa.exe")
NONMATCHING_OUTPUT = os.path.join(BUILD, "gta_sa_nonmatching.exe")
HEADER = os.path.join(ROOT, "config", "pe-header.bin")
IMPORT_DEFINITIONS = os.path.join(ROOT, "config", "imports")
SDK_LIBRARIES = ["advapi32.lib", "gdi32.lib", "kernel32.lib", "ole32.lib", "user32.lib", "winmm.lib", "ws2_32.lib"]
SCRIPT = os.path.join(BUILD, "gta_sa.ld")
SRC_OBJ = os.path.join(BUILD, "src")
DRAFT_OBJ = os.path.join(BUILD, "src-nonmatching")
# one file per source file, so that work on different ones can't conflict
# objects by what they were assembled from, shared between builds. Pipelines have one, as almost no file changes per run
OBJECT_CACHE = os.environ.get("GTASA_OBJ_CACHE") or ("/tmp/gtasa-obj-cache" if "GITHUB_ACTIONS" in os.environ else None)
CONSTANTS = ("__real@", "??_C@")
LINK_FAILED = os.path.join(BUILD, "link-failed")
DOESNT_MATCH = os.path.join(BUILD, "doesnt-match")
COMPILE_CACHE = os.path.join(OBJECT_CACHE or BUILD, "compiled")
FRAME_SLOT = re.compile(r"^(\S+\$\S*)\s+= (-?\d+)")
INCLUDE_LINE = re.compile(rb'^\s*#\s*include\s*["<]([^">]+)[">]', re.M)
MATCHED = os.path.join(ROOT, "config", "matched")
ALIASES = os.path.join(ROOT, "config", "aliases")
LABELS = os.path.join(ROOT, "config", "labels")
INCLUDES = [os.path.join(ROOT, "src"), os.path.join(ROOT, "deps", "rw36", "RW36", "Graphics", "rwsdk", "include", "d3d9")]
# the game's own flags, and RenderWare's, which schedules for the Pentium
CL_FLAGS = ["/nologo", "/c", "/O2", "/Gy", "/GX", "/MT"]
# /d2inlS100: its compiler inlines further than cl does by default. It's a fit, as its objects are stamped with another tool
RENDERWARE_FLAGS = ["/G5", "/d2inlS100"]
RENDERWARE = "RenderWare"
LINKER = "i686-w64-mingw32-ld"
CODE_START = 0x401000
LAUNCH_ATTEMPTS = 3
LAUNCH_FAILURE = "ShellExecuteEx failed"
LINK_FLAGS = [
    "-m", "i386pe", "-nostdlib", "-T", SCRIPT, "--image-base=0x400000", "--section-alignment=0x1000",
    "--file-alignment=0x200", "-e", "_CrtMain", "--subsystem", "windows:4.0", "--stack=0x200000", "--heap=0x200000",
]
SECTIONS = [
    (".text", 0x401000, ["text/"], [".text"]),
    ("_rwcseg", 0x857000, ["rwcseg/"], ["_rwcseg"]),
    (".rdata", 0x858000, ["imports/", "rdata/"], [".rdata"]),
    (".data", 0x8a4000, ["data/"], [".data"]),
    (".bss", 0, ["bss/"], [".bss"]),
    ("_TEXT_HA", 0xc9e000, ["text_ha/"], ["_TEXT_HA"]),
    ("_rwdseg", 0xcaf000, ["rwdseg/"], ["_rwdseg"]),
    (".rsrc", 0xcb0000, ["rsrc/"], [".rsrc$01", ".rsrc$02"]),
]
IMPORT_SECTIONS = ".idata$2 .idata$3 .idata$4 .idata$5 .idata$6 .idata$7".split()
DISCARDED = [".debug$S", ".debug$F", ".drectve", coff.UNUSED]
ASSEMBLE_ATTEMPTS = 3


def object_path(path):
    return os.path.join(OBJ, os.path.basename(path)[:-4] + ".obj")


def sources():
    with open(os.path.join(ROOT, "config", "link.txt")) as f:
        return [line.strip() for line in f if line.strip()]


def nonmatching_sources():
    return [path for path in sources() if not path.startswith("imports/")]


def cached_object(path):
    with open(os.path.join(ROOT, "asm", path), "rb") as f:
        key = hashlib.sha256(os.path.basename(path).encode() + b"\0" + f.read()).hexdigest()
    return os.path.join(OBJECT_CACHE, key[:2], key + ".obj")


def store_objects(files):
    """Only after a build has matched, as a batch that died can leave a bad object that would then stay around."""
    for path in files:
        cached = cached_object(path)
        if not os.path.exists(cached):
            os.makedirs(os.path.dirname(cached), exist_ok=True)
            # other builds may be reading it
            partial = f"{cached}.{os.getpid()}"
            shutil.copyfile(object_path(path), partial)
            os.replace(partial, cached)


def assemble(files):
    stale = []
    for path in files:
        source = os.path.join(ROOT, "asm", path)
        obj = object_path(path)
        if not os.path.exists(obj) or os.path.getmtime(obj) < os.path.getmtime(source):
            stale.append(path)
    if OBJECT_CACHE:
        os.makedirs(OBJ, exist_ok=True)
        cached = {path: cached_object(path) for path in stale}
        for path, source in cached.items():
            if os.path.exists(source):
                shutil.copyfile(source, object_path(path))
        print(f"{sum(os.path.exists(source) for source in cached.values())} objects came from the cache")
        stale = [path for path in stale if not os.path.exists(cached[path])]
    print(f"assembling {len(stale)} of {len(files)} files")
    # a fatal error stops the rest of ML's batch, so what's left gets further tries
    for attempt in range(ASSEMBLE_ATTEMPTS):
        if not stale:
            return
        errors = vc7.assemble([os.path.join(ROOT, "asm", path) for path in stale], OBJ)
        stale = [path for path in stale if not os.path.exists(object_path(path))]
    for name, line in errors:
        print(f"{name}({line}): error")
    if stale:
        sys.exit(f"nothing was assembled for {len(stale)} files, the first {stale[0]}")


def read_file(path):
    if not os.path.exists(path):
        return []
    with open(path) as f:
        return list(csv.DictReader(f))


def read_rows(directory):
    """Everything in one of the lists, from all of its files."""
    paths = [os.path.join(folder, name) for folder, _, names in os.walk(directory) for name in names]
    return [row for path in sorted(paths) for row in read_file(path)]


def list_file(directory, source):
    """A source's file in one of the lists: src/Game/Core/KeyGen.cpp has Game/Core/KeyGen.csv."""
    relative = os.path.relpath(os.path.join(ROOT, source), os.path.join(ROOT, "src"))
    return os.path.join(directory, os.path.splitext(relative)[0] + ".csv")


def asm_files(files, placed):
    """What's still linked from asm/."""
    replaced = set(placed)
    for row in placed.values():
        replaced.update(int(address, 16) for address in row["funclet_files"].split())
    return [path for path in files if int(os.path.basename(path)[:8], 16) not in replaced]


def read_placed(nonmatching=False):
    """What's linked from src/, by the address of what it replaces. Drafts only are in a non-matching build."""
    rows = read_rows(MATCHED)
    return {int(row["address"], 16): row for row in rows if nonmatching or row["status"] == "matching"}


def inputs_digest(source):
    """What a compile depends on of src/: the file and the headers it reaches, as the SDKs' don't change."""
    digest = hashlib.sha256()
    seen = set()
    pending = [os.path.abspath(source)]
    while pending:
        path = pending.pop()
        if path in seen:
            continue
        seen.add(path)
        with open(path, "rb") as f:
            text = f.read()
        digest.update(os.path.relpath(path, ROOT).encode() + b"\0" + hashlib.sha256(text).digest())
        for name in INCLUDE_LINE.findall(text):
            name = name.decode("utf-8", "replace")
            for folder in (os.path.dirname(path), INCLUDES[0]):
                found = os.path.normpath(os.path.join(folder, name))
                if os.path.isfile(found):
                    pending.append(found)
                    break
    return digest.digest()


def compile_source(source, nonmatching=False, extra=()):
    """Compiles a file of src/ into build/src, with its drafts if nonmatching and any extra flags. Returns its object's
    path, or None if it didn't compile."""
    output = DRAFT_OBJ if nonmatching else SRC_OBJ
    os.makedirs(output, exist_ok=True)
    stem = os.path.relpath(os.path.abspath(source), ROOT).replace(os.sep, "_").replace("/", "_").rsplit(".", 1)[0]
    flags = CL_FLAGS + (RENDERWARE_FLAGS if RENDERWARE in source.replace(os.sep, "/").split("/") else [])
    flags = flags + (["/DNONMATCHING"] if nonmatching else []) + list(extra)
    includes = [f"/I{vc7.winpath(path)}" for path in INCLUDES]
    path = os.path.join(output, stem + ".obj")
    key = hashlib.sha256(" ".join(flags).encode() + b"\0" + stem.encode() + b"\0" + inputs_digest(source)).hexdigest()
    cached = os.path.join(COMPILE_CACHE, key[:2], key + ".obj")
    if os.path.exists(cached):
        shutil.copyfile(cached, path)
        return path
    # wine can fail to start it right as another of its programs is ending
    for _ in range(LAUNCH_ATTEMPTS):
        result = vc7.run("CL.EXE", flags + includes + [f"/Fo{stem}.obj", vc7.winpath(source)], output)
        if LAUNCH_FAILURE not in result.stdout + result.stderr:
            break
    print(result.stdout[-2000:], end="")
    if result.returncode:
        # an old object would pass for this one
        if os.path.exists(path):
            os.remove(path)
        return None
    os.makedirs(os.path.dirname(cached), exist_ok=True)
    # other builds may be reading it, and other threads of this one writing it
    partial = f"{cached}.{os.getpid()}.{threading.get_ident()}"
    shutil.copyfile(path, partial)
    os.replace(partial, cached)
    return path


def frame_table(source, symbol, nonmatching=False, extra=()):
    """A function's stack frame from cl's listing: (offset, name) lowest first, as locals are negative and arguments aren't."""
    os.makedirs(SRC_OBJ, exist_ok=True)
    flags = CL_FLAGS + (RENDERWARE_FLAGS if RENDERWARE in source.replace(os.sep, "/").split("/") else [])
    flags = flags + (["/DNONMATCHING"] if nonmatching else []) + list(extra)
    includes = [f"/I{vc7.winpath(path)}" for path in INCLUDES]
    vc7.run("CL.EXE", flags + includes + ["/FAs", "/Faframe.asm", "/Foframe.obj", vc7.winpath(source)], SRC_OBJ)
    frame = []
    with open(os.path.join(SRC_OBJ, "frame.asm"), errors="replace") as f:
        for line in f:
            slot = FRAME_SLOT.match(line)
            if slot:
                frame.append((int(slot[2]), slot[1]))
            elif line.startswith(symbol + "\t") or line.startswith(symbol + " "):
                if " PROC" in line or "\tPROC" in line:
                    return sorted(frame)
            elif line.strip():
                frame = []
    return []


def compile_sources(jobs):
    """Compiles (source, nonmatching) pairs of src/ at the same time, as most of each is wine starting up. Returns their
    objects' paths by pair, None for one that didn't compile."""
    import concurrent.futures

    with concurrent.futures.ThreadPoolExecutor(vc7.JOBS) as pool:
        paths = pool.map(lambda job: compile_source(os.path.join(ROOT, job[0]), job[1]), jobs)
        return dict(zip(jobs, paths))


def section_name(address):
    return f".f{address & 0xffffff:06x}"


def funclet_name(address):
    return f".x{address & 0xffffff:06x}"


def contested_aliases():
    """Names with more than one label: a string the original has more than once, in the game and in RenderWare, say."""
    labels = collections.defaultdict(set)
    for row in read_rows(ALIASES):
        labels[row["name"]].add(row["label"])
    return {name for name, found in labels.items() if len(found) > 1}


def ready_object(path, rows):
    """Compiles nothing: gives each of a compiled object's functions the section name the script places it by."""
    obj = coff.Object(path)
    functions = obj.functions()
    placed = {}
    for row in rows:
        if row["symbol"] not in functions:
            why = obj.missing(row["symbol"]) or "cl drops a static function nothing here calls"
            sys.exit(f"{row['symbol']} isn't in {row['source']}: {why}")
        section = functions[row["symbol"]]
        address = int(row["address"], 16)
        placed[section] = section_name(address)
        funclets = obj.funclets(section)
        if funclets is not None:
            placed[funclets] = funclet_name(address)
            # the funclets get to the table through a symbol of its section, which the asm's stands in for
            for _, index, _ in obj.sections[funclets]["relocations"]:
                symbol = obj.symbols[index]
                if symbol["section"] > 0 and obj.sections[symbol["section"] - 1]["name"] == coff.TABLE:
                    obj.externalise(index, f"_eh_funcinfo_{address:x}")
    # a static variable is local to the object, and the asm's copy of it is the one that's used
    for section in placed:
        for _, index, _ in obj.sections[section]["relocations"]:
            symbol = obj.symbols[index]
            if symbol["storage"] == coff.STATIC and symbol["section"] > 0:
                home = symbol["section"] - 1
                if home not in placed and obj.sections[home]["name"] not in (coff.TABLE, coff.FUNCLETS):
                    obj.externalise(index, obj.local_name(symbol["name"]))
                    symbol["storage"] = coff.EXTERNAL
    # what isn't placed can be in other objects too, as strings and inline functions are, or be in the asm under the same name,
    # as C's are. What's used is the asm's, but a draft's constants have nothing else to go to and stay the object's own
    aliased = {row["name"] for row in read_rows(ALIASES)}
    used = {index for section in placed for _, index, _ in obj.sections[section]["relocations"]}
    for index, symbol in obj.symbols.items():
        home = symbol["section"] - 1
        if symbol["storage"] == coff.EXTERNAL and symbol["section"] > 0 and home not in placed:
            if obj.sections[home]["name"] in coff.UNPLACED:
                if symbol["name"] in aliased or (index in used and not symbol["name"].startswith(CONSTANTS)):
                    obj.externalise(index, symbol["name"])
                else:
                    obj.localise(index)
    # which one a contested name means depends on the file, so it can't be left for the script to say
    contested = contested_aliases()
    own = {row["name"]: row["label"] for row in read_file(list_file(ALIASES, rows[0]["source"]))}
    for index, symbol in obj.symbols.items():
        if symbol["name"] in contested and symbol["name"] in own and symbol["section"] == 0:
            obj.externalise(index, own[symbol["name"]])
    for i, section in enumerate(obj.sections):
        if i in placed:
            obj.trim(i)
            obj.rename(i, placed[i])
        elif section["name"] in coff.UNPLACED:
            obj.rename(i, coff.UNUSED)
    ready = path[:-4] + ".ready.obj"
    obj.save(ready)
    return ready


def placement(ready, name, size, fill):
    """Lines of the script that put a section here, at its original size when that matters."""
    base = f"__placed_{name[1:]}"
    lines = [f"    {base} = .;", f'    "{ready}"({name})']
    if size:
        lines.append(f"    FILL({int(fill, 16) * 0x01010101:#x}); . = {base} + {size}; FILL(0);")
    return lines


def quoted(label):
    """A label for the script, where a bare one can read as a number: aFx is hex af with a suffix, and gets no error."""
    name, _, offset = label.partition(" + ")
    return f'"{name}" + {offset}' if offset else f'"{name}"'


def script_lines(files, placed, readies, fixed, padded):
    """The linker script: output sections with their contents in link order, and the names the two worlds call things."""
    funclet_starts = {int(row["funclets"], 16): row for row in placed.values() if row["funclets"]}
    funclet_files = {
        int(address, 16) for row in placed.values() if row["funclet_files"] for address in row["funclet_files"].split()
    }
    lines = ["SECTIONS", "{"]
    for name, address, prefixes, inputs in SECTIONS:
        at = f" {address:#x}" if address and (fixed or address == CODE_START) else " ALIGN(0x1000)"
        lines.append(f"  {name}{at} : {{")
        for path in files:
            if not path.startswith(tuple(prefixes)):
                continue
            start = int(os.path.basename(path)[:8], 16)
            if start in placed:
                row = placed[start]
                lines += placement(readies[row["source"]], section_name(start), int(row["size"]) * padded, row["fill"])
            elif start in funclet_starts:
                row = funclet_starts[start]
                name = funclet_name(int(row["address"], 16))
                lines += placement(readies[row["source"]], name, int(row["funclet_size"]) * padded, row["funclet_fill"])
            elif start not in funclet_files:
                # the same spelling as the response file's, or ld on Windows loads the object a second time
                obj = os.path.relpath(object_path(path), ROOT).replace(os.sep, "/")
                lines += [f'    "{obj}"({section})' for section in inputs]
        lines.append("  }")
    if not fixed:
        lines.append("  .idata ALIGN(0x1000) : {")
        lines += [f"    SORT(*)({section})" for section in IMPORT_SECTIONS]
        lines.append("  }")
    lines.append("  /DISCARD/ : { " + " ".join(f"*({section})" for section in DISCARDED) + " }")
    lines.append("}")
    # two files can both use the same name
    contested = contested_aliases()
    for name, label in sorted({row["name"]: row["label"] for row in read_rows(ALIASES)}.items()):
        if name not in contested:
            lines.append(f'"{name}" = {quoted(label)};')
    lines.append("__fltused = 0;")
    lines.append("__except_list = 0;")
    # labels of a draft are only there in the builds it's in
    bases = {f"__placed_{section_name(address)[1:]}" for address in placed}
    bases |= {f"__placed_{funclet_name(address)[1:]}" for address in placed}
    for row in read_rows(LABELS):
        if row["base"] in bases:
            lines.append(f'"{row["label"]}" = {row["base"]} + {row["offset"]};')
    return lines


def link_with_ld(files, output, placed, fixed, padded, extra=()):
    """Links with a script made for this link, keeping a map of it next to the script."""
    readies = {}
    sources = sorted({row["source"] for row in placed.values()})
    rows_of = {source: [row for row in placed.values() if row["source"] == source] for source in sources}
    paths = compile_sources([(source, any(row["status"] != "matching" for row in rows_of[source])) for source in sources])
    for source in sources:
        path = paths[source, any(row["status"] != "matching" for row in rows_of[source])]
        if not path:
            sys.exit(f"{source} didn't compile")
        readies[source] = os.path.relpath(ready_object(path, rows_of[source]), ROOT).replace(os.sep, "/")
    with open(SCRIPT, "w") as f:
        f.write("\n".join(script_lines(files, placed, readies, fixed, padded)) + "\n")
    objects = [os.path.relpath(object_path(path), ROOT).replace(os.sep, "/") for path in asm_files(files, placed)]
    rsp = SCRIPT[:-3] + ".rsp"
    with open(rsp, "w") as f:
        f.write("\n".join(objects + sorted(readies.values())) + "\n")
    result = subprocess.run(
        [LINKER, *LINK_FLAGS, "-Map", output[:-4] + ".map", "-o", output, f"@{rsp}", *extra],
        cwd=ROOT, capture_output=True, text=True,
    )
    print(result.stdout[-1500:] + result.stderr[-1500:], end="")
    if fixed:
        # the map is left as it was, which --accept can't go by
        if result.returncode:
            open(LINK_FAILED, "w").close()
        elif os.path.exists(LINK_FAILED):
            os.remove(LINK_FAILED)
    if result.returncode:
        sys.exit("link failed")


def link(files):
    linked = os.path.join(OBJ, "gta_sa.exe")
    link_with_ld(files, linked, read_placed(), True, True, ["-s"])
    subprocess.run([sys.executable, os.path.join(ROOT, "tools", "fix-pe-header.py"), linked, HEADER, OUTPUT], check=True)
    # ld keeps the uninitialised data, which the game's headers don't say the file has
    pe = struct.unpack_from("<I", open(HEADER, "rb").read(), 0x3c)[0]
    with open(OUTPUT, "rb+") as f:
        header = f.read(0x1000)
        count = struct.unpack_from("<H", header, pe + 6)[0]
        table = pe + 24 + struct.unpack_from("<H", header, pe + 20)[0]
        ends = []
        for i in range(count):
            size, raw = struct.unpack_from("<II", header, table + i * 40 + 16)
            ends.append(raw + size)
        f.truncate(max(ends))


def import_libraries():
    """Makes import libraries for the DLLs no SDK has, and returns what to link against."""
    libraries = []
    for path in sorted(glob.glob(os.path.join(IMPORT_DEFINITIONS, "*.def"))):
        library = os.path.basename(path)[:-4] + ".lib"
        vc7.run("LIB.EXE", ["/NOLOGO", "/MACHINE:X86", f"/DEF:{vc7.winpath(path)}", f"/OUT:{library}"], OBJ)
        if not os.path.exists(os.path.join(OBJ, library)):
            sys.exit(f"no import library for {path}")
        libraries.append(os.path.join(OBJ, library))
    sdk = os.path.join(vc7.VC7, "PLATFORMSDK", "lib")
    found = {name.lower(): name for name in os.listdir(sdk)}
    return libraries + [os.path.join(sdk, found[library]) for library in SDK_LIBRARIES]


def link_nonmatching(files, output, placed=None, padded=False):
    placed = read_placed(True) if placed is None else placed
    link_with_ld(files, output, placed, False, padded, ["--disable-reloc-section", *import_libraries()])
    return output


def compare():
    with open(os.path.join(ROOT, "config", "gta_sa.sha256")) as f:
        want = f.read().strip()
    with open(OUTPUT, "rb") as f:
        got = f.read()
    if hashlib.sha256(got).hexdigest() == want:
        if os.path.exists(DOESNT_MATCH):
            os.remove(DOESNT_MATCH)
        print("matches")
        return
    # try-func.py takes the original's bytes from this executable
    open(DOESNT_MATCH, "w").close()
    print(f"doesn't match, sha256 {hashlib.sha256(got).hexdigest()}")
    # the original isn't needed to build, it only tells where the difference is
    if os.path.exists(ORIGINAL):
        with open(ORIGINAL, "rb") as f:
            original = f.read()
        print(f"size {len(got)}, expected {len(original)}")
        different = [i for i in range(min(len(original), len(got))) if original[i] != got[i]]
        print(f"{len(different)} bytes differ, the first at file offsets {[hex(i) for i in different[:8]]}")
    sys.exit(1)


def main():
    nonmatching = "--nonmatching" in sys.argv
    files = nonmatching_sources() if nonmatching else sources()
    placed = read_placed(nonmatching)
    if "--link-only" not in sys.argv:
        assemble(asm_files(files, placed))
    if nonmatching:
        print(f"built {link_nonmatching(files, NONMATCHING_OUTPUT, placed)}")
    else:
        link(files)
        compare()
        if OBJECT_CACHE:
            store_objects(asm_files(files, placed))


if __name__ == "__main__":
    main()
