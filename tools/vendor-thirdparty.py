#!/usr/bin/env python3
"""Re-creates a library of thirdparty/ from its upstream release and diffs it, or writes it there with --update.

usage: vendor-thirdparty.py [--update] <tarball>...

Maintenance only: the build compiles zlib, libpng and libjpeg from the files committed under thirdparty/ and downloads
nothing of them (docs/third-party.md). Each tarball is a release named below, downloaded by hand from its URL: it's
told apart by its sha256, so any other file is refused. The files the build uses, the headers they include and the
licence are read out of it as data, by name, and compared with thirdparty/<folder>/ (VENDOR.md aside): a file that
differs, is missing or is there but isn't taken is named, and the exit status is 1. --update writes them over the
folder instead, keeping its VENDOR.md. Nothing of a tarball is run or unpacked elsewhere, and the folders hold
upstream's files only: our changes are thirdparty/patches/<folder>/, which tools/libsource.py applies into the
checked-in copies the builds compile, thirdparty/prepared/<folder>/.
"""
import hashlib
import os
import sys
import tarfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
THIRDPARTY = os.path.join(ROOT, "thirdparty")
KEPT = "VENDOR.md"

# by the release's sha256: its folder of thirdparty/, where it comes from, and the files taken (paths in the release,
# below its top folder): the sources config/libraries/<library>.csv has members of, the headers they include, the
# licence
RELEASES = {
    "cae5847bc0e1cf113d3f70d037400da3e47c2e2b7b1c96b0b08447a5fbb906f4": (
        "zlib-1.1.3", "https://zlib.net/fossils/zlib-1.1.3.tar.gz",
        "README adler32.c crc32.c deflate.c infblock.c infcodes.c inffast.c inflate.c inftrees.c infutil.c trees.c "
        "zutil.c deflate.h infblock.h infcodes.h inffast.h inffixed.h inftrees.h infutil.h trees.h zconf.h zlib.h zutil.h"),
    "e2ba46d58e7a1a7034d01a27da8ac1d189ae3fb233dbf06f0cf00e4d5d33645f": (
        "libpng-1.0.12",
        "https://downloads.sourceforge.net/project/libpng/libpng10/older-releases/1.0.12/libpng-1.0.12.tar.gz",
        "LICENSE png.c pngerror.c pngget.c pngmem.c pngread.c pngrio.c pngrtran.c pngrutil.c pngset.c pngtrans.c "
        "pngwio.c pngwrite.c pngwtran.c pngwutil.c png.h pngconf.h"),
    "75c3ec241e9996504fe02a9ed4d12f16b74ade713972f3db9e65ce95cd27e35d": (
        "jpeg-6b", "https://www.ijg.org/files/jpegsrc.v6b.tar.gz",
        "README jcapimin.c jcapistd.c jccoefct.c jccolor.c jcdctmgr.c jchuff.c jcinit.c jcmainct.c jcmarker.c "
        "jcmaster.c jcomapi.c jcparam.c jcprepct.c jcsample.c jctrans.c jdapimin.c jdapistd.c jdatadst.c jdatasrc.c "
        "jdcoefct.c jdcolor.c jddctmgr.c jdhuff.c jdinput.c jdmainct.c jdmarker.c jdmaster.c jdpostct.c jdsample.c "
        "jdtrans.c jerror.c jfdctflt.c jidctflt.c jmemmgr.c jmemnobs.c jutils.c jchuff.h jdct.h jdhuff.h jerror.h "
        "jinclude.h jmemsys.h jmorecfg.h jpegint.h jpeglib.h jversion.h"),
    # the IDE projects' Normal configuration (#4835): Ogg Vorbis as static libraries, for Win32 and x64 (the game's
    # own 1.0.1 SDK is 32-bit DLLs). Decoding only: libvorbis's encoder (vorbisenc.c, its modes/ and books/) is left
    # out, as is everything that isn't the library
    "83e6704730683d004d20e21b8f7f55dcb3383cdf84c0daedf30bde175f774638": (
        "libogg-1.3.6", "https://downloads.xiph.org/releases/ogg/libogg-1.3.6.tar.gz",
        "COPYING src/bitwise.c src/framing.c src/crctable.h include/ogg/ogg.h include/ogg/os_types.h"),
    "0e982409a9c3fc82ee06e08205b1355e5c6aa4c36bca58146ef399621b0ce5ab": (
        "libvorbis-1.3.7", "https://downloads.xiph.org/releases/vorbis/libvorbis-1.3.7.tar.gz",
        "COPYING lib/analysis.c lib/bitrate.c lib/block.c lib/codebook.c lib/envelope.c lib/floor0.c lib/floor1.c "
        "lib/info.c lib/lookup.c lib/lpc.c lib/lsp.c lib/mapping0.c lib/mdct.c lib/psy.c lib/registry.c lib/res0.c "
        "lib/sharedbook.c lib/smallft.c lib/synthesis.c lib/vorbisfile.c lib/window.c lib/backends.h lib/bitrate.h "
        "lib/codebook.h lib/codec_internal.h lib/envelope.h lib/highlevel.h lib/lookup.h lib/lookup_data.h lib/lpc.h "
        "lib/lsp.h lib/masking.h lib/mdct.h lib/misc.h lib/os.h lib/psy.h lib/registry.h lib/scales.h lib/smallft.h "
        "lib/window.h include/vorbis/codec.h include/vorbis/vorbisfile.h"),
}


def taken(path):
    """The release's files the folder has, by path, and the folder: read as data, nothing is extracted."""
    with open(path, "rb") as f:
        digest = hashlib.sha256(f.read()).hexdigest()
    if digest not in RELEASES:
        sys.exit(f"{path} isn't one of the releases thirdparty/ has (its sha256 is {digest}): "
                 + ", ".join(url for _, url, _ in RELEASES.values()))
    folder, _, names = RELEASES[digest]
    wanted = names.split()
    files = {}
    with tarfile.open(path, "r:gz") as archive:
        for member in archive.getmembers():
            name = member.name.split("/", 1)[-1] if "/" in member.name else ""
            if member.isfile() and name in wanted:
                if name in files:
                    sys.exit(f"{path} has {name} twice")
                files[name] = archive.extractfile(member).read()
    missing = [name for name in wanted if name not in files]
    if missing:
        sys.exit(f"{path} has no {missing[0]}")
    return folder, files


def present(folder):
    """The folder's files by path, VENDOR.md aside."""
    found = {}
    for directory, _, names in os.walk(folder):
        for name in names:
            path = os.path.join(directory, name)
            relative = os.path.relpath(path, folder).replace(os.sep, "/")
            if relative != KEPT:
                with open(path, "rb") as f:
                    found[relative] = f.read()
    return found


def main(arguments):
    update = "--update" in arguments
    tarballs = [a for a in arguments if a != "--update"]
    if not tarballs or any(a.startswith("-") for a in tarballs):
        sys.exit(__doc__.split("\n\n")[1])
    status = 0
    for tarball in tarballs:
        folder, files = taken(tarball)
        target = os.path.join(THIRDPARTY, folder)
        if update:
            for name in present(target):
                os.remove(os.path.join(target, name))
            for name, data in sorted(files.items()):
                path = os.path.join(target, *name.split("/"))
                os.makedirs(os.path.dirname(path), exist_ok=True)
                with open(path, "wb") as f:
                    f.write(data)
            print(f"updated thirdparty/{folder}: {len(files)} files")
            continue
        have = present(target)
        differences = [f"{name} differs" for name in sorted(files) if name in have and have[name] != files[name]]
        differences += [f"{name} is missing" for name in sorted(set(files) - set(have))]
        differences += [f"{name} isn't upstream's" for name in sorted(set(have) - set(files))]
        for line in differences:
            print(f"thirdparty/{folder}/{line}")
        if differences:
            status = 1
        else:
            print(f"thirdparty/{folder}: the same {len(files)} files as upstream's")
    return status


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
