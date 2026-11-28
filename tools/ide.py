#!/usr/bin/env python3
"""What the IDE projects in ide/ run for Build, Rebuild and Clean (ide/README.md, #3740).

usage: ide.py build|rebuild|clean Matching|NonMatching [--compiled DIR]
       ide.py link|postlink Matching --compiled DIR

- **Matching** is tools/build.py: both executables, which have to be byte-identical to their targets. It ends in
  `matches`, or names the functions that differ, each as an error on its source file.
- **NonMatching** is tools/build.py --nonmatching and then tools/link7.py --nonmatching: everything in src/, drafts
  included, linked by ld and then by VS.NET 2002's LINK 7.0 with no fixed placement, into
  build/link7/gta_sa_nonmatching.exe. Nothing is compared. link7.py takes the objects' order from the matching
  build's map (build/obj/gta_sa.map), so the Matching configuration has to have been built once in the tree.
- With build.LINK7_BY_DEFAULT True (#3736), build.py links with LINK 7.0, so Matching does too, and NonMatching is
  build.py --nonmatching alone, which is LINK's link then; neither needs GNU ld.
- **NonMatching --compiled DIR** is VS.NET 2002's (ide/vs2002/, #3739): its game and renderware projects have
  compiled src/ into DIR themselves, so it's only tools/link7.py --nonmatching --compiled DIR, LINK 7.0 linking those
  objects. GNU ld isn't needed for it, only the Matching build's map. Clean removes only the link's output: the
  projects clean their own objects.
- **Matching --compiled DIR** is VS.NET 2002's matching build (ide/vs2002/'s MatchingLink7, which is its Matching once
  build.LINK7_BY_DEFAULT is True; #3739): its projects have compiled src/ into DIR without NONMATCHING, and `link` is
  tools/link7.py --matching --compiled DIR --only-link, LINK 7.0's link of those objects as link7.py --matching links
  build.py's (the project's custom build step), and `postlink` is --only-passes, postlink.py's passes on that link for
  both exes, each held to its sha256 (its post-build step); build is both. As for NonMatching, the objects' order is
  a matching build's map's, and that build has to have matched (link7.py says so otherwise).

Output is passed through as it comes, with GTASA_FULL_OUTPUT set so that cl's and LINK's messages aren't cut
(they're already in the `file(line) : error C2065: ...` form an IDE's error list reads), and the build's own failures
are written in that form too: `<source> : error GTASA0002: <address> <name>: <n> bytes differ ...` for a function
that doesn't match, `build.py : error GTASA0001: ...` and the like for the rest (ide/README.md has the codes). The exit
code is nonzero when anything failed, and the prerequisites are checked first (missing).

Clean removes what the configuration's build writes (the executables, maps, objects and links), not the content-keyed
compile cache in build/compiled, which can't be stale (tools/verify-cache.py), so Rebuild only recompiles what changed;
delete build/ for a build from nothing. Matching's Clean takes build/obj with it, which NonMatching's link needs again.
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
sys.path.insert(0, TOOLS)
import build  # noqa: E402

CONFIGURATIONS = {
    "Matching": [["build.py"]],
    "NonMatching": [["build.py", "--nonmatching"], ["link7.py", "--nonmatching"]],
}
if build.LINK7_BY_DEFAULT:
    # build.py --nonmatching is LINK's link then (#3736), and there's no ld link to follow it with
    CONFIGURATIONS["NonMatching"] = [["build.py", "--nonmatching"]]
# what each configuration's build writes, relative to build/
CLEANED = {
    "Matching": ["gta_sa.exe", "gta_sa_original.exe", "obj", "src", "src-od", "doesnt-match", "link-failed"],
    "NonMatching": ["gta_sa_nonmatching.exe", "gta_sa_nonmatching.map", "src-nonmatching", "src-od-nonmatching",
                    "link7/gta_sa_nonmatching.exe", "link7/gta_sa_nonmatching.map", "link7/nonmatching"],
}
if build.LINK7_BY_DEFAULT:
    # LINK's link of the matching build, which postlink.py's passes make the two exes from
    CLEANED["Matching"] += ["link7/gta_sa.exe", "link7/gta_sa.map"]
# what a link of an IDE's objects writes (--compiled)
CLEANED_COMPILED = {
    "Matching": ["link7/gta_sa.exe", "link7/gta_sa.map", "link7/gta_sa_original.exe", "link7/gta_sa_patched.exe"],
    "NonMatching": ["link7/gta_sa_nonmatching.exe", "link7/gta_sa_nonmatching.map"],
}
# a link of an IDE's objects (--compiled), by action: link7.py's arguments, each a step, with --compiled DIR after them
COMPILED_STEPS = {
    "NonMatching": {"build": [["--nonmatching"]]},
    "Matching": {"build": [["--matching", "--only-link"], ["--matching", "--only-passes"]],
                 "link": [["--matching", "--only-link"]], "postlink": [["--matching", "--only-passes"]]},
}
# build.py's compare(): the image that doesn't match, and then each differing function or section (describe_offsets)
DOESNT_MATCH = re.compile(r"^\S+ doesn't match \S+, sha256 ")
DIFFERS = re.compile(r"^  ([0-9a-f]{6,8}) (.+): (\d+) bytes$")
PLACE_DIFFERS = re.compile(r"^  (.+): (\d+) bytes$")
# messages already in the form an error list reads: cl's, ML's, LINK's, rc's
CANONICAL = re.compile(r"^(.+?)(\(\d+(,\d+)?\))? ?: (fatal )?(error|warning) [A-Z]+\d+")
LD_ERROR = re.compile(r"(undefined reference to|multiple definition of|cannot find|section .* overlaps)")
LINKER = "i686-w64-mingw32-ld"
# where MSYS2's mingw-w64-cross-mingw32-binutils puts the linker, and the folder of the msys-2.0.dll it needs
# (docs/decompiling.md, "On Windows, without devenv"): added to the PATH of the build's own if the PATH hasn't it
MSYS2 = [r"C:\msys64\opt\bin", r"C:\msys64\usr\bin"]
# what the deps zip unpacks (tools/package-deps.py), one file each that the build can't do without
DEPS = [("deps/vc7/BIN/CL.EXE", "VS.NET 2002's cl 13"), ("deps/vc6/BIN/CL.EXE", "VC6 SP5's cl, RenderWare's"),
        ("deps/dx90bsdk/sdk/Include/d3d9.h", "the DirectX 9.0b SDK"),
        ("deps/rw36/RW36/Graphics/rwsdk/include/d3d9", "the RenderWare 3.6 SDK"),
        ("deps/oggvorbis-win32sdk-1.0.1/lib/vorbisfile.lib", "the Ogg Vorbis SDK"),
        ("deps/eax40/include/eax.h", "the EAX 4.0 SDK's eax.h"),
        ("deps/eax-unified/lib/eax.lib", "Creative's EAX Unified eax.lib")]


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
            problems.append(error("deps", 6, f"{path} is missing ({what}): unzip the deps zip "
                                             "(tools/package-deps.py) in the repository's root"))
    if not compiled and not build.LINK7_BY_DEFAULT and not shutil.which(LINKER, path=env.get("PATH")):
        problems.append(error("ld", 7, f"{LINKER} isn't on the PATH: on Windows, MSYS2's "
                                       "`pacman -S mingw-w64-cross-mingw32-binutils` (ide/README.md)"))
    if configuration == "Matching" and action != "link":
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
        if " : error " in shown or " : fatal error " in shown:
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
    if (configuration == "NonMatching" or compiled) and not os.path.exists(REFERENCE_MAP):
        problems.append(error("link7.py", 5, "build/obj/gta_sa.map is missing: build the Matching configuration once "
                                             "first (ide.cmd build Matching, which is tools/build.py), as link7.py "
                                             "takes the objects' order from its map"))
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
    if configuration == "NonMatching":
        print(f"built {os.path.join('build', 'link7', 'gta_sa_nonmatching.exe')}")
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
