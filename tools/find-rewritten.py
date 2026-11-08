#!/usr/bin/env python3
"""Lists the functions whose bytes the copy protection's crack rewrote, into config/rewritten.csv.

usage: find-rewritten.py

It compares our base, deps/compact/gta_sa_compact.exe, with the cracked exe it was made from, deps/game/gta_sa.exe.
In the cracked exe, 500 functions start with a jmp into its .HOODLUM section, where their code is (moved), and 707 more
have single instructions replaced by a jmp to a stub (patched). Our base has all of it put back in place, but
reassembled: an instruction can be encoded in a form cl never emits, as docs/decompiling.md describes, and no source
gives those bytes. try-func.py --equivalent accepts such a function when its instructions are cl's other than in those
forms, and only where this file says the bytes were rewritten: all of a moved function, and the patched ranges of one.

The file only changes if deps/ does, so it's kept in config/ for whoever doesn't have the cracked exe.
"""
import csv
import os
import sys

import pefile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build

BASE = os.path.join(build.ROOT, "deps", "compact", "gta_sa_compact.exe")
CRACKED = os.path.join(build.ROOT, "deps", "game", "gta_sa.exe")
FUNCTIONS = os.path.join(build.ROOT, "config", "functions.csv")
OUTPUT = os.path.join(build.ROOT, "config", "rewritten.csv")
MOVED_TO = b".HOODLUM"


def image(path):
    pe = pefile.PE(path, fast_load=True)
    return pe, bytes(pe.get_memory_mapped_image()), pe.OPTIONAL_HEADER.ImageBase


def main():
    if not os.path.exists(CRACKED):
        sys.exit(f"{CRACKED} is needed, which is the cracked 1.0 US exe")
    _, base_image, image_base = image(BASE)
    cracked_pe, cracked_image, _ = image(CRACKED)
    moved_to = [
        (image_base + s.VirtualAddress, image_base + s.VirtualAddress + s.Misc_VirtualSize)
        for s in cracked_pe.sections if s.Name.rstrip(b"\0") == MOVED_TO
    ]
    if not moved_to:
        sys.exit(f"{CRACKED} has no {MOVED_TO.decode()} section, so it isn't the cracked exe")
    rows = []
    with open(FUNCTIONS) as f:
        for row in csv.DictReader(f):
            address, size = int(row["address"], 16), int(row["size"])
            ours = base_image[address - image_base : address - image_base + size]
            theirs = cracked_image[address - image_base : address - image_base + size]
            if ours == theirs:
                continue
            if theirs[0] == 0xE9:
                target = (address + 5 + int.from_bytes(theirs[1:5], "little", signed=True)) & 0xFFFFFFFF
                if any(start <= target < end for start, end in moved_to):
                    rows.append({"address": f"{address:x}", "kind": "moved", "ranges": ""})
                    continue
            # each run of bytes that differ, as the address it starts at and the one after it ends
            ranges, start = [], None
            for i in range(size + 1):
                differs = i < size and ours[i] != theirs[i]
                if differs and start is None:
                    start = i
                elif not differs and start is not None:
                    ranges.append(f"{address + start:x}-{address + i:x}")
                    start = None
            rows.append({"address": f"{address:x}", "kind": "patched", "ranges": " ".join(ranges)})
    with open(OUTPUT, "w", newline="") as f:
        writer = csv.DictWriter(f, ["address", "kind", "ranges"], lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)
    moved = sum(row["kind"] == "moved" for row in rows)
    print(f"wrote {OUTPUT}: {moved} moved and {len(rows) - moved} patched functions")


if __name__ == "__main__":
    main()
