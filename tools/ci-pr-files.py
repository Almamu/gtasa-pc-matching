#!/usr/bin/env python3
"""Copies what a pull request may change into a pipeline's trusted checkout of main, as data.

usage: ci-pr-files.py PR_CHECKOUT

That's src/, asm/ and the three lists try-func.py writes, a directory each. Nothing else of a pull request is used, its tools and workflows
above all, and nothing changes if any of it looks wrong: no links or special files, plain names only, and rows that can't
reach outside src/ or say anything but a name in the linker script, as their fields end up there.
"""
import csv
import os
import re
import shutil
import stat
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TREES = ("src", "asm", "config/matched", "config/aliases", "config/labels")
LISTS = {
    "config/matched": ["address", "source", "symbol", "status", "size", "fill", "funclets", "funclet_size", "funclet_fill",
                           "funclet_files"],
    "config/aliases": ["name", "label"],
    "config/labels": ["label", "base", "offset"],
}
PATH = re.compile(r"[A-Za-z0-9_][A-Za-z0-9_.-]*(/[A-Za-z0-9_][A-Za-z0-9_.-]*)*")
SOURCE = re.compile(r"src/[A-Za-z0-9_][A-Za-z0-9_.-]*(/[A-Za-z0-9_][A-Za-z0-9_.-]*)*\.(c|cpp)")
NAME = re.compile(r"[A-Za-z0-9_?@$.]*")
ADDRESSES = re.compile(r"[0-9a-f]*( [0-9a-f]+)*")
# a global inside a bigger one can be an offset from its label
LABEL = re.compile(r"[A-Za-z0-9_?@$.]+( \+ [0-9]+)?")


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


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    checkout = os.path.abspath(sys.argv[1])
    problems = [problem for tree in TREES for problem in problems_in_tree(checkout, tree)]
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
    print("took src/, asm/ and config's lists from the pull request")


if __name__ == "__main__":
    main()
