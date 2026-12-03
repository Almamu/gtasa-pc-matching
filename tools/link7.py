#!/usr/bin/env python3
"""Links the game with VS.NET 2002's LINK.EXE 7.0, as the original was linked (#3736; docs/decompiling.md#linking-with-link-70),
from the checked-in response file link/gta_sa.rsp, and checks that file against config/.

usage: link7.py --matching [--compact] [--compiled DIR [--only-link | --only-passes]]
       link7.py --nonmatching [--fixes] [--compiled DIR]
       link7.py --check-response | --write-response

What LINK is given is what the original's linker was given, as far as the tree has it, all in link/gta_sa.rsp, each
path from build/link7/, where LINK runs:

- **The flags** the original's image says: /FIXED (no .reloc), /OPT:NOREF (it keeps functions nothing calls),
  /FILEALIGN:0x200, /BASE:0x400000, /SUBSYSTEM:WINDOWS,4.0, /STACK and /HEAP of 0x200000,0x1000, /DELAYLOAD of d3d9,
  DINPUT8, DSOUND and DDRAW, and /DEBUG with the PDB's 80-character path (pdb_flags).
- **Objects, unchanged**, in the original's order: cl's objects of src/ as cl wrote them, what's left of asm/
  (HASP4's code, the data at c9e000) as ML's objects (build.py assembles them), libjpeg's objects (the original has
  them among the game's) and the resources as rc.exe's .res. An object's place is where its first function of its own
  is in the original (an inline copy can be another object's, as LINK keeps a COMDAT from the first object that has
  it); one with no code goes after the object whose data comes just before its own (config_order). LINK orders the
  output sections by their first object, code first, so HASP4's _TEXT_HA (data) going ahead of RenderWare's
  baprocfp.asm gives the original's .text, _rwcseg, .rdata, .data, _TEXT_HA, _rwdseg, .rsrc.
- **Libraries as archives**, which LINK pulls members out of as it resolves names, after the objects: RenderWare's 13
  archives, which LIB.EXE makes first, each from its checked-in response file, link/lib/<archive>.rsp (#4817: the
  objects of src/RenderWare, ML's of its .asm files and libsource.py's libpng and zlib, in config/archives.csv's
  order, last first, as LIB writes them reversed; rpworld.lib has D3DX in it and rwcore.lib d3d9.lib's imports, as
  the RW 3.6 SDK's do), then the rest in LIBRARY_ORDER's order: DirectInput, QuickTime and the GUID libraries from
  deps/, the import libraries (the Platform SDK's, DirectX 9's, the Ogg Vorbis SDK's and Creative's eax.lib),
  rwcore.lib a second time, DELAYIMP, and the C runtime last (by the objects' /DEFAULTLIB; LIBCMT as deps/vc7/LIB/crt's
  copy, with mbtoupr.obj's .text 4-aligned, standing in for the original's build of it, which tools/crt-library.py
  writes once, #4818).
- **No import thunks, import tables or IAT from asm/**: LINK writes them from the import libraries and /DELAYLOAD,
  and postlink.py's passes write the dump's IAT and the delay-load names' padding over them.
- **Weak externals** of link/weak/<stem>.asm (ML's ALIAS), each right after <stem>.obj, the first object that asks for
  its names, where an object asks for a name nothing defines (#4819, #4820). None are left.

--matching is the link (response_objects makes what the response files name that tools still make: the archives,
libjpeg's, libpng's and zlib's objects, the weak externals' objects, the resources' .res by rc.exe), then
postlink.py's passes as build.py runs them,
for build/link7/gta_sa_original.exe, the compact exe (the SecuROM pass over every dual and equivalent function), held
to config/gta_sa.sha256; build/link7/gta_sa_normal.exe, the normal exe, is LINK's own link as it is, with no pass and
no check (the user's ruling of 2026-12-02, #4822). With --compact, only the first. It prints `matches` and exits 0
only if the compact exe matches; otherwise it says where it differs (build.py's compare, with the first of config/'s
functions and data LINK's map has elsewhere) or which pass refused the link, and exits 1. build.py links the same way
(link_response, #4477), after compiling src/ (build.compile_placed).

--matching --compiled DIR is VS.NET 2002's matching link (ide/vs2002/, #3739): its game and renderware projects have
compiled src/ into DIR without NONMATCHING, as build.py's matching build compiles it, and this links those objects in
the place of build.py's (found as for --nonmatching --compiled, below), with everything else as --matching. With
--only-link it stops after the link (the IDE's link step), and with --only-passes it runs only postlink.py's passes
and the comparison on the link that's there (its post-build step), the SecuROM pass sizing cl's code from DIR's
objects.

--nonmatching links the non-matching build with LINK (#3749) from the checked-in response file, as the matching link
is (link_nonmatching, #4869): the objects build.py --nonmatching compiles (NONMATCHING defined in every file with
something not matching) in place of cl's matching ones, on the command line and in RenderWare's archives, in the
response file's order, and no SecuROM pass, header or IAT patch. It writes build/link7/gta_sa_nonmatching.exe and its
map, and the exe's symbols file from that map, build/link7/gta_sa_nonmatching.symbols.txt (linksymbols.py, #4750).
A C or C++ file of src/ nothing is placed from, which the matching build hasn't got (a file someone added: a mod's),
is compiled with NONMATCHING and linked after every object of the response file's (new_sources); it's NormalX32's link
(ide/README.md), so changes need nothing in config/.

--compiled DIR (with --nonmatching) links objects something else compiled instead of compiling them: VS.NET 2002's
solution (ide/vs2002/, #3739) compiles the game with its own cl 13 and RenderWare with VC6 into DIR, and this is its
link. Each file's object is looked for in DIR and its folders by build.py's stem (src_RenderWare_..._stdkey.obj) or by
the file's own name (Camera.obj, cl's default in a project, as no two game files share one); a file with none is an
error. Everything else (the order, asm/'s and src/'s asm, the resources, the archives) is as above. DIR is from the
repository's root, or an absolute path.

--check-response holds link/'s files, which the link reads, to config/ (#4869). **The response file is the order's
source of truth**: it's what LINK links by, and the build's match proves it. config/ describes the original
independently of it, and this derives from config/ alone (no link, no map: config_order) the objects on LINK's command
line in the original's order, each by its first function of its own in config/matched/ (cl's objects say which are
inline copies), else after the object whose contributions in config/matched/, config/data/ or config/libraries/ come
just before its own, as LINK lays out each section group object by object, with what's left in asm/ and libjpeg's
members among them; and link/lib/'s LIB response files from config/archives.csv. It writes them into
build/link7/derived/ and fails if the checked-in ones differ, or if config/ places nothing of a file of src/: one of
the checks before a pull request. The response file's flags and libraries are its own (nothing in config/ says them:
the build's match does), and link/weak/'s weak externals are kept as they are, each after the object it was after
(which names need one is LINK's to say, by failing). After a change that moves an object on purpose (a new file of
src/, with its rows), --write-response writes them. Until #4869 it derived them from build.py's layout map with a
trial link (object_order, aliases_for).

The tools read LINK's own map of the matching link (build/link7/gta_sa.map, linkmap.py) for names and addresses:
try-func.py, linksymbols.py, export-symbols.py, bss-order.py, build.py's mismatch report, modernlink.py. Until #4869,
build.py also wrote a GNU ld script of the layout and its map (build/obj/gta_sa.map, write_layout), which these read,
and this had a measurement mode against it (--emulate-order, --emulate-copies, --order-file, --objects, --compare;
the measurements are in docs/decompiling.md), which went with it once LINK's link matched from the sources' order.
"""
import bisect
import collections
import difflib
import glob
import os
import re
import shutil
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import archives as archives_  # noqa: E402
import build  # noqa: E402
import coff  # noqa: E402
import libraries  # noqa: E402
import vc7  # noqa: E402

ROOT = build.ROOT
OUT = os.path.join(build.BUILD, "link7")
OUTPUT = os.path.join(OUT, "gta_sa.exe")
CODE = (".text", "_rwcseg")
# where the game's funclets (.text$x) start, after LIBCMT's last member (mbtoupr.obj's _mbctoupper at 8370d0): an
# object whose only code is from there is ranked by its data (config_order)
FUNCLETS = 0x837170
# the original's output sections and where each starts, for config_order
OUTPUT_SECTIONS = [(".text", 0x401000), ("_rwcseg", 0x857000), (".rdata", 0x858000), (".data", 0x8a4000),
                   (".bss", 0x8e3ee0), ("_TEXT_HA", 0xc9e000), ("_rwdseg", 0xcaf000), (".rsrc", 0xcb0000)]
ASM_SOURCES = sorted(os.path.relpath(p, ROOT).replace(os.sep, "/") for p in glob.glob(os.path.join(ROOT, "src", "**", "*.asm"), recursive=True))
# /DEBUG, as the original was linked (#3736): LINK writes the debug directory first in the .rdata group (858380, 0x1c
# bytes) and the CodeView record in .rdata$debug, between the .rdata group and .rdata$r (88df44): RSDS, the GUID, the
# age and the PDB's path, 0x69 bytes in the original (its cracked exe's moved debug directory says so), so a path of
# 80 characters, 0x6c with its padding. postlink.py zeroes both, as the original's are. The PDB is written next to the
# exe, and the record names it by its path from the repository, which LINK 7.0's /PDBALTPATH gives as it is, the same
# on every machine (/PDB's own would be the full path); the name is padded to make that path 80 characters. The
# response file has the flags this gives for the matching link (link/gta_sa.rsp's /DEBUG, /PDB, /PDBALTPATH)
PDB_PATH_LENGTH = 80


def pdb_flags(stem):
    name = stem.ljust(PDB_PATH_LENGTH - len("build\\link7\\.pdb"), "_") + ".pdb"
    path = "build\\link7\\" + name
    assert len(path) == PDB_PATH_LENGTH, path
    return ["/DEBUG", f"/PDB:{name}", f"/PDBALTPATH:{path}"]


# what LINK's /DEBUG loads besides MSPDB70.DLL, from VS.NET 2002's COMMON7/IDE (tools/extract-deps.sh)
MSOBJ = os.path.join(vc7.VC7, "BIN", "MSOBJ10.DLL")
# the libraries after RenderWare's archives, in the order the original's linker searched them, as its import thunks
# and library members are in its image (docs/decompiling.md#linking-with-link-70), as link/gta_sa.rsp has them:
# the project's own (WinMM's timeEndPeriod after rpmatfx's code, then DINPUT8's thunk and members, DSOUND's, DDRAW's,
# vorbisfile's and WS2_32's thunks, QuickTime's members, EAX's thunk; strmiids' GUIDs, which are data, come after
# dinput8's), Visual Studio's inherited ones (KERNEL32's, USER32's, GDI32's, ADVAPI32's and ole32's thunks, Uuid's GUIDs
# after strmiids'), then rwcore.lib again, and DELAYIMP, which the IDE adds for /DELAYLOAD. rwcore.lib is there twice
# as d3d9dxttex.obj, which only rpmatfx's effectPipesD3D9.obj asks for, comes after all of those and before DELAYIMP's
# and LIBCMT's members: LINK searches the libraries in turn, each once, the default libraries (LIBCMT, LIBCPMT) after
# the command line's, and only then starts again from the first. dxguid's GUIDs don't say where it was: it's put with
# the project's. modernlink.py orders its libraries by this (library_order)
LIBRARY_ORDER = ["d3dx9.lib", "WinMM.Lib", "dinput8.lib", "dsound.lib", "ddraw.lib", "vorbisfile.lib", "WS2_32.Lib",
                 "qtmlClient.lib", "eax.lib", "dxguid.lib", "strmiids.lib", "Kernel32.Lib", "User32.Lib", "Gdi32.Lib",
                 "AdvAPI32.Lib", "Ole32.Lib", "Uuid.Lib", "rwcore.lib", "DELAYIMP.LIB"]
# LIBCMT as the original's build of it had mbtoupr.obj's .text aligned (#3736): deps' copy that tools/crt-library.py
# writes once when deps/ is made (#4818), found through /LIBPATH ahead of LIB's
CRT = os.path.join(vc7.VC7, "LIB", "crt")
# the non-matching link's: its own output, beside the matching link's
NONMATCHING_OUTPUT = os.path.join(OUT, "gta_sa_nonmatching.exe")


def named_flags(name):
    """The flags that name a link's output, the exe, its map and its PDB, for a link of its own beside the matching
    one: the non-matching link's, securom.py's trial's (link_response's name), check-relocation.py's moved link's."""
    return {"/OUT:gta_sa.exe": f"/OUT:gta_sa_{name}.exe", "/MAP:gta_sa.map": f"/MAP:gta_sa_{name}.map",
            **dict(zip(pdb_flags("gta_sa"), pdb_flags(f"gta_sa_{name}")))}


# --matching's two exes, the compact one held to config/gta_sa.sha256, and the normal one LINK's own link, as build.py's
# are
MATCHING_ORIGINAL = os.path.join(OUT, "gta_sa_original.exe")
MATCHING_NORMAL = os.path.join(OUT, "gta_sa_normal.exe")
# the matching link's command line, checked in (link_response, #4816): LINK's flags and inputs, each from
# build/link7/; and the sources of the weak externals it names (weak\<stem>.obj: ML's object of link/weak/<stem>.asm,
# given right after <stem>.obj, the first object that asks for those names; none are left)
RESPONSE = os.path.join(ROOT, "link", "gta_sa.rsp")
WEAK_SOURCES = os.path.join(ROOT, "link", "weak")
# RenderWare's archives' LIB response files (response_objects, #4817), each run from build/link7/
LIB_RESPONSES = os.path.join(ROOT, "link", "lib")
DERIVED = os.path.join(OUT, "derived")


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


def library_order(ours, others, loose):
    """The libraries on LINK's command line: RenderWare's archives (config/archives.csv's order), then the others in
    LIBRARY_ORDER's, any it doesn't name last. An archive whose members all went into one of ours (d3dx9.lib into
    rpworld.lib, d3d9.lib into rwcore.lib) isn't given itself, but for --objects."""
    merged = set() if loose else {archives_.whole_path(source) for source in archives_.whole()}
    others = [path for path in others if path not in merged]
    by_name = {os.path.basename(path).lower(): path for path in others}
    for path in [p for p in ours if os.path.basename(p).lower() in {name.lower() for name in LIBRARY_ORDER}]:
        # one of ours given a second time: LINK searches a library once for each path it's given, and only once for
        # the same path given twice, so the second is a copy in another folder
        again = os.path.join(os.path.dirname(path), "again", os.path.basename(path))
        os.makedirs(os.path.dirname(again), exist_ok=True)
        shutil.copyfile(path, again)
        by_name[os.path.basename(path).lower()] = again
    named = [by_name[name.lower()] for name in LIBRARY_ORDER if name.lower() in by_name]
    return ours + named + [path for path in others if path not in named]


def crt_library():
    """The /LIBPATH that has LINK take deps/vc7/LIB/crt/LIBCMT.LIB (tools/crt-library.py's) for the objects'
    /DEFAULTLIB:LIBCMT.LIB, or a clear stop where it isn't there."""
    if not os.path.exists(os.path.join(CRT, "LIBCMT.LIB")):
        sys.exit(f"{os.path.relpath(os.path.join(CRT, 'LIBCMT.LIB'), ROOT)} is missing: run tools/crt-library.py once "
                 "(deps zips from before #4818 haven't got it)")
    # quoted, as it's read from the response file (run_link) and the folder may have a space in its name
    return f'/LIBPATH:"{vc7.winpath(CRT)}"'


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
                  or next((n for n in here if n != name and n.startswith(build.CONSTANTS)), None))
        if target:
            weak.append((name, target))
        else:
            absolute.append((name, address))
    return weak, absolute


def response_inputs(lines):
    """The inputs of a response file's lines (its flags left out), unquoted, as it gives them."""
    return [line.strip('"') for line in lines if not line.startswith("/")]


def source_stems():
    """{stem: file of src/} of every C, C++ and asm file of src/, by the stem build.py names its object by."""
    found = {}
    for folder, _, names in os.walk(os.path.join(ROOT, "src")):
        for name in names:
            if name.endswith((".c", ".cpp", ".asm")):
                source = os.path.relpath(os.path.join(folder, name), ROOT).replace(os.sep, "/")
                found[archives_.stem(source)] = source
    return found


def assemble_into(source, folder, stem):
    """ML's object of a .asm file, in folder as stem.obj."""
    os.makedirs(folder, exist_ok=True)
    result = vc7.run("ML.EXE", vc7.ML_FLAGS + [f"/Fo{stem}.obj", vc7.winpath(source)], folder)
    if result.returncode:
        sys.exit(result.stdout)
    return os.path.join(folder, stem + ".obj")


def read_response(path):
    with open(path) as f:
        return [line.rstrip("\n") for line in f if line.strip()]


def lib_responses():
    """{name: lines} of link/lib/'s LIB response files, in their names' order."""
    if not os.path.isdir(LIB_RESPONSES):
        return {}
    return {name: read_response(os.path.join(LIB_RESPONSES, name))
            for name in sorted(os.listdir(LIB_RESPONSES)) if name.endswith(".rsp")}


def lib_response_lines(archive, rows, out):
    """An archive's LIB response file as derive_response writes it from config/archives.csv's rows: /OUT, an archive
    taken whole first (d3dx9.lib, d3d9.lib: LIB puts a library's members first), then the objects last first, as LIB
    writes them in the reverse of its command line's order (archives.py). A file of src/ is cl's object
    (..\\src\\<stem>.obj) or ML's (asm\\<stem>.obj), a library's member the object thirdparty_objects compiles
    (<library>\\<member>); member names are those paths."""
    def local(path):
        return os.path.relpath(path, OUT).replace(os.sep, "\\")

    lines = ["/NOLOGO", "/MACHINE:X86", f"/OUT:{out}"]
    lines += [f'"{local(archives_.whole_path(source))}"' for member, source in rows if not member]
    objects = []
    for member, source in rows:
        if not member:
            continue
        if source.startswith("src/"):
            folder = "asm" if source.endswith(".asm") else "..\\src"
            objects.append(f'"{folder}\\{archives_.stem(source)}.obj"')
        else:
            objects.append(f'"{source}\\{member}"')
    return lines + objects[::-1]


def thirdparty_objects(inputs):
    """libsource.py's objects of libjpeg, libpng and zlib, wherever the response files name one
    (<library>\\<member>.obj), into build/link7/<library>/ (until #4817's makefile rules)."""
    import libsource

    found = libraries.libraries()
    wanted = collections.defaultdict(list)
    for path in inputs:
        parts = path.split("\\")
        if len(parts) == 2 and parts[0] in found and libsource.is_source(found[parts[0]]["path"]):
            wanted[parts[0]].append(parts[1])
    for library, members in sorted(wanted.items()):
        os.makedirs(os.path.join(OUT, library), exist_ok=True)
        for member, data in libsource.objects(found[library], sorted(set(members))).items():
            with open(os.path.join(OUT, library, member), "wb") as f:
                f.write(data)


def response_objects(compiled_folder=None, compiled=None):
    """--matching's inputs that are made before LINK runs, where the checked-in response files name them, all under
    build/link7/: RenderWare's archives, each by LIB.EXE from its response file of link/lib/ (rwcore.lib a second time
    into archives/again/, as LINK searches one path once), from cl's objects, ML's of src/'s .asm files (asm\\) and
    libpng's and zlib's; libjpeg's, libpng's and zlib's objects (thirdparty_objects) and the weak externals' objects (ML's of link/weak/). Gives the response file's lines as LINK takes them: with
    compiled_folder, cl's objects (..\\src\\<stem>.obj) are that folder's instead (compiled_objects), in the LIB
    response files too; compiled, if given, is {stem: object} of cl's objects to give instead (the non-matching
    link's, nonmatching_objects)."""
    lines = read_response(RESPONSE)
    libs = lib_responses()
    inputs = response_inputs(lines) + [p for rows in libs.values() for p in response_inputs(rows)]
    stems = source_stems()
    if compiled is None and compiled_folder:
        wanted = [stems[p.split("\\")[-1][:-4]] for p in inputs if p.startswith("..\\src\\")]
        compiled = compiled_objects(sorted(set(wanted)), compiled_folder)

    def given(rows):
        if not compiled:
            return rows
        result = []
        for line in rows:
            path = line.strip('"')
            if path.startswith("..\\src\\"):
                stem = path.split("\\")[-1][:-4]
                if stem not in compiled:
                    sys.exit(f"no object of cl's for {path}")
                line = f'"{vc7.winpath(compiled[stem])}"'
            result.append(line)
        return result

    thirdparty_objects(inputs)
    # the resources' .res the response file names, rc.exe's (build.compile_resources, done again only when the
    # script or the icon changed): build.py's script compiled it for its own object until #4869
    if "..\\rsrc\\gta_sa.res" in inputs:
        build.compile_resources()
    shutil.rmtree(os.path.join(OUT, "weak"), ignore_errors=True)
    shutil.rmtree(os.path.join(OUT, "asm"), ignore_errors=True)
    for path in inputs:
        stem = path.split("\\")[-1][:-4]
        if path.startswith("asm\\") and not os.path.exists(os.path.join(OUT, "asm", stem + ".obj")):
            assemble_into(os.path.join(ROOT, stems[stem]), os.path.join(OUT, "asm"), stem)
        elif path.startswith("weak\\"):
            assemble_into(os.path.join(WEAK_SOURCES, stem + ".asm"), os.path.join(OUT, "weak"), stem)
    folder = os.path.join(OUT, "lib")
    shutil.rmtree(folder, ignore_errors=True)
    os.makedirs(folder)
    for name, rows in libs.items():
        out = next(line[len("/OUT:"):] for line in rows if line.startswith("/OUT:"))
        target = os.path.join(OUT, *out.split("\\"))
        os.makedirs(os.path.dirname(target), exist_ok=True)
        if os.path.exists(target):
            os.remove(target)
        with open(os.path.join(folder, name), "w") as f:
            f.write("\n".join(given(rows)) + "\n")
        result = vc7.run("LIB.EXE", [f"@lib\\{name}"], OUT)
        if result.returncode or not os.path.exists(target):
            sys.exit(f"LIB didn't make {out} from link/lib/{name}: {result.stdout[-2000:]}{result.stderr[-500:]}")
    crt_library()
    return given(lines)


def link_response(compiled_folder=None, name="", edit=None, compiled=None):
    """--matching's link (and build.py's): LINK given the checked-in response file, link/gta_sa.rsp (RESPONSE,
    #4816), which has the original's command line as far as the tree has it: the flags, the objects in the original's
    order, the libraries in LIBRARY_ORDER's (rwcore.lib twice), each path from build/link7/, where LINK runs. Nothing of
    config/'s placement, no ld script or map: response_objects makes what the file names that tools still make.
    A link with a name (securom.py's trial, check-relocation.py's moved link) writes gta_sa_<name>.exe, its map and
    its PDB (named_flags) and its own response file and log, so the matching link's stay; edit, if given, gets the
    response file's lines and gives those LINK takes (check-relocation.py puts its padding objects in). Returns the
    exe's path."""
    if not os.path.exists(MSOBJ):
        sys.exit(f"{os.path.relpath(MSOBJ, ROOT)} is missing, which LINK's /DEBUG needs: run tools/extract-deps.sh again, "
                 "or unzip a deps zip that has it")
    os.makedirs(OUT, exist_ok=True)
    lines = response_objects(compiled_folder, compiled)
    suffix = f"_{name}" if name else ""
    if name:
        renamed = named_flags(name)
        lines = [renamed.get(line, line) for line in lines]
    if edit:
        lines = edit(lines)
    rsp = f"link{suffix}.rsp"
    with open(os.path.join(OUT, rsp), "w") as f:
        f.write("\n".join(lines) + "\n")
    result = vc7.run("LINK.EXE", [f"@{rsp}"], OUT)
    log = result.stdout + result.stderr
    with open(os.path.join(OUT, f"link{suffix}.log"), "w") as f:
        f.write(log)
    print(build.tail(log, 3000), end="")
    output = os.path.join(OUT, f"gta_sa{suffix}.exe")
    if result.returncode or unresolved(log):
        sys.exit("LINK failed")
    print(f"linked {os.path.relpath(output, ROOT)} from {os.path.relpath(RESPONSE, ROOT)}")
    return output


def output_section(address):
    """The original's output section an address is in (OUTPUT_SECTIONS)."""
    return OUTPUT_SECTIONS[bisect.bisect_right([start for _, start in OUTPUT_SECTIONS], address) - 1][0]


def inline_names(path):
    """The externals cl's object defines in a COMDAT of selection 2 (any one): the inline functions, whose copy in an
    object isn't that object's own."""
    with open(path, "rb") as f:
        selection, defines = section_symbols(f.read())
    return {name for index, name in defines.items() if selection.get(index) == 2}


def linked_asm():
    """What's still linked from asm/ (HASP4's code, the data at c9e000): every file of asm/ but SecuROM's bytes
    (asm/securom/, which postlink.py's pass writes), by its object's name."""
    return sorted(os.path.basename(path)[:-4] for path in glob.glob(os.path.join(ROOT, "asm", "*", "*.asm"))
                  if os.path.basename(os.path.dirname(path)) != "securom")


def config_contributions():
    """What config/ says each object has where, as (output section, address, object) with the object as the response
    file names it: the functions and funclets config/matched/ places from each file of src/ and the data config/data/
    places, the files left in asm/ at their addresses, the resources at .rsrc's start, and libjpeg's members where
    config/libraries/ has their code and data (the libraries LINK takes members of from an archive aren't on its command
    line: RenderWare's, libpng's and zlib's in RenderWare's archives, deps/' own). Also gives each object of src/'s own
    functions' addresses (not its inline copies: inline_names), and the files of src/ config/ places nothing of."""
    found, own = [], collections.defaultdict(list)
    rows_of = collections.defaultdict(list)
    for row in build.read_placed(True).values():
        rows_of[row["source"]].append(row)
    data_of = collections.defaultdict(list)
    for row in build.read_data().values():
        data_of[row["source"]].append(row)
    empty = []
    for source in sorted(set(rows_of) | build.data_sources()):
        stem = archives_.stem(source)
        if source.endswith(".asm"):
            name = f"asm\\{stem}.obj"
            inline = set()
        else:
            name = f"..\\src\\{stem}.obj"
            raw = os.path.join(build.SRC_OBJ, stem + ".obj")
            if not os.path.exists(raw):
                sys.exit(f"no {os.path.relpath(raw, ROOT)}: run tools/build.py first, as which of a file's functions are "
                         "its own and which inline copies is cl's object's to say")
            inline = inline_names(raw)
        if not rows_of[source] and not data_of[source]:
            empty.append(source)
        for row in rows_of[source]:
            address = int(row["address"], 16)
            found.append((output_section(address), address, name))
            if row["symbol"] not in inline and address < FUNCLETS:
                own[name].append(address)
            if row["funclets"]:
                found.append((".text", int(row["funclets"], 16), name))
        for row in data_of[source]:
            address = int(row["address"], 16)
            found.append((output_section(address), address, name))
    for stem in linked_asm():
        address = int(stem[:8], 16)
        found.append((output_section(address), address, f"..\\obj\\{stem}.obj"))
    found.append((".rsrc", OUTPUT_SECTIONS[-1][1], "..\\rsrc\\gta_sa.res"))
    taken = archives_.library_members()
    for start, (library, member, *_) in libraries.slots().items():
        row = libraries.libraries()[library]
        if row["path"].startswith("thirdparty/") and (library, member) not in taken:
            found.append((output_section(start), start, f"{library}\\{member}"))
    return found, own, empty


def config_order():
    """The objects on LINK's command line in the original's order, from config/ alone (config_contributions): by their
    first function of their own in its code, else by their first contribution; one with no code right after the
    object whose contributions come just before its own in any output section, as LINK lays out each section group
    object by object. Ties go by the order of the objects' names, as build.py's layout map's objects' did (#4478).
    RenderWare's objects aren't among them: they're its archives' members, in link/lib/'s response files. Returns the
    order and the files of src/ config/ places nothing of, which config/ gives no place."""
    contributions, own, empty = config_contributions()
    first = {}
    for section, address, name in contributions:
        # .text's funclets and initialisers (from FUNCLETS) come after all of the objects' code, in their own group: an
        # object whose only code is there (an initialiser, as scriptdebug.cpp's) is ranked by its data
        if section in CODE and not (section == ".text" and address >= FUNCLETS):
            first[name] = min(first.get(name, 1 << 40), address)
    for name in first:
        if own.get(name):
            first[name] = min(own[name])
    rank = dict(first)
    by_section = collections.defaultdict(list)
    for section, address, name in contributions:
        by_section[section].append((address, name))
    for items in by_section.values():
        last = 0
        for _, name in sorted(items):
            if name in first:
                last = first[name]
            else:
                rank[name] = max(rank.get(name, 0), last + 0.5)
    archived = {f"..\\src\\{archives_.stem(source)}.obj" for source in archives_.sources()}
    archived |= {f"asm\\{archives_.stem(source)}.obj" for source in archives_.sources()}
    order = sorted((name for name in rank if name not in archived), key=lambda name: (rank[name], sort_key(name)))
    return order, empty


def sort_key(name):
    """An object's name as build.py's layout map named it, which config_order's ties went by (#4478): cl's objects
    under build/src/, asm/'s and the resources' under build/obj/, libjpeg's members as build/obj/libraries/libjpeg/
    <their index among the library's members>-<member>."""
    parts = name.split("\\")
    if parts[:2] == ["..", "src"]:
        return "build/src/" + parts[2]
    if parts[:2] == ["..", "obj"]:
        return "build/obj/" + parts[2]
    if parts[:2] == ["..", "rsrc"]:
        return "build/obj/gta_sa.res.obj"
    library, member = parts
    members = sorted({m for l, m, *_ in libraries.slots().values() if l == library})
    return f"build/obj/libraries/{library}/{members.index(member):03d}-{member}"


def is_library(line):
    return line.strip('"').lower().endswith(".lib")


def derive_response():
    """The response file and link/lib/'s LIB response files as config/ gives them, written to build/link7/derived/:
    the gate's check of the checked-in ones (--check-response; --write-response writes them into link/). The response
    file is the checked-in one's flags and libraries, which nothing in config/ says (the build's match is their check),
    with its objects in config_order's order, each weak external of link/weak/ still right after the object it was
    after; link/lib/'s are config/archives.csv's (lib_response_lines). Returns the response file's text, {weak
    external file's name: its text} (link/weak/'s, as they are: which names need one is LINK's to say, which it does
    by failing) and {LIB response file's name: its text}, or exits with the files of src/ config/ gives no place."""
    current = read_response(RESPONSE)
    order, empty = config_order()
    if empty:
        sys.exit("config/ places nothing of " + ", ".join(empty) + ", so it gives no place on LINK's command line: "
                 "a file of src/ needs a row in config/matched/ or config/data/")
    flags = [line for line in current if line.startswith("/")]
    weak_after, previous = collections.defaultdict(list), None
    for line in current:
        if line.startswith('"weak\\'):
            weak_after[previous].append(line)
        elif not line.startswith("/") and not is_library(line):
            previous = line.strip('"')
    objects = []
    for name in order:
        objects.append(f'"{name}"')
        objects += weak_after.pop(name, [])
    for left in weak_after.values():
        objects += left
    result = flags + objects + [line for line in current if is_library(line)]
    text = "\n".join(result) + "\n"
    libs = {}
    for archive, rows in archives_.read().items():
        libs[archive + ".rsp"] = lib_response_lines(archive, rows, f"archives\\{archive}.lib")
        if f'"archives\\again\\{archive}.lib"' in result:
            libs[archive + "-again.rsp"] = lib_response_lines(archive, rows, f"archives\\again\\{archive}.lib")
    libs = {name: "\n".join(rows) + "\n" for name, rows in libs.items()}
    weak = folder_texts(WEAK_SOURCES)
    shutil.rmtree(DERIVED, ignore_errors=True)
    os.makedirs(os.path.join(DERIVED, "lib"))
    for name, body in libs.items():
        with open(os.path.join(DERIVED, "lib", name), "w") as f:
            f.write(body)
    with open(os.path.join(DERIVED, "gta_sa.rsp"), "w") as f:
        f.write(text)
    return text, weak, libs


def folder_texts(folder):
    if not os.path.isdir(folder):
        return {}
    texts = {}
    for name in sorted(os.listdir(folder)):
        with open(os.path.join(folder, name)) as f:
            texts[name] = f.read()
    return texts


def check_response(write=False):
    """--check-response: whether link/gta_sa.rsp, link/weak/ and link/lib/ are what derive_response gives; with write
    (--write-response), they're made so."""
    text, weak, libs = derive_response()
    folders = [(WEAK_SOURCES, weak), (LIB_RESPONSES, libs)]
    current = open(RESPONSE).read() if os.path.exists(RESPONSE) else ""
    if write:
        with open(RESPONSE, "w") as f:
            f.write(text)
        for folder, wanted in folders:
            os.makedirs(folder, exist_ok=True)
            for name in set(folder_texts(folder)) - set(wanted):
                os.remove(os.path.join(folder, name))
            for name, body in wanted.items():
                with open(os.path.join(folder, name), "w") as f:
                    f.write(body)
        print(f"wrote {os.path.relpath(RESPONSE, ROOT)}, {len(weak)} files of link/weak/ and {len(libs)} of link/lib/")
        return True
    problems = []
    if current != text:
        diff = difflib.unified_diff(current.splitlines(), text.splitlines(), "link/gta_sa.rsp", "derived", lineterm="", n=1)
        problems.append("\n".join(list(diff)[:40]))
    for folder, wanted in folders:
        on_disk = folder_texts(folder)
        here = os.path.relpath(folder, ROOT).replace(os.sep, "/")
        for name in sorted(set(on_disk) | set(wanted)):
            if on_disk.get(name) != wanted.get(name):
                problems.append(f"{here}/{name} isn't what config/ gives (build/link7/derived/"
                                f"{os.path.basename(folder)}/{name})")
    for problem in problems:
        print(problem)
    if problems:
        print(f"{os.path.relpath(RESPONSE, ROOT)} and link/'s files aren't what config/ (its placed functions and data, "
              "config/libraries/, config/archives.csv) gives: if that changed on purpose, tools/link7.py --write-response "
              "writes them")
        return False
    print(f"{os.path.relpath(RESPONSE, ROOT)}'s objects and link/lib/ are what config/ gives")
    return True


def placed_sources():
    """The files of src/ the non-matching build places a function or data of, with their rows."""
    rows_of = collections.defaultdict(list)
    for row in build.read_placed(True).values():
        rows_of[row["source"]].append(row)
    return rows_of, set(rows_of) | build.data_sources()


def new_sources():
    """--nonmatching: the C and C++ files of src/ that nothing is placed from, which the reference link hasn't got: a
    file someone added (a mod's). Every file of src/ is placed from today, so this is empty in the tree itself."""
    _, known = placed_sources()
    found = []
    for folder, _, names in os.walk(os.path.join(ROOT, "src")):
        for name in names:
            source = os.path.relpath(os.path.join(folder, name), ROOT).replace(os.sep, "/")
            if name.endswith((".c", ".cpp")) and source not in known:
                found.append(source)
    return sorted(found)


def nonmatching_objects(compiled=None, new=()):
    """cl's objects as build.py --nonmatching compiles them: every file of src/ with a function or data placed, with
    NONMATCHING defined where it has anything not matching (build.draft_compile), by the stem the reference link's
    objects are named by, and new's files (new_sources), with NONMATCHING. With compiled, a folder's objects instead
    (compiled_objects), for either link: the files the matching build places are among those the non-matching build
    places."""
    rows_of, known = placed_sources()
    sources = sorted(source for source in known | set(new) if not source.endswith(".asm"))
    if compiled:
        return compiled_objects(sources, compiled)
    jobs = [(source, source in new or build.draft_compile(rows_of.get(source, ()), False)) for source in sources]
    paths = build.compile_sources(jobs)
    failed = [source for source, path in paths.items() if not path]
    if failed:
        sys.exit(f"didn't compile: {', '.join(source for source, _ in failed)}")
    # kept, as compile_sources' folder is this process's and goes when it ends
    folder = os.path.join(OUT, "nonmatching")
    os.makedirs(folder, exist_ok=True)
    found = {}
    for (source, _), path in paths.items():
        found[source.replace("/", "_").rsplit(".", 1)[0]] = os.path.join(folder, os.path.basename(path))
        shutil.copyfile(path, found[source.replace("/", "_").rsplit(".", 1)[0]])
    return found


def compiled_objects(sources, folder):
    """--compiled: each source's object in folder (or below it) by its stem, else by its file's own name, as an IDE's
    compiles name them."""
    on_disk = {}
    for here, _, names in os.walk(folder):
        for name in sorted(names):
            if name.lower().endswith(".obj"):
                on_disk.setdefault(name[:-4].lower(), os.path.join(here, name))
    found, missing = {}, []
    for source in sources:
        stem = source.replace("/", "_").rsplit(".", 1)[0]
        path = on_disk.get(stem.lower()) or on_disk.get(os.path.basename(source).rsplit(".", 1)[0].lower())
        if path:
            found[stem] = path
        else:
            missing.append(source)
    if missing:
        sys.exit(f"no object in {os.path.relpath(folder, ROOT)} for {len(missing)} files ({', '.join(missing[:5])}"
                 f"{', ...' if len(missing) > 5 else ''}): was it compiled? (tools/gen-ide.py lists every file of src/)")
    return found


def response_layout():
    """What link/gta_sa.rsp gives LINK, for a link by another linker in its order (modernlink.py's, #4869): the
    objects as (kind, ...) in the response file's order, each of RenderWare's archives' members where the archive
    first comes, in config/archives.csv's order: ("src", stem) for cl's object of a file of src/, ("asm", stem) for a
    .asm file of src/, ("file", path) for one of build/obj/ (asm/'s), ("res", path) for the resources, ("member",
    library, member) for a library's member compiled from thirdparty/ (libjpeg's on the command line, libpng's and
    zlib's in RenderWare's archives); and the libraries of deps/ as paths, in its order (an archive given whole into one
    of RenderWare's, d3dx9.lib, where that one comes), DELAYIMP's too."""
    archive_rows = archives_.read()
    objects, libs, seen = [], [], set()

    def local(line):
        return os.path.normpath(os.path.join(OUT, *line.strip('"').split("\\")))

    for line in read_response(RESPONSE):
        if line.startswith("/"):
            continue
        path = line.strip('"')
        parts = path.split("\\")
        if parts[0] == "archives":
            archive = parts[-1][:-4]
            if archive in seen:
                continue
            seen.add(archive)
            for member, source in archive_rows[archive]:
                if not member:
                    libs.append(archives_.whole_path(source))
                elif source.startswith("src/"):
                    objects.append(("asm" if source.endswith(".asm") else "src", archives_.stem(source)))
                else:
                    objects.append(("member", source, member))
        elif is_library(path):
            libs.append(local(path))
        elif parts[:2] == ["..", "src"]:
            objects.append(("src", parts[2][:-4]))
        elif parts[:2] == ["..", "rsrc"]:
            objects.append(("res", local(path)))
        elif parts[0] == "weak":
            continue
        elif len(parts) == 2 and parts[0] in libraries.libraries():
            objects.append(("member", parts[0], parts[1]))
        else:
            objects.append(("file", local(path)))
    return objects, list(dict.fromkeys(libs))


def reference_names(path=None):
    """({name: address}, {address: [names]}) of the matching link, from LINK's map (linkmap.py), for aliases_for: each
    name an object defines there, and the names build.py's linker script set (config/labels/'s labels, at their slot's
    address and offset; config/aliases/'s names, at their label's address)."""
    import linkmap

    path = path or linkmap.MATCHING
    symbols = linkmap.addresses(path)
    by_address = linkmap.by_address(path)

    def define(name, address):
        if name not in symbols:
            symbols[name] = address
            by_address[address].append(name)

    for row in build.read_rows(build.LABELS):
        m = re.match(r"^__placed_[fdx]([0-9a-f]+)$", row["base"])
        if m:
            define(row["label"], int(m[1], 16) + int(row["offset"]))
    for row in build.read_rows(build.ALIASES):
        if row["label"] in symbols:
            define(row["name"], symbols[row["label"]])
    return symbols, by_address


def link_nonmatching(compiled_folder=None):
    """--nonmatching: the non-matching build linked by LINK from the checked-in response file, as the matching link is
    (link_response), with cl's objects of the non-matching build (nonmatching_objects: NONMATCHING defined in every file
    with something not matching, or compiled_folder's) in place of the matching build's, on the command line and in
    RenderWare's archives alike, and the files of src/ nothing is placed from (new_sources, a mod's) after every
    object. It writes build/link7/gta_sa_nonmatching.exe, its map and PDB (named_flags). The objects' order is the
    response file's, the matching build's, so nothing of the matching build's layout is read (#4869)."""
    new = new_sources()
    compiled = nonmatching_objects(compiled_folder, new)
    extra = []
    for source in new:
        print(f"{source}: not in the matching build, linked after every object of its")
        extra.append(f'"{vc7.winpath(compiled[archives_.stem(source)])}"')

    def after_objects(lines):
        at = next((i for i, line in enumerate(lines) if is_library(line)), len(lines))
        return lines[:at] + extra + lines[at:]

    return link_response(name="nonmatching", edit=after_objects, compiled=compiled)


def check_matching(folders=(build.SRC_OBJ,), normal=True, patcher=None):
    """--matching: postlink.py's passes over LINK's link of the real objects, as build.py's main runs them: the compact
    exe, held to its sha256, and unless normal is False the normal exe, LINK's link as it is (#4822). Whether the
    compact exe passes. folders: where the SecuROM pass finds the objects LINK linked, to size their code (build.py's,
    or an IDE's with --compiled). patcher: the IDE's build of tools/postlink/postlink.c (VS.NET 2002's postlink
    project), else postlink.py builds its own."""
    import postlink
    import securom

    rewritten = securom.linked(securom.read_table())
    compact = build.read_original()
    matches = True
    try:
        # folders: where link_layout finds the objects of the functions the SecuROM pass rewrites, as build.py does
        failed = postlink.run(OUTPUT, OUTPUT[:-4] + ".map", MATCHING_ORIGINAL, rewritten, compact, folders=list(folders),
                              patcher=patcher)
    except SystemExit as e:
        print(f"postlink.py refused LINK's link for {os.path.relpath(MATCHING_ORIGINAL, ROOT)}: {e.code}")
        return False
    for address, why in sorted(failed.items()):
        print(f"the SecuROM pass can't rewrite {address:x} in {os.path.relpath(MATCHING_ORIGINAL, ROOT)}: {why}")
    if build.compare(MATCHING_ORIGINAL, build.TARGET, build.read_original) and not failed:
        print(f"{os.path.relpath(MATCHING_ORIGINAL, ROOT)} matches {os.path.relpath(build.TARGET, ROOT)}")
    else:
        matches = False
    if not normal:
        return matches
    shutil.copyfile(OUTPUT, MATCHING_NORMAL)
    print(f"{os.path.relpath(MATCHING_NORMAL, ROOT)} is LINK's own link, with none of postlink.py's passes")
    return matches

def main():
    if not any(flag in sys.argv for flag in ("--matching", "--nonmatching", "--check-response", "--write-response")):
        sys.exit("link7.py takes --matching, --nonmatching, --check-response or --write-response: the measurement "
                 "(--emulate-order, --emulate-copies, --order-file, --objects, --compare) read build.py's layout "
                 "map, which went with its linker script in #4869\n" + __doc__.split("\n\n")[1])
    if "--check-response" in sys.argv or "--write-response" in sys.argv:
        # cl's objects say which of a file's functions are inline copies (config_contributions)
        if not os.path.isdir(build.SRC_OBJ):
            sys.exit("run tools/build.py first: which of a file's functions are its own is cl's objects' to say")
    elif not os.path.isdir(build.OBJ):
        # the checked-in response file names the objects of asm/ build.py assembles, which a build that didn't match
        # has too (#4713)
        sys.exit("run tools/build.py first: this links the objects of asm/ it assembles")
    elif "--matching" in sys.argv and "--only-link" not in sys.argv and os.path.exists(build.DOESNT_MATCH):
        sys.exit("run tools/build.py first: this links its objects, and it has to match")
    if "--check" in sys.argv:
        sys.exit("--check went with GNU ld's link (#4478): --check-response is the check of link/'s files")
    if "--check-response" in sys.argv or "--write-response" in sys.argv:
        if not check_response(write="--write-response" in sys.argv):
            sys.exit(1)
        return
    # --fixes: GTA_FIXES in the non-matching build's compiles (build.py's FIXES)
    build.fixes_requested(sys.argv)
    compiled = None
    if "--compiled" in sys.argv:
        at = sys.argv.index("--compiled") + 1
        if at == len(sys.argv):
            sys.exit("--compiled takes a folder")
        if "--nonmatching" not in sys.argv and "--matching" not in sys.argv:
            sys.exit("--compiled goes with --nonmatching or --matching")
        # as an IDE gives it, with backslashes, from the root
        folder = sys.argv[at].replace("\\", "/")
        compiled = folder if os.path.isabs(folder) else os.path.join(ROOT, *folder.split("/"))
    if "--nonmatching" in sys.argv:
        link_nonmatching(compiled)
        # its symbols file, from its own map (#4750)
        import linksymbols

        if not linksymbols.run(NONMATCHING_OUTPUT):
            sys.exit(1)
        return
    if "--matching" in sys.argv:
        only_link, only_passes = "--only-link" in sys.argv, "--only-passes" in sys.argv
        if (only_link or only_passes) and not compiled or only_link and only_passes:
            sys.exit("--only-link and --only-passes are --matching --compiled's two steps, one at a time")
        if not only_passes:
            link_response(compiled)
        if only_link:
            return
        if not os.path.exists(OUTPUT):
            sys.exit(f"{os.path.relpath(OUTPUT, ROOT)} is missing: link it first (--only-link)")
        # an IDE's objects are in a folder per project below DIR
        folders = [build.SRC_OBJ] if not compiled else sorted(
            {here for here, _, names in os.walk(compiled) if any(name.lower().endswith(".obj") for name in names)})
        # VS.NET 2002's postlink project builds the patcher into the compiled folder (gen-ide.py's vs2002)
        patcher = os.path.join(compiled, "postlink.exe") if compiled else None
        if not check_matching(folders, normal="--compact" not in sys.argv,
                              patcher=patcher if patcher and os.path.exists(patcher) else None):
            print("doesn't match")
            sys.exit(1)
        # their symbols files: the matching build's, from LINK's map of it and what config/ places (#4750, #4869)
        import linksymbols

        exes = [MATCHING_ORIGINAL] + ([] if "--compact" in sys.argv else [MATCHING_NORMAL])
        if not all([linksymbols.run(exe, linksymbols.MATCHING_MAP) for exe in exes]):
            sys.exit("the exes match, but their symbols files weren't written")
        print("matches")
        return
    sys.exit(__doc__)

if __name__ == "__main__":
    main()
