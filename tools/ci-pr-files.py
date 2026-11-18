#!/usr/bin/env python3
"""Copies what a pull request may change into a pipeline's trusted checkout of main, as data.

usage: ci-pr-files.py PR_CHECKOUT

That's src/, asm/, the three lists try-func.py writes and config/data/'s, a directory each. Nothing else of a pull request is used, its tools and workflows
above all, and nothing changes if any of it looks wrong: no links or special files, plain names only, and rows that can't
reach outside src/ or say anything but a name in the linker script, as their fields end up there. Also the dual
functions' patch and its sha256 (make-patch.py), as try-func.py --dual writes them: hex and numbers only, but for why a
function was refused, which nothing reads. And config/securom.csv, which says which of them the SecuROM pass links
from src/ (securom.py): an address, the offsets of the tail and the sequences taken from asm/securom/ or nothing, a
fill byte and why a function is refused. asm/securom/'s files, SecuROM's bytes the pass reads as text, have to be
comments, org, db and end lines only (securom_bytes.py).
"""
import csv
import os
import re
import shutil
import stat
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import securom_bytes

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TREES = ("src", "asm", "config/matched", "config/aliases", "config/labels", "config/data")
LISTS = {
    "config/matched": ["address", "source", "symbol", "status", "size", "fill", "funclets", "funclet_size", "funclet_fill",
                           "funclet_files"],
    "config/aliases": ["name", "label"],
    "config/labels": ["label", "base", "offset"],
    "config/data": ["address", "source", "symbol", "size", "fill"],
}
PATH = re.compile(r"[A-Za-z0-9_][A-Za-z0-9_.-]*(/[A-Za-z0-9_][A-Za-z0-9_.-]*)*")
SOURCE = re.compile(r"src/[A-Za-z0-9_][A-Za-z0-9_.-]*(/[A-Za-z0-9_][A-Za-z0-9_.-]*)*\.(c|cpp|asm)")
NAME = re.compile(r"[A-Za-z0-9_?@$.]*")
ADDRESSES = re.compile(r"[0-9a-f]*( [0-9a-f]+)*")
# a global inside a bigger one can be an offset from its label
LABEL = re.compile(r"[A-Za-z0-9_?@$.]+( \+ [0-9]+)?")
PATCH = "config/dual-patch.csv"
PATCH_COLUMNS = {
    "address": r"[0-9a-f]+", "length": r"[0-9]+", "fill": r"([0-9a-f]{2})?", "bytes": r"([0-9a-f]{2})*",
    "funclets": r"[0-9a-f]*", "funclet_length": r"[0-9]*", "funclet_fill": r"([0-9a-f]{2})?",
    "funclet_bytes": r"([0-9a-f]{2})*", "refused": r"[ -~]*",
}
PATCH_SHA256 = "config/gta_sa_patched.sha256"
# which dual and equivalent functions the SecuROM pass links from src/ (securom.py), which try-func.py writes with the patch
SECUROM = "config/securom.csv"
SECUROM_COLUMNS = {
    "address": r"[0-9a-f]+", "tail": r"([0-9a-f]+-[0-9a-f]+)?",
    "sequences": r"((near@[0-9a-f]+|[0-9a-f]+-[0-9a-f]+=[0-9a-f]+-[0-9a-f]+)( (near@[0-9a-f]+|[0-9a-f]+-[0-9a-f]+=[0-9a-f]+-[0-9a-f]+))*)?",
    "funclet_fill": r"([0-9a-f]{2})?", "refused": r"[ -~]*",
}
SHA256 = re.compile(r"[0-9a-f]{64}\n?")


def problems_in_tree(checkout, tree):
    root = os.path.join(checkout, tree)
    if not os.path.lexists(root):
        return
    if not stat.S_ISDIR(os.lstat(root).st_mode):
        yield f"{tree} isn't a directory"
        return
    for folder, directories, files in os.walk(root):
        for name in directories + files:
            path = os.path.join(folder, name)
            relative = os.path.relpath(path, checkout).replace(os.sep, "/")
            mode = os.lstat(path).st_mode
            if not PATH.fullmatch(relative):
                yield f"unsupported name: {relative!r}"
            elif not stat.S_ISDIR(mode) and not stat.S_ISREG(mode):
                yield f"a link or special file: {relative}"


def problems_in_lists(checkout, directory, columns):
    for folder, _, names in os.walk(os.path.join(checkout, directory)):
        for name in names:
            path = os.path.join(folder, name)
            relative = os.path.relpath(path, checkout).replace(os.sep, "/")
            if not name.endswith(".csv"):
                yield f"not a list: {relative}"
            elif stat.S_ISREG(os.lstat(path).st_mode):
                yield from problems_in_list(path, relative, columns)


def problems_in_list(path, name, columns):
    with open(path, encoding="utf-8", newline="") as f:
        reader = csv.DictReader(f)
        if reader.fieldnames != columns:
            yield f"{name}: unexpected columns {reader.fieldnames}"
            return
        for row in reader:
            for column in columns:
                value = row[column]
                if column == "source":
                    wrong = not SOURCE.fullmatch(value or "") or "/../" in value
                elif column == "funclet_files":
                    wrong = not ADDRESSES.fullmatch(value or "")
                elif column == "label" and name.startswith("config/aliases/"):
                    wrong = not LABEL.fullmatch(value or "")
                else:
                    wrong = not NAME.fullmatch(value or "")
                if wrong:
                    yield f"{name} line {reader.line_num}: unsupported {column}: {value!r}"


def problems_in_patch(checkout):
    for name in (PATCH, PATCH_SHA256, SECUROM):
        if os.path.lexists(os.path.join(checkout, name)) and not stat.S_ISREG(os.lstat(os.path.join(checkout, name)).st_mode):
            yield f"a link or special file: {name}"
            return
    for name, columns in ((PATCH, PATCH_COLUMNS), (SECUROM, SECUROM_COLUMNS)):
        path = os.path.join(checkout, name)
        if not os.path.exists(path):
            continue
        with open(path, encoding="utf-8", newline="") as f:
            reader = csv.DictReader(f)
            if reader.fieldnames != list(columns):
                yield f"{name}: unexpected columns {reader.fieldnames}"
                continue
            for row in reader:
                for column, pattern in columns.items():
                    if not re.fullmatch(pattern, row[column] or ""):
                        yield f"{name} line {reader.line_num}: unsupported {column}"
    path = os.path.join(checkout, PATCH_SHA256)
    if os.path.exists(path):
        with open(path, encoding="utf-8") as f:
            if not SHA256.fullmatch(f.read()):
                yield f"{PATCH_SHA256} isn't a sha256"


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    checkout = os.path.abspath(sys.argv[1])
    problems = [problem for tree in TREES for problem in problems_in_tree(checkout, tree)]
    problems += list(problems_in_patch(checkout))
    problems += list(securom_bytes.problems(os.path.join(checkout, "asm", "securom")))
    problems += [problem for directory, columns in LISTS.items() for problem in problems_in_lists(checkout, directory, columns)]
    if os.path.lexists(os.path.join(checkout, "config", "matched.csv")):
        problems.append("config/matched.csv has become config/matched/: merge main into the branch")
    if not os.path.isdir(os.path.join(checkout, "asm")):
        problems.append("no asm/")
    if problems:
        for problem in problems[:50]:
            print(f"::error::{problem}", file=sys.stderr)
        sys.exit(1)

    for tree in TREES:
        shutil.rmtree(os.path.join(ROOT, tree), ignore_errors=True)
        if os.path.isdir(os.path.join(checkout, tree)):
            shutil.copytree(os.path.join(checkout, tree), os.path.join(ROOT, tree))
    for name in (PATCH, PATCH_SHA256, SECUROM):
        if os.path.exists(os.path.join(checkout, name)):
            shutil.copyfile(os.path.join(checkout, name), os.path.join(ROOT, name))
    print("took src/, asm/, config's lists and the dual functions' patch from the pull request")


if __name__ == "__main__":
    main()
