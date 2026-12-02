"""The import thunks, made from config/import-thunks.csv as Microsoft's linker makes them from an import library.

An import library's members are short import entries, which hold no code: the linker writes each DLL function's thunk
itself, `jmp dword ptr [__imp_<name>]`, and for a delay-loaded DLL a stub the IAT slot starts out pointing to, which hands
the slot and the DLL's descriptor to __delayLoadHelper2. So there's no library object to link these from, and this writes
what the linker would: one section per thunk, named as build.py names a placed function's (.f<address>), for the script
to place at its address with its fill. Each row says which DLL's import it is, from the exe's import tables, and the label
the rest of the build calls it by.
"""
import csv
import os
import struct

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
THUNKS = os.path.join(ROOT, "config", "import-thunks.csv")
JMP = "jmp"
DELAY = "delay"
# DELAYIMP.LIB's ___delayLoadHelper2@8 (delayhlp.obj), still in asm/ under its placeholder
DELAY_HELPER = "sub_820dbd"
DIR32 = 6
REL32 = 0x14
CODE = 0x60100020  # code, execute, read, 1-byte aligned
EXTERNAL = 2
FUNCTION = 0x20


def read():
    """config/import-thunks.csv by address."""
    with open(THUNKS) as f:
        return {int(row["address"], 16): row for row in csv.DictReader(f)}


def descriptor(dll):
    """The label of a delay-loaded DLL's descriptor: d3d9.dll's is d3d9_dll_import_table."""
    return os.path.splitext(dll)[0] + "_dll_import_table"


def code(row):
    """A thunk's bytes and its relocations, as (offset, symbol, type)."""
    if row["kind"] == JMP:
        return b"\xff\x25" + bytes(4), [(2, row["import"], DIR32)]
    if row["kind"] == DELAY:
        # mov eax, offset __imp_<name>; jmp to the DLL's tail, which follows as each of these DLLs has one import:
        # push ecx; push edx; push eax; push offset <descriptor>; call __delayLoadHelper2; pop edx; pop ecx; jmp eax
        data = b"\xb8" + bytes(4) + b"\xe9" + bytes(4) + b"\x51\x52\x50\x68" + bytes(4) + b"\xe8" + bytes(4) + b"\x5a\x59\xff\xe0"
        return data, [(1, row["import"], DIR32), (14, descriptor(row["dll"]), DIR32), (19, DELAY_HELPER, REL32)]
    raise ValueError(f"{row['address']}: no thunk of kind {row['kind']}")


def section_name(address):
    return f".f{address & 0xffffff:06x}"


def write(path, rows=None, decorated=False):
    """Writes the thunks' object, a section each, and returns its path. With decorated (the matching link's), each jmp
    thunk also has the name its import library gives it (_GetProcAddress@8 for __imp__GetProcAddress@8), which asm/'s
    HASP4 calls, as the original's object did (#4820); the non-matching link takes those from the import libraries."""
    rows = read() if rows is None else rows
    strings = bytearray()
    names = {}

    def symbol_name(name):
        if len(name) <= 8:
            return name.encode().ljust(8, b"\0")
        if name not in names:
            names[name] = 4 + len(strings)
            strings.extend(name.encode() + b"\0")
        return b"\0\0\0\0" + struct.pack("<I", names[name])

    sections = [(address, *code(row), row["label"]) for address, row in sorted(rows.items())]
    externals = sorted({symbol for _, _, relocations, _ in sections for _, symbol, _ in relocations})
    index = {name: i for i, name in enumerate(externals)}
    symbols = [symbol_name(name) + struct.pack("<IhHBB", 0, 0, 0, EXTERNAL, 0) for name in externals]
    for number, (_, _, _, label) in enumerate(sections, 1):
        symbols.append(symbol_name(label) + struct.pack("<IhHBB", 0, number, FUNCTION, EXTERNAL, 0))
    if decorated:
        for number, (address, _, _, label) in enumerate(sections, 1):
            name = rows[address]["import"][len("__imp_"):]
            if rows[address]["kind"] == "jmp" and name != label:
                symbols.append(symbol_name(name) + struct.pack("<IhHBB", 0, number, FUNCTION, EXTERNAL, 0))
    headers = bytearray()
    body = bytearray()
    start = 20 + 40 * len(sections)
    for address, data, relocations, _ in sections:
        raw = start + len(body)
        body += data
        relocation_pointer = start + len(body)
        for offset, symbol, kind in relocations:
            body += struct.pack("<IIH", offset, index[symbol], kind)
        headers += section_name(address).encode().ljust(8, b"\0")
        headers += struct.pack("<IIIIIIHHI", 0, 0, len(data), raw, relocation_pointer, 0, len(relocations), 0, CODE)
    table = start + len(body)
    header = struct.pack("<HHIIIHH", 0x14C, len(sections), 0, table, len(symbols), 0, 0)
    with open(path, "wb") as f:
        f.write(header + headers + body + b"".join(symbols) + struct.pack("<I", 4 + len(strings)) + strings)
    return path
