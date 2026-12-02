#!/usr/bin/env python3
"""What the IDE projects in ide/ run for their Matching configuration's Build, Rebuild and Clean (ide/README.md, #3740,
#4839).

usage: ide.py build|rebuild|clean Matching [--compiled DIR]
       ide.py link|postlink Matching --compiled DIR

The projects' other configuration, Normal, runs nothing of this: Visual Studio compiles and links it itself.

- **Matching** is tools/build.py's matching build linked by VS.NET 2002's LINK 7.0, the objective of #3736:
  build.py --link7 until build.LINK7_BY_DEFAULT is True, build.py then. Its tools are deps/'s: cl 13 for the game, VC6
  SP5 for RenderWare, ML 7, LINK 7.0, so no GNU ld (MSYS2) is needed. It makes the compact exe, build/gta_sa.exe
  (config/gta_sa.sha256), and the normal one, build/gta_sa_normal.exe (config/gta_sa_normal.sha256), and ends in
  `matches`, or names the functions that differ, each as an error on its source file. Until LINK 7.0's link matches
  (the function order, #3750) it ends in `doesn't match`: that's the link, not the projects.
- **Matching --compiled DIR** is VS.NET 2002's (ide/vs2002/, #3739): its projects have compiled src/ into DIR
  without NONMATCHING, and `link` is tools/link7.py --matching --compiled DIR --only-link, LINK 7.0's link of those
  objects as link7.py --matching links build.py's (the project's custom build step), and `postlink` is
  --only-passes, postlink.py's passes on that link (its post-build step), for both exes, each checked as build.py
  checks it; build is both. LINK is given the checked-in response file, link/gta_sa.rsp (#4816), with the objects of
  asm/ build.py assembles, so build.py has to have been run once in the tree (link7.py says so otherwise).

Output is passed through as it comes, with GTASA_FULL_OUTPUT set so that cl's and LINK's messages aren't cut
(they're already in the `file(line) : error C2065: ...` form an IDE's error list reads), and the build's own failures
are written in that form too: `<source> : error GTASA0002: <address> <name>: <n> bytes differ ...` for a function
that doesn't match, `build.py : error GTASA0001: ...` and the like for the rest (ide/README.md has the codes). The exit
code is nonzero when anything failed, and the prerequisites are checked first (missing).

Clean removes what the build writes (the executables, maps, objects and links), not the content-keyed compile cache in
build/compiled, which can't be stale (tools/verify-cache.py), so Rebuild only recompiles what changed; delete build/
for a build from nothing.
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
sys.path.insert(0, TOOLS)
import build  # noqa: E402
from link7 import pdb_flags as link7_pdb_flags  # noqa: E402

MATCHING = "Matching"
# build.py with LINK 7.0's link (#3736): --link7 until it's build.py's own
CONFIGURATIONS = {MATCHING: [["build.py"] + ([] if build.LINK7_BY_DEFAULT else ["--link7"])]}
# LINK's PDB, named so that its path from the repository is 80 characters (link7.pdb_flags)
PDB = "link7/" + link7_pdb_flags("gta_sa")[1][len("/PDB:"):]
# what the build writes, relative to build/: build.py's objects, LINK's link of them, postlink.py's two exes and the
# symbols files (linksymbols.py)
CLEANED = {MATCHING: ["gta_sa.exe", "gta_sa_original.exe", "gta_sa_normal.exe", "gta_sa.symbols.txt",
                      "gta_sa_normal.symbols.txt", "obj", "src", "src-od", "doesnt-match", "link-failed",
                      "link7/gta_sa.exe", "link7/gta_sa.map", PDB]}
# what a link of an IDE's objects writes (--compiled)
CLEANED_COMPILED = {MATCHING: ["link7/gta_sa.exe", "link7/gta_sa.map", PDB, "link7/gta_sa_original.exe",
                               "link7/gta_sa_normal.exe", "link7/gta_sa_original.symbols.txt",
                               "link7/gta_sa_normal.symbols.txt"]}
# a link of an IDE's objects (--compiled), by action: link7.py's arguments, each a step, with --compiled DIR after them
COMPILED_STEPS = {
    MATCHING: {"build": [["--matching", "--only-link"], ["--matching", "--only-passes"]],
               "link": [["--matching", "--only-link"]], "postlink": [["--matching", "--only-passes"]]},
}
# build.py's compare(): the image that doesn't match, and then each differing function or section (describe_offsets)
DOESNT_MATCH = re.compile(r"^\S+ doesn't match \S+, sha256 ")
DIFFERS = re.compile(r"^  ([0-9a-f]{6,8}) (.+): (\d+) bytes$")
PLACE_DIFFERS = re.compile(r"^  (.+): (\d+) bytes$")
# what deps/ has to hold (README.md, "Getting started")
DEPS = build.DEPS


def error(origin, code, text):
    return f"{origin} : error GTASA{code:04d}: {text}"


def environment():
    """The build's environment: the IDE's, with cl's and LINK's messages whole."""
    return dict(os.environ, GTASA_FULL_OUTPUT="1", PYTHONUNBUFFERED="1", PYTHONIOENCODING="utf-8")


def missing(configuration, compiled=None, action="build"):
    """What the build needs and doesn't have, as errors: deps/, capstone for the SecuROM pass, and for a link of an
    IDE's objects the matching build's map."""
    problems = []
    for path, what in DEPS:
        if not os.path.exists(os.path.join(ROOT, *path.split("/"))):
            problems.append(error("deps", 6, f"{path} is missing ({what}): README.md's \"Getting started\" "
                                             "says where it comes from (the deps zip, tools/fetch-deps.py, or your own)"))
    if action != "link":
        check = subprocess.run([sys.executable, "-c", "import capstone"], capture_output=True)
        if check.returncode:
            problems.append(error("python", 8, f"capstone isn't installed for {sys.executable}: "
                                               "`python -m pip install capstone`"))
    # a link of an IDE's objects is link/gta_sa.rsp's (#4816), with the objects of asm/ build.py assembles
    if compiled and not os.path.isdir(build.OBJ):
        problems.append(error("link7.py", 5, "build/obj is missing: run tools/build.py once first (ide.cmd build "
                                             "Matching from a command prompt), as link7.py links the objects of asm/ "
                                             "it assembles"))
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
    problems = missing(configuration, compiled, action)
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
