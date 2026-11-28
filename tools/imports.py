#!/usr/bin/env python3
"""The import tables, written from the import libraries as Microsoft's linker writes them (#2746).

usage: imports.py [--check]

An import library holds no tables: its members are short import entries (a DLL's name, a symbol, a hint or an ordinal,
and how the name is spelt), and the linker writes the tables from them. So this does: from the import libraries of
deps/ (the Platform SDK's of deps/vc7, DirectX 9's of deps/dx90bsdk, the Ogg Vorbis SDK's vorbisfile.lib, Creative's
EAX Unified eax.lib), any .def file in config/imports/ (none now), and config/import-tables.csv, which says what the
exe imports and in what order. No byte the linker writes is in either: the description is names, and the import
libraries give the hints and ordinals. What isn't the linker's, the dump's IAT and two bytes of the linker's buffer, is
said as data where it goes.

config/import-tables.csv has a row per import, `dll,symbol,slot,kind,dumped`: the DLL as its import library spells
it, the library's symbol (`_RegCloseKey@4`, whose IAT entry is `__imp__RegCloseKey@4`), its slot in its DLL's IAT,
`import` or `delay` (a /DELAYLOAD DLL's), and for an import the dword the compact exe has in its IAT slot, in hex. The
exe is a dump of the running game, so that's what the dumping machine's loader put there, the address of the function
in its DLL (Windows XP's KERNEL32.dll at 7c800000, EAX.DLL moved to 330000), where the linker writes the import's
hint/name RVA. The rows are in the order the linker met the imports, which is the order of the hint/name table, and the
rest follows from that order:

- **The import directory** has the DLLs in the order of their first row: WINMM, vorbisfile, WS2_32, EAX, KERNEL32,
  USER32, GDI32, ADVAPI32, ole32.
- **The IAT** (the start of .rdata) and the lookup tables after the directory have the DLLs in ASCII order of their
  names (`ADVAPI32.dll` ... `WS2_32.dll`, `ole32.dll`, `vorbisfile.dll`), each DLL's functions by slot, then a zero.
  The lookup tables' entries are the hint/name RVAs (or ordinals), the IAT's the `dumped` values.
- **The hint/name table** is the rows' names in order, each DLL's own name after the first run of its rows: KERNEL32's
  imports come in two runs, the game's and then the C runtime's after ole32's, and `KERNEL32.dll` follows the first.
  An entry is its hint, its name and a zero, padded to an even length, and so is a DLL's name.
- **Delay-loaded DLLs** (d3d9, DINPUT8, DSOUND, DDRAW): a descriptor each in the order of their first row, the lookup
  table and the IAT (in .data) in ASCII order, the names in row order with a hint of 0 (the exe has 0 for
  DirectDrawCreateEx, where DirectX 9's ddraw.lib says 9), a bound IAT of zeros per DLL in descriptor order, and the
  DLL's name and module handle each a section of its own, as the linker puts them among the other objects' .rdata and
  .bss. Each IAT entry starts out at the DLL's thunk, `__imp_load_<symbol>`, which thunks.py writes. The padding of an
  odd-length entry in the names isn't zero in the exe (`d` after DirectInput8Create, `l` after DirectDrawCreateEx): it's
  what was left in the original linker's buffer (LINK 7.0 leaves `R` or `*`), no input's, and
  config/libraries/imports-padding.csv has it, `symbol,byte` (hex), for each entry the dump has a non-zero byte after.

What this writes is an object with a section per table, `imports.obj` (the IAT, import directory, lookup tables and
names) and `delayimp.obj` (the delay-load ones). libraries.py takes them as the members of the library `imports`
(config/libraries.csv), and config/libraries/imports-data.csv places them as any library's data is (library-data.py
found where, given where each run is). Addresses are relocations (an RVA is IMAGE_REL_I386_DIR32NB), so where they
are is the script's alone. The non-matching build leaves `imports.obj` out, as ld writes its own tables from the import
libraries there. LINK 7.0's link (link7.py) leaves both out and writes its own tables: postlink.py's passes then write
the `dumped` values over its IAT (iat.py) and the padding over its delay-load names (delay_names).

--check compares what it writes with the compact exe, when it's there, table by table.
"""
import collections
import csv
import glob
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TABLE = os.path.join(ROOT, "config", "import-tables.csv")
PADDING = os.path.join(ROOT, "config", "libraries", "imports-padding.csv")
DEFINITIONS = os.path.join(ROOT, "config", "imports")
LIBRARIES = [
    ("vc7/PLATFORMSDK/lib", ["AdvAPI32.Lib", "Gdi32.Lib", "Kernel32.Lib", "Ole32.Lib", "User32.Lib", "WinMM.Lib",
                             "WS2_32.Lib"]),
    ("dx90bsdk/sdk/Lib", ["d3d9.lib", "ddraw.lib", "dinput8.lib", "dsound.lib"]),
    ("oggvorbis-win32sdk-1.0.1/lib", ["vorbisfile.lib"]),
    ("eax-unified/lib", ["eax.lib"]),
]
# the library config/libraries.csv has these as, and its members
LIBRARY = "imports"
TABLES = "imports.obj"
DELAY = "delayimp.obj"
IMPORT, DELAYED = "import", "delay"
IMPORT_OBJECT = b"\0\0\xff\xff"
ARCHIVE = b"!<arch>\n"
ORDINAL_FLAG = 0x80000000
IMAGE_BASE = 0x400000
DIR32, DIR32NB = 6, 7
EXTERNAL, STATIC = 2, 3
# an import's name, by its name type: the symbol, the symbol without its prefix, or without its prefix and @n
NAME_ORDINAL, NAME, NAME_NOPREFIX, NAME_UNDECORATE = 0, 1, 2, 3
# the section flags: initialised data, read (and write), and aligned to 4, or 2 for names, or uninitialised
RDATA = 0x40000040
DATA = 0xC0000040
BSS = 0xC0000080
ALIGN_2, ALIGN_4 = 0x00200000, 0x00300000
DESCRIPTOR = 20
DELAY_DESCRIPTOR = 32


class Import(collections.namedtuple("Import", "dll hint name")):
    """A short import entry: its DLL, its hint (its ordinal when it has no name) and the name it's imported by."""


def archive_imports(path):
    """{symbol: Import} of an import library's short import entries."""
    with open(path, "rb") as f:
        data = f.read()
    if data[:len(ARCHIVE)] != ARCHIVE:
        sys.exit(f"{path} isn't an archive")
    found = {}
    position = len(ARCHIVE)
    while position + 60 <= len(data):
        size = int(data[position + 48:position + 58])
        body = data[position + 60:position + 60 + size]
        position += 60 + size + (size & 1)
        if body[:4] != IMPORT_OBJECT:
            continue
        hint, kind = struct.unpack_from("<HH", body, 16)
        symbol, dll = body[20:].split(b"\0")[:2]
        symbol = symbol.decode()
        name_type = kind >> 2 & 7
        name = symbol
        if name_type == NAME_ORDINAL:
            name = None
        elif name_type in (NAME_NOPREFIX, NAME_UNDECORATE):
            name = symbol.lstrip("?@_")
            if name_type == NAME_UNDECORATE:
                name = name.split("@")[0]
        found[symbol] = Import(dll.decode(), hint, name)
    return found


def definition_imports(path):
    """{symbol: Import} of a .def file, as LIB.EXE makes an import library of it: a C name gets its underscore, an
    export's hint is its place among the names in order, and one with NONAME is imported by its ordinal."""
    dll = None
    exports = []
    with open(path) as f:
        for line in f:
            words = line.split()
            if not words:
                continue
            if words[0] == "LIBRARY":
                dll = words[1]
            elif words[0] != "EXPORTS":
                ordinal = next((int(w[1:]) for w in words[1:] if w.startswith("@")), None)
                exports.append((words[0], ordinal, "NONAME" in words[1:]))
    names = sorted(name.split("@")[0] for name, _, noname in exports if not noname)
    found = {}
    for name, ordinal, noname in exports:
        undecorated = name.split("@")[0]
        if noname:
            found["_" + name] = Import(dll, ordinal, None)
        else:
            found["_" + name] = Import(dll, names.index(undecorated), undecorated)
    return found


def library_imports():
    """{symbol: Import} of every import library and .def this takes imports from."""
    found = {}
    for folder, names in LIBRARIES:
        for name in names:
            path = os.path.join(ROOT, "deps", *folder.split("/"), name)
            if not os.path.exists(path):
                sys.exit(f"{os.path.relpath(path, ROOT)} isn't there: the import tables are written from it. "
                         "tools/fetch-deps.sh and extract-deps.sh put it there")
            found.update(archive_imports(path))
    for path in sorted(glob.glob(os.path.join(DEFINITIONS, "*.def"))):
        found.update(definition_imports(path))
    return found


def read():
    with open(TABLE) as f:
        return list(csv.DictReader(f))


class Section:
    """A section being written: its bytes, relocations (offset, symbol, type) and the symbols it defines."""

    def __init__(self, name, flags, align):
        self.name, self.flags = name, flags | align
        self.data = bytearray()
        self.relocations = []
        self.symbols = []
        self.size = None
        # where an entry's padding byte is (names_section)
        self.pads = []

    def label(self, name, external=True):
        self.symbols.append((name, len(self.data), EXTERNAL if external else STATIC))

    def dword(self, value=0, target=None, kind=DIR32NB):
        """A dword, or a relocation to (symbol, offset): the offset goes in the field, as the addend."""
        if target is not None:
            symbol, value = target
            self.relocations.append((len(self.data), symbol, kind))
        self.data += struct.pack("<I", value)

    def even(self):
        if len(self.data) & 1:
            self.data += b"\0"


def entry(text, pad=0):
    """A name with its zero, padded to an even length (with pad)."""
    data = text.encode() + b"\0"
    return data + bytes([pad]) * (len(data) & 1)


def padding():
    """{symbol: byte} of config/libraries/imports-padding.csv: the linker's buffer's leftovers the dump has as the
    padding of those imports' hint/name entries."""
    with open(PADDING) as f:
        return {row["symbol"]: int(row["byte"], 16) for row in csv.DictReader(f)}


def ascii_order(dlls):
    return sorted(dlls, key=lambda dll: dll.encode())


def tables(rows, found):
    """The sections of each member, {member: [Section]}."""
    for row in rows:
        if row["symbol"] not in found:
            sys.exit(f"config/import-tables.csv: no import library has {row['symbol']}")
        if found[row["symbol"]].dll != row["dll"]:
            sys.exit(f"config/import-tables.csv: {row['symbol']} is {found[row['symbol']].dll}'s, not {row['dll']}'s")
    members = {}
    for member, kind in ((TABLES, IMPORT), (DELAY, DELAYED)):
        mine = [row for row in rows if row["kind"] == kind]
        order = list(dict.fromkeys(row["dll"] for row in mine))
        by_slot = {dll: sorted((row for row in mine if row["dll"] == dll), key=lambda row: int(row["slot"]))
                   for dll in order}
        for dll, slots in by_slot.items():
            if [int(row["slot"]) for row in slots] != list(range(len(slots))):
                sys.exit(f"config/import-tables.csv: {dll}'s slots aren't 0 to {len(slots) - 1}")
        members[member] = (write_tables if kind == IMPORT else write_delay)(mine, order, by_slot, found)
    return members


def names_section(rows, found, delay):
    """The hint/name table: each named import's entry in row order, and for the directory's DLLs each DLL's name
    after its first run of rows. Returns the section and where each entry is."""
    names = Section(".idata$6", RDATA, ALIGN_2)
    names.label("$names", external=False)
    at = {}
    pads = padding()
    current = None
    for row in rows + [None]:
        dll = row and row["dll"]
        if not delay and dll != current and current is not None and current not in at:
            at[current] = len(names.data)
            names.data += entry(current)
        current = dll
        if row is None:
            break
        imported = found[row["symbol"]]
        if imported.name is not None:
            at[row["symbol"]] = len(names.data)
            # the delay-load tables' hints are 0
            hint = 0 if delay else imported.hint
            names.data += struct.pack("<H", hint) + entry(imported.name, pads.get(row["symbol"], 0))
            if len(imported.name) % 2 == 0:
                names.pads.append(len(names.data) - 1)
    return names, at


def thunk_table(section, dlls, by_slot, found, name_at, names, iat=False):
    """A lookup table or the IAT (each entry labelled `__imp_<symbol>`, its value the dump's): each DLL's entries by
    slot, a zero after each. Returns where each DLL's starts."""
    starts = {}
    for dll in dlls:
        starts[dll] = len(section.data)
        for row in by_slot[dll]:
            imported = found[row["symbol"]]
            if iat:
                section.label("__imp_" + row["symbol"])
                section.dword(int(row["dumped"], 16))
            elif imported.name is None:
                section.dword(ORDINAL_FLAG | imported.hint)
            else:
                section.dword(target=(names, name_at[row["symbol"]]))
        section.dword()
    return starts


def write_tables(rows, order, by_slot, found):
    names, name_at = names_section(rows, found, False)
    iat = Section(".idata$5", RDATA, ALIGN_4)
    lookup = Section(".idata$4", RDATA, ALIGN_4)
    lookup.label("$lookup", external=False)
    directory = Section(".idata$2", RDATA, ALIGN_4)
    directory.label("$directory", external=False)
    dlls = ascii_order(order)
    iat_at = thunk_table(iat, dlls, by_slot, found, name_at, names, iat=True)
    lookup_at = thunk_table(lookup, dlls, by_slot, found, name_at, names)
    for dll in order:
        directory.label("__IMPORT_DESCRIPTOR_" + os.path.splitext(dll)[0], external=False)
        directory.dword(target=(lookup, lookup_at[dll]))
        directory.dword()
        directory.dword()
        directory.dword(target=(names, name_at[dll]))
        directory.dword(target=(iat, iat_at[dll]))
    directory.label("__NULL_IMPORT_DESCRIPTOR", external=False)
    directory.data += bytes(DESCRIPTOR)
    return [iat, directory, lookup, names]


def write_delay(rows, order, by_slot, found):
    names, name_at = names_section(rows, found, True)
    names.name = ".rdata"
    descriptors = Section(".rdata", RDATA, ALIGN_4)
    descriptors.label("$descriptors", external=False)
    lookup = Section(".rdata", RDATA, ALIGN_4)
    lookup.label("$lookup", external=False)
    bound = Section(".rdata", RDATA, ALIGN_4)
    bound.label("$bound", external=False)
    iat = Section(".data", DATA, ALIGN_4)
    iat.label("$iat", external=False)
    dlls = ascii_order(order)
    lookup_at = thunk_table(lookup, dlls, by_slot, found, name_at, names)
    iat_at = {}
    for dll in dlls:
        iat_at[dll] = len(iat.data)
        for row in by_slot[dll]:
            iat.label("__imp_" + row["symbol"])
            # the thunk that loads the DLL, thunks.py's, until it has
            iat.dword(target=("__imp_load_" + row["symbol"], 0), kind=DIR32)
        iat.dword()
    bound_at = {}
    for dll in order:
        bound_at[dll] = len(bound.data)
        bound.data += bytes(4 * (len(by_slot[dll]) + 1))
    sections = [descriptors, lookup, names, bound, iat]
    for dll in order:
        stem = os.path.splitext(dll)[0]
        name = Section(".rdata", RDATA, ALIGN_4)
        name.label("$" + stem + "_name", external=False)
        name.data += dll.encode() + b"\0"
        module = Section(".bss", BSS, ALIGN_4)
        module.label("__hmod__" + stem, external=False)
        module.size = 4
        sections += [name, module]
        descriptors.label("__DELAY_IMPORT_DESCRIPTOR_" + stem, external=False)
        descriptors.dword(1)  # dlattrRva: what follows is RVAs
        descriptors.dword(target=(name, 0))
        descriptors.dword(target=(module, 0))
        descriptors.dword(target=(iat, iat_at[dll]))
        descriptors.dword(target=(lookup, lookup_at[dll]))
        descriptors.dword(target=(bound, bound_at[dll]))
        descriptors.dword()
        descriptors.dword()
    descriptors.data += bytes(DELAY_DESCRIPTOR)
    return sections


def coff(sections):
    """An object of the sections: a symbol for each label (static ones first), relocations to a section by its first
    label, to anything else by an undefined external of that name."""
    strings = bytearray()

    def short(name):
        if len(name.encode()) <= 8:
            return name.encode().ljust(8, b"\0")
        offset = 4 + len(strings)
        strings.extend(name.encode() + b"\0")
        return b"\0\0\0\0" + struct.pack("<I", offset)

    symbols = []
    index = {}
    first = {}
    for number, section in enumerate(sections, 1):
        first[id(section)] = len(symbols)
        for name, value, storage in section.symbols:
            index[name] = len(symbols)
            symbols.append((name, value, number, storage))
    for section in sections:
        for offset, symbol, kind in section.relocations:
            if not isinstance(symbol, Section) and symbol not in index:
                index[symbol] = len(symbols)
                symbols.append((symbol, 0, 0, EXTERNAL))
    headers = bytearray()
    body = bytearray()
    start = 20 + 40 * len(sections)
    for section in sections:
        raw = 0 if section.size is not None else start + len(body)
        size = section.size if section.size is not None else len(section.data)
        if section.size is None:
            body += section.data
        relocations = start + len(body) if section.relocations else 0
        for offset, symbol, kind in section.relocations:
            target = first[id(symbol)] if isinstance(symbol, Section) else index[symbol]
            body += struct.pack("<IIH", offset, target, kind)
        headers += section.name.encode().ljust(8, b"\0")
        headers += struct.pack("<IIIIIIHHI", 0, 0, size, raw, relocations, 0, len(section.relocations), 0,
                               section.flags)
    table = start + len(body)
    records = b"".join(short(name) + struct.pack("<IhHBB", value, number, 0, storage, 0)
                       for name, value, number, storage in symbols)
    header = struct.pack("<HHIIIHH", 0x14C, len(sections), 0, table, len(symbols), 0, 0)
    return bytes(header + headers + body + records + struct.pack("<I", 4 + len(strings)) + strings)


def delay_names():
    """The delay-load hint/name table as this writes it, and where in it each odd-length entry's padding byte is: what
    postlink.py's delay_names writes over LINK's."""
    names = tables(read(), library_imports())[DELAY][2]
    return bytes(names.data), names.pads


def iat():
    """The IAT as this writes it, the dump's, and the import of each entry, by its offset: what iat.py writes over
    LINK's."""
    section = tables(read(), library_imports())[TABLES][0]
    return bytes(section.data), {value: name for name, value, _ in section.symbols}


def members():
    """[(member, object bytes)] of the library `imports`, as libraries.py takes an archive's."""
    return [(member, coff(sections)) for member, sections in tables(read(), library_imports()).items()]


def check():
    """Each table against the compact exe's, its relocations filled in from where the exe has each table."""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import importlib
    image = importlib.import_module("library-rows").image()
    built = tables(read(), library_imports())
    # where the exe has them, from its data directories: what this checks, not what it's built from
    exe = open(os.path.join(ROOT, "deps", "compact", "gta_sa_compact.exe"), "rb").read()
    pe = struct.unpack_from("<I", exe, 0x3c)[0]
    directory = lambda n: struct.unpack_from("<II", exe, pe + 0x78 + 8 * n)
    iat_rva, iat_size = directory(12)
    import_rva, _ = directory(1)
    delay_rva, _ = directory(13)
    rva = lambda a: struct.unpack_from("<I", image(a, 4))[0]
    iat, table_directory, lookup, names = built[TABLES]
    at = {id(iat): IMAGE_BASE + iat_rva, id(table_directory): IMAGE_BASE + import_rva}
    count = len(table_directory.data) // DESCRIPTOR - 1
    at[id(lookup)] = IMAGE_BASE + min(rva(at[id(table_directory)] + DESCRIPTOR * i) for i in range(count))
    at[id(names)] = at[id(lookup)] + len(lookup.data)
    descriptors, delay_lookup, delay_names, bound, delay_iat = built[DELAY][:5]
    at[id(descriptors)] = IMAGE_BASE + delay_rva
    first = at[id(descriptors)]
    at[id(delay_lookup)] = IMAGE_BASE + min(rva(first + 32 * i + 16) for i in range(len(built[DELAY][5:]) // 2))
    at[id(delay_names)] = at[id(delay_lookup)] + len(delay_lookup.data)
    at[id(bound)] = IMAGE_BASE + rva(first + 20)
    at[id(delay_iat)] = IMAGE_BASE + min(rva(first + 32 * i + 12) for i in range(len(built[DELAY][5:]) // 2))
    for i, section in enumerate(built[DELAY][5:]):
        at[id(section)] = IMAGE_BASE + rva(first + 32 * (i // 2) + 4 + 4 * (i % 2))
    bad = 0
    for member, sections in built.items():
        for section in sections:
            data = bytearray(section.data if section.size is None else bytes(section.size))
            for offset, symbol, kind in section.relocations:
                if isinstance(symbol, Section):
                    value = at[id(symbol)] + struct.unpack_from("<I", data, offset)[0] - (IMAGE_BASE if kind == DIR32NB else 0)
                    struct.pack_into("<I", data, offset, value)
                else:
                    data[offset:offset + 4] = image(at[id(section)] + offset, 4)
            original = image(at[id(section)], len(data)) if section.size is None else bytes(len(data))
            same = original == bytes(data)
            bad += not same
            if not same:
                first_difference = next(i for i in range(len(data)) if original[i:i + 1] != data[i:i + 1])
                print(f"  from +{first_difference:#x}: {bytes(original[first_difference:first_difference + 24])} "
                      f"!= {bytes(data[first_difference:first_difference + 24])}")
            print(f"{member} {section.name:9} {section.symbols[0][0]:28} {at[id(section)]:x} {len(data):5x} "
                  f"{'same' if same else 'differs'}")
    # the header's size of the IAT leaves out the last DLL's zero
    if iat_size != len(iat.data) - 4:
        print(f"the IAT's size is {iat_size:#x}, this one's {len(iat.data):#x}")
        bad += 1
    print(f"{bad} differ")
    return bad


if __name__ == "__main__":
    if "--check" in sys.argv:
        sys.exit(1 if check() else 0)
    for member, data in members():
        print(member, len(data))
