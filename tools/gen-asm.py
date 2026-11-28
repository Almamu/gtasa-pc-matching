#!/usr/bin/env python3
"""Disassembles the game into asm/, one file per function, and writes config/link.txt, the link order.

usage: gen-asm.py

This creates the tree once: asm/ is then source, and functions leave it as they are translated. Every file is assembled
and compared against the executable. An instruction ML can't reproduce is written as bytes, keeping its label.
"""
import bisect
import collections
import concurrent.futures
import glob
import hashlib
import os
import re
import struct
import sys

import pefile
from capstone import CS_ARCH_X86, CS_MODE_32, CS_OP_IMM, CS_OP_MEM, Cs
from capstone.x86 import X86_REG_INVALID

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import vc7
import imports  # noqa: E402

ROOT = vc7.ROOT
EXE = os.path.join(ROOT, "deps", "compact", "gta_sa_compact.exe")
IDA = os.path.join(ROOT, "deps", "ida-android")
ASM = os.path.join(ROOT, "asm")
OBJ = os.path.join(ROOT, "build", "obj")
LINK = os.path.join(ROOT, "config", "link.txt")
PSDK_LIB = os.path.join(vc7.VC7, "PLATFORMSDK", "lib")
# the Ogg Vorbis SDK's import library, vorbisfile.dll's
VORBISFILE_LIB = os.path.join(ROOT, "deps", "oggvorbis-win32sdk-1.0.1", "lib", "vorbisfile.lib")
# Creative's EAX Unified import library, whose imports are by ordinal only
EAX_LIB = os.path.join(ROOT, "deps", "eax-unified", "lib", "eax.lib")
IMPORT_DEFINITIONS = os.path.join(ROOT, "config", "imports")

CODE_SECTIONS = (".text", "_rwcseg")
FALSE_POINTERS = os.path.join(vc7.ROOT, "build", "false-pointers.txt")
# segment attributes per section
SEGMENTS = {
    ".text": "byte public use32 'CODE'",
    "_rwcseg": "byte public use32 'CODE'",
    ".rdata": "byte public use32 READONLY 'CONST'",
    ".data": "byte public use32 'DATA'",
    ".bss": "byte public use32 'BSS'",
    "_TEXT_HA": "byte public use32 'DATA'",
    "_rwdseg": "byte public use32 'DATA'",
    ".rsrc": "byte public use32 READONLY 'CONST'",
}
# how each section is spelled in the source, and what ML calls it in the object
SEGMENT_NAMES = {".data": "_DATA", ".bss": "_BSS", ".rsrc": ".rsrc$01"}
OBJECT_NAMES = {".rsrc": ".rsrc$01"}
# no .model: its default segments would align every object's code
HEADER = (
    ".686p\n.xmm\noption dotname\noption casemap:none\n"
    "assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing\n"
)
# bytes per data file, so ML doesn't get near the size it fails at
DATA_FILE_SIZE = 0x8000
ALIGNMENT = 16
ALIGNED_SECTIONS = (".rdata", ".data", ".bss", "_rwdseg")
LAST_ATTEMPT = 10
BRANCHES = {
    "jmp", "call", "je", "jne", "ja", "jae", "jb", "jbe", "jl", "jle", "jg", "jge", "js", "jns", "jo", "jno", "jp",
    "jnp", "jecxz", "loop", "loope", "loopne",
}
# instructions with an address for an immediate that the database has no reference for: integers can look like one too
ADDRESS_IMMEDIATES = {0x5536d0, 0x5536e0, 0x5536f0, 0x5536fa, 0x5558d3, 0x5876fe, 0x58777b, 0x5d0ea8, 0x72f487}
RESERVED = set(
    """aaa aad aam aas catstr instr sizestr substr add addr ah al and arg assume ax bh bl byte bp bx byte ch cl comm cs cx db dd df dh di dl dq ds dt dup dw dword
    dx eax ebp ebx echo ecx edi edx else end endif endm endp ends eq equ es esi esp exit extern far fs ge gs gt high
    if in include int length local loop low lt macro mask mod name ne near not offset opattr or org out proc ptr public
    purge qword real4 real8 rep ret sal sar sbyte sdword seg segment shl short shr si size sizeof sp ss st str struc
    struct sub subtitle sword tbyte test textequ this title type typedef union while width word xor""".split()
)


def sanitize(name):
    name = re.sub(r"[^A-Za-z0-9_@$?]", "_", name)
    if name[0].isdigit():
        name = "_" + name
    if name.lower() in RESERVED:
        name += "_"
    return name[:200]


def read_tsv(name):
    with open(os.path.join(IDA, name), errors="replace") as f:
        return [line.rstrip("\n").split("\t") for line in f]


def import_symbols():
    """The symbols import libraries give each DLL's functions, by name and for ordinal imports by number."""
    symbols = collections.defaultdict(dict)
    paths = [os.path.join(PSDK_LIB, name) for name in os.listdir(PSDK_LIB) if name.lower().endswith(".lib")]
    for path in paths + [VORBISFILE_LIB]:
        name = os.path.basename(path)
        with open(path, "rb") as f:
            for symbol in re.findall(rb"__imp__[^\0]+", f.read()):
                symbol = symbol.decode()
                symbols[name[:-4].lower()][symbol[7:].split("@")[0]] = symbol
    for symbol, imported in imports.archive_imports(EAX_LIB).items():
        if imported.name is None:
            symbols[imported.dll.lower()[:-4]][imported.hint] = f"__imp_{symbol}"
    for path in glob.glob(os.path.join(IMPORT_DEFINITIONS, "*.def")):
        with open(path) as f:
            for line in f.read().split("EXPORTS\n")[1].splitlines():
                m = re.fullmatch(r"((\w+)(?:@\d+)?)(?: @(\d+) NONAME)?", line)
                table = symbols[os.path.basename(path)[:-4].lower()]
                table[int(m[3]) if m[3] else m[2]] = f"__imp__{m[1]}"
    return symbols


class Game:
    def __init__(self):
        self.pe = pefile.PE(EXE, fast_load=True)
        self.pe.parse_data_directories()
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.image = bytes(self.pe.get_memory_mapped_image())
        self.sections = []
        for s in self.pe.sections:
            name = s.Name.rstrip(b"\0").decode()
            start = self.base + s.VirtualAddress
            raw = start + min(s.SizeOfRawData, s.Misc_VirtualSize)
            self.sections.append((name, start, raw, start + s.Misc_VirtualSize))
        self.first = self.sections[0][1]
        self.end = self.sections[-1][3]
        self.functions = sorted((int(a, 16), int(b, 16)) for a, b in read_tsv("functions.tsv"))
        self.names = {int(a, 16): n for a, n in read_tsv("names.tsv") if len(a) == 8}
        self.xrefs = collections.defaultdict(set)
        self.data_xrefs = collections.defaultdict(set)
        for source, target, kind in read_tsv("xrefs.tsv"):
            self.xrefs[int(source, 16)].add(int(target, 16))
            if kind == "d":
                self.data_xrefs[int(source, 16)].add(int(target, 16))
        self.tables = set()
        self.empty_tables = set()
        self.cases = set()
        self.read_imports()
        self.read_rvas()

    def read_imports(self):
        """Names the import table's slots, and finds what of .rdata only the matching build has."""
        symbols = import_symbols()
        directories = self.pe.OPTIONAL_HEADER.DATA_DIRECTORY
        iat = directories[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IAT"]]
        tables = directories[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]]
        self.import_spans = [
            (self.base + iat.VirtualAddress, self.base + iat.VirtualAddress + iat.Size),
            (self.base + tables.VirtualAddress, next(s[2] for s in self.sections if s[0] == ".rdata")),
        ]
        for library in self.pe.DIRECTORY_ENTRY_IMPORT:
            table = symbols[library.dll.decode().lower()[:-4]]
            for entry in library.imports:
                self.names[entry.address] = table[entry.name.decode() if entry.name else entry.ordinal]

    def read_rvas(self):
        """Finds the dwords holding an RVA, which the linker has to fill for the game to be able to move.

        ML has no imagerel operator, but the base never changes, so they're pointers less the base.
        """
        self.rvas = {}
        self.delay_slots = set()
        directories = self.pe.OPTIONAL_HEADER.DATA_DIRECTORY
        delay = directories[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT"]]
        pos = self.base + delay.VirtualAddress
        while self.dword(pos + 4):
            names = self.base + self.dword(pos + 16)
            slots = self.base + self.dword(pos + 12)
            for field in range(4, 28, 4):
                if self.dword(pos + field):
                    self.rvas[pos + field] = self.base + self.dword(pos + field)
            while self.dword(names):
                # the top bit is an import by ordinal
                if not self.dword(names) & 0x80000000:
                    self.rvas[names] = self.base + self.dword(names)
                self.delay_slots.add(slots)
                names += 4
                slots += 4
            pos += 32

        resources = directories[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_RESOURCE"]]
        start = self.base + resources.VirtualAddress

        def walk(table):
            named, numbered = struct.unpack_from("<HH", self.image, table - self.base + 12)
            for i in range(named + numbered):
                offset = self.dword(table + 16 + 8 * i + 4)
                if offset & 0x80000000:
                    walk(start + (offset & 0x7fffffff))
                else:
                    self.rvas[start + offset] = self.base + self.dword(start + offset)

        walk(start)

    def addresses_only(self, value):
        """The HASP envelope's stub fills its section with addresses of it the database doesn't know about."""
        return self.section(value) == "_TEXT_HA"

    def in_import_tables(self, address):
        return any(a <= address < b for a, b in self.import_spans)

    def bytes(self, start, end):
        return self.image[start - self.base : end - self.base]

    def dword(self, address):
        return struct.unpack_from("<I", self.image, address - self.base)[0]

    def section(self, address):
        for name, start, _, end in self.sections:
            if start <= address < end:
                return name
        return None


class Unit:
    """One asm file."""

    def __init__(self, section, start, end, directory=None):
        self.section, self.start, self.end = section, start, end
        self.directory = directory or section.lstrip("._").lower()
        self.items = []  # code, with the bytes around and between its instructions being tables and padding
        self.code_end = end
        self.limit = end
        self.inner = set()  # addresses in the middle of an instruction


def split_code(game):
    units = []
    for name, start, raw, _ in game.sections:
        if name not in CODE_SECTIONS:
            continue
        starts = sorted({s for s, _ in game.functions if start <= s < raw} | {start})
        ends = dict(game.functions)
        for i, s in enumerate(starts):
            unit = Unit(name, s, starts[i + 1] if i + 1 < len(starts) else raw)
            unit.code_end = min(ends.get(s, s), unit.end)
            # past a function that isn't padding is code the database has no function for
            if game.bytes(unit.code_end, unit.end).strip(b"\xcc\x90"):
                unit.code_end = unit.end
            unit.limit = unit.code_end
            units.append(unit)
    return units


def split_data(game, labels):
    units = []
    for name, start, raw, end in game.sections:
        if name in CODE_SECTIONS:
            continue
        # the rest of a section past its bytes is page rounding, only .data has uninitialised data
        for section, a, b in ((name, start, raw), (".bss", raw, end if name == ".data" else raw)):
            if a >= b:
                continue
            # the import tables are files of their own, as only the matching build lays them out by hand
            cuts = sorted({a, b} | ({x for span in game.import_spans for x in span} if section == ".rdata" else set()))
            for c, d in zip(cuts, cuts[1:]):
                directory = "imports" if game.in_import_tables(c) else None
                # SSE data has to stay aligned wherever a file ends up, so files start where it can
                marks = sorted(x for x in labels if c < x < d and x % ALIGNMENT == 0)
                s = c
                boundary = (c + ALIGNMENT - 1) & -ALIGNMENT
                if not directory and c < boundary < d:
                    units.append(Unit(section, c, boundary, directory))
                    s = boundary
                for mark in marks:
                    if mark - s >= DATA_FILE_SIZE:
                        units.append(Unit(section, s, mark, directory))
                        s = mark
                units.append(Unit(section, s, d, directory))
    return units


def segment_attributes(unit):
    attributes = SEGMENTS[unit.section]
    if unit.section in ALIGNED_SECTIONS and unit.start % ALIGNMENT == 0:
        return attributes.replace("byte", "para", 1)
    return attributes


def indexed(i, game, unit, mnemonic):
    """The address an indexed memory operand goes into in this file, if the instruction has one."""
    if i.mnemonic == mnemonic:
        for op in i.operands:
            if op.type == CS_OP_MEM and op.mem.index != X86_REG_INVALID and game.section(op.mem.disp) in CODE_SECTIONS:
                return op.mem.disp & 0xffffffff
    return None


def case_bytes(i, game):
    """The bytes a switch picks its case from, which the compiler reads with either of these."""
    if i.mnemonic in ("mov", "movzx") and i.operands[1].type == CS_OP_MEM and i.operands[1].size == 1:
        mem = i.operands[1].mem
        # with no scale the register is the base, not the index
        if mem.base != X86_REG_INVALID and mem.index == X86_REG_INVALID and game.section(mem.disp) in CODE_SECTIONS:
            return mem.disp & 0xffffffff
    return None


def walk_table(game, unit, pos):
    """References a jump table's entries, which can go into another file, and returns where it ends."""
    while pos + 4 <= unit.end and pos not in game.cases and game.section(game.dword(pos)) in CODE_SECTIONS:
        game.xrefs[pos].add(game.dword(pos))
        game.data_xrefs[pos].add(game.dword(pos))
        pos += 4
    return pos


def looks_like_table(game, unit, pos):
    """Hand written tables can be indexed from either end, so what's used to read them isn't where they start."""
    return pos % 4 == 0 and pos + 8 <= unit.end and all(unit.start <= game.dword(pos + k) < unit.end for k in (0, 4))


def decode(game, md, unit):
    """Decodes a file's instructions, going around the jump tables found on the way, and adds the tables it finds."""
    unit.items = []
    pos = unit.start
    while pos < unit.limit and pos not in game.cases:
        if pos in game.tables or looks_like_table(game, unit, pos):
            after = walk_table(game, unit, pos)
            if after > pos:
                pos = after
                continue
            game.empty_tables.add(pos)
        i = next(md.disasm(game.bytes(pos, min(pos + 16, unit.limit)), pos, 1), None)
        if i is None:
            break
        unit.items.append(i)
        pos += i.size
        if i.mnemonic == "jmp":
            game.tables.update(t for t in game.data_xrefs.get(i.address, ()) if unit.start <= t < unit.end)
        jump_table = indexed(i, game, unit, "jmp")
        if jump_table:
            game.tables.add(jump_table)
        # the bytes picking a case aren't code, and what comes after them is more tables
        cases = case_bytes(i, game)
        if cases:
            game.cases.add(cases)
    for table in range(pos, unit.end):
        if table in game.tables:
            walk_table(game, unit, table)
    unit.code_end = pos
    unit.inner = {a for i in unit.items for a in range(i.address + 1, i.address + i.size)}


def decode_all(game, md, units):
    """Decodes until no file has a table that was found after it was decoded, as they can be used from anywhere."""
    pending = units
    while pending:
        before = game.tables | game.cases
        for unit in pending:
            decode(game, md, unit)
        found = sorted((game.tables | game.cases) - before)
        pending = [u for u in units if any(u.start <= t < u.end for t in found)]
    # code that looked like a table, or a table going into another file, which would need looking at
    print(f"{len(game.empty_tables)} tables with no entries in their file: {[hex(a) for a in sorted(game.empty_tables)]}")


def label_map(game, units):
    """Names every address something refers to."""
    used = {}
    labels = {}

    def add(address, name):
        name = sanitize(name)
        if name in used:
            name = f"{name}_{address:x}"
        used[name] = address
        labels[address] = name

    for address, name in sorted(game.names.items()):
        if game.first <= address < game.end:
            add(address, name)
    for start, _ in game.functions:
        if start not in labels:
            add(start, f"sub_{start:x}")
    for targets in list(game.xrefs.values()) + [game.rvas.values(), map(game.dword, game.delay_slots)]:
        for target in targets:
            if game.first <= target < game.end and target not in labels:
                prefix = "loc" if game.section(target) in CODE_SECTIONS else "unk"
                add(target, f"{prefix}_{target:x}")
    # a memory operand into the image is an address even if the database has no reference for it, as is a branch
    for unit in units:
        for i in unit.items:
            for op in i.operands:
                target = None
                if op.type == CS_OP_MEM and game.first <= op.mem.disp & 0xffffffff < game.end:
                    target = op.mem.disp & 0xffffffff
                elif op.type == CS_OP_IMM and (game.addresses_only(op.imm & 0xffffffff) or i.mnemonic in BRANCHES):
                    target = op.imm & 0xffffffff
                if target is not None and game.first <= target < game.end:
                    if target not in labels:
                        prefix = "loc" if game.section(target) in CODE_SECTIONS else "unk"
                        add(target, f"{prefix}_{target:x}")
    return labels


def printable(value):
    return all(0x20 <= byte < 0x7f for byte in struct.pack("<I", value)[:3])


def number_pair(value):
    return value & 0xff00ff00 == 0


def hexnum(value):
    return f"0{value:X}h"


def plain(text):
    return re.sub(r"0x[0-9a-f]+", lambda m: hexnum(int(m.group(0), 16)), text)


def fix_mnemonic(mnemonic, ops):
    mnemonic = {"pushal": "pushad", "popal": "popad"}.get(mnemonic, mnemonic)
    if mnemonic == "int3":
        return "int", "3"
    if re.fullmatch(r"(rep |repne |repe )?(stos|movs|scas|cmps|lods)[bwd]", mnemonic):
        ops = ""
    if re.fullmatch(r"st\(\d\)", ops):
        if mnemonic in ("fadd", "fmul", "fsub", "fsubr", "fdiv", "fdivr"):
            ops = "st(0), " + ops
        elif mnemonic in ("faddp", "fmulp", "fsubp", "fsubrp", "fdivp", "fdivrp"):
            ops += ", st(0)"
    return mnemonic, ops


class Writer:
    def __init__(self, game, labels):
        self.game, self.labels = game, labels
        self.force_bytes = collections.defaultdict(set)  # file -> addresses
        self.unresolved = 0
        self.bodies = {}
        self.inside = set()  # labels in the middle of an instruction, written as an offset from their function
        self.starts = set()

    def symbol(self, value, unit, local):
        if value in local:
            return local[value]
        return self.labels.get(value)

    def reference(self, i, op, value, unit, local):
        """The label of an operand. Immediates need a cross reference, as plenty of integers look like addresses."""
        if value in self.game.xrefs.get(i.address, ()) or op.type == CS_OP_MEM or self.game.addresses_only(value):
            return self.symbol(value, unit, local)
        return None

    def need(self, externs, name, value, unit):
        if not unit.start <= value < unit.end:
            externs[name.split("+")[0]] = "near" if self.game.section(value) in CODE_SECTIONS else "byte"

    def rendered(self, i, unit, local, externs):
        """The instruction as text, or None when it can't be written."""
        ops = i.op_str
        if i.mnemonic in BRANCHES and i.operands and i.operands[0].type == CS_OP_IMM:
            target = i.operands[0].imm & 0xffffffff
            name = self.symbol(target, unit, local)
            if name is None:
                return None
            self.need(externs, name, target, unit)
            if i.mnemonic in ("jecxz", "loop", "loope", "loopne"):
                return f"{i.mnemonic} {name}"
            # ML takes forward branches as near otherwise
            size = "short " if i.size == 2 else "near ptr "
            return f"{i.mnemonic} {size}{name}"

        for op in i.operands:
            value = None
            if op.type == CS_OP_IMM:
                value = op.imm & 0xffffffff
            elif op.type == CS_OP_MEM:
                value = op.mem.disp & 0xffffffff
            if value is None:
                continue
            name = self.reference(i, op, value, unit, local)
            if name is None:
                if self.game.first <= value < self.game.end:
                    self.unresolved += 1
                continue
            self.need(externs, name, value, unit)
            literal = f"0x{value:x}"
            if op.type == CS_OP_IMM:
                ops = ops.replace(literal, f"offset {name}", 1)
            elif f"[{literal}]" in ops:
                ops = ops.replace(f"[{literal}]", f"ds:[{name}]", 1)
            else:
                ops = ops.replace(literal, name, 1)

        mnemonic, ops = fix_mnemonic(i.mnemonic, ops)
        ops = ops.replace("xword ptr", "tbyte ptr")
        if i.mnemonic == "lea" and re.search(r", \[0x", ops):
            ops = ops.replace("[", "ds:[", 1)
        for mem in re.findall(r"\[(e[a-ds][xpi]|e[sb]p) \+ (e[a-ds][xpi]|ebp)\b(?! \*|\*)", ops):
            ops = ops.replace(f"[{mem[0]} + {mem[1]}", f"[{mem[0]} + {mem[1]}*1", 1)
        ops = plain(ops)
        return f"{mnemonic} {ops}".strip()

    def as_bytes(self, i, unit, local, externs):
        """The instruction as bytes, with the label of an address operand kept."""
        raw = bytes(i.bytes)
        offset = size = name = None
        for op in i.operands:
            value = None
            if op.type == CS_OP_IMM and i.imm_size == 4:
                value, offset = op.imm & 0xffffffff, i.imm_offset
            elif op.type == CS_OP_MEM and i.disp_size == 4:
                value, offset = op.mem.disp & 0xffffffff, i.disp_offset
            # a relative branch has no address in it, unlike the memory operand of an indirect one
            if value is not None and (op.type == CS_OP_MEM or i.mnemonic not in BRANCHES):
                name = self.reference(i, op, value, unit, local)
                if name:
                    self.need(externs, name, value, unit)
                    break
        comment = f"; {i.mnemonic} {i.op_str}"
        if not name:
            return ["db " + ",".join(hexnum(b) for b in raw) + " " + comment]
        lines = []
        if offset:
            lines.append("db " + ",".join(hexnum(b) for b in raw[:offset]) + " " + comment)
        lines.append(f"dd offset {name}")
        if offset + 4 < len(raw):
            lines.append("db " + ",".join(hexnum(b) for b in raw[offset + 4 :]))
        return lines

    def table_lines(self, unit, local, externs, start, end, data_pointers):
        """Bytes and pointers from start to end."""
        game = self.game
        lines = []
        pos = start
        pending = []

        def flush():
            nonlocal pending
            for j in range(0, len(pending), 16):
                lines.append("db " + ",".join(hexnum(b) for b in pending[j : j + 16]))
            pending = []

        while pos < end:
            if pos in local or pos in self.labels:
                flush()
                lines.append(f"{local[pos] if pos in local else self.labels[pos]}:")
            if pos in game.rvas:
                name = self.symbol(game.rvas[pos], unit, local)
                flush()
                self.need(externs, name, game.rvas[pos], unit)
                lines.append(f"dd offset {name}-{hexnum(game.base)}")
                pos += 4
                continue
            if pos + 4 <= end and pos in data_pointers:
                value = game.dword(pos)
                name = self.symbol(value, unit, local)
                if name:
                    flush()
                    self.need(externs, name, value, unit)
                    lines.append(f"dd offset {name}")
                    pos += 4
                    continue
            pending.append(game.image[pos - game.base])
            pos += 1
        flush()
        return lines

    def inner_label(self, address, unit, local):
        if address in unit.inner:
            return f"{local[unit.start]}+{address - unit.start}"
        return f"L_{address:x}"

    def write(self, unit, stem, data_pointers):
        game = self.game
        externs = {}
        publics = [a for a in sorted(self.unit_labels.get(id(unit), ())) if a not in self.inside]
        local = {a: self.labels[a] for a in sorted(self.unit_labels.get(id(unit), ()))}
        local.setdefault(unit.start, f"L_{unit.start:x}")
        forced = self.force_bytes[stem]

        # branch and table targets inside the file that nothing else names
        for i in unit.items:
            if i.mnemonic in BRANCHES and i.operands and i.operands[0].type == CS_OP_IMM:
                target = i.operands[0].imm & 0xffffffff
                if unit.start <= target < unit.end and target not in local:
                    local[target] = self.inner_label(target, unit, local)
        for pos in range(unit.start, unit.end - 3):
            if pos in data_pointers:
                target = game.dword(pos)
                if unit.start <= target < unit.end and target not in local:
                    local[target] = self.inner_label(target, unit, local)

        body = []
        linemap = {}
        pos = unit.start
        for i in unit.items:
            body += self.table_lines(unit, local, externs, pos, i.address, data_pointers)
            pos = i.address + i.size
            if i.address in local:
                body.append(f"{local[i.address]}:")
            text = None if i.address in forced else self.rendered(i, unit, local, externs)
            if text is None:
                lines = self.as_bytes(i, unit, local, externs)
            else:
                lines = [text]
            for line in lines:
                linemap[len(body)] = i.address
                body.append(line)
        body += self.table_lines(unit, local, externs, pos, unit.end, data_pointers)

        head = [HEADER.rstrip("\n")]
        for name, kind in sorted(externs.items()):
            if name not in local.values():
                head.append(f"extern {name}:{kind}")
        for address in publics:
            head.append(f"public {self.labels[address]}")
        segment = SEGMENT_NAMES.get(unit.section, unit.section)
        head.append(f"{segment} segment {segment_attributes(unit)}")
        first = "\n".join(head).count("\n") + 2
        text = "\n".join(head + body + [f"{segment} ends", "end", ""])
        directory = os.path.join(ASM, unit.directory)
        os.makedirs(directory, exist_ok=True)
        with open(os.path.join(directory, stem + ".asm"), "w") as f:
            f.write(text)
        self.bodies[stem] = (first, len(body), linemap)
        return {first + line: address for line, address in linemap.items()}

    def write_bss(self, unit, stem):
        lines = [HEADER.rstrip("\n")]
        labels = sorted(a for a in self.unit_labels.get(id(unit), ()))
        for address in labels:
            lines.append(f"public {self.labels[address]}")
        segment = SEGMENT_NAMES.get(unit.section, unit.section)
        lines.append(f"{segment} segment {segment_attributes(unit)}")
        pos = unit.start
        for address in labels:
            if address > pos:
                lines.append(f"db {address - pos} dup (?)")
            lines.append(f"{self.labels[address]}:")
            pos = address
        if unit.end > pos:
            lines.append(f"db {unit.end - pos} dup (?)")
        lines += [f"{segment} ends", "end", ""]
        directory = os.path.join(ASM, unit.directory)
        os.makedirs(directory, exist_ok=True)
        with open(os.path.join(directory, stem + ".asm"), "w") as f:
            f.write("\n".join(lines))


def listed_offsets(path):
    """The offset of each line from the segment on, out of an ML listing."""
    with open(path, errors="replace") as f:
        lines = re.findall(r"^ ([0-9A-F]{8})(?:\s|$)", f.read(), re.M)
    return [int(x, 16) for x in lines]


def external_branch(i, unit):
    if i.mnemonic not in BRANCHES or not i.operands or i.operands[0].type != CS_OP_IMM:
        return False
    return not unit.start <= (i.operands[0].imm & 0xffffffff) < unit.end


def coff_section(path, section):
    """Bytes of a section in an object, and the mask of what relocations will fill."""
    with open(path, "rb") as f:
        o = f.read()
    count, _, symbols, nsym, optional = struct.unpack_from("<HIIIH", o, 2)
    for i in range(count):
        header = 20 + optional + 40 * i
        name = o[header : header + 8].rstrip(b"\0").decode("latin1")
        size, data, relocs = struct.unpack_from("<III", o, header + 16)
        nrelocs = struct.unpack_from("<H", o, header + 32)[0]
        if name == section:
            raw = o[data : data + size]
            mask = bytearray(size)
            for r in range(nrelocs):
                at = struct.unpack_from("<I", o, relocs + 10 * r)[0]
                mask[at : at + 4] = b"\1\1\1\1"
            return raw, mask
    return None, None


def unit_range(labels, unit):
    ordered = unit_range.ordered
    return ordered[bisect.bisect_left(ordered, unit.start) : bisect.bisect_left(ordered, unit.end)]


def main():
    game = Game()
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True

    code = split_code(game)
    print(f"{len(code)} code files, decoding")
    decode_all(game, md, code)
    for unit in code:
        for i in unit.items:
            if i.address in ADDRESS_IMMEDIATES:
                game.xrefs[i.address].update(op.imm & 0xffffffff for op in i.operands if op.type == CS_OP_IMM)
    labels = label_map(game, code)
    starts = {i.address for unit in code for i in unit.items}
    inside = set()
    unit_range.ordered = sorted(labels)
    for unit in code:
        for address in [a for a in unit_range(labels, unit) if a in unit.inner]:
            labels[address] = f"{labels[unit.start]}+{address - unit.start}"
            inside.add(address)
    data = split_data(game, labels)
    units = code + data
    print(f"{len(data)} data files, {len(labels)} labels")

    # a pointer is a dword the database has a reference from, or one that holds the address of a label
    data_pointers = set(game.delay_slots)
    inferred = 0
    for source, targets in game.data_xrefs.items():
        if game.section(source) and source + 4 <= game.end and game.dword(source) in targets:
            data_pointers.add(source)
    for name, start, raw, _ in game.sections:
        step_start = (start + 3) & ~3
        for pos in range(step_start, raw - 3, 4):
            value = game.dword(pos)
            if pos not in data_pointers and value in labels and value not in inside:
                # text can look like a label's address, but it doesn't come in tables of them
                if printable(value) and not {game.dword(pos - 4), game.dword(pos + 4)} & labels.keys():
                    continue
                # resources are never pointers, the import tables only hold RVAs, and the HASP envelope is packed
                if name in CODE_SECTIONS + (".rsrc", "_TEXT_HA") or game.in_import_tables(pos):
                    continue
                # something else starts in the middle of it
                if any(pos + k in labels for k in (1, 2, 3)):
                    continue
                data_pointers.add(pos)
                inferred += 1
    # the database and values alike take text and pairs of 16-bit numbers for addresses, and moving what they seem to
    # point at would corrupt them. Jump tables are in code and known from the instructions using them, so they're fine
    def false_pointer(pos):
        if game.section(pos) in CODE_SECTIONS:
            return False
        value = game.dword(pos)
        target = game.section(value)
        function = value in labels and value not in inside and not labels[value].startswith("loc_")
        if target in CODE_SECTIONS and not function:
            return printable(value) or number_pair(value)
        if not number_pair(value) or target == ".rdata":
            return False
        around = [pos + k for k in (-8, -4, 4, 8)]
        numbers = [game.dword(p) for p in around if p not in data_pointers]
        # unwind tables have a pointer every 8 bytes, with small numbers in between
        return any(number_pair(n) and n & 0xffff and n >> 16 for n in numbers) or (
            not value & 0xffff and len(numbers) == len(around)
        )

    false_pointers = sorted(pos for pos in data_pointers - set(game.delay_slots) if false_pointer(pos))
    data_pointers -= set(false_pointers)
    print(f"{len(data_pointers)} data pointers, {inferred} of them inferred from their value")
    with open(FALSE_POINTERS, "w") as f:
        for pos in false_pointers:
            f.write(f"{pos:x} {game.dword(pos):08x}\n")
    print(f"{len(false_pointers)} left out, listed in {FALSE_POINTERS}")

    writer = Writer(game, labels)
    writer.inside, writer.starts = inside, starts
    ordered = sorted(labels)
    writer.unit_labels = {}
    for unit in units:
        a, b = bisect.bisect_left(ordered, unit.start), bisect.bisect_left(ordered, unit.end)
        writer.unit_labels[id(unit)] = ordered[a:b]

    stems = {}
    for unit in units:
        name = labels.get(unit.start, "")
        name = re.sub(r"[^A-Za-z0-9_]", "_", name)[:60].strip("_")
        stems[id(unit)] = f"{unit.start:08x}_{name}" if name else f"{unit.start:08x}"

    os.makedirs(OBJ, exist_ok=True)
    for attempt in range(LAST_ATTEMPT + 1):
        maps = {}
        for unit in units:
            stem = stems[id(unit)]
            if attempt and stem not in dirty:
                continue
            if unit.section == ".bss":
                writer.write_bss(unit, stem)
            else:
                maps[stem] = writer.write(unit, stem, data_pointers)
        wanted = list(maps) + ([stems[id(u)] for u in units if u.section == ".bss"] if not attempt else [])
        by_stem = {stems[id(u)]: u for u in units}
        print(f"pass {attempt}: assembling {len(wanted)} files")
        errors = vc7.assemble(
            [os.path.join(ASM, by_stem[s].directory, s + ".asm") for s in wanted], OBJ
        )
        dirty = set()
        missing = []
        wrong = []
        stuck = []
        wrong_kinds = collections.Counter()
        for stem, line in errors:
            address = maps.get(stem, {}).get(line)
            if address is not None:
                writer.force_bytes[stem].add(address)
                dirty.add(stem)
            else:
                print(f"  {stem}: error at line {line} isn't an instruction")
        for stem in maps:
            if stem in dirty:
                continue
            unit = by_stem[stem]
            path = os.path.join(OBJ, stem + ".obj")
            if not os.path.exists(path):
                missing.append(stem)
                continue
            raw, mask = coff_section(path, OBJECT_NAMES.get(unit.section, unit.section))
            want = game.bytes(unit.start, unit.end)
            if raw is None:
                missing.append(stem)
                continue
            if raw == want or (
                len(raw) == len(want) and not any(not mask[i] and raw[i] != want[i] for i in range(len(raw)))
            ):
                continue
            wrong.append(stem)

        # the listing has each line's offset, so all of a file's wrong instructions show at once
        def compare(stem):
            unit = by_stem[stem]
            source = os.path.join(ASM, unit.directory, stem + ".asm")
            relative = os.path.relpath(source, OBJ).replace("/", "\\")
            vc7.run("ML.EXE", ["/nologo", "/c", "/coff", "/Cp", f"/Fl{stem}.lst", "/Sn", relative], OBJ)
            offsets = listed_offsets(os.path.join(OBJ, stem + ".lst"))[1:]
            return stem, offsets

        with concurrent.futures.ThreadPoolExecutor(20) as pool:
            listed = list(pool.map(compare, wrong))
        for stem, offsets in listed:
            unit = by_stem[stem]
            if not os.path.exists(os.path.join(OBJ, stem + ".obj")):
                missing.append(stem)
                continue
            raw, mask = coff_section(os.path.join(OBJ, stem + ".obj"), OBJECT_NAMES.get(unit.section, unit.section))
            _, count, linemap = writer.bodies[stem]
            spans = {}
            for line, address in linemap.items():
                if line < len(offsets):
                    next_offset = offsets[line + 1] if line + 1 < len(offsets) else len(raw)
                    start, end = spans.get(address, (offsets[line], next_offset))
                    spans[address] = (min(start, offsets[line]), max(end, next_offset))
            wrong_items = []
            for i in unit.items:
                if i.address not in spans or i.address in writer.force_bytes[stem]:
                    continue
                start, end = spans[i.address]
                built = raw[start:end]
                same = len(built) == i.size and all(
                    mask[start + k] or built[k] == i.bytes[k] for k in range(i.size)
                )
                if not same:
                    wrong_items.append(i)
            # a wrong instruction changes the branches over it, so those only count once the rest is right
            branches = [i for i in wrong_items if i.mnemonic in BRANCHES]
            others = [i for i in wrong_items if i.mnemonic not in BRANCHES]
            for i in others or branches:
                if external_branch(i, unit):
                    stuck.append(f"{i.address:x} {i.mnemonic} {i.op_str}")
                    continue
                writer.force_bytes[stem].add(i.address)
                wrong_kinds[i.mnemonic] += 1
                dirty.add(stem)
        forced = sum(len(v) for v in writer.force_bytes.values())
        print(f"  {len(wrong)} wrong, {len(dirty)} to fix, {forced} as bytes, {len(missing)} without an object")
        print(f"  {wrong_kinds.most_common(12)}")
        if stuck:
            print(f"  {len(stuck)} branches out of a file are wrong: {stuck[:6]}")
        # a fatal error stops the rest of ML's batch, so these only need another go
        if missing and attempt == LAST_ATTEMPT:
            sys.exit(f"nothing was assembled for: {missing[:5]}")
        dirty.update(missing)
        if not dirty:
            break

    os.makedirs(os.path.dirname(LINK), exist_ok=True)
    with open(os.path.join(ROOT, "config", "pe-header.bin"), "wb") as f:
        f.write(game.image[: game.pe.OPTIONAL_HEADER.SizeOfHeaders])
    with open(EXE, "rb") as f:
        digest = hashlib.sha256(f.read()).hexdigest()
    with open(os.path.join(ROOT, "config", "gta_sa.sha256"), "w") as f:
        f.write(digest + "\n")
    with open(LINK, "w") as f:
        for unit in units:
            f.write(f"{unit.directory}/{stems[id(unit)]}.asm\n")
    print(f"{writer.unresolved} address-like operands left as numbers")


main()
