#!/usr/bin/env python3
"""Packs what a build needs into build/gtasa-buildtools.zip, for pipelines: no game files, only the toolchain and SDKs.

usage: package-deps.py

Unzip it in the repository's root. Windows needs nothing else; anything else also needs wine.
"""
import os
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUTPUT = os.path.join(ROOT, "build", "gtasa-buildtools.zip")
PATHS = [
    "deps/vc7/BIN",
    "deps/vc7/INCLUDE",
    "deps/vc7/LIB",
    "deps/vc7/PLATFORMSDK/Include",
    "deps/vc7/PLATFORMSDK/lib",
    # VC6 SP5 with the Processor Pack, RenderWare's compiler
    "deps/vc6/BIN",
    "deps/dx90bsdk/sdk",
    "deps/rw36/RW36/Graphics/rwsdk",
    "deps/qt6sdk/QT6 SDK (Win)",
    # zlib's and libpng's original releases, compiled at each link
    "deps/zlib-1.1.3",
    "deps/libpng-1.0.12",
    # IJG's libjpeg 6b release, which tools/libsource.py compiles from
    "deps/jpeg-6b",
    # Visual C++ 2010 SP1, for comparing against the Steam exe (tools/dual.py)
    "deps/vc10/bin",
    "deps/vc10/include",
    "deps/vc10/lib",
]
# debug information of the libraries, nothing links against it
SKIPPED = (".pdb", ".obj.txt")


def main():
    os.makedirs(os.path.dirname(OUTPUT), exist_ok=True)
    count = 0
    with zipfile.ZipFile(OUTPUT, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for path in PATHS:
            full = os.path.join(ROOT, path)
            if not os.path.isdir(full):
                sys.exit(f"{path} is missing, run tools/extract-deps.sh first")
            for directory, _, files in os.walk(full):
                for name in sorted(files):
                    if name.lower().endswith(SKIPPED):
                        continue
                    source = os.path.join(directory, name)
                    z.write(source, os.path.relpath(source, ROOT))
                    count += 1
    print(f"{count} files, {os.path.getsize(OUTPUT) / 1048576:.0f} MB")


main()
