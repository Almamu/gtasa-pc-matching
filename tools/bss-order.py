#!/usr/bin/env python3
"""Shows why a game file's .bss comes out in the order it does: each global's name value and its bucket in the front
end's file scope table, which the .bss order follows (docs/decompiling.md#the-order-of-a-files-bss).

usage: bss-order.py SOURCE [--nonmatching] [--flags '...'] [--all]

C1XX keeps the symbols of the file scope in a chained hash table of 1,024 buckets. A symbol goes in at the head of the
bucket of its name's value & 0x3ff, where the name is the identifier for a global (in C or C++) and the decorated name
for a class's static member (so its class and its type are part of it), and the value is a hash of that text that
C1XX keeps with the name (the hash itself isn't known yet: this measures it). At the end of the file the front end
walks the table bucket by bucket, from 0 up, each bucket from its head, and writes the data symbols' records to gl in
that order (104271b7); C2 lays .bss out in the order it reads them. So in a bucket the one defined last comes first, and
definition order matters only there.

This compiles SOURCE with the build's flags and a copy of C1XX.DLL (build/bss-order) whose scope table insert (10401f3f)
logs each symbol's name, value and table, then prints the object's .bss in order with each symbol's value, bucket and,
if the matching build's map has it, the original's address. --all prints every insert into the file scope's table too.
deps/ isn't touched, and the build doesn't use any of it. It's for cl 13's C1XX.DLL (13.00.9466) only: RenderWare's
VC6 C1.DLL isn't covered.
"""
import argparse
import hashlib
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import coff
import vc7

OUTPUT = os.path.join(vc7.ROOT, "build", "bss-order")
SHA256 = "30c3affd786752b4a037c4b4f035b7962d1fb5a335366e093bc73d0eb02e5558"
BASE = 0x10400000
INSERT = 0x10401f3f        # a scope table's insert: [esp+4] = the symbol, ecx = the table ([+14h] buckets, [+18h] mask)
INSERT_BYTES = bytes.fromhex("8b5424048b4208")  # mov edx, [esp+4]; mov eax, [edx+8]
CAVE = 0x10540680          # .text's slack, to 10541000
DATA = 0x105a5ad0          # .data's slack, to 105a6000
GETENV, FOPEN, FWRITE, FFLUSH = 0x1054118c, 0x105411cc, 0x10541134, 0x10541164
RECORD = 0x50              # symbol, name, value, table, mask, then 0x3c bytes of the name's text
TEXT = 0x3c


def patch(clean):
    """C1XX.DLL with its scope table insert logging to the file HD_BSS_LOG names."""
    data = bytearray(clean)
    pe = struct.unpack_from("<I", data, 0x3c)[0]
    optional = pe + 24
    directory = optional + 96 + 5 * 8
    sections = [optional + struct.unpack_from("<H", data, pe + 20)[0] + i * 40
                for i in range(struct.unpack_from("<H", data, pe + 6)[0])]

    def offset(va):
        for header in sections:
            size, start, raw_size, raw = struct.unpack_from("<IIII", data, header + 8)
            if start <= va - BASE < start + raw_size:
                return va - BASE - start + raw
        sys.exit(f"{va:x} isn't in C1XX.DLL")

    filevar, buf, env_name, mode = DATA, DATA + 4, DATA + 4 + RECORD, DATA + 4 + RECORD + 12
    strings = b"HD_BSS_LOG\0\0ab\0"
    data[offset(env_name):offset(env_name) + len(strings)] = strings
    code, fixes = bytearray(), []

    def raw(*b):
        code.extend(b)

    def absolute(v):
        fixes.append(CAVE + len(code))
        code.extend(struct.pack("<I", v))

    def jump(op, target):           # a near jump or call
        raw(*op)
        code.extend(struct.pack("<i", target - (CAVE + len(code)) - 4))

    raw(0x60)                                       # pushad
    raw(0xa1); absolute(filevar)                    # mov eax, [file]
    raw(0x85, 0xc0, 0x75, 0x00); have = len(code)   # test eax, eax; jnz have
    raw(0x68); absolute(env_name)
    raw(0xff, 0x15); absolute(GETENV)
    raw(0x83, 0xc4, 0x04, 0x85, 0xc0, 0x74, 0x00); none1 = len(code)
    raw(0x68); absolute(mode)
    raw(0x50, 0xff, 0x15); absolute(FOPEN)
    raw(0x83, 0xc4, 0x08)
    raw(0xa3); absolute(filevar)
    raw(0x85, 0xc0, 0x74, 0x00); none2 = len(code)
    code[have - 1] = len(code) - have
    raw(0x8b, 0x54, 0x24, 0x24)                     # mov edx, [esp+24h]   the symbol
    raw(0x89, 0x15); absolute(buf)
    raw(0x8b, 0x42, 0x08)                           # mov eax, [edx+8]     its name
    raw(0xa3); absolute(buf + 4)
    raw(0x8b, 0x48, 0x08)                           # mov ecx, [eax+8]     the name's value
    raw(0x89, 0x0d); absolute(buf + 8)
    raw(0x8b, 0x4c, 0x24, 0x18)                     # mov ecx, [esp+18h]   the table
    raw(0x89, 0x0d); absolute(buf + 12)
    raw(0x8b, 0x49, 0x18)                           # mov ecx, [ecx+18h]   its mask
    raw(0x89, 0x0d); absolute(buf + 16)
    raw(0x8b, 0x70, 0x04)                           # mov esi, [eax+4]     the name's text
    raw(0xbf); absolute(buf + 20)
    raw(0xb9, TEXT // 4, 0, 0, 0, 0xf3, 0xa5)       # mov ecx, n; rep movsd
    raw(0xff, 0x35); absolute(filevar)
    raw(0x6a, RECORD, 0x6a, 0x01)
    raw(0x68); absolute(buf)
    raw(0xff, 0x15); absolute(FWRITE)
    raw(0x83, 0xc4, 0x10)
    raw(0xff, 0x35); absolute(filevar)
    raw(0xff, 0x15); absolute(FFLUSH)
    raw(0x83, 0xc4, 0x04)
    code[none1 - 1] = len(code) - none1
    code[none2 - 1] = len(code) - none2
    raw(0x61)                                       # popad
    raw(*INSERT_BYTES)
    jump((0xe9,), INSERT + len(INSERT_BYTES))
    if CAVE + len(code) > 0x10541000 or any(data[offset(CAVE):offset(CAVE) + len(code)]):
        sys.exit("the cave isn't free")
    data[offset(CAVE):offset(CAVE) + len(code)] = code
    site = offset(INSERT)
    if bytes(data[site:site + len(INSERT_BYTES)]) != INSERT_BYTES:
        sys.exit(f"the bytes at {INSERT:x} aren't the insert's")
    data[site:site + len(INSERT_BYTES)] = (b"\xe9" + struct.pack("<i", CAVE - INSERT - 5)).ljust(len(INSERT_BYTES), b"\x90")

    # relocations for the added code, in .reloc's slack, in case the DLL isn't loaded at its preferred base
    reloc_rva, reloc_size = struct.unpack_from("<II", data, directory)
    header = next(h for h in sections if data[h:h + 8].rstrip(b"\0") == b".reloc")
    at = offset(BASE + reloc_rva) + reloc_size
    start = at - reloc_size
    for page in sorted({(v - BASE) & ~0xfff for v in fixes}):
        items = [0x3000 | ((v - BASE) & 0xfff) for v in fixes if (v - BASE) & ~0xfff == page]
        items += [0] * (len(items) & 1)
        block = struct.pack("<II", page, 8 + 2 * len(items)) + struct.pack(f"<{len(items)}H", *items)
        data[at:at + len(block)] = block
        at += len(block)
    if at - start > struct.unpack_from("<I", data, header + 16)[0]:
        sys.exit(".reloc has no room")
    struct.pack_into("<I", data, directory + 4, at - start)
    struct.pack_into("<I", data, header + 8, max(struct.unpack_from("<I", data, header + 8)[0], at - start))
    return bytes(data)


def make_copy():
    copy = os.path.join(OUTPUT, "BIN")
    marker = os.path.join(copy, "C1XX.DLL")
    if os.path.exists(marker) and os.path.getmtime(marker) >= os.path.getmtime(os.path.abspath(__file__)):
        return copy
    clean = open(os.path.join(vc7.VC7, "BIN", "C1XX.DLL"), "rb").read()
    if hashlib.sha256(clean).hexdigest() != SHA256:
        sys.exit("deps/vc7/BIN/C1XX.DLL isn't 13.00.9466's")
    os.makedirs(OUTPUT, exist_ok=True)
    partial = tempfile.mkdtemp(prefix="BIN.", suffix=".partial", dir=OUTPUT)
    shutil.rmtree(partial)
    shutil.copytree(os.path.join(vc7.VC7, "BIN"), partial)
    target = os.path.join(partial, "C1XX.DLL")
    os.chmod(target, 0o644)
    with open(target, "wb") as f:
        f.write(patch(clean))
    shutil.rmtree(copy, ignore_errors=True)
    os.replace(partial, copy)
    return copy


def original_addresses():
    """Each symbol's address in the matching build's map, the original's for what's linked where it was."""
    path = os.path.join(build.OBJ, "gta_sa.map")
    found = {}
    if os.path.exists(path):
        for line in open(path, errors="replace"):
            m = re.match(r"\s+0x([0-9a-f]{8,16})\s+(\S+)", line)
            if m:
                found.setdefault(m[2], int(m[1], 16))
    return found


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("source")
    parser.add_argument("--nonmatching", action="store_true")
    parser.add_argument("--flags", default="")
    parser.add_argument("--all", action="store_true")
    options = parser.parse_args()
    toolchain, flags = build.compiler(options.source)
    if toolchain != vc7.VC7:
        sys.exit("only cl 13's sources: RenderWare's VC6 C1.DLL isn't covered")
    copy = make_copy()
    work = tempfile.mkdtemp(prefix="bss-order.", dir=OUTPUT)
    try:
        log = os.path.join(work, "inserts")
        env = vc7.env()
        env["HD_BSS_LOG"] = vc7.winpath(log)
        flags = flags + (["/DNONMATCHING"] if options.nonmatching else []) + build.resolve_flags(options.flags.split())
        includes = [f"/I{vc7.winpath(path)}" for path in build.INCLUDES]
        command = [os.path.join(copy, "CL.EXE")] + flags + includes + ["/Foorder.obj", vc7.winpath(os.path.abspath(options.source))]
        if not vc7.WINDOWS:
            env["WINEPREFIX"] = os.path.join(OUTPUT, "wine")
            command.insert(0, "wine")
        result = subprocess.run(command, cwd=work, env=env, capture_output=True, text=True, errors="replace")
        if result.returncode:
            sys.exit(result.stdout[-3000:] + result.stderr[-1000:])
        data = open(log, "rb").read() if os.path.exists(log) else b""
        inserts = []
        for at in range(0, len(data) - RECORD + 1, RECORD):
            symbol, name, value, table, mask = struct.unpack_from("<5I", data, at)
            text = data[at + 20:at + RECORD].split(b"\0")[0].decode("latin-1")
            inserts.append((text, value, table, mask))
        # the file scope's table is the one the first symbols go in (the compiler's own: __vec_ctor and the like)
        scope = inserts[0][2] if inserts else None
        by_name = {}
        for text, value, table, mask in inserts:
            if table == scope:
                by_name.setdefault(text, (value, mask))
        obj = coff.Object(os.path.join(work, "order.obj"))
        rows = sorted((s["value"], s["name"]) for s in obj.symbols.values()
                      if s["section"] > 0 and obj.sections[s["section"] - 1]["name"] == ".bss"
                      and not s["name"].startswith("."))
        original = original_addresses()
        print(f"{'offset':>8}  {'bucket':>6}  {'value':>6}  {'original':>8}  name")
        for at, name in rows:
            # a C global's name is its identifier with "_" before it, a C++ global's is decorated: ?<identifier>@@3...
            identifier = re.match(r"\?([^@?]+)@@3", name)
            candidates = [name, name[1:] if name.startswith("_") else name, identifier and identifier[1]]
            key = next((c for c in candidates if c in by_name), None)
            value, mask = by_name[key] if key else (None, None)
            where = original.get(name)
            print(f"{at:8x}  {'' if value is None else f'{value & mask:6x}':>6}  {'' if value is None else f'{value:6x}':>6}  "
                  f"{'' if where is None else f'{where:8x}':>8}  {name}")
        if options.all:
            print("\nthe file scope's table, in insert order: bucket, value, name")
            for text, value, table, mask in inserts:
                if table == scope:
                    print(f"  {value & mask:4x} {value:6x} {text}")
    finally:
        shutil.rmtree(work, ignore_errors=True)


if __name__ == "__main__":
    main()
