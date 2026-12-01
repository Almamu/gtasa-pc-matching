#!/usr/bin/env python3
"""One render queue backend's units as one object, with every global symbol they define renamed with the backend's
prefix (rq/RQBackend.h, #4685), so that backends written under the same names (RQ_Command_*, RQTexture::Create ...)
link into one executable side by side.

  prefix-backend.py --prefix gles2_ --out rq_gles2.o --link "<compiler> -m32" --nm nm --objcopy objcopy
                    --dispatchers RQBackend.cpp.o <the set's objects...>

The objects are linked into one relocatable object (the compiler's -r), the symbols it defines globally (functions,
data, and the weak copies of inline functions, vtables and type info, whose COMDAT groups are renamed with them) are
renamed with objcopy --redefine-syms, and what the set still refers to stays as it is: the common code's. The set's
RQBackendTable.cpp gives <prefix>RQBackendFill, which RQBackend.cpp calls.

It fails if the set refers to one of the dispatchers' functions (RQBackend.cpp's), which would be a backend missing
an entry: its table would point at the dispatcher, which would call itself.
"""
import argparse
import os
import shlex
import subprocess
import sys


def symbols(nm, path, defined, types="TDBRWVuiGSC"):
    """The global symbols an object defines (defined, of those nm types) or refers to (not defined)."""
    flags = ["--defined-only", "--extern-only"] if defined else ["--undefined-only"]
    out = subprocess.run([nm, *flags, "--format=posix", path], capture_output=True, text=True, check=True).stdout
    names = set()
    for line in out.splitlines():
        fields = line.split()
        if len(fields) >= 2 and (not defined or fields[1] in types):
            names.add(fields[0])
    return names


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--prefix", required=True)
    parser.add_argument("--out", required=True)
    parser.add_argument("--link", required=True, help="the compiler and its target options, which link with -r")
    parser.add_argument("--nm", default="nm")
    parser.add_argument("--objcopy", default="objcopy")
    parser.add_argument("--dispatchers", action="append", default=[])
    parser.add_argument("objects", nargs="+")
    args = parser.parse_args()

    merged = args.out + ".merged.o"
    result = subprocess.run([*shlex.split(args.link), "-r", "-nostdlib", "-o", merged, *args.objects],
                            capture_output=True, text=True)
    if result.returncode:
        sys.exit(f"prefix-backend.py: linking the set failed:\n{result.stderr}")

    defined = symbols(args.nm, merged, True)
    undefined = symbols(args.nm, merged, False)
    dispatched = set()
    for path in args.dispatchers:
        dispatched |= symbols(args.nm, path, True, "T")  # its functions: the shared data is the backends' to use
    missing = sorted(undefined & dispatched)
    if missing:
        sys.exit(f"prefix-backend.py: the {args.prefix} backend lacks entries rq/RQBackend.h needs: "
                 + " ".join(missing))
    if "RQBackendFill" not in defined:
        sys.exit(f"prefix-backend.py: the {args.prefix} backend's set has no RQBackendFill (rq/RQBackendTable.cpp)")

    renames = args.out + ".syms"
    with open(renames, "w") as f:
        for name in sorted(defined):
            f.write(f"{name} {args.prefix}{name}\n")
    result = subprocess.run([args.objcopy, f"--redefine-syms={renames}", merged, args.out],
                            capture_output=True, text=True)
    os.remove(merged)
    if result.returncode:
        sys.exit(f"prefix-backend.py: objcopy failed:\n{result.stderr}")


if __name__ == "__main__":
    main()
