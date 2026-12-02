#!/usr/bin/env python3
"""What the IDE projects in ide/ run for Build, Rebuild and Clean (ide/README.md, #3740).

usage: ide.py build|rebuild|clean Compact|NormalMatching|NormalX32|Modern|ModernOpt [--compiled DIR]
       ide.py link|postlink Compact|NormalMatching --compiled DIR

- **Compact** is tools/build.py --compact: the compact exe, build/gta_sa.exe, the SecuROM-matching build, which has to
  be the game's compact exe byte for byte (config/gta_sa.sha256). It ends in `matches`, or names the functions that
  differ, each as an error on its source file. It has no other configuration.
- **NormalMatching** is tools/build.py: the normal exe, build/gta_sa_normal.exe, the same link with no SecuROM pass,
  held to config/gta_sa_normal.sha256 and to the compact exe outside the pass's slots, so it makes the compact exe
  too. Normal's other configuration is NormalX32; a 64-bit one (x64) is for later and isn't here (#4421).
- **NormalX32** (the non-matching build, which was NonMatching) is tools/link7.py --nonmatching: everything in src/,
  drafts included, linked by VS.NET 2002's LINK 7.0 with no fixed placement, into build/link7/gta_sa_nonmatching.exe.
  Nothing is compared. link7.py takes the objects' order from the matching build's map (build/obj/gta_sa.map), so
  Compact or NormalMatching has to have been built once in the tree. It isn't build.py --nonmatching's ld link first:
  that one places each section by config/, so it refuses what isn't there (a new function, global or file), which
  LINK takes (nx1, 2026-12-01). build.py --nonmatching stays a gate (with link7.py --nonmatching --check).
- **Modern** and **ModernOpt** (#4713, the NMake projects only) are tools/modern.py --link and --link --opt: every
  file of src/ compiled by clang and linked by lld-link into build/modern/gta_sa.exe (-O0, for the debugger) or
  build/modern-opt/gta_sa.exe (-O2), each with its PDB, with D3D9, OpenGL and Vulkan where their headers are found
  (ide/README.md). clang and lld-link are LLVM's (its Windows installer's, found in its folder when they aren't on the
  PATH; or GTASA_CLANG and GTASA_LLD_LINK). They take the objects' order and the resources from a matching build, so
  Compact or NormalMatching has to have been built once. modern.py runs with --verbose, so that a file that doesn't
  compile has its diagnostics in the error list (clang's in cl's form, `file(line,col): error: ...`). Clean removes
  build/modern or build/modern-opt: modern.py has no compile cache, each build compiles everything.
- With build.LINK7_BY_DEFAULT True (#3736), build.py links with LINK 7.0, so Compact and NormalMatching do too, and
  NormalX32 is build.py --nonmatching alone, which is LINK's link then; none needs GNU ld. Before that, GTASA_LINK7=1
  in the environment makes Compact and NormalMatching build.py --link7 (for a machine without GNU ld): they end in
  `doesn't match` until LINK's function order is the original's (#3750), but write the map and resources the other
  configurations need.
- **NormalX32 --compiled DIR** is VS.NET 2002's (ide/vs2002/, #3739): its game and renderware projects have
  compiled src/ into DIR themselves, so it's only tools/link7.py --nonmatching --compiled DIR, LINK 7.0 linking those
  objects. GNU ld isn't needed for it, only a matching build's map (Compact's or NormalMatching's). Clean removes
  only the link's output: the projects clean their own objects.
- **Compact --compiled DIR** and **NormalMatching --compiled DIR** are VS.NET 2002's matching builds (ide/vs2002/'s
  CompactLink7 and NormalMatchingLink7, which are its Compact and NormalMatching once build.LINK7_BY_DEFAULT is True;
  #3739): its projects have compiled src/ into DIR without NONMATCHING, and `link` is tools/link7.py --matching
  --compiled DIR --only-link, LINK 7.0's link of those objects as link7.py --matching links build.py's (the project's
  custom build step), and `postlink` is --only-passes, postlink.py's passes on that link (its post-build step):
  Compact's with --compact, for the compact exe alone, NormalMatching's for both exes, each checked as build.py checks
  it; build is both. As for NormalX32, the objects' order is a matching build's map's, and that build has to have
  matched (link7.py says so otherwise).

Output is passed through as it comes, with GTASA_FULL_OUTPUT set so that cl's and LINK's messages aren't cut
(they're already in the `file(line) : error C2065: ...` form an IDE's error list reads), and the build's own failures
are written in that form too: `<source> : error GTASA0002: <address> <name>: <n> bytes differ ...` for a function
that doesn't match, `build.py : error GTASA0001: ...` and the like for the rest (ide/README.md has the codes). The exit
code is nonzero when anything failed, and the prerequisites are checked first (missing).

Clean removes what the configuration's build writes (the executables, maps, objects and links), not the content-keyed
compile cache in build/compiled, which can't be stale (tools/verify-cache.py), so Rebuild only recompiles what changed;
delete build/ for a build from nothing. Compact's and NormalMatching's Clean take build/obj with them, which NormalX32's
link needs again.
"""
import csv
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BUILD = os.path.join(ROOT, "build")
TOOLS = os.path.join(ROOT, "tools")
MATCHED = os.path.join(ROOT, "config", "matched")
REFERENCE_MAP = os.path.join(BUILD, "obj", "gta_sa.map")
REFERENCE_RESOURCES = os.path.join(BUILD, "rsrc", "gta_sa.res")
sys.path.insert(0, TOOLS)
import build  # noqa: E402
from link7 import pdb_flags as link7_pdb_flags  # noqa: E402

CONFIGURATIONS = {
    "Compact": [["build.py", "--compact"]],
    "NormalMatching": [["build.py"]],
    # LINK's link alone: build.py --nonmatching's ld link places by config/, and refuses code config/ hasn't got
    "NormalX32": [["link7.py", "--nonmatching"]],
    # the clang-built exe (#4713)
    "Modern": [["modern.py", "--link", "--verbose"]],
    "ModernOpt": [["modern.py", "--link", "--opt", "--verbose"]],
}
# the configurations of the clang-built exe, which need LLVM, and a matching build's map and resources
MODERN = {"Modern": "build/modern/gta_sa.exe", "ModernOpt": "build/modern-opt/gta_sa.exe"}
# the configurations of the matching build, which compile src/ as build.py's matching build does
MATCHING = ("Compact", "NormalMatching")
# GTASA_LINK7=1 links Compact and NormalMatching with LINK 7.0 before the switch (build.py --link7), for a machine
# without GNU ld: they end in `doesn't match` until LINK's function order is the original's (#3750), but they write
# the map and resources NormalX32, Modern and ModernOpt need (#4713)
LINK7 = build.LINK7_BY_DEFAULT or os.environ.get("GTASA_LINK7", "") not in ("", "0")
if LINK7 and not build.LINK7_BY_DEFAULT:
    for configuration in ("Compact", "NormalMatching"):
        CONFIGURATIONS[configuration] = [CONFIGURATIONS[configuration][0] + ["--link7"]]
if build.LINK7_BY_DEFAULT:
    # build.py --nonmatching is LINK's link then (#3736), and there's no ld link to follow it with
    CONFIGURATIONS["NormalX32"] = [["build.py", "--nonmatching"]]
# what each configuration's build writes, relative to build/
# LINK's PDB, named so that its path from the repository is 80 characters (link7.pdb_flags)
PDB = {stem: "link7/" + link7_pdb_flags(stem)[1][len("/PDB:"):] for stem in ("gta_sa", "gta_sa_nonmatching")}
CLEANED = {
    "Compact": ["gta_sa.exe", "gta_sa_original.exe", "gta_sa.symbols.txt", "obj", "src", "src-od", "doesnt-match",
                "link-failed"],
    "NormalMatching": ["gta_sa.exe", "gta_sa_original.exe", "gta_sa_normal.exe", "gta_sa.symbols.txt",
                       "gta_sa_normal.symbols.txt", "obj", "src", "src-od", "doesnt-match", "link-failed"],
    "NormalX32": ["gta_sa_nonmatching.exe", "gta_sa_nonmatching.map", "src-nonmatching", "src-od-nonmatching",
                  "link7/gta_sa_nonmatching.exe", "link7/gta_sa_nonmatching.map",
                  "link7/gta_sa_nonmatching.symbols.txt", PDB["gta_sa_nonmatching"], "link7/nonmatching"],
    "Modern": ["modern"],
    "ModernOpt": ["modern-opt"],
}
if LINK7:
    # LINK's link of the matching build, which postlink.py's passes make the two exes from
    for configuration in MATCHING:
        CLEANED[configuration] += ["link7/gta_sa.exe", "link7/gta_sa.map", PDB["gta_sa"]]
# what a link of an IDE's objects writes (--compiled)
CLEANED_COMPILED = {
    "Compact": ["link7/gta_sa.exe", "link7/gta_sa.map", PDB["gta_sa"], "link7/gta_sa_original.exe"],
    "NormalMatching": ["link7/gta_sa.exe", "link7/gta_sa.map", PDB["gta_sa"], "link7/gta_sa_original.exe",
                       "link7/gta_sa_normal.exe"],
    "NormalX32": ["link7/gta_sa_nonmatching.exe", "link7/gta_sa_nonmatching.map", "link7/gta_sa_nonmatching.symbols.txt",
                  PDB["gta_sa_nonmatching"]],
}
# a link of an IDE's objects (--compiled), by action: link7.py's arguments, each a step, with --compiled DIR after them
COMPILED_STEPS = {
    "NormalX32": {"build": [["--nonmatching"]]},
    "Compact": {"build": [["--matching", "--only-link"], ["--matching", "--only-passes", "--compact"]],
                "link": [["--matching", "--only-link"]], "postlink": [["--matching", "--only-passes", "--compact"]]},
    "NormalMatching": {"build": [["--matching", "--only-link"], ["--matching", "--only-passes"]],
               "link": [["--matching", "--only-link"]], "postlink": [["--matching", "--only-passes"]]},
}
# build.py's compare(): the image that doesn't match, and then each differing function or section (describe_offsets)
DOESNT_MATCH = re.compile(r"^\S+ doesn't match \S+, sha256 ")
DIFFERS = re.compile(r"^  ([0-9a-f]{6,8}) (.+): (\d+) bytes$")
PLACE_DIFFERS = re.compile(r"^  (.+): (\d+) bytes$")
# messages already in the form an error list reads: cl's, ML's, LINK's, rc's
CANONICAL = re.compile(r"^(.+?)(\(\d+(,\d+)?\))? ?: (fatal )?(error|warning) [A-Z]+\d+")
# clang's with -fdiagnostics-format=msvc (modern.py's): `file(line,col): error: text`, which the error list reads too
CLANG_ERROR = re.compile(r"^.+?\(\d+(,\d+)?\) ?: (fatal )?error: ")
LD_ERROR = re.compile(r"(undefined reference to|multiple definition of|cannot find|section .* overlaps)")
LINKER = "i686-w64-mingw32-ld"
# where MSYS2's mingw-w64-cross-mingw32-binutils puts the linker, and the folder of the msys-2.0.dll it needs
# (docs/decompiling.md, "On Windows, without devenv"): added to the PATH of the build's own if the PATH hasn't it
MSYS2 = [r"C:\msys64\opt\bin", r"C:\msys64\usr\bin"]
# what deps/ has to hold (README.md, "Getting started")
DEPS = build.DEPS


def error(origin, code, text):
    return f"{origin} : error GTASA{code:04d}: {text}"


def environment():
    """The build's environment: the IDE's, with MSYS2's linker found if it's where MSYS2 puts it."""
    env = dict(os.environ, GTASA_FULL_OUTPUT="1", PYTHONUNBUFFERED="1", PYTHONIOENCODING="utf-8")
    if sys.platform == "win32" and not shutil.which(LINKER):
        found = [folder for folder in MSYS2 if os.path.isdir(folder)]
        if found:
            # last, so that nothing of MSYS2's (its cmd, its python) takes the place of Windows' own
            env["PATH"] = os.pathsep.join([env.get("PATH", "")] + found)
    return env


def missing(configuration, env, compiled=None, action="build"):
    """What the build needs and doesn't have, as errors: deps/, the linker (not for a link of compiled objects),
    capstone for the SecuROM pass."""
    problems = []
    for path, what in DEPS:
        if not os.path.exists(os.path.join(ROOT, *path.split("/"))):
            problems.append(error("deps", 6, f"{path} is missing ({what}): README.md's \"Getting started\" "
                                             "says where it comes from (the deps zip, tools/fetch-deps.py, or your own)"))
    if not compiled and configuration in MATCHING and not LINK7 \
            and not shutil.which(LINKER, path=env.get("PATH")):
        problems.append(error("ld", 7, f"{LINKER} isn't on the PATH: on Windows, MSYS2's "
                                       "`pacman -S mingw-w64-cross-mingw32-binutils`, or set GTASA_LINK7=1 for "
                                       "LINK 7.0's link, which doesn't match yet (ide/README.md)"))
    if configuration in MODERN:
        import vc7
        clang = os.environ.get("GTASA_CLANG") or vc7.llvm_tool("clang")
        lld = os.environ.get("GTASA_LLD_LINK") or vc7.llvm_tool("lld-link", clang)
        for tool, found in (("clang", clang), ("lld-link", lld)):
            if not found:
                problems.append(error(tool, 9, f"no {tool}: install LLVM (llvm.org's Windows installer, which this "
                                               f"finds in its own folder), or put it on the PATH, or give "
                                               f"GTASA_{tool.upper().replace('-', '_')} (ide/README.md)"))
    if configuration in MATCHING and action != "link":
        check = subprocess.run([sys.executable, "-c", "import capstone"], capture_output=True)
        if check.returncode:
            problems.append(error("python", 8, f"capstone isn't installed for {sys.executable}: "
                                               "`python -m pip install capstone`"))
    return problems


def sources_by_address():
    found = {}
    for folder, _, names in os.walk(MATCHED):
        for name in names:
            if name.endswith(".csv"):
                with open(os.path.join(folder, name), newline="") as f:
                    for row in csv.DictReader(f):
                        found[int(row["address"], 16)] = row["source"]
    return found


def translate(line, state):
    """The line as the IDE should see it."""
    if DOESNT_MATCH.match(line):
        state["differs"] = True
        return error("build.py", 1, line)
    m = DIFFERS.match(line) if state.get("differs") else None
    place = PLACE_DIFFERS.match(line) if state.get("differs") else None
    if m or place:
        if m:
            if "sources" not in state:
                state["sources"] = sources_by_address()
            source = state["sources"].get(int(m[1], 16))
            origin = os.path.normpath(os.path.join(ROOT, source)) if source else "build.py"
            shown = error(origin, 2, f"{m[1]} {m[2]}: {m[3]} bytes differ from the original")
        else:
            # data, or the headers: no function, so no file to go to
            shown = error("build.py", 2, f"{place[1]}: {place[2]} bytes differ from the original")
        # both executables name the same places: the error list needs each once
        if shown in state.setdefault("named", set()):
            return line
        state["named"].add(shown)
        return shown
    if not CANONICAL.match(line) and LD_ERROR.search(line):
        return error("ld", 3, line)
    return line


def run(script, args, env):
    """Runs one of tools/' scripts, passing its output through translated, and returns its exit code."""
    command = [sys.executable, os.path.join(TOOLS, script), *args]
    print(" ".join([os.path.join("tools", script), *args]), flush=True)
    process = subprocess.Popen(command, cwd=ROOT, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                               text=True, encoding="utf-8", errors="replace")
    state, last, errors = {}, "", 0
    for line in process.stdout:
        line = line.rstrip("\r\n")
        shown = translate(line, state)
        print(shown, flush=True)
        if " : error " in shown or " : fatal error " in shown or CLANG_ERROR.match(shown):
            errors += 1
        if line.strip():
            last = shown
    code = process.wait()
    if code and not errors:
        # nothing said what failed: sys.exit's message, or a traceback's last line, is the error
        print(error(script, 4, last or f"exited with {code}"), flush=True)
    return code


def clean(configuration, compiled=None):
    for path in CLEANED_COMPILED[configuration] if compiled else CLEANED[configuration]:
        full = os.path.join(BUILD, *path.split("/"))
        if os.path.isdir(full):
            shutil.rmtree(full)
        elif os.path.exists(full):
            os.remove(full)
    print(f"cleaned {configuration}")
    return 0


def build_configuration(configuration, compiled=None, action="build"):
    env = environment()
    problems = missing(configuration, env, compiled, action)
    if configuration in MODERN and not (os.path.exists(REFERENCE_MAP) and os.path.exists(REFERENCE_RESOURCES)):
        problems.append(error("modern.py", 5, "build/obj/gta_sa.map or build/rsrc/gta_sa.res is missing: build the "
                                              "Compact configuration once first (ide.cmd build Compact), as "
                                              "modern.py takes the objects' order and the resources from it"))
    # NormalX32 takes its order from the matching build's map; the Link7 configurations link from link/gta_sa.rsp
    if configuration == "NormalX32" and not os.path.exists(REFERENCE_MAP):
        problems.append(error("link7.py", 5, "build/obj/gta_sa.map is missing: build the Compact configuration once "
                                             "first (ide.cmd build Compact, which is tools/build.py --compact), as "
                                             "link7.py takes the objects' order from its map"))
    for problem in problems:
        print(problem, flush=True)
    if problems:
        return 1
    if compiled:
        steps = [["link7.py", *args, "--compiled", compiled] for args in COMPILED_STEPS[configuration][action]]
    else:
        steps = CONFIGURATIONS[configuration]
    for script, *args in steps:
        code = run(script, args, env)
        if code:
            return code
    if configuration == "NormalX32":
        print(f"built {os.path.join('build', 'link7', 'gta_sa_nonmatching.exe')}")
    if configuration in MODERN:
        print(f"built {os.path.join(*MODERN[configuration].split('/'))}")
    return 0


def main():
    args = sys.argv[1:]
    compiled = None
    if len(args) == 4 and args[2] == "--compiled" and args[1] in COMPILED_STEPS:
        compiled = args[3]
        args = args[:2]
    # link and postlink are a link of an IDE's objects' steps, one at a time
    steps = COMPILED_STEPS[args[1]] if compiled else {}
    if len(args) != 2 or args[0] not in ("rebuild", "clean", *steps, "build") or args[1] not in CONFIGURATIONS:
        sys.exit(__doc__.split("\n\n")[1])
    action, configuration = args
    code = 0
    if action in ("clean", "rebuild"):
        code = clean(configuration, compiled)
    if action != "clean":
        code = build_configuration(configuration, compiled, "build" if action == "rebuild" else action)
    sys.exit(code)


if __name__ == "__main__":
    main()
