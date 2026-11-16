"""Library code built from the library's own source, as the original's developers built it among the game's objects:
libjpeg 6b, and RenderWare's libpng 1.0.12 and zlib 1.1.3, each from its upstream release's files, committed byte for
byte under thirdparty/<folder>/ (docs/third-party.md; tools/vendor-thirdparty.py checks them against the release).

A row of config/libraries.csv whose path is a folder of thirdparty/ is one of these. Its toolchain is the cl that
compiles it (vc7, the game's, or vc6, RenderWare's) and its flags are that cl's for it. A flag {other} names another
library of config/libraries.csv instead: that one's headers are put next to this one's files (libpng's {zlib}).
The folder's .c and .h files are read as they are, and thirdparty/patches/<folder>/ has what's ours or the game's:
headers that go next to them (jconfig.h, which the library leaves to its configure) and diffs (*.patch), the game's
changes and its configuration, applied in memory, so the folder stays upstream's. Each .c a row of
config/libraries/<library>.csv names as its member is compiled with its row's cl, and libraries.py then takes the
object for that member as it would take an archive's. The objects are kept under a key of everything that makes them,
so that a link only compiles them the first time.
"""
import glob
import hashlib
import os
import re
import shutil
import sys
import tempfile

import vc7

ROOT = vc7.ROOT
THIRDPARTY = "thirdparty/"
PATCHES = os.path.join(ROOT, "thirdparty", "patches")
OBJ = os.path.join(ROOT, "build", "obj", "libraries")
TOOLCHAINS = {"vc7": vc7.VC7, "vc6": vc7.VC6}
# what's read of the folder: the sources and their headers, nothing else
TAKEN = (".c", ".h")
HUNK = re.compile(r"^@@ -\d+(?:,(\d+))? \+\d+(?:,(\d+))? @@")
LAUNCH_ATTEMPTS = 3
LAUNCH_FAILURE = "ShellExecuteEx failed"


def is_source(path):
    return path.startswith(THIRDPARTY)


def source_folder(row):
    """A library's folder of thirdparty/, or a clear stop where it isn't there."""
    path = os.path.join(ROOT, *row["path"].split("/"))
    if not os.path.isdir(path):
        sys.exit(f"{row['path']} isn't there: {row['library']}'s code is compiled from it")
    return path


def read_folder(path):
    """The folder's .c and .h files, by name."""
    files = {}
    for name in sorted(os.listdir(path)):
        if name.endswith(TAKEN) and os.path.isfile(os.path.join(path, name)):
            with open(os.path.join(path, name), "rb") as f:
                files[name] = f.read()
    return files


def apply_patch(files, patch, name):
    """A unified diff applied to files, in place: each hunk's old lines have to be in the file exactly once."""
    lines = patch.decode().splitlines(keepends=True)
    target = None
    i = 0
    while i < len(lines):
        line = lines[i]
        if line.startswith("+++ "):
            target = line[4:].strip().split("\t")[0].split("/", 1)[-1]
            if target not in files:
                sys.exit(f"{name} changes {target}, which the library doesn't have")
        elif line.startswith("@@"):
            counts = HUNK.match(line)
            if not counts or target is None:
                sys.exit(f"{name}: a hunk header that can't be read: {line.strip()}")
            left, right = (int(counts[k]) if counts[k] is not None else 1 for k in (1, 2))
            old, new = [], []
            i += 1
            while left or right:
                if i >= len(lines):
                    sys.exit(f"{name} ends inside a hunk")
                kind, body = lines[i][:1], lines[i][1:] if lines[i][:1] != "\n" else "\n"
                if kind in (" ", "\n"):
                    old.append(body)
                    new.append(body)
                    left, right = left - 1, right - 1
                elif kind == "-":
                    old.append(body)
                    left -= 1
                elif kind == "+":
                    new.append(body)
                    right -= 1
                elif kind != "\\":
                    sys.exit(f"{name}: a hunk line that can't be read: {lines[i].strip()}")
                i += 1
            text = files[target].decode("latin-1")
            old, new = "".join(old), "".join(new)
            # the library's files have CRLF or LF as they come
            newline = "\r\n" if "\r\n" in text else "\n"
            old, new = old.replace("\n", newline), new.replace("\n", newline)
            if text.count(old) != 1:
                sys.exit(f"{name}: a hunk for {target} isn't in it exactly once")
            files[target] = text.replace(old, new).encode("latin-1")
            continue
        i += 1


def prepared(row):
    """The library's files as they're compiled: upstream's, with ours added and the diffs applied."""
    folder = source_folder(row)
    files = read_folder(folder)
    own = os.path.join(PATCHES, os.path.basename(folder))
    for path in sorted(glob.glob(os.path.join(own, "*.h"))):
        with open(path, "rb") as f:
            files[os.path.basename(path)] = f.read()
    for path in sorted(glob.glob(os.path.join(own, "*.patch"))):
        with open(path, "rb") as f:
            apply_patch(files, f.read(), os.path.relpath(path, ROOT))
    return files


def objects(row, wanted):
    """Compiles the objects wanted names (jutils.obj from jutils.c), gives {member: object's bytes}."""
    import libraries

    files = prepared(row)
    flags = []
    for flag in row["flags"].split():
        if flag.startswith("{") and flag.endswith("}"):
            others = libraries.libraries()
            if flag[1:-1] not in others:
                sys.exit(f"{row['library']}'s flags name {flag}, which config/libraries.csv hasn't")
            for name, data in prepared(others[flag[1:-1]]).items():
                if name.endswith(".h"):
                    files.setdefault(name, data)
        else:
            flags.append(flag)
    toolchain = TOOLCHAINS[row.get("toolchain") or "vc7"]
    sources = sorted(source_name(member) for member in wanted)
    missing = [name for name in sources if name not in files]
    if missing:
        sys.exit(f"{row['library']} has no source {missing[0]}")
    key = hashlib.sha256()
    key.update(os.path.basename(toolchain).encode() + b"\0" + " ".join(flags).encode() + b"\0" + " ".join(sources).encode() + b"\0")
    for name in sorted(files):
        key.update(name.encode() + b"\0" + hashlib.sha256(files[name]).digest())
    folder = os.path.join(OBJ, row["library"], "compiled-" + key.hexdigest()[:16])
    if not all(os.path.exists(os.path.join(folder, member)) for member in wanted):
        compile_all(files, sources, flags, folder, toolchain)
    found = {}
    for member in wanted:
        with open(os.path.join(folder, member), "rb") as f:
            found[member] = f.read()
    return found


def source_name(member):
    return member.rsplit(".", 1)[0] + ".c"


def obj_name(source):
    return source.rsplit(".", 1)[0] + ".obj"


def compile_all(files, wanted, flags, folder, toolchain=vc7.VC7):
    """Compiles into a folder of its own and only then gives it the final name, as other links may be reading it."""
    os.makedirs(os.path.dirname(folder), exist_ok=True)
    work = tempfile.mkdtemp(prefix=os.path.basename(folder) + ".", dir=os.path.dirname(folder))
    try:
        source = os.path.join(work, "source")
        os.makedirs(source)
        for name, data in files.items():
            with open(os.path.join(source, name), "wb") as f:
                f.write(data)
        output = os.path.join(work, "objects")
        os.makedirs(output)
        for _ in range(LAUNCH_ATTEMPTS):
            result = vc7.run("CL.EXE", ["/nologo", "/c"] + flags + [vc7.winpath(os.path.join(source, name)) for name in wanted],
                             output, toolchain)
            if LAUNCH_FAILURE not in result.stdout + result.stderr:
                break
        failed = [name for name in wanted if not os.path.exists(os.path.join(output, obj_name(name)))]
        if result.returncode or failed:
            print(result.stdout[-3000:] + result.stderr[-1000:], end="")
            sys.exit(f"{failed[0] if failed else 'the library'} didn't compile")
        try:
            os.replace(output, folder)
        except OSError:
            # another link made it first, from the same key
            if not os.path.isdir(folder):
                raise
    finally:
        shutil.rmtree(work, ignore_errors=True)
