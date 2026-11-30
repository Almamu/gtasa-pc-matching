#!/usr/bin/env python3
"""The universal (arm64 + x86_64) gtasa-pc.app from two single-architecture builds (docs/macos-port.md#universal):
Homebrew's libraries are the build machine's architecture only, so each architecture is built on its own machine
(macos-15 for arm64, macos-15-intel for x86_64) and the two .apps are put together here. Every Mach-O file of the
arm64 .app (the executable, Contents/Frameworks' libraries) is joined with the x86_64 .app's file of the same path by
lipo. A library in Contents/Frameworks that only one of them has is copied as it is, one architecture only: Homebrew's
two bottles of a library can be at different versions (in #4662's first run FFmpeg's OpenSSL was libcrypto.4 on arm64,
libcrypto.3 on Intel, and x265 216 and 217), and each slice of the joined files keeps its own load commands, so each
architecture loads only its own names, all of which bundle-dylibs.py put in its .app. Any other Mach-O file (the
executable) only one of them has is an error. The rest (Info.plist, the icon) is the arm64 .app's. The result is
signed ad hoc again.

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
    only_arm64, only_x86_64 = arm64_files - x86_64_files, x86_64_files - arm64_files
    stray = sorted(f for f in only_arm64 | only_x86_64 if not f.startswith("Contents/Frameworks/"))
    if stray:
        sys.exit("make-universal: only one of the two .apps has " + ", ".join(stray))
    if os.path.exists(out):
        shutil.rmtree(out)
    shutil.copytree(arm64, out, symlinks=True)
    both = arm64_files & x86_64_files
    for relative in sorted(both):
        subprocess.run(["lipo", "-create", os.path.join(arm64, relative), os.path.join(x86_64, relative),
                        "-output", os.path.join(out, relative)], check=True)
    for relative in sorted(only_x86_64):
        shutil.copy2(os.path.join(x86_64, relative), os.path.join(out, relative))
    # the x86_64 .app's links to its own libraries (libSDL3.dylib), where the arm64 one has none of that name
    frameworks = os.path.join(x86_64, "Contents", "Frameworks")
    for name in sorted(os.listdir(frameworks)) if os.path.isdir(frameworks) else []:
        source, target = os.path.join(frameworks, name), os.path.join(out, "Contents", "Frameworks", name)
        if os.path.islink(source) and not os.path.lexists(target):
            os.symlink(os.readlink(source), target)
    for relative in sorted(arm64_files | x86_64_files):
        if "/Frameworks/" in relative:
            subprocess.run(["codesign", "--force", "--sign", "-", "--timestamp=none", os.path.join(out, relative)],
                           check=True)
    subprocess.run(["codesign", "--force", "--sign", "-", "--timestamp=none", out], check=True)
    print(f"make-universal: {out}, {len(both)} Mach-O files arm64 + x86_64"
          + (", arm64 only: " + ", ".join(sorted(os.path.basename(f) for f in only_arm64)) if only_arm64 else "")
          + (", x86_64 only: " + ", ".join(sorted(os.path.basename(f) for f in only_x86_64)) if only_x86_64 else ""))


if __name__ == "__main__":
    main()
