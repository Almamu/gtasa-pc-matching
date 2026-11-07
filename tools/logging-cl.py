#!/usr/bin/env python3
"""Runs cl with a logging copy of C2.DLL, to see the inliner's decisions (docs/decompiling.md#the-logging-compiler).

usage: logging-cl.py <cl's arguments>      as in: logging-cl.py /nologo /c /O2 /d2Fgout.log file.cpp

The first run makes the copy in build/logging-cl, with a wine prefix of its own, and never touches deps/. The build doesn't
use this: it's only for finding things out. It runs in the folder it's started from, so the log goes there.
"""
import os
import shutil
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import vc7

OUTPUT = os.path.join(vc7.ROOT, "build", "logging-cl")
BIN = os.path.join(OUTPUT, "BIN")


def make_copy():
    partial = BIN + ".partial"
    shutil.rmtree(partial, ignore_errors=True)
    shutil.copytree(os.path.join(vc7.VC7, "BIN"), partial)
    clean = os.path.join(vc7.VC7, "BIN", "C2.DLL")
    os.remove(os.path.join(partial, "C2.DLL"))  # copied read-only
    subprocess.run([sys.executable, os.path.join(vc7.ROOT, "tools", "patch-c2.py"), clean, os.path.join(partial, "C2.DLL")], check=True)
    os.replace(partial, BIN)


def main():
    if not os.path.isdir(BIN):
        make_copy()
    env = vc7.env()
    command = [os.path.join(BIN, "CL.EXE")] + sys.argv[1:]
    if not vc7.WINDOWS:
        env["WINEPREFIX"] = os.path.join(OUTPUT, "wine")
        command.insert(0, "wine")
    return subprocess.run(command, env=env).returncode


if __name__ == "__main__":
    sys.exit(main())
