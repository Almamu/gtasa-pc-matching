#!/usr/bin/env python3
"""Gives a linked executable the game's headers, which no linker option can produce.

usage: fix-pe-header.py <linked.exe> <tools/postlink/pe-header.bin> <output.exe>

The game was altered after it was linked: it has no Rich header, keeps leftover section headers of the protected
executable, and its checksum isn't valid for the file. Only for matching builds: these headers describe the game's layout.
"""
import struct
import sys


def main():
    linked, header, output = sys.argv[1:4]
    with open(linked, "rb") as f:
        data = bytearray(f.read())
    with open(header, "rb") as f:
        replacement = f.read()
    pe = struct.unpack_from("<I", data, 0x3c)[0]
    size = struct.unpack_from("<I", data, pe + 24 + 60)[0]
    if size != len(replacement):
        sys.exit(f"SizeOfHeaders is {size:#x}, the game's headers are {len(replacement):#x} bytes")
    data[:size] = replacement
    with open(output, "wb") as f:
        f.write(data)


main()
