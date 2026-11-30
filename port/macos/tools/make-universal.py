#!/usr/bin/env python3
"""The universal (arm64 + x86_64) gtasa-pc.app from two single-architecture builds (docs/macos-port.md#universal):
Homebrew's libraries are the build machine's architecture only, so each architecture is built on its own machine
(macos-14 for arm64, an Intel runner for x86_64) and the two .apps are put together here. Every Mach-O file of the
arm64 .app (the executable, Contents/Frameworks' libraries) is joined with the x86_64 .app's file of the same path by
lipo; a library only one of them has is an error, as the other architecture would fail to load. The rest (Info.plist,
the icon) is the arm64 .app's. The result is signed ad hoc again.

usage: make-universal.py ARM64.app X86_64.app OUT.app
Needs macOS's lipo, file and codesign.
"""
import os
import shutil
import subprocess
import sys


def is_macho(path):
    with open(path, "rb") as f:
        magic = f.read(4)
    return magic in (b"\xcf\xfa\xed\xfe", b"\xce\xfa\xed\xfe", b"\xca\xfe\xba\xbe")


def macho_files(app):
    found = set()
    for folder, _, names in os.walk(app):
        for name in names:
            path = os.path.join(folder, name)
            if not os.path.islink(path) and is_macho(path):
                found.add(os.path.relpath(path, app))
    return found


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    arm64, x86_64, out = (os.path.abspath(p) for p in sys.argv[1:])
    arm64_files, x86_64_files = macho_files(arm64), macho_files(x86_64)
    if arm64_files != x86_64_files:
        sys.exit("make-universal: the two .apps' Mach-O files differ:\n  only arm64: "
                 + ", ".join(sorted(arm64_files - x86_64_files)) + "\n  only x86_64: "
                 + ", ".join(sorted(x86_64_files - arm64_files)))
    if os.path.exists(out):
        shutil.rmtree(out)
    shutil.copytree(arm64, out, symlinks=True)
    for relative in sorted(arm64_files):
        subprocess.run(["lipo", "-create", os.path.join(arm64, relative), os.path.join(x86_64, relative),
                        "-output", os.path.join(out, relative)], check=True)
    for relative in sorted(arm64_files):
        if "/Frameworks/" in relative:
            subprocess.run(["codesign", "--force", "--sign", "-", "--timestamp=none", os.path.join(out, relative)],
                           check=True)
    subprocess.run(["codesign", "--force", "--sign", "-", "--timestamp=none", out], check=True)
    print(f"make-universal: {out}, {len(arm64_files)} Mach-O files arm64 + x86_64")


if __name__ == "__main__":
    main()
