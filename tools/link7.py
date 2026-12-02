#!/usr/bin/env python3
"""Links the matching build's objects with VS.NET 2002's LINK.EXE 7.0 instead of GNU ld, and says how far that is from
the original (ROADMAP.md, Phase 2; docs/decompiling.md#linking-with-link-70).

usage: link7.py [--objects] [--emulate-order [--emulate-copies]] [--order-file] [--compare]
       link7.py --matching [--compact] [--objects] [--compiled DIR [--only-link | --only-passes]]
       link7.py --nonmatching [--fixes] [--objects] [--check] [--compiled DIR]
       link7.py --check-response | --write-response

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
- **Libraries as archives**, which LINK pulls members out of as it resolves names, on the command line after the
  objects: RenderWare's (archives.py builds them from the objects of src/RenderWare and libsource.py's libpng and
  zlib, by config/archives.csv: rpworld.lib has D3DX in it and rwcore.lib d3d9.lib's imports, as the RW 3.6 SDK's
  do), then the rest in LIBRARY_ORDER's order: DirectInput, QuickTime and the GUID libraries from deps/, the import
  libraries (the Platform SDK's, DirectX 9's, the Ogg Vorbis SDK's and Creative's eax.lib), rwcore.lib a second time, DELAYIMP,
  and the C runtime last (by the objects' /DEFAULTLIB; LIBCMT as crt_library's copy of deps', with mbtoupr.obj's
  .text 4-aligned, standing in for the original's build of it, CRT_ALIGNED). --objects gives RenderWare's objects and libpng's and zlib's
  on the command line at their place instead, and d3dx9.lib as an archive of its own, as link7.py did before #3752.
- **No import thunks, import tables or IAT from asm/**: LINK writes them from the import libraries and /DELAYLOAD.
- **The names only config/aliases/ joins**: where an object asks for a name nothing defines (a C function declared
  as C++, a global declared under another name), the reference link's map gives the address the script sent it to,
  and a name defined there by the inputs, and a COFF object of weak externals (each the name, defaulting to that one:
  what ML's ALIAS writes) joins them. LINK 7.0 has no /ALTERNATENAME. Each weak external goes in an object of its
  own right after the first object that asks for its name (placed_aliases), as the original's asked for the real
  name there, and LINK pulls an import's member (so its IAT slot and thunk) in the order it met the names; HASP4's
  77 objects of asm/ count as the one object they were (#3736). A name sent into the middle of another
  object's data has no defined name at its address: it gets an absolute symbol at its address, which only a link at
  the original's addresses can use, so each of those is a source fix still to make.

The flags are the original's as far as its image says: /FIXED (no .reloc), /OPT:NOREF (it keeps functions nothing
calls), /FILEALIGN:0x200, /BASE:0x400000, /SUBSYSTEM:WINDOWS,4.0, /STACK and /HEAP of 0x200000,0x1000, and
/DELAYLOAD of d3d9, DINPUT8, DSOUND and DDRAW.

--emulate-order gives every cl object its sections in the original's order first (the order build.py places them in,
and for a COMDAT the first object has, where the original has another object's copy), which stands in for sources
that define their functions and data so that cl emits them as the original's did. Nothing's bytes change, only the
section table's order, so what's left different is what LINK itself does differently and what the sources still emit
that the original's didn't (inline copies in another object).

--emulate-copies (with --emulate-order) also leaves out of cl's objects the copies of inlines the original has
nowhere (unplaced_copies: a code COMDAT the reference link placed nowhere, none of whose names the original has),
marking them IMAGE_SCN_LNK_REMOVE: it stands for sources that don't write them out (#3901, #3751), so what's left
different is everything else (#3736).

--matching is the link itself, as build.py would call it in ld's place: the real objects (no --emulate-*, which stand
in for sources still to fix), given to LINK by the checked-in response file link/gta_sa.rsp (link_response, #4816),
not by an order worked out from config/: the flags, the objects in the original's order, the libraries in
LIBRARY_ORDER's (rwcore.lib twice), each path from build/link7/, where LINK runs, and the weak externals still needed
as ML's objects of link/weak/*.asm (ALIAS), each right after the first object that asks for its names. What it names
is made first, with no ld script or map (response_objects): RenderWare's 13 archives by LIB.EXE, each from its
checked-in response file, link/lib/<archive>.rsp (#4817: the members in config/archives.csv's order, last first, as
LIB writes them reversed, d3dx9.lib and d3d9.lib given whole, rwcore.lib a second time by rwcore-again.rsp); what
tools still make: libjpeg's, libpng's and zlib's objects (libsource.py) and the LIBCMT copy (#4818). Then postlink.py's passes as build.py runs them on ld's link, for both exes:
build/link7/gta_sa_original.exe, the compact exe (the SecuROM pass over every dual and equivalent function), held to
config/gta_sa.sha256, and build/link7/gta_sa_normal.exe, the normal exe (no SecuROM pass), held to
config/gta_sa_normal.sha256 and to the compact one outside the pass's slots (postlink.check_normal). With --compact, only the first. build.py makes both of one link, so
LINK's one link serves both too. It prints `matches` and exits 0 only if both pass; otherwise it says where each
differs (build.py's compare, check_normal) or which pass refused the link, and exits 1. Until the function order
(#3750) and the rest of #3736 are in the sources, it doesn't match.

--matching --compiled DIR is VS.NET 2002's matching link (ide/vs2002/, #3739): its game and renderware projects have
compiled src/ into DIR without NONMATCHING, as build.py's matching build compiles it, and this links those objects in
the place of build.py's (found as for --nonmatching --compiled, below), with everything else as --matching. With
--only-link it stops after the link (the IDE's link step), and with --only-passes it runs only postlink.py's passes
and the comparison on the link that's there (its post-build step), the SecuROM pass sizing cl's code from DIR's
objects.

build.py --link7 (off by default) links with this in ld's place, from link/gta_sa.rsp as --matching does; it writes
its script as ever but runs no ld, only for the layout's map below.

--check-response derives the response file, link/weak/ and link/lib/ (from config/archives.csv) as link() did before #4816, from the reference link's map
(object_order) and config/aliases (aliases_for, placed_aliases), into build/link7/derived/, and fails if the
checked-in ones differ: a gate-only check while ld's link exists (`--nonmatching --check` runs it too). After a
change that moves an object or a weak external on purpose, --write-response writes them. script_reference gives what
the map gives from the script alone, the same command line, weak externals and image but for its time stamps
(#3736). build.py then runs postlink.py's passes on LINK's exe and checks both exes, as --matching does. In place of
ld's map, it writes the script's layout as ld's map has it (write_layout) to build/obj/gta_sa.map, which this reads
as ever, as do try-func.py and the other tools; build.py --nonmatching --link7 is this --nonmatching's link.

--order-file writes build/link7/order.txt, an /ORDER file of every function's COMDAT in the original's order, and
links with it: LINK puts what it names first, in that order, and everything else after, and it won't take a static
function (LNK4037), so it can't give the original's order (the measurement is in the docs).

--nonmatching links the non-matching build with LINK (#3749): the objects build.py --nonmatching compiles (NONMATCHING
defined in every file with something not matching), in the same plain object order, nothing placed or reordered, no
absolute symbols (it fails if a name needs one), and no SecuROM pass, header or IAT patch. It writes
build/link7/gta_sa_nonmatching.exe and its map, and the exe's symbols file from that map,
build/link7/gta_sa_nonmatching.symbols.txt (linksymbols.py, #4750). --check then compares it with build.py --nonmatching's
build/gta_sa_nonmatching.exe, which links the same objects with ld (check_nonmatching): every input section of code
and data has to have the same bytes in LINK's image but for pointers that moved with what they point to. It counts
apart the pointers ld's link sends to asm/'s copy of a file's data and the library members LINK pulls itself, and
fails on anything else in the game's, RenderWare's or asm/'s objects, on pointers that disagree on where a section
went and on pointers of ld's to where it put nothing; what it can't explain goes to build/link7/unexplained.txt. It's
one of the checks before a pull request (#3757). A C or C++ file of src/ nothing is placed from, which the matching
build hasn't got (a file someone added: a mod's), is compiled with NONMATCHING and linked after every object of the
reference link's (new_sources); it's NormalX32's link (ide/README.md), so changes need nothing in config/.

--compiled DIR (with --nonmatching) links objects something else compiled instead of compiling them: VS.NET 2002's
solution (ide/vs2002/, #3739) compiles the game with its own cl 13 and RenderWare with VC6 into DIR, and this is its
link. Each file's object is looked for in DIR and its folders by build.py's stem (src_RenderWare_..._stdkey.obj) or by
the file's own name (Camera.obj, cl's default in a project, as no two game files share one); a file with none is an
error. Everything else (the order, asm/'s and src/'s asm, the resources, the archives, the aliases) is as above. DIR
is from the repository's root, or an absolute path.

--compare prints, against build/gta_sa_original.exe and the reference link's map: each section's share of equal
bytes, how many objects' symbols are where the original has them relative to each other (by output section, and for
the data by LINK's input section group, .rdata, .data and .bss, as LINK lays out each group object by object: an
object's .data and .bss are two runs, so counted together they never agree; data_layout, which writes what's out of
place and the symbols the original has among another object's to data-layout.txt), the order of the library
members' code in LINK's and the original's, all together and by library (RenderWare's objects as the members of its
archives they are, D3DX's, libpng's and zlib's by their library wherever they are; a member whose code has no public
name, as DirectInput's data-format tables, found by its bytes: unnamed_code), and what the sources would need
for LINK (source_order): the objects whose own functions cl emits in another order than the original's, and the
COMDATs LINK would take from another object than the original's; and, after postlink.py's passes but the header
on a copy (build/link7/gta_sa_passes.exe), how much of each of the original's sections LINK's image has at the
original's address, and the first input section that isn't (section_drift, #3736); every place where LINK's address
for a name, commons too, minus the original's changes (drift_points); and the whole file after every pass, the
header's too (build/link7/gta_sa_full.exe), against the compact exe: its length, headers, LINK's own data
directories where they aren't the game's, and each section's bytes that differ (whole_file); then, from LINK's map,
every function LINK lays out in another order than the original's within its object, inline copies and own functions
alike, which source_order's counts don't see (copy_order), and how many of the code's differing bytes are in those
functions or in pointers to them that moved with them, and how many are left, which nothing out of order explains
(residue, #4476). It all goes to
build/link7/:
link.rsp (the command line), objects.txt (the order), archives/ (RenderWare's), members.txt (what each of their
members is), aliases.obj and aliases/ (the weak externals), gta_sa.exe and its map, and data-layout.txt.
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
# build.py's script, as script_reference reads it
SCRIPT_BLOCK = re.compile(r"^  (\S+) 0x([0-9a-f]+) : \{$")
SCRIPT_PLACED = re.compile(r"^\s+(__placed_[fxd][0-9a-f]+) = \.;$")
SCRIPT_INPUT = re.compile(r'^\s+"([^"]+)"\(([^)]+)\)$')
SCRIPT_MOVE = re.compile(r"^\s+(?:FILL\([^)]*\); )?\. = (__placed_[fxd][0-9a-f]+) \+ (\d+);")
SCRIPT_AT_PLACED = re.compile(r'^"([^"]+)" = (__placed_[fxd][0-9a-f]+) \+ (\d+);$')
SCRIPT_AT_NAME = re.compile(r'^"([^"]+)" = "([^"]+)"(?: \+ (\d+))?;$')
# write_layout's: a room's start, its end with the FILL around it, a common's room, a name the script sets, and its value
SCRIPT_ROOM_START = re.compile(r"^\s+(__placed_\S+) = \.;$")
SCRIPT_FILL = re.compile(r"^\s+FILL\(([^)]*)\); \. = (__placed_\S+) \+ (\d+); FILL\(([^)]*)\);$")
SCRIPT_ROOM = re.compile(r"^\s+\. = (__placed_\S+) \+ (\d+);$")
SCRIPT_ASSIGNMENT = re.compile(r'^"?([^"=\s]+)"? = (.+);$')
SCRIPT_VALUE = re.compile(r'^"?([^"+\s]+)"?(?: \+ (\d+))?$')
FILE_ALIGNMENT = 0x200
ASM_OBJECT = re.compile(r"^build/obj/([0-9a-f]{8})[_.]")
CODE = (".text", "_rwcseg")
# what check_nonmatching compares: the code and data of every input, but for the import tables and the resources
CHECKED = (".text", "_rwcseg", ".rdata", ".data", "_TEXT_HA", "_rwdseg")
# where the game's funclets (.text$x) start, after LIBCMT's last member (mbtoupr.obj's _mbctoupper at 8370d0): an
# inline copy's first owner is looked for in .text proper only, and --compare counts the library members' code there
FUNCLETS = 0x837170
ASM_SOURCES = sorted(os.path.relpath(p, ROOT).replace(os.sep, "/") for p in glob.glob(os.path.join(ROOT, "src", "**", "*.asm"), recursive=True))
FLAGS = [
    "/NOLOGO", "/OUT:gta_sa.exe", "/MAP:gta_sa.map", "/FIXED", "/OPT:NOREF", "/INCREMENTAL:NO", "/FILEALIGN:0x200",
    "/BASE:0x400000", "/SUBSYSTEM:WINDOWS,4.0", "/STACK:0x200000,0x1000", "/HEAP:0x200000,0x1000",
    "/DELAYLOAD:d3d9.dll", "/DELAYLOAD:DINPUT8.dll", "/DELAYLOAD:DSOUND.dll", "/DELAYLOAD:DDRAW.dll",
]
# /DEBUG, as the original was linked (#3736): LINK writes the debug directory first in the .rdata group (858380, 0x1c
# bytes) and the CodeView record in .rdata$debug, between the .rdata group and .rdata$r (88df44): RSDS, the GUID, the
# age and the PDB's path, 0x69 bytes in the original (its cracked exe's moved debug directory says so), so a path of
# 80 characters, 0x6c with its padding. postlink.py zeroes both, as the original's are. The PDB is written next to the
# exe, and the record names it by its path from the repository, which LINK 7.0's /PDBALTPATH gives as it is, the same
# on every machine (/PDB's own would be the full path); the name is padded to make that path 80 characters
PDB_PATH_LENGTH = 80


def pdb_flags(stem):
    name = stem.ljust(PDB_PATH_LENGTH - len("build\\link7\\.pdb"), "_") + ".pdb"
    path = "build\\link7\\" + name
    assert len(path) == PDB_PATH_LENGTH, path
    return ["/DEBUG", f"/PDB:{name}", f"/PDBALTPATH:{path}"]


FLAGS += pdb_flags("gta_sa")
# what LINK's /DEBUG loads besides MSPDB70.DLL, from VS.NET 2002's COMMON7/IDE (tools/extract-deps.sh)
MSOBJ = os.path.join(vc7.VC7, "BIN", "MSOBJ10.DLL")
# the libraries after RenderWare's archives, in the order the original's linker searched them, as its import thunks
# and library members are in its image (docs/decompiling.md#linking-with-link-70): the project's own (WinMM's
# timeEndPeriod after rpmatfx's code, then DINPUT8's thunk and members, DSOUND's, DDRAW's, vorbisfile's and WS2_32's
# thunks, QuickTime's members, EAX's thunk; strmiids' GUIDs, which are data, come after dinput8's), Visual Studio's
# inherited ones (KERNEL32's, USER32's, GDI32's, ADVAPI32's and ole32's thunks, Uuid's GUIDs after strmiids'), then
# rwcore.lib again, and DELAYIMP, which the IDE adds for /DELAYLOAD. rwcore.lib is there twice as d3d9dxttex.obj, which
# only rpmatfx's effectPipesD3D9.obj asks for, comes after all of those and before DELAYIMP's and LIBCMT's members:
# LINK searches the libraries in turn, each once, the default libraries (LIBCMT, LIBCPMT) after the command line's,
# and only then starts again from the first. dxguid's GUIDs don't say where it was: it's put with the project's.
# d3dx9.lib is only given with --objects (it's in rpworld.lib otherwise), where rpworld.lib would be
LIBRARY_ORDER = ["d3dx9.lib", "WinMM.Lib", "dinput8.lib", "dsound.lib", "ddraw.lib", "vorbisfile.lib", "WS2_32.Lib",
                 "qtmlClient.lib", "eax.lib", "dxguid.lib", "strmiids.lib", "Kernel32.Lib", "User32.Lib", "Gdi32.Lib",
                 "AdvAPI32.Lib", "Ole32.Lib", "Uuid.Lib", "rwcore.lib", "DELAYIMP.LIB"]
# LIBCMT's member whose .text the original's library aligns otherwise (#3736): the original has 2 `cc` at 8370ce,
# between strupr.obj's code and mbtoupr.obj's (`__mbctoupper` at 8370d0, which chdir.obj calls), which one search of
# LIBCMT loads one after the other. deps/vc7's LIBCMT.LIB (VS.NET 2002 RTM, and SP1's is the same) has mbtoupr.obj's
# .text 1-aligned, so LINK puts it at 8370ce, and everything after it in .text (the KERNEL32 thunks, the funclets, the
# initialisers) and every pointer to that is 2 or 0x10 early. Nothing in deps/ has a mbtoupr.obj aligned otherwise,
# so crt_library stands in for the original's build of LIBCMT: a copy of deps' library under build/link7/crt/ with
# that member's .text alignment field (IMAGE_SCN_ALIGN_*) raised and nothing else changed, which LINK finds through
# /LIBPATH ahead of LIB's (the objects' /DEFAULTLIB:LIBCMT.LIB still names it, so the libraries' order and LIBCMT's
# search are deps' library's). 8370d0 is 16-aligned, so 2, 4, 8 and 16 all give the original's image: 4 it is, the
# alignment of the RTM's own 4-aligned members. If the original's LIBCMT ever turns up, it replaces the copy
CRT = os.path.join(OUT, "crt")
CRT_SOURCE = os.path.join(vc7.VC7, "LIB", "LIBCMT.LIB")
CRT_ALIGNED = {"build\\intel\\mt_obj\\mbtoupr.obj": 4}
# the non-matching link's: its own output, so the matching layout's measurement stays
NONMATCHING_OUTPUT = os.path.join(OUT, "gta_sa_nonmatching.exe")
NONMATCHING_FLAGS = {"/OUT:gta_sa.exe": "/OUT:gta_sa_nonmatching.exe", "/MAP:gta_sa.map": "/MAP:gta_sa_nonmatching.map",
                     **dict(zip(pdb_flags("gta_sa"), pdb_flags("gta_sa_nonmatching")))}
# every byte check_nonmatching can't explain
UNEXPLAINED = os.path.join(OUT, "unexplained.txt")
# what --compare finds of the data's layout, object by object (data_layout)
DATA_LAYOUT = os.path.join(OUT, "data-layout.txt")
# which object LINK was given for each of the reference link's inputs (check_nonmatching)
INPUTS = os.path.join(OUT, "inputs.txt")
# RenderWare's archives (archives.py), and which input each member of theirs is (link_symbols)
ARCHIVES = os.path.join(OUT, "archives")
MEMBERS = os.path.join(OUT, "members.txt")
# what --compare calls RenderWare's members
RENDERWARE = "RENDERWARE"
# the objects LINK writes itself: what imports.py (the import tables, the dump's IAT among them, left out with the
# library's members below) and thunks.py write; and what's left in asm/ of the original's linker's own bytes (#3736),
# which ld needs and LINK writes as the original's did: 8a5a4c's 0x34 zeros (between the last .CRT$X* entry and the
# .data group, which LINK starts at 8a5a80 itself, as the original has it, though streaming.cpp's .data there is
# 4-aligned), and 884c39's 7 bytes (the padding after DELAYIMP's "d3d9.dll" at 884c30, its 0x96 the linker's buffer as
# in the delay-load names: LINK writes the name and its padding there itself, and asm/'s copy only put 7 bytes ahead
# of RenderWare's .rdata); and the zeros of the original's /DEBUG records, which LINK writes with /DEBUG
# (PDB_PATH_LENGTH): 858380's debug directory and 88df44's CodeView record
SKIPPED = ("build/obj/import-thunks.obj", "build/obj/008a5a4c.obj", "build/obj/00884c39_aC_1.obj",
           "build/obj/00858380.obj", "build/obj/0088df44.obj")
WEAK_EXTERNAL, SEARCH_ALIAS, ABSOLUTE = 105, 3, -1
# HASP4's functions, asm/'s objects of 401000-403d60 (placed_aliases)
HASP4 = re.compile(r"build/obj/0040[1-3][0-9a-f]{3}_")
# what section_drift reads as a pointer: an address from the image's first section to past its last
IMAGE_BASE, IMAGE_END = 0x400000, 0xcb1000
LNK_REMOVE = 0x800
CODE_FLAG = 0x20  # IMAGE_SCN_CNT_CODE
# LINK's link after every one of postlink.py's passes, the header's and the file's end too, for whole_file
WHOLE = os.path.join(OUT, "gta_sa_full.exe")
# a C common in LINK's map (drift_points)
COMMON = re.compile(r"^ \S+\s+(\S+)\s+([0-9a-f]{8})\s+<common>")
DIRECTORIES = ("export", "import", "resource", "exception", "security", "base relocation", "debug", "architecture",
               "global pointer", "TLS", "load configuration", "bound import", "IAT", "delay-load import", "CLR",
               "reserved")
SECTION_RELOCATION = 0xa  # IMAGE_REL_I386_SECTION, the only 2-byte one
# LINK's link after postlink.py's passes but the header (and truncate), for section_drift
PASSED = os.path.join(OUT, "gta_sa_passes.exe")
# --matching's two exes, the compact one held to config/gta_sa.sha256 and the normal one to config/gta_sa_normal.sha256
# and to the compact one outside the SecuROM pass's slots, as build.py's are
MATCHING_ORIGINAL = os.path.join(OUT, "gta_sa_original.exe")
MATCHING_NORMAL = os.path.join(OUT, "gta_sa_normal.exe")
# the matching link's command line, checked in (link_response, #4816): LINK's flags and inputs, each from
# build/link7/; and the sources of the weak externals it names (weak\<stem>.obj: ML's object of link/weak/<stem>.asm,
# given right after <stem>.obj, the first object that asks for those names), which derive_response checks against
# what config/ gives while ld's link is there
RESPONSE = os.path.join(ROOT, "link", "gta_sa.rsp")
WEAK_SOURCES = os.path.join(ROOT, "link", "weak")
# RenderWare's archives' LIB response files (response_objects, #4817), each run from build/link7/
LIB_RESPONSES = os.path.join(ROOT, "link", "lib")
DERIVED = os.path.join(OUT, "derived")
WEAK_HEADER = """; Weak externals for the matching link by LINK 7.0 (link/gta_sa.rsp gives this right after {after}): each
; ALIAS joins a name an object asks for to the one its definition has, as nothing defines the first. Written by
; tools/link7.py --write-response from config/aliases; each goes when the sources ask for the defined name (#4819, #4820)
"""


def reference_map(path=MAP):
    """The reference link's map (or another ld map): its input sections as (output section, address, size, object),
    and its symbols' and the script's names by address."""
    found, names, by_address = [], {}, collections.defaultdict(list)
    out = None
    with open(path, errors="replace") as f:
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
    # ld's list of discarded input sections (.debug$S, .drectve ...) comes before the memory map, with no output
    # section: those aren't contributions, and an object with only data would be ordered by them (at 0)
    return [c for c in found if c[2] and c[0] is not None], names, by_address


def script_reference(path=build.SCRIPT):
    """What reference_map gives, from build.py's script and the objects it names instead of ld's map of the link, so
    that no ld link is needed: each input section where the script puts it (after a `__placed_` name, at the address
    `.` has there; an object of asm/ at its file's address; each aligned as its object says, as ld does), the names
    its objects define there, and the names the script sets. A name is as ld's map gives it, without its first
    underscore. ld's own names (`__image_base__` ...) and the absolute symbols of library members nothing places
    aren't in it, and where an object of asm/ or a library member has a COMDAT another object's copy of wins, both
    are, the first first; neither is a name LINK asks for (fin, #3736)."""
    objects = {}
    found, names, by_address = [], {}, collections.defaultdict(list)
    out, here, placed, later = None, 0, {}, []
    # by the names the script uses, which are the objects' own: ld's map gives an object's names without their first
    # underscore, and the script's as the script has them
    script_names = {}

    def define(name, address, shown=None):
        script_names.setdefault(name, address)
        shown = shown or name
        names.setdefault(shown, address)
        by_address[address].append(shown)

    with open(path) as f:
        for line in f:
            line = line.rstrip("\n")
            m = SCRIPT_BLOCK.match(line)
            if m:
                out, here = m[1], int(m[2], 16)
                continue
            m = SCRIPT_PLACED.match(line)
            if m:
                # a funclet's name is its function's address, not its own
                placed[m[1]] = here
                continue
            m = SCRIPT_MOVE.match(line)
            if m:
                here = placed[m[1]] + int(m[2])
                continue
            m = SCRIPT_INPUT.match(line)
            if m:
                path_, name = m[1], m[2]
                asm = ASM_OBJECT.match(path_)
                if asm and not PLACED.match(name):
                    here = int(asm[1], 16)
                if path_ not in objects:
                    objects[path_] = coff.Object(os.path.join(ROOT, path_))
                obj = objects[path_]
                index = {i for i, s in enumerate(obj.sections) if s["name"] == name}
                if index:
                    bits = (obj.sections[min(index)]["flags"] >> 20) & 0xf
                    align = 1 << (bits - 1) if bits else 16
                    here = (here + align - 1) // align * align
                size = sum(len(obj.sections[i]["data"]) for i in index)
                found.append((out, here, size, path_))
                for s in obj.symbols.values():
                    if s["storage"] != coff.EXTERNAL:
                        continue
                    shown = s["name"][1:] if s["name"].startswith("_") else s["name"]
                    if s["section"] == -1:
                        define(s["name"], s["value"], shown)
                    elif s["section"] - 1 in index:
                        define(s["name"], here + s["value"], shown)
                here += size
                continue
            m = SCRIPT_AT_PLACED.match(line)
            if m:
                define(m[1], placed[m[2]] + int(m[3]))
                continue
            m = SCRIPT_AT_NAME.match(line)
            if m:
                later.append((m[1], m[2], int(m[3] or 0)))
    # a name set to another name, which may be set later in the script
    while later:
        left = [row for row in later if row[1] not in script_names]
        for name, other, offset in later:
            if other in script_names:
                define(name, script_names[other] + offset)
        if len(left) == len(later):
            break
        later = left
    return [c for c in found if c[2] and c[0] is not None], names, by_address


def fill_text(expression):
    """What ld's map shows of a script's FILL(): a hex number's bytes as written (0x0 is 00), a decimal one's 4."""
    if expression.startswith("0x"):
        digits = expression[2:]
        return digits.rjust(len(digits) + len(digits) % 2, "0")
    return f"{int(expression):08x}"


def write_layout(script=build.SCRIPT, output=MAP):
    """The layout of build.py's script as ld's map of its link has it, from the script and the objects it names (and
    its response file's for the LOAD lines), with no link: build.py --link7 writes it where ld's map would be
    (build/obj/gta_sa.map), so that every tool that reads that map works after either link (sw, #3736). Each input
    section is where script_reference puts it, with the names its object defines there but those the script sets,
    which ld lists with the script's assignments, each where it comes; ld's alignment and FILL padding as *fill*
    rows, and each output section's size as ld gives it, a multiple of the file alignment but for .bss's. On the same
    build, every map reader of tools/ gets from it what it gets from ld's map, but for ld's own names (__image_base__
    and the like, but ___ImageBase, which LINK defines too) and the empty COMMON rows ld adds for the objects with
    commons. Returns how many of the script's
    assignments it couldn't work out, which it leaves out."""
    objects = {}
    rows = []
    out, start, here, placed, fill = None, 0, 0, {}, ""
    names, later, discarded, header = {}, [], [], None
    # a name the script sets is the script's, not its object's
    with open(script) as f:
        assigned = {m[1] for m in map(SCRIPT_ASSIGNMENT.match, f) if m}

    def close():
        size = here - start if out == ".bss" else (here - start + FILE_ALIGNMENT - 1) // FILE_ALIGNMENT * FILE_ALIGNMENT
        rows[header] = rows[header].format(size=size)

    def gap(to):
        nonlocal here
        if to > here:
            rows.append(f" *fill*         0x{here:08x} {to - here:#10x} {fill}" if fill else
                        f" *fill*         0x{here:08x} {to - here:#10x} ")
        here = to

    def assignment(name, value, text):
        rows.append(f"                0x{value:08x}                        {name} = {text}")

    with open(script) as f:
        for line in f:
            line = line.rstrip("\n")
            m = SCRIPT_BLOCK.match(line)
            if m:
                if out is not None:
                    close()
                out, start = m[1], int(m[2], 16)
                here, fill, header = start, "", len(rows) + 1
                rows += ["", f"{out:<15} 0x{start:08x} {{size:#10x}}"]
                continue
            m = SCRIPT_ROOM_START.match(line)
            if m:
                placed[m[1]] = names[m[1]] = here
                assignment(m[1], here, ".")
                continue
            m = SCRIPT_FILL.match(line)
            if m:
                fill = fill_text(m[1])
                rows.append(f" FILL mask 0x{fill}")
                assignment(".", placed[m[2]] + int(m[3]), f"({m[2]} + {int(m[3]):#x})")
                gap(placed[m[2]] + int(m[3]))
                fill = fill_text(m[4])
                rows.append(f" FILL mask 0x{fill}")
                continue
            m = SCRIPT_ROOM.match(line)
            if m:
                assignment(".", placed[m[1]] + int(m[2]), f"({m[1]} + {int(m[2]):#x})")
                gap(placed[m[1]] + int(m[2]))
                continue
            m = SCRIPT_INPUT.match(line)
            if m:
                path, name = m[1], m[2]
                rows.append(f" {path}({name})")
                asm = ASM_OBJECT.match(path)
                if asm and not PLACED.match(name):
                    here = int(asm[1], 16)
                if path not in objects:
                    objects[path] = coff.Object(os.path.join(ROOT, path))
                obj = objects[path]
                for index, section in enumerate(obj.sections):
                    if section["name"] != name:
                        continue
                    bits = (section["flags"] >> 20) & 0xf
                    align = 1 << (bits - 1) if bits else 16
                    gap((here + align - 1) // align * align)
                    rows.append(f" {name:<14} 0x{here:08x} {len(section['data']):#10x} {path}")
                    found = []
                    for i, s in obj.symbols.items():
                        if s["storage"] == coff.EXTERNAL and s["section"] - 1 == index and s["name"] not in assigned:
                            # ld's map gives an object's name without its first underscore
                            found.append((here + s["value"], i, s["name"][1:] if s["name"].startswith("_") else s["name"]))
                            names.setdefault(s["name"], here + s["value"])
                    rows += [f"                0x{address:08x}                {shown}" for address, _, shown in sorted(found)]
                    here += len(section["data"])
                continue
            if line.startswith("  /DISCARD/"):
                close()
                out = None
                discarded = re.findall(r"\*\([^)]*\)", line)
                continue
            m = SCRIPT_ASSIGNMENT.match(line)
            if m:
                later.append((m[1], m[2]))
    rows += ["", "/DISCARD/"] + [f" {pattern}" for pattern in discarded]
    # the script's names, each assignment where it comes: one set to another may be set later in the script
    values = [None] * len(later)
    progress = True
    while progress:
        progress = False
        for i, (name, expression) in enumerate(later):
            m = SCRIPT_VALUE.match(expression)
            if values[i] is not None or not m or not (m[1].isdigit() or m[1] in names):
                continue
            if m[1].isdigit():
                values[i] = (int(m[1]), f"{int(m[1]):#x}")
            else:
                values[i] = (names[m[1]] + int(m[2] or 0), f"({m[1]} + {int(m[2]):#x})" if m[2] else m[1])
            names[name] = values[i][0]
            progress = True
    for (name, _), value in zip(later, values):
        if value is not None:
            assignment(name, *value)
    with open(script[:-3] + ".rsp") as f:
        rows += [""] + [f"LOAD {path.strip()}" for path in f if path.strip()]
    # of ld's own names, the one LINK defines too, as its map lists it (link_symbols, compare)
    image_base = f"                0x{IMAGE_BASE:08x}                        ___ImageBase = {IMAGE_BASE:#x}"
    with open(output, "w") as f:
        f.write("Linker script and memory map\n\n" + image_base + "\n" + "\n".join(rows) + "\n")
    return values.count(None)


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
        # .text's funclets and initialisers (from FUNCLETS) come after all of the objects' code, in their own group: an
        # object whose only code is there (an initialiser, as scriptdebug.cpp's) is ranked by its data
        if section in CODE and not (section == ".text" and address >= FUNCLETS):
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
    # each section group is laid out in the objects' order, so one with no code comes after every object whose
    # contributions are ahead of its own in any of them
    for items in by_section.values():
        last = 0
        for _, path in sorted(items):
            if path in first:
                last = first[path]
            else:
                rank[path] = max(rank.get(path, 0), last + 0.5)
    return sorted(rank, key=lambda path: (rank[path], path))


def permute(raw, ready, output, extra, drop=()):
    """The object with its section table in the order of the addresses the reference link put its sections at (those
    of ready, build.py's readied copy, whose sections are renamed .f/.x/.d<address>), and for a COMDAT of extra's at
    the address the original has the copy at. The rest keep their order, after those. Symbols and associative
    COMDATs are renumbered; no section's bytes change. The sections of drop are marked IMAGE_SCN_LNK_REMOVE, which
    LINK leaves out of the image."""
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
    for i in drop:
        flags = struct.unpack_from("<I", data, 20 + i * 40 + 36)[0]
        struct.pack_into("<I", data, 20 + i * 40 + 36, flags | LNK_REMOVE)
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


def unplaced_copies(raw, ready, addresses):
    """The code sections of cl's object (raw) that the reference link placed nowhere (build.py's readied copy, ready,
    has them as .unused) and whose every name the original has nowhere either: the copies of inlines the original's
    units never wrote out (#3901, #3751), which /OPT:NOREF keeps. With their associative sections, for --emulate-copies
    to mark IMAGE_SCN_LNK_REMOVE."""
    names = section_names(open(ready, "rb").read())
    obj = coff.Object(raw)
    drop = set()
    for index, section in enumerate(obj.sections):
        if names[index] != ".unused" or not section["flags"] & CODE_FLAG:
            continue
        named = [s["name"] for s in obj.symbols.values() if s["section"] == index + 1
                 and not s["name"].startswith((".", "$"))]
        if named and all(addresses.get(n, addresses.get(n[1:]) if n.startswith("_") else None) is None
                         for n in named):
            drop.add(index)
            print(f"--emulate-copies leaves out {named[0]} of {os.path.relpath(raw, ROOT)}")
    return drop | {i for i, section in enumerate(obj.sections) if section["parent"] in drop}


def copy_children(raw, extra, cache={}):
    """Where the original has the funclets (.text$x) and EH tables (.xdata$x) of the COMDATs extra gives the place of
    another object's copy (#3736): cl makes them associative to their function, so LINK takes them with the copy it
    keeps, and they go in its object's order. A funclet is keyed by its function's address, as build.py's readied
    copies name it (.x<function>); an EH table by the address the reference link put the copy's at (the readied
    copy's .d<address> that refers to the function's .x or .f<address>). Without this they'd come after the
    object's others."""
    if "owners" not in cache:
        cache["owners"] = {isec: path for _, isec, _, _, path in ld_inputs(MAP) if isec.startswith(".f")}
        cache["objects"] = {}
    if not extra:
        return {}
    obj = coff.Object(raw)
    found = {}
    for index, address in extra.items():
        owner = cache["owners"].get(f".f{address:06x}")
        tables = []
        if owner:
            if owner not in cache["objects"]:
                cache["objects"][owner] = coff.Object(os.path.join(ROOT, owner))
            ready = cache["objects"][owner]
            # the readied copy's EH table isn't associative any more: it's the .d<address> that refers to the
            # function's funclets (.x<function>) or to the function
            own = {i for i, s in enumerate(ready.sections) if s["name"] in (f".f{address:06x}", f".x{address:06x}")}
            tables = sorted(int(s["name"][2:], 16) for s in ready.sections
                            if s["name"].startswith(".d") and PLACED.match(s["name"])
                            and any(ready.symbols[symbol]["section"] - 1 in own for _, symbol, _ in s["relocations"]))
        for child, section in enumerate(obj.sections):
            if section["parent"] != index or child in extra:
                continue
            if section["name"].startswith(".text$x"):
                found[child] = address
            elif section["name"].startswith(".xdata$x") and tables:
                found[child] = tables.pop(0)
    return found


def raw_object(path, emulate, owned, addresses, compiled=None, copies=False):
    """What LINK is given for an input of the reference link; compiled has the non-matching build's objects of cl's
    by stem, when it's that link. With copies (--emulate-copies), the copies unplaced_copies finds are left out."""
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
    if compiled is not None:
        if stem not in compiled:
            sys.exit(f"no object of cl's for {path} in the non-matching build")
        return compiled[stem]
    raw = next((p for p in (os.path.join(build.SRC_OBJ, stem + ".obj"), os.path.join(build.DRAFT_OBJ, stem + ".obj"))
                if os.path.exists(p)), None)
    if raw is None:
        sys.exit(f"no object of cl's for {path}: run tools/build.py first")
    if not emulate:
        return raw
    with open(raw, "rb") as f:
        _, defines = section_symbols(f.read())
    drop = unplaced_copies(raw, os.path.join(ROOT, path), addresses) if copies else set()
    extra = {}
    for index, name in defines.items():
        if index in drop:
            continue
        if name not in owned:
            owned.add(name)
            # ld's map gives a C name without its first underscore (`powf` for _powf), so a C function's copy, such
            # as a CRT float inline's, had no place and came at the end of the first object that has it
            address = addresses.get(name, addresses.get(name[1:]) if name.startswith("_") else None)
            if address is not None:
                extra[index] = address
    extra.update(copy_children(raw, extra))
    folder = os.path.join(OUT, "emulated")
    os.makedirs(folder, exist_ok=True)
    output = os.path.join(folder, stem + ".obj")
    permute(raw, os.path.join(ROOT, path), output, extra, drop)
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


def import_libraries():
    found = [os.path.join(ROOT, "deps", folder, name) for folder, names in imports.LIBRARIES for name in names]
    for path in sorted(glob.glob(os.path.join(ROOT, "config", "imports", "*.def"))):
        library = os.path.join(OUT, os.path.basename(path)[:-4] + ".lib")
        vc7.run("LIB.EXE", ["/NOLOGO", "/MACHINE:X86", f"/DEF:{vc7.winpath(path)}", f"/OUT:{vc7.winpath(library)}"], OUT)
        found.append(library)
    return found


def crt_library():
    """Writes CRT/LIBCMT.LIB, deps' LIBCMT.LIB with the .text of CRT_ALIGNED's members aligned as it says, and gives
    the /LIBPATH that has LINK take it for the objects' /DEFAULTLIB:LIBCMT.LIB."""
    with open(CRT_SOURCE, "rb") as f:
        data = bytearray(f.read())
    if data[:len(libraries.ARCHIVE)] != libraries.ARCHIVE:
        sys.exit(f"{os.path.relpath(CRT_SOURCE, ROOT)} isn't an archive")
    position, names, left = len(libraries.ARCHIVE), b"", dict(CRT_ALIGNED)
    while position + libraries.MEMBER_HEADER <= len(data):
        header = bytes(data[position:position + libraries.MEMBER_HEADER])
        name = header[:16].rstrip()
        size = int(header[48:58])
        body = position + libraries.MEMBER_HEADER
        if name == b"//":
            names = bytes(data[body:body + size])
        elif name[:1] == b"/" and name[1:].isdigit():
            start = int(name[1:])
            member = names[start:names.index(b"\0", start)].decode("latin-1")
            if member in left:
                count, optional = struct.unpack_from("<H", data, body + 2)[0], struct.unpack_from("<H", data, body + 16)[0]
                texts = [body + 20 + optional + 40 * i for i in range(count)
                         if data[body + 20 + optional + 40 * i:][:8].rstrip(b"\0") == b".text"]
                if len(texts) != 1:
                    sys.exit(f"{member} in {os.path.relpath(CRT_SOURCE, ROOT)} has {len(texts)} .text sections, not 1")
                flags = struct.unpack_from("<I", data, texts[0] + 36)[0]
                align = left.pop(member)
                struct.pack_into("<I", data, texts[0] + 36, flags & ~0xf00000 | (align.bit_length() << 20))
        position = body + size + (size & 1)
    if left:
        sys.exit(f"{os.path.relpath(CRT_SOURCE, ROOT)} has no {', '.join(left)}")
    os.makedirs(CRT, exist_ok=True)
    with open(os.path.join(CRT, "LIBCMT.LIB"), "wb") as f:
        f.write(data)
    # its members' debug information, which /DEBUG looks for next to the library (LNK4099 otherwise). The toolchain zip
    # leaves .pdb files out (package-deps.py), so the pipelines haven't got it: --check passes without it
    if os.path.exists(CRT_SOURCE[:-4] + ".PDB"):
        shutil.copyfile(CRT_SOURCE[:-4] + ".PDB", os.path.join(CRT, "LIBCMT.PDB"))
    # quoted, as it's read from the response file (run_link) and the folder may have a space in its name
    return f'/LIBPATH:"{vc7.winpath(CRT)}"'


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


def first_asker(inputs, name, cache={}):
    """The index of the first of the inputs (objects, not libraries) that asks for name, or None."""
    for i, path in enumerate(inputs):
        if path.lower().endswith((".lib", ".res")):
            continue
        if path not in cache:
            cache[path] = {s["name"] for s in coff.Object(path).symbols.values()
                           if s["storage"] == coff.EXTERNAL and s["section"] == 0 and not s["value"]}
        if name in cache[path]:
            return i
    return None


def placed_aliases(inputs, weak):
    """The inputs with each weak external in an object of its own right after the first input that asks for its name:
    the original's object asked for the name the weak external defaults to itself, so LINK met that name there, and
    a library member's or an import's place in its pull (and so in a DLL's IAT) follows where it was first asked for.
    A name only library members ask for stays in aliases.obj, after every object.

    LINK takes an object's names in its symbol table's order (an object with them reversed reverses their IAT
    slots). HASP4 was one object, which asm/ has as 77 (401000-403d60), and its thunks' names go after the last of
    them, sorted. Asked for in the 77's order (GetProcAddress first, at 401fbb), KERNEL32's IAT has GetProcAddress,
    LoadLibraryA, GetModuleHandleA; the original's has GetModuleHandleA, GetProcAddress, LoadLibraryA, which is
    their sorted order. That order is the IAT's evidence only: what wrote HASP4's object isn't known, and ML 7 writes
    its externals in the order they're declared."""
    after = collections.defaultdict(list)
    for name, target in weak:
        i = first_asker(inputs, name)
        if i is not None:
            after[i].append((name, target))
    hasp = [i for i, path in enumerate(inputs) if HASP4.search(path.replace(os.sep, "/"))]
    moved = sorted(w for i in list(after) if i in hasp for w in after.pop(i))
    if moved:
        after[max(hasp)] = moved
    result = []
    folder = os.path.join(OUT, "aliases")
    shutil.rmtree(folder, ignore_errors=True)
    for i, path in enumerate(inputs):
        result.append(path)
        if i in after:
            extra = os.path.join(folder, f"{i:04d}.obj")
            os.makedirs(folder, exist_ok=True)
            write_weak(extra, after[i], [])
            result.append(extra)
    return result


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


def response_objects(compiled_folder=None):
    """--matching's inputs that are made before LINK runs, where the checked-in response files name them, all under
    build/link7/: RenderWare's archives, each by LIB.EXE from its response file of link/lib/ (rwcore.lib a second time
    into archives/again/, as LINK searches one path once), from cl's objects, ML's of src/'s .asm files (asm\\) and
    libpng's and zlib's; libjpeg's, libpng's and zlib's objects (thirdparty_objects); the LIBCMT copy (crt_library) and
    the weak externals' objects (ML's of link/weak/). Gives the response file's lines as LINK takes them: with
    compiled_folder, cl's objects (..\\src\\<stem>.obj) are that folder's instead (compiled_objects), in the LIB
    response files too."""
    lines = read_response(RESPONSE)
    libs = lib_responses()
    inputs = response_inputs(lines) + [p for rows in libs.values() for p in response_inputs(rows)]
    stems = source_stems()
    compiled = {}
    if compiled_folder:
        wanted = [stems[p.split("\\")[-1][:-4]] for p in inputs if p.startswith("..\\src\\")]
        compiled = compiled_objects(sorted(set(wanted)), compiled_folder)

    def given(rows):
        if not compiled_folder:
            return rows
        result = []
        for line in rows:
            path = line.strip('"')
            if path.startswith("..\\src\\"):
                stem = path.split("\\")[-1][:-4]
                line = f'"{vc7.winpath(compiled[stem])}"'
            result.append(line)
        return result

    thirdparty_objects(inputs)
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


def link_response(compiled_folder=None):
    """--matching's link (and build.py --link7's): LINK given the checked-in response file, link/gta_sa.rsp (RESPONSE,
    #4816), which has the original's command line as far as the tree has it: the flags, the objects in the original's
    order, the libraries in LIBRARY_ORDER's (rwcore.lib twice), each path from build/link7/, where LINK runs. Nothing of
    config/'s placement, no ld script or map: response_objects makes what the file names that tools still make."""
    if not os.path.exists(MSOBJ):
        sys.exit(f"{os.path.relpath(MSOBJ, ROOT)} is missing, which LINK's /DEBUG needs: run tools/extract-deps.sh again, "
                 "or unzip a deps zip that has it")
    os.makedirs(OUT, exist_ok=True)
    lines = response_objects(compiled_folder)
    rsp = os.path.join(OUT, "link.rsp")
    with open(rsp, "w") as f:
        f.write("\n".join(lines) + "\n")
    result = vc7.run("LINK.EXE", ["@link.rsp"], OUT)
    log = result.stdout + result.stderr
    with open(os.path.join(OUT, "link.log"), "w") as f:
        f.write(log)
    print(build.tail(log, 3000), end="")
    if result.returncode or unresolved(log):
        sys.exit("LINK failed")
    print(f"linked {os.path.relpath(OUTPUT, ROOT)} from {os.path.relpath(RESPONSE, ROOT)}")


def derive_response():
    """The response file and weak externals' sources link() derives from build.py's layout (the reference link's
    map), as RESPONSE and WEAK_SOURCES have them, written to build/link7/derived/: the gate-only check of the checked-in
    ones while ld's link exists (--check-response; --write-response writes them into link/). Returns the response
    file's text and {weak external file's name: its text}."""
    link()
    with open(os.path.join(OUT, "link.rsp")) as f:
        lines = [line.rstrip("\n") for line in f if line.strip()]

    def local(text):
        path = text if vc7.WINDOWS else text[2:].replace("\\", "/")
        return os.path.relpath(path, OUT).replace(os.sep, "\\")

    result, weak, previous = [], {}, None
    for line in lines:
        if line.startswith("/LIBPATH:"):
            result.append("/LIBPATH:" + local(line[len("/LIBPATH:"):].strip('"')))
            continue
        if line.startswith("/"):
            result.append(line)
            continue
        path = local(line.strip('"'))
        if path.startswith("members\\libjpeg\\"):
            path = "libjpeg\\" + path.split("\\")[-1].split("-", 1)[1]
        elif path.startswith("aliases\\") or path == "aliases.obj":
            obj = coff.Object(os.path.join(OUT, *path.split("\\")))
            symbols = [s for _, s in sorted(obj.symbols.items())]
            if not symbols:
                continue
            stem = "objects" if path == "aliases.obj" else previous
            names = {i: s["name"] for i, s in obj.symbols.items()}
            targets = [s["name"] for s in symbols if s["storage"] == coff.EXTERNAL]
            pairs = [(s["name"], names[s["default"]]) for s in symbols if s["storage"] == WEAK_EXTERNAL]
            weak[stem + ".asm"] = WEAK_HEADER.format(after="every object" if stem == "objects" else stem + ".obj") + "".join(
                f"EXTERNDEF {name}:PROC\n" for name in targets) + "".join(
                f"ALIAS <{name}> = <{target}>\n" for name, target in pairs) + "END\n"
            path = f"weak\\{stem}.obj"
        else:
            previous = path.split("\\")[-1][:-4]
        result.append(f'"{path}"')
    text = "\n".join(result) + "\n"
    libs = {}
    for archive, rows in archives_.read().items():
        libs[archive + ".rsp"] = lib_response_lines(archive, rows, f"archives\\{archive}.lib")
        if f'"archives\\again\\{archive}.lib"' in result:
            libs[archive + "-again.rsp"] = lib_response_lines(archive, rows, f"archives\\again\\{archive}.lib")
    libs = {name: "\n".join(rows) + "\n" for name, rows in libs.items()}
    shutil.rmtree(DERIVED, ignore_errors=True)
    os.makedirs(os.path.join(DERIVED, "weak"))
    os.makedirs(os.path.join(DERIVED, "lib"))
    for name, body in libs.items():
        with open(os.path.join(DERIVED, "lib", name), "w") as f:
            f.write(body)
    with open(os.path.join(DERIVED, "gta_sa.rsp"), "w") as f:
        f.write(text)
    for name, body in weak.items():
        with open(os.path.join(DERIVED, "weak", name), "w") as f:
            f.write(body)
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
                problems.append(f"{here}/{name} isn't what the layout gives (build/link7/derived/"
                                f"{os.path.basename(folder)}/{name})")
    for problem in problems:
        print(problem)
    if problems:
        print(f"{os.path.relpath(RESPONSE, ROOT)} and link/'s files aren't what build.py's layout and config/archives.csv "
              "give: if that changed on purpose, tools/link7.py --write-response writes them")
        return False
    print(f"{os.path.relpath(RESPONSE, ROOT)}, link/weak/ and link/lib/ are what build.py's layout gives")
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
    # kept, as compile_sources' folder is this process's and goes when it ends, and check_nonmatching reads them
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


def link(emulate=False, order_file=False, nonmatching=False, loose=False, compiled_folder=None, copies=False,
         reference=None):
    if not os.path.exists(MSOBJ):
        sys.exit(f"{os.path.relpath(MSOBJ, ROOT)} is missing, which LINK's /DEBUG needs: run tools/extract-deps.sh again, "
                 "or unzip a deps zip that has it")
    os.makedirs(OUT, exist_ok=True)
    # a file the matching build hasn't got goes into the non-matching link only, after every object of the reference
    # link's: a mod's new file, which no matching build's map can give a place
    new = new_sources() if nonmatching else []
    compiled = nonmatching_objects(compiled_folder, new) if nonmatching or compiled_folder else None
    # reference: what reference_map gives, from elsewhere (script_reference, for build.py --link7)
    contributions, symbols, by_address = reference or reference_map()
    objects = object_order(contributions)
    with open(os.path.join(OUT, "objects.txt"), "w") as f:
        f.write("\n".join(objects) + "\n")
    library_paths, archives = library_inputs(objects)
    # what goes in RenderWare's archives instead of on the command line (archives.py), unless --objects
    archived = {} if loose else {archives_.stem(source): source for source in archives_.sources()}
    taken = {} if loose else archives_.library_members()
    members = {}
    inputs, owned, given = [], set(), {}
    for path in objects:
        if path in SKIPPED or path.startswith("build/obj/libraries/imports/"):
            continue
        if path in library_paths:
            if not library_paths[path].lower().endswith(".lib"):
                key = (path.split("/")[3], os.path.basename(path).split("-", 1)[1])
                if key in taken:
                    members[key] = library_paths[path]
                else:
                    inputs.append(library_paths[path])
                given[input_key(path)] = library_paths[path]
            continue
        found = raw_object(path, emulate, owned, symbols, compiled, copies)
        stem = os.path.basename(path).split(".")[0]
        if stem in archived:
            members[archived[stem]] = found
        else:
            inputs.append(found)
        given[input_key(path)] = found
    for source in new:
        print(f"{source}: not in the matching build, linked after every object of its")
        inputs.append(compiled[source.replace("/", "_").rsplit(".", 1)[0]])
    with open(INPUTS, "w") as f:
        f.write("".join(f"{key}\t{value}\n" for key, value in given.items()))
    # the C runtime's are the objects' /DEFAULTLIB
    archives = [a for a in archives if os.path.basename(a).upper() not in ("LIBCMT.LIB", "LIBCPMT.LIB")]
    ours = []
    if not loose:
        def object_of(key):
            if key not in members:
                sys.exit(f"config/archives.csv has {key}, which the reference link didn't link")
            return members[key]
        ours = archives_.build(object_of, ARCHIVES)
    with open(MEMBERS, "w") as f:
        f.write("".join(f"{archive}:{member}\t{source}\n" for archive, rows in ({} if loose else archives_.read()).items()
                        for member, source in rows if member))
    flags = list(FLAGS) + [crt_library()]
    if nonmatching:
        flags = [NONMATCHING_FLAGS.get(flag, flag) for flag in flags]
    if order_file:
        flags.append("/ORDER:@order.txt")
        # every function placed from src/ by its own name, in the original's order; /ORDER takes a C name without
        # its underscore. An initialiser's key isn't a name an object has
        rows = sorted((int(row["address"], 16), row["symbol"]) for row in build.read_rows(build.MATCHED))
        functions = [name for address, name in rows if address < FUNCLETS and not coff.KEY.match(name)]
        with open(os.path.join(OUT, "order.txt"), "w") as f:
            f.write("\n".join(n if n.startswith("?") else n[1:] for n in functions) + "\n")
    libs = library_order(ours, archives + import_libraries(), loose)
    aliases = os.path.join(OUT, "aliases.obj")
    write_weak(aliases, [], [])
    code, log = run_link(inputs + [aliases] + libs, flags)
    names = unresolved(log)
    if names:
        weak, absolute = aliases_for(names, inputs + list(members.values()), symbols, by_address)
        early = {name for name, _ in weak if first_asker(inputs, name) is not None}
        print(f"{len(weak)} names joined by weak externals, {len(absolute)} only by absolute symbols:")
        for name, address in absolute:
            print(f"  {name} {address:x}")
        if nonmatching and absolute:
            # an absolute symbol is an address of the original's, which nothing at that address in this link backs
            sys.exit("the non-matching link can't use absolute symbols: these need defining in src/")
        write_weak(aliases, [w for w in weak if w[0] not in early], absolute)
        code, log = run_link(placed_aliases(inputs, weak) + [aliases] + libs, flags)
    with open(os.path.join(OUT, "link.log"), "w") as f:
        f.write(log)
    print(build.tail(log, 3000), end="")
    if code or unresolved(log):
        sys.exit("LINK failed")
    print(f"linked {os.path.relpath(NONMATCHING_OUTPUT if nonmatching else OUTPUT, ROOT)}")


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
    contributions, theirs, their_names = reference_map()
    line = re.compile(r"^ (000[0-9a-f]):([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8}) f? ?i? *(\S+)$")
    # where LINK's .text proper ends (its funclets, .text$x, come after it), from its map's section list
    text = re.compile(r"^ 0001:([0-9a-f]{8}) ([0-9a-f]{8})H \.text\s")
    # the map's list of what each output section is made of: LINK groups the input sections by name (.rdata,
    # .rdata$r, .xdata$x ... in .rdata; .CRT$X*, .data and .bss in .data), and lays each group out object by object
    group_line = re.compile(r"^ (000[0-9a-f]):([0-9a-f]{8}) ([0-9a-f]{8})H (\S+)\s")
    groups = []
    text_end = FUNCLETS
    per = collections.defaultdict(list)
    members = []
    # the libraries LINK was given as archives, by their labels
    archived_labels = set()
    origin = member_origins()
    with open(OUTPUT[:-4] + ".map", errors="replace") as f:
        for text_line in f:
            m = text.match(text_line)
            if m:
                text_end = new_sections[0][1] + int(m[1], 16) + int(m[2], 16)
            m = group_line.match(text_line)
            if m:
                groups.append((m[1], int(m[2], 16), int(m[2], 16) + int(m[3], 16), m[4]))
                continue
            m = line.match(text_line.rstrip())
            if not m:
                continue
            number, offset, name, address, obj = m[1], int(m[2], 16), m[3], int(m[4], 16), m[5]
            original = theirs.get(name, theirs.get(name[1:]) if name.startswith("_") else None)
            if original is not None:
                # an object's .data and .bss are two runs of LINK's, as are its .rdata and its EH tables: their
                # symbols are compared group by group, by the input section group they're in
                group = next((g for s, a, b, g in groups if s == number and a <= offset < b), None)
                per[obj, number, group].append((address, original, name))
            if ":" in obj:
                archive, member = obj.split(":", 1)
                archived_labels.add(origin.get((archive.lower(), member.lower()), (archive.upper(),))[0])
            if ":" in obj and number == "0001" and address < text_end and not obj.lower().endswith(".dll"):
                # an import library's .dll member is the import tables LINK writes itself, not a member's code
                members.append((address,) + origin.get((archive.lower(), member.lower()), (archive.upper(), member.lower())))
    # a name the reference link has only as another's (dat, #3736) says nothing of its object's layout: an absolute
    # symbol in a section's object (LIBCMT's __fltused, at 0 there), a name its map gives another object's copy in
    # another output section (RenderWare's VC6 string literals in .data, which config/aliases/ give the names of
    # LIBCMT's and D3DX9's in .rdata), and one at an address where LINK lays out that name, or another the reference
    # has there, of another object or symbol: a name LINK's map has twice and the reference once (the statics
    # SetCompAlphaCB, LIBCMT's _fix_grouping) or a label of the reference's on another's name (IDA's __wctype on
    # LIBCMT's __ctype)
    outputs = [(a, a + max(s, r)) for _, a, s, r, _ in old_sections]
    output_of = lambda address: next((i for i, (a, b) in enumerate(outputs) if a <= address < b), None)
    # the names LINK lays out at each address
    placed_at = collections.defaultdict(set)
    for found in per.values():
        for a, b, name in found:
            if a == b:
                placed_at[a].update((name, name[1:]) if name.startswith("_") else (name,))
    for key, found in list(per.items()):
        if key[1] == "0000":
            continue
        found[:] = [(a, b, name) for a, b, name in found
                    if output_of(b) is not None and output_of(a) == output_of(b)
                    and (a == b or not placed_at[b] & set(their_names.get(b, ())))]
        if not found:
            del per[key]

    def laid_out(found):
        found = sorted(found)
        return all(a - found[0][0] == b - found[0][1] for a, b, _ in found)

    total, kept, placed = collections.Counter(), collections.Counter(), collections.Counter()
    by_section = collections.defaultdict(list)
    for (obj, section, _), found in per.items():
        by_section[obj, section] += found
    for (obj, section), found in by_section.items():
        found.sort()
        total[section] += 1
        if laid_out(found):
            kept[section] += 1
            placed[section] += found[0][0] == found[0][1]
    print("objects whose public symbols are laid out as the original's, by section of LINK's: " + ", ".join(
        f"{s}: {kept[s]} of {total[s]} ({placed[s]} at the original's address)" for s in sorted(total)))
    data_layout(per, laid_out)
    # the original's library members' order, from where build.py placed them
    theirs_members = []
    rows = libraries.read()
    for start, (library, member, *_rest) in sorted(libraries.slots(rows).items()):
        if start < FUNCLETS and rows[start]["kind"] == libraries.CODE:
            theirs_members.append((start, library.upper(), member.replace(chr(92), "/").rsplit("/", 1)[-1].lower()))
    # and RenderWare's objects', as the members of its archives they are (config/archives.csv)
    archived = {archives_.stem(source): f"{archive}/{member}".lower() for source, (archive, member) in archives_.sources().items()}
    first = {}
    for section, address, _, path in contributions:
        stem = os.path.basename(path).split(".")[0]
        if section == ".text" and address < FUNCLETS and path.startswith("build/src/") and stem in archived:
            first[stem] = min(first.get(stem, address), address)
    theirs_members += [(address, RENDERWARE, archived[stem]) for stem, address in first.items()]
    members += unnamed_code(new, new_sections, rows, {(l, m) for _, l, m in members}, archived_labels, text_end)

    def unique(items):
        seen, out = set(), []
        for x in items:
            if x not in seen:
                seen.add(x)
                out.append(x)
        return out

    def in_order(a, b):
        return sum(block.size for block in difflib.SequenceMatcher(a=a, b=b, autojunk=False).get_matching_blocks())

    # the libraries both have members of: the import tables' are LINK's own
    labels = {l for _, l, _ in theirs_members} & {l for _, l, _ in members}
    a = unique((l, m) for _, l, m in sorted(theirs_members) if l in labels)
    b = unique((l, m) for _, l, m in sorted(members) if l in labels)
    print(f"library members' code, in the order LINK pulled them: the original has {len(a)}, LINK pulled {len(b)}, "
          f"{in_order(a, b)} in the original's order")
    for library in sorted(labels):
        a = unique(m for _, l, m in sorted(theirs_members) if l == library)
        b = unique(m for _, l, m in sorted(members) if l == library)
        if not b:
            continue
        print(f"  {library}: the original has {len(a)} members' code, LINK pulled {len(b)}, {in_order(a, b)} in the original's order")


def pointer_or_equal(new, old, address, masked):
    """Whether a run of LINK's bytes at an address is the original's there, but for pointers: a byte its input's
    relocations cover, or one of four bytes that read as an address in the image (or a branch to one) in both."""
    low, high = IMAGE_BASE + 0x1000, IMAGE_END
    i = 0
    while i < len(new):
        if new[i] == old[i] or i in masked:
            i += 1
            continue
        for at in range(i, i - 4, -1):
            if at < 0 or at + 4 > len(new):
                continue
            a, b = struct.unpack_from("<I", new, at)[0], struct.unpack_from("<I", old, at)[0]
            target_a, target_b = (address + at + 4 + a) & 0xffffffff, (address + at + 4 + b) & 0xffffffff
            if (low <= a < high and low <= b < high) or (low <= target_a < high and low <= target_b < high):
                i = at + 4
                break
        else:
            return False
    return True


def section_drift(passed):
    """How much of each of the original's sections LINK's link has where the original has it (#3736), from the
    reference link's input sections (which are at the original's addresses): an input is in place when LINK's image
    (after postlink.py's passes but the header's) has its bytes at that address, pointers aside (pointer_or_equal),
    and the first one that isn't is where the section stops agreeing. Everything after that is usually the same
    bytes shifted, which the layout counts above measure instead. .bss and what's past a section's raw data have no
    bytes to compare, and the IAT is left to iat.py."""
    new, new_sections = image(passed)
    old, old_sections = image(build.REFERENCE)
    objects, seen, inputs = {}, collections.Counter(), collections.defaultdict(list)
    for section, input_section, address, size, path in ld_inputs(MAP):
        occurrence = seen[path, input_section]
        seen[path, input_section] += 1
        # the IAT's slots are iat.py's to check (postlink.py's iat pass says which aren't the dump's imports)
        if section is None or path is None or section == ".bss" or "/imports/" in path:
            continue
        if path not in objects:
            try:
                objects[path] = coff.Object(os.path.join(ROOT, path))
            except (OSError, struct.error):
                objects[path] = None
        masked = set()
        found = [s for s in objects[path].sections if s["name"] == input_section] if objects[path] else []
        if occurrence < len(found):
            for offset, _, kind in found[occurrence]["relocations"]:
                masked.update(range(offset, offset + (2 if kind == SECTION_RELOCATION else 4)))
        inputs[section].append((address, size, path, input_section, masked))
    print("each of the original's sections, as LINK's link has it after postlink.py's passes (iat refused aside), by "
          "the reference link's input sections at their addresses, pointers aside:")
    for name, start, size, raw_size, _ in old_sections:
        same = differ = 0
        first = None
        for address, length, path, input_section, masked in sorted(inputs.get(name, ())):
            if address >= start + raw_size:
                continue
            a, b = read_at(new, new_sections, address, length), read_at(old, old_sections, address, length)
            if a is not None and pointer_or_equal(a, b, address, masked):
                same += length
            else:
                differ += length
                first = first or (address, input_section, path)
        where = f"; the first that isn't at {first[0]:x} ({first[1]} of {first[2]})" if first else ""
        print(f"  {name}: {same:#x} of {same + differ:#x} bytes in place ({same / max(same + differ, 1):.2%}){where}")


def whole_file(path):
    """The whole file LINK's link gives after all of postlink.py's passes, the header's and the file's end too
    (gta_sa_full.exe), against the compact exe's (#3736): the file's length, the headers, LINK's own data directories
    against the game's (the header pass writes the game's, so a table LINK put elsewhere is one the game's headers
    point past), and each section's raw data: the bytes that differ and the first of them."""
    new, old = open(path, "rb").read(), open(build.REFERENCE, "rb").read()
    linked = open(OUTPUT, "rb").read()
    print(f"the whole file after every pass ({os.path.relpath(path, ROOT)}): {len(new):#x} bytes, the original's "
          f"{len(old):#x}; headers {sum(a != b for a, b in zip(new[:0x1000], old[:0x1000]))} bytes differ")
    for i, name in enumerate(DIRECTORIES):
        ours, theirs = directory(linked, i), directory(old, i)
        if ours != theirs:
            print(f"  LINK's {name} directory is {ours[0]:x}+{ours[1]:x}, the game's {theirs[0]:x}+{theirs[1]:x}")
    _, sections = image(build.REFERENCE)
    for name, address, _, raw_size, raw in sections:
        a, b = new[raw:raw + raw_size], old[raw:raw + raw_size]
        differ = [i for i in range(min(len(a), len(b))) if a[i] != b[i]]
        where = f", the first at {address + differ[0]:x}" if differ else ""
        print(f"  {name}: {len(differ):#x} of {raw_size:#x} bytes differ{where}")


def directory(data, index):
    pe = struct.unpack_from("<I", data, 0x3c)[0]
    return struct.unpack_from("<II", data, pe + 24 + 96 + 8 * index)


def drift_points(path_map):
    """Every place where LINK's address for a name minus the original's changes, in the original's order (#3736):
    each sits right after what LINK lays out differently (a copy the original lacks, a section of another size or
    alignment). Both maps' names, the reference link's labels and aliases too, and C's commons, which LINK's map
    lists as <common>; a name the reference link gives one address with another's (an alias) shows as a change and
    its undoing at one address."""
    link_names = link_symbols(path_map)
    with open(path_map, errors="replace") as f:
        for text in f:
            m = COMMON.match(text)
            if m:
                link_names.setdefault(m[1], int(m[2], 16))
                link_names.setdefault(m[1][1:], int(m[2], 16))
    _, names, _ = reference_map()
    by_address = collections.defaultdict(list)
    for name, address in names.items():
        if name in link_names and IMAGE_BASE < address < IMAGE_END:
            by_address[address].append((link_names[name] - address, name))
    # a name the reference link gives another's address (an alias, a label) can disagree with the rest there: the
    # delta at an address is the one before it if any name there has it, else the commonest
    each, previous = [], None
    for address in sorted(by_address):
        found = by_address[address]
        deltas = collections.Counter(delta for delta, _ in found)
        delta = previous if previous in deltas else deltas.most_common(1)[0][0]
        each.append((address, delta, min(name for d, name in found if d == delta)))
        previous = delta
    # one address whose names alone disagree with both neighbours is a name the reference link puts elsewhere than
    # its object does (a label of config/labels/ inside a library member's code), not a change of layout
    each = [p for i, p in enumerate(each) if not (0 < i < len(each) - 1 and each[i - 1][1] == each[i + 1][1] != p[1])]
    shown, previous = [], None
    for address, delta, name in each:
        if delta != previous:
            shown.append((address, delta, name))
            previous = delta
    print(f"where LINK's address minus the original's changes, by {sum(map(len, by_address.values()))} names both maps have: "
          f"{len(shown)} places")
    for address, delta, name in shown:
        print(f"  {address:x} {delta:+#x} {name}")


def data_layout(per, laid_out):
    """What --compare says of the data (#3736): for LINK's input section groups of .rdata, .data and .bss, how many
    objects' public symbols are laid out as the original's, and which objects have symbols the original has among
    another object's (displaced: in the original's address order, the run of an object's symbols that isn't its
    longest, between other objects' runs). It writes DATA_LAYOUT: each object whose symbols aren't laid out, with
    the symbols where the shift from the original's address changes (in LINK's order), and the displaced runs."""
    wanted = ((".rdata", "0003"), (".data", "0004"), (".bss", "0004"))
    total, kept = collections.Counter(), collections.Counter()
    lines = []
    for (obj, number, group), found in sorted(per.items()):
        if (group, number) not in wanted:
            continue
        total[group] += 1
        if laid_out(found):
            kept[group] += 1
            continue
        lines.append(f"{group} {obj}: {len(found)} symbols")
        shift = None
        for a, b, name in sorted(found):
            if a - b != shift:
                lines.append(f"  {a:08x} (the original's {b:08x}, shift {a - b:+x}) {name}")
                shift = a - b
    displaced = collections.Counter()
    for group, number in wanted:
        order = sorted((b, obj, name) for (obj, n, g), found in per.items() if (g, n) == (group, number)
                       for _, b, name in found)
        runs = []
        for b, obj, name in order:
            if runs and runs[-1][0] == obj:
                runs[-1][1].append((b, name))
            else:
                runs.append((obj, [(b, name)]))
        of = collections.defaultdict(list)
        for i, (obj, run) in enumerate(runs):
            of[obj].append((len(run), -i, i))
        for obj, found in sorted(of.items()):
            if len(found) < 2:
                continue
            displaced[group] += 1
            longest = max(found)[2]
            for size, _, i in sorted(found, key=lambda x: x[2]):
                if i != longest:
                    b, name = runs[i][1][0]
                    lines.append(f"{group} {obj}: {size} displaced from {b:08x} ({name}), between "
                                 f"{runs[i - 1][0] if i else None} and {runs[i + 1][0] if i + 1 < len(runs) else None}")
    with open(DATA_LAYOUT, "w") as f:
        f.write("\n".join(lines) + "\n")
    print("objects whose public symbols are laid out as the original's, by input section group: " + ", ".join(
        f"{g} {kept[g]} of {total[g]} ({displaced[g]} with symbols displaced)" for g, _ in wanted)
          + f"; the rest in {os.path.relpath(DATA_LAYOUT, ROOT)}")


def unnamed_code(new, new_sections, rows, seen, linked, text_end):
    """[(address, library, member)] of the library members' code that LINK's map can't name: a member whose code
    section holds only static data has no line there (dinput8.lib's dilib5.obj and dilib4.obj, whose .text is the
    static `c_rgodfDIMouse2` and `c_rgodfDIJoy2` that their `c_dfDIMouse2` and `c_dfDIJoystick2` in .rdata point at).
    For each code slot of config/libraries/ of a library LINK was given as an archive (linked: libjpeg's objects are
    the project's own) whose member isn't among those seen, the member's section is looked for in LINK's .text by its
    bytes, its relocations' four bytes left out; it counts where it's found exactly once."""
    text = next(s for s in new_sections if s[0] == ".text")
    body = read_at(new, new_sections, text[1], text_end - text[1])
    wanted = {}
    for start, (library, member, section, *_rest) in libraries.slots(rows).items():
        short = member.replace(chr(92), "/").rsplit("/", 1)[-1].lower()
        if (start < FUNCLETS and rows[start]["kind"] == libraries.CODE and library.upper() in linked
                and (library.upper(), short) not in seen):
            wanted.setdefault(library, {})[member] = (section, short)
    found = []
    table = libraries.libraries()
    for library, by_member in wanted.items():
        for name, data in libraries.library_members(table[library], set(by_member)):
            if name not in by_member:
                continue
            section, short = by_member[name]
            # the COFF section header: SizeOfRawData, PointerToRawData, PointerToRelocations, PointerToLinenumbers and
            # NumberOfRelocations, from its 16th byte
            header = 20 + (section - 1) * 40
            size, raw, relocations, _, number = struct.unpack_from("<IIIIH", data, header + 16)
            chunk = data[raw:raw + size]
            masked = set()
            for i in range(number):
                offset = struct.unpack_from("<I", data, relocations + i * 10)[0]
                masked.update(range(offset, offset + 4))
            pattern = re.compile(b"".join(b"." if i in masked else re.escape(chunk[i:i + 1]) for i in range(size)), re.S)
            hits = [m.start() for m in pattern.finditer(body)]
            if len(hits) == 1:
                found.append((text[1] + hits[0], library.upper(), short))
    return found


def member_origins():
    """{(archive, member) of LINK's map: (library, member)} for the members of RenderWare's archives (config/archives.csv,
    as the last link wrote them in MEMBERS): an object of src/ as RENDERWARE's <archive>/<member>, libpng's and zlib's by
    their library, and those of an archive taken whole (d3dx9.lib in rpworld.lib) by that archive."""
    found = {}
    if not os.path.exists(MEMBERS) or not os.path.getsize(MEMBERS):
        return found
    with open(MEMBERS) as f:
        for text in f:
            key, source = text.rstrip("\n").split("\t")
            archive, member = key.lower().split(":", 1)
            found[archive, member] = (RENDERWARE, f"{archive}/{member}") if source.startswith("src/") else (source.upper(), member)
    for source, archive in archives_.whole().items():
        label = os.path.basename(source)[:-4] if source.lower().endswith(".lib") else source
        for name in archives_.member_names(archives_.whole_path(source)):
            short = name.replace("\\", "/").rsplit("/", 1)[-1].lower()
            found.setdefault((archive.lower(), short), (label.upper(), short))
    return found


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


def link_functions(path_map):
    """LINK's map's functions of .text proper as [(LINK's address, the original's address, name, object)], one per
    address of LINK's: the original's address by the reference link's name for it (a static one's as
    link_symbols names it, a C one without its first underscore). A function the reference link has no address for
    is left out."""
    line = re.compile(r"^ 0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) f (?:i )?\s*(\S+)$")
    _, names, _ = reference_map()
    stems = {}
    if os.path.exists(MEMBERS):
        with open(MEMBERS) as f:
            for text in f:
                key, source = text.rstrip("\n").split("\t")
                if source.startswith("src/"):
                    stems[key.lower()] = archives_.stem(source) + ".obj"
    found, static = {}, False
    with open(path_map, errors="replace") as f:
        for text in f:
            if text.startswith(" Static symbols"):
                static = True
            m = line.match(text.rstrip())
            if not m:
                continue
            name, address, obj = m[1], int(m[2], 16), stems.get(m[3].lower(), m[3])
            key = f"__local_{obj[:-4]}_{name}" if static else name
            original = names.get(key, names.get(key[1:]) if key.startswith("_") else None)
            # cl's objects only: a library member's names can be another member's in the reference link
            if original is None or not 0x401000 <= original < FUNCLETS or address in found or not obj.startswith("src_"):
                continue
            found[address] = (address, original, name, obj)
    return sorted(found.values())


def copy_order(path_map):
    """#4476/#4475: the functions LINK lays out in another order than the original's within their object, inline
    copies and own functions alike, from LINK's map: for each object, the original's addresses of the functions LINK
    took from it in LINK's order, and those outside their longest increasing run. source_order's counts can't see
    these (it orders an object's own functions alone, and only asks whether a copy is in its object's span), and they
    are what's left of the image's difference in .text (residue). Returns {original address: LINK's address} of every
    function of .text proper LINK puts elsewhere than the original."""
    functions = link_functions(path_map)
    by_object = collections.defaultdict(list)
    for address, original, name, obj in functions:
        by_object[obj].append((address, original, name))
    out = []
    for obj, items in by_object.items():
        sequence = [original for _, original, _ in items]
        # the longest strictly increasing run, with each element's predecessor, to name those outside it
        tails, tail_index, previous = [], [], [None] * len(sequence)
        for i, value in enumerate(sequence):
            k = bisect.bisect_left(tails, value)
            previous[i] = tail_index[k - 1] if k else None
            tails[k:k + 1], tail_index[k:k + 1] = [value], [i]
        keep, i = set(), tail_index[-1] if tail_index else None
        while i is not None:
            keep.add(i)
            i = previous[i]
        out += [(obj, *items[i]) for i in range(len(items)) if i not in keep]
    objects = sorted({obj for obj, *_ in out})
    print(f"functions LINK lays out in another order than the original's within their object (copies and own): "
          f"{len(out)} in {len(objects)} objects")
    for obj, address, original, name in sorted(out, key=lambda o: o[2]):
        print(f"  {obj}: {name} at {address:x}, the original's {original:x}")
    return {original: address for address, original, _, _ in functions if address != original}


def residue(whole, moved):
    """#4476: the bytes of code (.text, _rwcseg) where LINK's whole file (after every pass) differs from the compact
    exe, split into those of a function LINK puts elsewhere (moved, copy_order's: the original's range of it), those
    of a pointer (rel32 or abs32) to such a function that has moved with it, and the rest, which no copy explains."""
    new, sections = image(whole)
    old, _ = image(build.REFERENCE)
    # a function's range runs to the next input section of code, so that it takes its padding with it
    code = sorted({address for section, address, _, _ in reference_map()[0] if section in CODE})
    ranges = sorted((original, code[bisect.bisect_right(code, original)] if original < code[-1] else original + 16,
                     address - original) for original, address in moved.items())
    starts = [r[0] for r in ranges]

    def delta_at(target):
        i = bisect.bisect_right(starts, target) - 1
        return ranges[i][2] if i >= 0 and target < ranges[i][1] else None

    in_moved, pointers, left = 0, 0, []
    for name, address, _, raw_size, raw in sections:
        if name not in CODE:
            continue
        covered = set()
        for offset in range(raw_size):
            if new[raw + offset] == old[raw + offset]:
                continue
            if offset in covered:
                pointers += 1
                continue
            here = address + offset
            if delta_at(here) is not None:
                in_moved += 1
                continue
            for start in range(max(offset - 3, 0), offset + 1):
                if start + 4 > raw_size:
                    continue
                a, b = struct.unpack_from("<i", new, raw + start)[0], struct.unpack_from("<i", old, raw + start)[0]
                at = address + start + 4
                if any(d is not None and t + d == u
                       for t, u, d in ((b, a, delta_at(b)), (at + b, at + a, delta_at(at + b)))):
                    covered.update(o for o in range(start, start + 4) if new[raw + o] != old[raw + o])
                    break
            if offset in covered:
                pointers += 1
            else:
                left.append(raw + offset)
    print(f"the code's bytes that differ after every pass: {in_moved + pointers + len(left)}, of which {in_moved} in "
          f"functions LINK puts elsewhere, {pointers} in pointers to them that moved with them, {len(left)} left")
    for where in build.describe_offsets(new, left, 20):
        print(f"  left: {where}")
    return len(left)


def link_symbols(path):
    """LINK's map's symbols by name: a public one by its own, a static one of an object of src/ by the name build.py's
    readied object gives it (__local_<stem>_<name>), as ld's map has them."""
    line = re.compile(r"^ [0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) (?:f )?(?:i )?\s*(\S+)$")
    found, static = {}, False
    # a member of RenderWare's archives is named by its archive and member (rwcore:bastream.obj), and stands for
    # the object of its file of src/
    stems = {}
    if os.path.exists(MEMBERS):
        with open(MEMBERS) as f:
            for text in f:
                key, source = text.rstrip("\n").split("\t")
                if source.startswith("src/"):
                    stems[key.lower()] = archives_.stem(source) + ".obj"
    with open(path, errors="replace") as f:
        for text in f:
            if text.startswith(" Static symbols"):
                static = True
            m = line.match(text.rstrip())
            if not m or "<" in m[3]:
                continue
            name, address = m[1], int(m[2], 16)
            if static:
                obj = stems.get(m[3].lower(), m[3])
                if not obj.startswith("src_"):
                    continue
                name = f"__local_{obj[:-4]}_{name}"
            found.setdefault(name, address)
            # ld's map gives a name without its first underscore: a C function's _name as name, an import's IAT entry
            # __imp__name as _imp__name
            if name.startswith("_"):
                found.setdefault(name[1:], address)
    return found


def input_key(path):
    """An input of an ld link by what it's compiled from: build.py's readied objects of a file of src/ are named
    differently in the matching and non-matching links."""
    return "src:" + os.path.basename(path).split(".")[0] if path.startswith(("build/src/", "build/src-nonmatching/")) \
        else path


def ld_inputs(path):
    """An ld map's input sections as (output section, input section, address, size, object)."""
    found, out = [], None
    with open(path, errors="replace") as f:
        lines = f.read().split("\n")
    i = 0
    while i < len(lines):
        line = lines[i]
        m = SECTION.match(line)
        if m and not line.startswith(" "):
            out = m[1]
        m = ONE.match(line)
        if m:
            found.append((out, m[1], int(m[2], 16), int(m[3], 16), m[4]))
        elif NAME.match(line) and i + 1 < len(lines) and TAIL.match(lines[i + 1]):
            t = TAIL.match(lines[i + 1])
            found.append((out, NAME.match(line)[1], int(t[1], 16), int(t[2], 16), t[3]))
            i += 1
        i += 1
    return [row for row in found if row[3]]


def section_anchors(path, raw, link_names):
    """Where LINK put each section of an object ld linked (build.py's readied copy, path) that it was given as raw,
    by (name, occurrence) of the readied copy's section names: by the names the readied copy defines in it, which
    LINK's map has (its statics as link_symbols names them), else by raw's. The readied copy has raw's sections in
    raw's order, renamed, a function's without the fill after it, and a placed block of data from the symbol it's placed
    by, so raw's names only do for a section that starts as raw's does."""
    ready, given = coff.Object(path), coff.Object(raw)
    if len(ready.sections) != len(given.sections):
        return {}

    def shifts(obj):
        found = collections.defaultdict(list)
        for symbol in obj.symbols.values():
            if symbol["section"] > 0 and symbol["storage"] in (coff.EXTERNAL, coff.STATIC):
                name = symbol["name"]
                for key in ((name,) if symbol["storage"] == coff.EXTERNAL else ()) + (f"__local_{given.stem}_{name}",):
                    if key in link_names:
                        found[symbol["section"] - 1].append(link_names[key] - symbol["value"])
                        break
        return found

    mine, theirs = shifts(ready), shifts(given)
    anchors, seen = {}, collections.Counter()
    for index, (section, original) in enumerate(zip(ready.sections, given.sections)):
        occurrence = seen[section["name"]]
        seen[section["name"]] += 1
        found = mine.get(index) or (theirs.get(index) if original["data"][:len(section["data"])] == section["data"]
                                    else None)
        if found:
            anchors[section["name"], occurrence] = collections.Counter(found).most_common(1)[0][0]
    return anchors


class Moves:
    """Where LINK put an address of ld's: a name's at that address if both maps have one, else the shift of the input
    section it's in (or just past the end of: a loop's end), else of the closest name before it both have."""

    def __init__(self, ld_names, link_names, placed):
        self.exact, self.every = {}, collections.defaultdict(set)
        for name, address in ld_names.items():
            if name in link_names:
                self.exact.setdefault(address, link_names[name])
                self.every[address].add(link_names[name])
        self.symbols = sorted(self.exact.items())
        self.placed = sorted(placed)
        self.starts = [start for start, _, _ in self.placed]

    def __call__(self, address, past=False):
        if address in self.exact:
            return self.exact[address]
        i = bisect.bisect_right(self.starts, address - past) - 1
        if i >= 0:
            start, size, anchor = self.placed[i]
            if start <= address < start + size + past:
                return anchor + address - start
        i = bisect.bisect_right(self.symbols, (address, 1 << 32)) - 1
        return address - self.symbols[i][0] + self.symbols[i][1] if i >= 0 else None

    def names(self, address):
        """Where LINK put each of the names ld has at this address: ld gives a function and its alias one address
        (config/aliases/), LINK each its own."""
        return self.every.get(address, ())

    def near(self, address, reach=0x100):
        """The shifts of the input sections a pointer to this address may have been built from: the one it's in and
        those within reach of it (an array indexed from before its start, a loop's end past it)."""
        i = max(bisect.bisect_right(self.starts, address - reach) - 1, 0)
        j = bisect.bisect_right(self.starts, address + reach)
        return {(anchor - start) & 0xffffffff for start, size, anchor in self.placed[i:j]
                if start + size + reach > address}


DIR32 = 6  # IMAGE_REL_I386_DIR32


def ld_rooms(path):
    """An ld map's rooms the script gives what has no section, a common (build.py's and libraries.py's): __placed_<x>
    and its size, as (address, size)."""
    found, previous = [], None
    with open(path, errors="replace") as f:
        for text in f:
            m = re.match(r"\s+0x([0-9a-f]+)\s+(\S+) = (\S.*)$", text)
            if not m:
                previous = None
                continue
            room = re.match(r"\((\S+) \+ 0x([0-9a-f]+)\)$", m[3])
            if m[2] == "." and previous and room and room[1] == previous[0] and int(room[2], 16):
                found.append((previous[1], int(room[2], 16)))
            previous = (m[2], int(m[1], 16)) if m[3] == "." else None
    return found


def check_nonmatching():
    """Whether LINK's non-matching exe is build.py --nonmatching's, moved: both link the same objects, so every input
    section ld placed has to be in LINK's image with the same bytes, but for pointers and relative branches to what
    moved with them (check-relocation.py's test, with each of ld's input sections found in LINK's image by a name both
    maps have). ld's import tables and thunks and the resources are each linker's own, and so is a library member LINK
    pulled and ld didn't."""
    ld_map = build.NONMATCHING_OUTPUT[:-4] + ".map"
    if not os.path.exists(build.NONMATCHING_OUTPUT) or not os.path.exists(ld_map):
        print("no build/gta_sa_nonmatching.exe to check against: run tools/build.py --nonmatching")
        return False
    _, ld_names, by_address = reference_map(ld_map)
    link_names = link_symbols(NONMATCHING_OUTPUT[:-4] + ".map")
    with open(INPUTS) as f:
        given = dict(line.rstrip("\n").split("\t") for line in f if line.strip())
    before, before_sections = image(build.NONMATCHING_OUTPUT)
    after, after_sections = image(NONMATCHING_OUTPUT)
    first = min(start for _, start, *_ in before_sections)
    last = max(start + max(size, raw) for _, start, size, raw, _ in before_sections)
    starts = sorted(by_address)
    # where LINK put each input section: by the names its object defines in it, else by a name at its start, else by
    # the first name inside it both maps have
    inputs = ld_inputs(ld_map) + [(".bss", None, address, size, None) for address, size in ld_rooms(ld_map)]
    placed, pending, anchors, seen = [], [], {}, collections.Counter()
    for section, input_section, address, size, path in inputs:
        anchor = None
        if path is not None:
            occurrence = seen[path, input_section]
            seen[path, input_section] += 1
            if section not in CHECKED + (".bss",) or path in SKIPPED or "/imports/" in path:
                continue
            if path not in anchors:
                raw = given.get(input_key(path))
                anchors[path] = section_anchors(os.path.join(ROOT, path), raw, link_names) if raw else {}
            anchor = anchors[path].get((input_section, occurrence))
        for at in [] if anchor is not None else \
                starts[bisect.bisect_left(starts, address):bisect.bisect_left(starts, address + size)]:
            name = next((n for n in by_address[at] if n in link_names), None)
            if name:
                anchor = link_names[name] - (at - address)
                break
        if anchor is None:
            pending.append((address, size, section, path))
        else:
            placed.append((address, size, anchor, section, path))
    # a section with no name LINK's map gives (a function's funclets, a file's static data) is where the pointers to it
    # say it is, if they all agree, and is then checked as the others are; again, for the sections only those reach
    unexplained, compared, losing, copies, orphans = [], set(), [], 0, 0
    inside = sorted((address, address + size) for section, _, address, size, _ in inputs
                    if section in CHECKED + (".bss",))
    inside_starts = [a for a, _ in inside]
    asm_data = sorted((address, address + size) for section, _, address, size, path in inputs
                      if section in (".rdata", ".data", ".bss") and path and re.match(r"build/obj/[0-9a-f]{8}", path))
    # what each pointer of a section of src/ is to, by its relocation in the readied object ld linked: a name and an
    # offset from it, which another copy of what it names, past its end too (a loop's end), is explained by
    targets = {}
    readied = collections.defaultdict(list)
    for section, input_section, address, size, path in inputs:
        if path and path.startswith(("build/src/", "build/src-nonmatching/")) and section in CHECKED:
            readied[path].append((input_section, address))
    for path, rows in readied.items():
        obj, seen_names = coff.Object(os.path.join(ROOT, path)), collections.Counter()
        by_name = collections.defaultdict(list)
        for index, section in enumerate(obj.sections):
            by_name[section["name"]].append(index)
        for input_section, address in rows:
            occurrence = seen_names[input_section]
            seen_names[input_section] += 1
            if occurrence >= len(by_name[input_section]):
                continue
            for offset, index, kind in obj.sections[by_name[input_section][occurrence]]["relocations"]:
                if kind == DIR32 and obj.symbols[index]["name"] in ld_names:
                    targets[address + offset] = ld_names[obj.symbols[index]["name"]]

    def orphan(address):
        i = bisect.bisect_right(inside_starts, address) - 1
        return i < 0 or address >= inside[i][1]

    def in_asm_data(address):
        if address is None:
            return False
        i = bisect.bisect_right(asm_data, (address, 1 << 32)) - 1
        return i >= 0 and address < asm_data[i][1]

    def same_bytes(address, moved, size=8):
        if not (first <= address < last and first <= moved < last):
            return False
        old, new = read_at(before, before_sections, address, size), read_at(after, after_sections, moved, size)
        return old is not None and old == new

    def placing(address, size, section, votes, moves):
        """Where the pointers to a section say it went: of the shifts they give and those of the sections near it,
        the one under which most of its bytes are LINK's, the most voted for of those (a .bss section has no bytes to
        tell them apart). A pointer to just past the end of the section before or before the start of the one after
        votes for its neighbour's shift."""
        counts = collections.Counter(moved for _, moved in votes)
        old = read_at(before, before_sections, address, size) if section != ".bss" else None

        def score(shift):
            new = read_at(after, after_sections, (address + shift) & 0xffffffff, size) if old is not None else None
            return sum(a == b for a, b in zip(old, new)) if new is not None else 0
        candidates = set(counts) | (moves.near(address, 0x10) if old is not None else set())
        return max(candidates, key=lambda shift: (score(shift), counts[shift], -shift))

    while True:
        moves = Moves(ld_names, link_names, [(address, size, anchor) for address, size, anchor, *_ in placed])
        pending.sort()
        pending_starts = [address for address, *_ in pending]

        def waiting(address):
            i = bisect.bisect_right(pending_starts, address) - 1
            return i if i >= 0 and address < pending[i][0] + pending[i][1] else None

        votes = collections.defaultdict(list)
        for address, size, anchor, section, path in placed:
            if section == ".bss" or address in compared:
                continue
            compared.add(address)
            old, new = read_at(before, before_sections, address, size), read_at(after, after_sections, anchor, size)
            if old is None or new is None:
                unexplained.append((section, address, path, "outside the image"))
                continue
            i = 0
            while i < size:
                if old[i] == new[i]:
                    i += 1
                    continue
                # a pointer that moved with what it points to first, then the rest: the bytes of one instruction's
                # pointer and the next's can read as a pointer to something else (HASP4's 402883)
                for strong, back in [(True, back) for back in range(4)] + [(False, back) for back in range(4)]:
                    at = i - back
                    if at < 0 or at + 4 > size:
                        continue
                    value, got = struct.unpack_from("<I", old, at)[0], struct.unpack_from("<I", new, at)[0]
                    target = (address + at + 4 + value) & 0xffffffff
                    moved_to = (anchor + at + 4 + got) & 0xffffffff
                    if (first <= value < last and (got in (moves(value), moves(value, True))
                                                   or got in moves.names(value))) or (
                            first <= target < last and (moves(target) == moved_to or moved_to in moves.names(target))):
                        pass
                    elif strong:
                        continue
                    elif first <= value < last and waiting(value) is not None:
                        votes[waiting(value)].append((value, (got - value) & 0xffffffff))
                    elif first <= target < last and waiting(target) is not None:
                        votes[waiting(target)].append((target, (moved_to - target) & 0xffffffff))
                    elif (first <= value < last and (got - value) & 0xffffffff in moves.near(value)) or (
                            first <= target < last and (moved_to - target) & 0xffffffff in moves.near(target)):
                        pass
                    elif (first <= value < last and orphan(value)) or (first <= target < last and orphan(target)):
                        # ld's link points where it put nothing (build.py --nonmatching gave a common no room once,
                        # and its labels of config/labels/ then fell on whatever ld put next: #3757)
                        orphans += 1
                    elif same_bytes(value, got) or same_bytes(target, moved_to) or (
                            first <= value < last and in_asm_data(value)) or in_asm_data(targets.get(address + at)):
                        # another copy of the data: ld links asm/'s copy of a file's data where asm/ still has it
                        # (docs/data-left.md), LINK the file's own definition
                        copies += 1
                    else:
                        continue
                    i = at + 4
                    break
                else:
                    unexplained.append((section, address + i, path, f"{old[i]:02x} became {new[i]:02x}"))
                    i += 1
        if not votes:
            break
        for index in sorted(votes, reverse=True):
            address, size, section, path = pending.pop(index)
            shift = placing(address, size, section, votes[index], moves)
            losing += [(value, moved) for value, moved in votes[index] if moved != shift]
            placed.append((address, size, (address + shift) & 0xffffffff, section, path))
    # a pointer that voted for another place than its section got is one to a neighbour of it: an array indexed from
    # before its start, a loop's end past it, both of which point into the section next to what they name
    moves = Moves(ld_names, link_names, [(address, size, anchor) for address, size, anchor, *_ in placed])
    conflicting = sum(1 for value, moved in losing if moved not in moves.near(value))
    print(f"{len(compared)} of ld's input sections of code and data found in LINK's image, by name or by what points "
          f"to them; {len(pending)} nothing points to")
    print(f"{copies} pointers go to another copy of the data (asm/'s in ld's link); {len(unexplained)} bytes differ with no pointer to "
          f"explain them, and {conflicting} pointers don't agree on where what they point to is")
    print(f"{orphans} pointers of ld's go where it put nothing")
    for path, count in collections.Counter(path for _, _, path, _ in unexplained).most_common(20):
        print(f"  {count} in {path}")
    ours = [row for row in unexplained if not row[2].startswith("build/obj/libraries/")]
    print(f"{len(ours)} of the bytes are in the game's, RenderWare's and asm/'s objects, the rest in library members "
          f"LINK pulls from the archives itself")
    for section, address, path, what in unexplained[:40]:
        print(f"  {section} {address:x} {path}: {what}")
    with open(UNEXPLAINED, "w") as f:
        f.write("".join(f"{section} {address:x} {path}: {what}\n" for section, address, path, what in unexplained))
    return not ours and not conflicting and not orphans


def check_matching(folders=(build.SRC_OBJ,), normal=True):
    """--matching: postlink.py's passes over LINK's link of the real objects, as build.py's main runs them over ld's:
    the compact exe, held to its sha256, and unless normal is False the normal exe, held to its sha256 and to the
    compact one outside the SecuROM pass's slots. Whether they pass. folders: where the SecuROM pass finds the objects LINK linked, to size
    their code (build.py's, or an IDE's with --compiled)."""
    import postlink
    import securom

    rewritten = securom.linked(securom.read_table())
    compact = build.read_original()
    matches = True
    try:
        # folders: where link_layout finds the objects of the functions the SecuROM pass rewrites, as --compare
        failed = postlink.run(OUTPUT, OUTPUT[:-4] + ".map", MATCHING_ORIGINAL, rewritten, compact, folders=list(folders))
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
    postlink.run(OUTPUT, OUTPUT[:-4] + ".map", MATCHING_NORMAL, None)
    problems, inside, touched = postlink.check_normal(
        MATCHING_NORMAL, MATCHING_ORIGINAL, postlink.securom_slots(OUTPUT[:-4] + ".map", rewritten, list(folders)))
    for problem in problems:
        print(problem)
    if problems:
        print(f"{os.path.relpath(MATCHING_NORMAL, ROOT)} isn't {os.path.relpath(MATCHING_ORIGINAL, ROOT)}'s bytes "
              "outside the SecuROM pass's slots")
        return False
    print(f"{os.path.relpath(MATCHING_NORMAL, ROOT)} is {os.path.relpath(MATCHING_ORIGINAL, ROOT)}'s bytes but in "
          f"{touched} of the SecuROM pass's {len(rewritten)} slots ({inside} bytes)")
    if build.compare(MATCHING_NORMAL, build.NORMAL_TARGET, lambda: None):
        print(f"{os.path.relpath(MATCHING_NORMAL, ROOT)} matches {os.path.relpath(build.NORMAL_TARGET, ROOT)}")
        return matches
    return False


def main():
    if "--matching" in sys.argv and "--only-link" in sys.argv:
        # the IDE's link step: the checked-in response file and the objects of asm/ build.py assembled, no map
        if not os.path.isdir(build.OBJ):
            sys.exit("run tools/build.py first: this links the objects of asm/ it assembles")
    elif not os.path.exists(MAP) or os.path.exists(build.DOESNT_MATCH):
        sys.exit("run tools/build.py first: this links its objects, and it has to match")
    if "--check-response" in sys.argv or "--write-response" in sys.argv:
        if not check_response(write="--write-response" in sys.argv):
            sys.exit(1)
        return
    # --fixes: GTA_FIXES in the non-matching build's compiles (build.py's FIXES)
    build.fixes_requested(sys.argv)
    compiled = None
    if "--compiled" in sys.argv:
        at = sys.argv.index("--compiled") + 1
        if at == len(sys.argv) or "--check" in sys.argv:
            sys.exit("--compiled takes a folder, and --check compares build.py's own objects, not those")
        if "--nonmatching" not in sys.argv and "--matching" not in sys.argv:
            sys.exit("--compiled goes with --nonmatching or --matching")
        # as an IDE gives it, with backslashes, from the root
        folder = sys.argv[at].replace("\\", "/")
        compiled = folder if os.path.isabs(folder) else os.path.join(ROOT, *folder.split("/"))
    if "--nonmatching" in sys.argv:
        link(nonmatching=True, loose="--objects" in sys.argv, compiled_folder=compiled)
        # its symbols file, from its own map (#4750)
        import linksymbols

        if not linksymbols.run(NONMATCHING_OUTPUT):
            sys.exit(1)
        if "--check" in sys.argv and not check_nonmatching():
            sys.exit(1)
        # and that the matching link's checked-in order is still the one build.py's layout gives (#4816)
        if "--check" in sys.argv and not compiled and not check_response():
            sys.exit(1)
        return
    if "--matching" in sys.argv:
        if any(flag in sys.argv for flag in ("--emulate-order", "--emulate-copies", "--order-file", "--compare")):
            sys.exit("--matching links the real objects as they are: it takes none of the measurement's flags")
        only_link, only_passes = "--only-link" in sys.argv, "--only-passes" in sys.argv
        if (only_link or only_passes) and not compiled or only_link and only_passes:
            sys.exit("--only-link and --only-passes are --matching --compiled's two steps, one at a time")
        if "--objects" in sys.argv:
            sys.exit("--matching links from link/gta_sa.rsp, which has RenderWare's archives: --objects is the "
                     "measurement's")
        if not only_passes:
            link_response(compiled)
        if only_link:
            return
        if not os.path.exists(OUTPUT):
            sys.exit(f"{os.path.relpath(OUTPUT, ROOT)} is missing: link it first (--only-link)")
        # an IDE's objects are in a folder per project below DIR
        folders = [build.SRC_OBJ] if not compiled else sorted(
            {here for here, _, names in os.walk(compiled) if any(name.lower().endswith(".obj") for name in names)})
        if not check_matching(folders, normal="--compact" not in sys.argv):
            print("doesn't match")
            sys.exit(1)
        # their symbols files: the matching build's, from build/obj/gta_sa.map and what it placed (#4750)
        import linksymbols

        exes = [MATCHING_ORIGINAL] + ([] if "--compact" in sys.argv else [MATCHING_NORMAL])
        if not all([linksymbols.run(exe, linksymbols.LD_MAP) for exe in exes]):
            sys.exit("the exes match, but their symbols files weren't written")
        print("matches")
        return
    copies = "--emulate-copies" in sys.argv
    if copies and "--emulate-order" not in sys.argv:
        sys.exit("--emulate-copies goes with --emulate-order: it leaves sections out of the objects that reorders")
    link("--emulate-order" in sys.argv, "--order-file" in sys.argv, loose="--objects" in sys.argv, copies=copies)
    if "--compare" in sys.argv:
        compare()
        source_order()
        import postlink
        import securom
        rewritten = securom.linked(securom.read_table())
        postlink.run(OUTPUT, OUTPUT[:-4] + ".map", PASSED, rewritten, folders=[build.SRC_OBJ], keep_going=True,
                     header=False)
        section_drift(PASSED)
        drift_points(OUTPUT[:-4] + ".map")
        postlink.run(OUTPUT, OUTPUT[:-4] + ".map", WHOLE, rewritten, folders=[build.SRC_OBJ], keep_going=True)
        whole_file(WHOLE)
        residue(WHOLE, copy_order(OUTPUT[:-4] + ".map"))


if __name__ == "__main__":
    main()
