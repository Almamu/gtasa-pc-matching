#!/usr/bin/env python3
"""Writes the dump's IAT over a linked executable's: the values asm/imports has (#3737).

usage: iat.py <linked.exe> <output.exe>

The compact exe is a dump of the running game, so its IAT holds what the loader put there, the addresses of the
dumping machine's DLLs' functions, where a linker writes each import's hint/name RVA (imports.py). ld's matching link
takes the IAT from asm/imports as it is, and this changes nothing there. LINK writes its own IAT from the import
libraries, and this puts the dump's values over it.

The IAT is found from the linked executable's own data directory, so this runs before fix-pe-header.py replaces the
headers (or, where the link has none, as ld's hasn't, from the game's headers). Before writing, each slot is checked
against the label asm/imports has at its offset: a slot that isn't the dump's value already has to be what the
linker writes for that import, its hint/name entry with the name the import library gives (imports.py reads them)
or its ordinal, and a zero where the dump has a DLL's end. So an IAT with its imports in another order than the
original's, or other imports, is refused, not overwritten.
"""
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import imports  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DUMPED = os.path.join(ROOT, "asm", "imports", "00858000_imp__RegCloseKey_4.asm")
LABEL = re.compile(r"^(\S+):$")
DB = re.compile(r"^db (.*)$")
ORDINAL_FLAG = 0x80000000
IAT_DIRECTORY = 12
HEADER = os.path.join(ROOT, "config", "pe-header.bin")


def dumped():
    """asm/imports' IAT: its bytes, and its labels by offset."""
    data, labels, inside = bytearray(), {}, False
    with open(DUMPED) as f:
        for line in f:
            line = line.strip()
            if line.startswith(".rdata segment"):
                inside = True
            elif line == ".rdata ends":
                inside = False
            elif inside and LABEL.match(line):
                labels[len(data)] = LABEL.match(line)[1]
            elif inside and DB.match(line):
                data += bytes(int(value.rstrip("hH"), 16) for value in DB.match(line)[1].split(","))
            elif inside:
                sys.exit(f"{os.path.relpath(DUMPED, ROOT)} has {line!r}, which isn't a label or db")
    return bytes(data), labels


def mismatches(image, base, rva, data, labels):
    """The slots of the linked IAT (at rva) that are neither the dump's values nor what the import library says the
    linker writes for the import the dump has there: its hint/name entry's name, or its ordinal."""
    known = imports.library_imports()
    found = []
    ranges = file_ranges(image, base)
    iat = read(image, ranges, base + rva, len(data))
    for offset in range(0, len(data), 4):
        ours, theirs = struct.unpack_from("<I", iat, offset)[0], struct.unpack_from("<I", data, offset)[0]
        if ours == theirs:
            continue
        label = labels.get(offset)
        wanted = known.get(label[len("__imp_"):]) if label else None
        if label is None:
            found.append(f"+{offset:x} is {ours:#x}, where the dump has the end of a DLL's imports")
        elif wanted is None:
            found.append(f"+{offset:x} is {label}, which no import library has")
        elif wanted.name is None:
            if ours != ORDINAL_FLAG | wanted.hint:
                found.append(f"+{offset:x} ({label}) is {ours:#x}, not ordinal {wanted.hint}")
        elif ours & ORDINAL_FLAG or not ours:
            found.append(f"+{offset:x} ({label}) is {ours:#x}")
        else:
            hint_name = read(image, ranges, base + ours + 2, 256)
            name = hint_name.split(b"\0")[0].decode("latin-1") if hint_name else hex(ours)
            if name != wanted.name:
                found.append(f"+{offset:x} ({label}) is {name}")
    return found


def file_ranges(image, base):
    pe = struct.unpack_from("<I", image, 0x3c)[0]
    count = struct.unpack_from("<H", image, pe + 6)[0]
    table = pe + 24 + struct.unpack_from("<H", image, pe + 20)[0]
    ranges = []
    for i in range(count):
        size, address, raw_size, raw = struct.unpack_from("<IIII", image, table + i * 40 + 8)
        ranges.append((base + address, base + address + min(size or raw_size, raw_size), raw))
    return ranges


def read(image, ranges, address, size):
    for start, end, raw in ranges:
        if start <= address < end:
            return image[raw + address - start : raw + min(address + size, end) - start]
    return None


def apply(linked, output):
    """Writes linked with the dump's IAT to output, or exits saying why it can't."""
    with open(linked, "rb") as f:
        image = bytearray(f.read())
    data, labels = dumped()
    pe = struct.unpack_from("<I", image, 0x3c)[0]
    base = struct.unpack_from("<I", image, pe + 24 + 28)[0]
    rva, size = struct.unpack_from("<II", image, pe + 24 + 96 + 8 * IAT_DIRECTORY)
    if not rva:
        # ld's matching link writes no import directories (its tables are imports.py's objects and asm/imports): the
        # IAT is where the game's headers have it
        with open(HEADER, "rb") as f:
            header = f.read()
        at = struct.unpack_from("<I", header, 0x3c)[0] + 24 + 96 + 8 * IAT_DIRECTORY
        rva, size = struct.unpack_from("<II", header, at)
    # asm/imports ends with the last DLL's last import, and the dump's header gives that size; LINK's takes in the zero
    # after it
    if size not in (len(data), len(data) + 4):
        sys.exit(f"{linked}'s IAT is {size:#x} bytes at {base + rva:x}, the dump's {len(data):#x}")
    problems = mismatches(image, base, rva, data, labels)
    if problems:
        sys.exit(f"{linked}'s IAT at {base + rva:x} isn't the dump's imports in its order: "
                 + "; ".join(problems[:5]) + (f" and {len(problems) - 5} more" if len(problems) > 5 else ""))
    ranges = file_ranges(image, base)
    offset = next(raw + base + rva - start for start, end, raw in ranges if start <= base + rva < end)
    image[offset : offset + len(data)] = data
    with open(output, "wb") as f:
        f.write(image)


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(__doc__.split("\n\n")[1])
    apply(*sys.argv[1:3])
