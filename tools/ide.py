#!/usr/bin/env python3
"""What the IDE projects in ide/ run for their Matching configuration's Build, Rebuild and Clean (ide/README.md, #3740,
#4839).

usage: ide.py build|rebuild|clean Matching

VS2005's Makefile project runs it (through ide.cmd); vs2010's and vs2025's Matching is ide/matching.targets and VS.NET
2002's its own projects (ide/vs2002/), which run the original's tools themselves and none of this (#4821). The
projects' other configuration, Normal, runs nothing of this either: Visual Studio compiles and links it itself.

- **Matching** is tools/build.py's matching build linked by VS.NET 2002's LINK 7.0, the objective of #3736:
  build.py, whose link is LINK 7.0's since #4477 (--link7 before; GNU ld's went in #4478). Its tools are
  deps/'s: cl 13 for the game, VC6 SP5 for RenderWare, ML 7, LINK 7.0, so no GNU ld (MSYS2) is needed. It makes the
  compact exe, build/gta_sa.exe (config/gta_sa.sha256), and the normal one, build/gta_sa_normal.exe (LINK's own link,
  unchecked, #4822), and ends in `matches`, or names the functions that differ, each as an error on its source
  file.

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
# build.py, whose link is LINK 7.0's (#3736, #4477)
CONFIGURATIONS = {MATCHING: [["build.py"]]}
# LINK's PDB, named so that its path from the repository is 80 characters (link7.pdb_flags)
PDB = "link7/" + link7_pdb_flags("gta_sa")[1][len("/PDB:"):]
# what the build writes, relative to build/: build.py's objects, LINK's link of them, postlink.py's two exes and the
# symbols files (linksymbols.py)
CLEANED = {MATCHING: ["gta_sa.exe", "gta_sa_original.exe", "gta_sa_normal.exe", "gta_sa.symbols.txt",
                      "gta_sa_normal.symbols.txt", "obj", "src", "src-od", "doesnt-match", "link-failed",
                      "link7/gta_sa.exe", "link7/gta_sa.map", PDB]}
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


def missing(configuration):
    """What the build needs and doesn't have, as errors: deps/, and capstone for the SecuROM pass."""
    problems = []
    for path, what in DEPS:
        if not os.path.exists(os.path.join(ROOT, *path.split("/"))):
            problems.append(error("deps", 6, f"{path} is missing ({what}): README.md's \"Getting started\" "
                                             "says where it comes from (the deps zip, tools/fetch-deps.py, or your own)"))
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


def clean(configuration):
    for path in CLEANED[configuration]:
        full = os.path.join(BUILD, *path.split("/"))
        if os.path.isdir(full):
            shutil.rmtree(full)
        elif os.path.exists(full):
            os.remove(full)
    print(f"cleaned {configuration}")
    return 0


def build_configuration(configuration):
    env = environment()
    problems = missing(configuration)
    for problem in problems:
        print(problem, flush=True)
    if problems:
        return 1
    for script, *args in CONFIGURATIONS[configuration]:
        code = run(script, args, env)
        if code:
            return code
    return 0


def main():
    args = sys.argv[1:]
    if len(args) != 2 or args[0] not in ("rebuild", "clean", "build") or args[1] not in CONFIGURATIONS:
        sys.exit(__doc__.split("\n\n")[1])
    action, configuration = args
    code = 0
    if action in ("clean", "rebuild"):
        code = clean(configuration)
    if action != "clean":
        code = build_configuration(configuration)
    sys.exit(code)


if __name__ == "__main__":
    main()
