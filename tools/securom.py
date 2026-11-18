#!/usr/bin/env python3
"""SecuROM's re-encoding of the functions it rewrote, applied to cl 13's code, so the matching build can link them from
src/ and still be the compact exe byte for byte, with no game exe there.

usage: securom.py            writes config/securom.csv: which dual and equivalent functions the pass links from src/,
                             with SecuROM's sequences and tails it takes from their asm objects, and why the others
                             stay linked from asm/
       securom.py --check    says the same without writing anything

SecuROM moved 500 functions into its own section and patched single instructions of 707 more, and our base's maker put
them back. What it did to cl's code is a deterministic reassembly (docs/decompiling.md#securoms-re-encoding-pass,
#2526), so layout() turns cl's linked bytes of a function into SecuROM's:

- a scale-1 [base + index] has its base and index swapped (esp, which can't be an index, stays the base);
- a zero displacement is dropped, but an ebp base keeps (or takes) a zero disp8: cl's padding leas get shorter;
- cmp r8, r8 is 38 /r, not cl's 3a /r, and test r, r has its ModRM fields swapped;
- a 16-bit immediate that fits in a signed byte is 66 83 /x ib;
- the bytes a short jmp skips, cl's padding, are nops;
- relative branches are laid out again, short where the displacement fits and near otherwise.

That's the whole function in a moved one. In a patched one, only the instructions config/rewritten.csv's ranges touch
are re-encoded: padding becomes nops, and an instruction that gets shorter starts where the range does (where the
crack's jmp to SecuROM's stub was), or ends where cl's did if it doesn't fit from there, with nops round it.

What no rule gives comes from the function's own asm object, which the build assembles anyway and which is the compact
exe's slot byte for byte (its relocations done against the link's map). Nothing comes from a game exe:
- SecuROM's inline sequences, which the maker collapsed: a long push of a small value, a branch it laid out near, a pad
  it dropped or put in, 470510's folded cmp, 49af10's shr ebp, 0. find_sequences() aligns the rules' output with the
  asm's instruction by instruction, and each place they differ has to be one such sequence: one of cl's instructions
  at most, pads aside, for at most MOST_SPLICED bytes of SecuROM's. The table's sequences column has them as offsets:
  near@<cl's offset> for a branch laid out near (its bytes are the rules', from cl's target), and
  <low>-<high>=<low>-<high> for cl's bytes between two offsets of its code replaced by the asm's between two offsets of
  the slot (a pad dropped has an empty asm range, one put in an empty cl range). The function's own code is still cl's.
- the bytes after a moved function's code where SecuROM's code doesn't fill its slot: SecuROM's own (its stubs), which
  go exactly as far as cl's code does (as the original's did), with nops after them. The tail column has their offsets.
Each slot is checked against the asm object byte for byte, in the build too, and a function that isn't is refused, as
one with a jump table or another absolute reference into its own code is (the rules don't move those). No byte of the
game is kept in config/securom.csv. The compact exe is only an extra check here: where it's there, securom.py compares
the whole build with it.
"""
import argparse
import csv
import difflib
import os
import re
import struct
import sys

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import coff

TABLE = os.path.join(build.ROOT, "config", "securom.csv")
FIELDS = ["address", "tail", "sequences", "funclet_fill", "refused"]
REWRITTEN = os.path.join(build.ROOT, "config", "rewritten.csv")
NEAR = "near"
SPLICE = "splice"
SEQUENCE = re.compile(r"^(?:near@([0-9a-f]+)|([0-9a-f]+)-([0-9a-f]+)=([0-9a-f]+)-([0-9a-f]+))$")
# the most bytes of SecuROM's one sequence may put in: 470510's folded cmp is 11
MOST_SPLICED = 16
# COFF's i386 relocations
DIR32 = 0x06
REL32 = 0x14
NOP = 0x90
MOVED = "moved"
PATCHED = "patched"
# 66 + one of these with an imm16 is an ALU op on ax: add, or, adc, sbb, and, sub, xor, cmp
AX_IMMEDIATE = (0x05, 0x0D, 0x15, 0x1D, 0x25, 0x2D, 0x35, 0x3D)
JCC_SHORT = range(0x70, 0x80)
SHORT_ONLY = range(0xE0, 0xE4)
OPERAND_SIZE = 0x66
# a function placed from src/, in a link's map
PLACED = re.compile(r"^ \.f[0-9a-f]{6}\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) ")
# a symbol and its address, in a link's map
MAP_SYMBOL = re.compile(r"^\s+0x([0-9a-f]+)\s+([^\s=]+)(\s+=\s+(?:([^\s()+]+)$)?)?")

_md = Cs(CS_ARCH_X86, CS_MODE_32)
_md.detail = True


class Unpredictable(Exception):
    """The rules can't give this function's bytes."""


def signed(data):
    return int.from_bytes(data, "little", signed=True) if data else 0


def fits8(value):
    return -128 <= value < 128


def one_byte_opcode(i):
    return i.opcode[1] == 0 and i.opcode[0] != 0x0F


def is_padding(i):
    """cl's padding: nop, mov edi, edi and the leas of a register to itself."""
    b = bytes(i.bytes)
    if b in (b"\x90", b"\x8b\xff"):
        return True
    return i.mnemonic == "lea" and len(i.operands) == 2 and i.operands[1].mem.index == 0 and \
        i.operands[1].mem.disp == 0 and i.operands[0].reg == i.operands[1].mem.base


def reencode(i):
    """One instruction that isn't a relative branch, as SecuROM encodes it."""
    b = bytes(i.bytes)
    mo = i.modrm_offset
    prefixes = b[: len(b) - len(b.lstrip(bytes([OPERAND_SIZE, 0xF2, 0xF3, 0x2E, 0x36, 0x3E, 0x26, 0x64, 0x65, 0xF0])))]
    wide16 = OPERAND_SIZE in prefixes
    if not mo:
        op = b[len(prefixes)] if len(b) > len(prefixes) else None
        if wide16 and op in AX_IMMEDIATE and len(b) == len(prefixes) + 3 and fits8(signed(b[-2:])):
            return prefixes + bytes([0x83, 0xC0 | (op & 0x38), b[-2] & 0xFF])
        return b
    head, modrm = b[:mo], b[mo]
    mod, reg, rm = modrm >> 6, (modrm >> 3) & 7, modrm & 7
    pos = mo + 1
    sib = None
    if mod != 3 and rm == 4:
        sib = b[pos]
        pos += 1
    if mod == 1:
        size = 1
    elif mod == 2 or (mod == 0 and (rm == 5 or (sib is not None and sib & 7 == 5))):
        size = 4
    else:
        size = 0
    disp = signed(b[pos : pos + size])
    rest = b[pos + size :]
    op = i.opcode[0] if one_byte_opcode(i) else None
    if wide16 and op == 0x81 and len(rest) == 2 and fits8(signed(rest)):
        head, rest = head[:-1] + b"\x83", rest[:1]
    if mod == 3:
        if op == 0x3A:
            return head[:-1] + b"\x38" + bytes([0xC0 | rm << 3 | reg]) + rest
        if op == 0x85:
            return head + bytes([0xC0 | rm << 3 | reg]) + rest
        return head + bytes([modrm]) + rest
    if sib is not None:
        scale, index, base = sib >> 6, (sib >> 3) & 7, sib & 7
        no_base = mod == 0 and base == 5
        if scale == 0 and index != 4 and not no_base and base != 4:
            index, base = base, index
    else:
        base, no_base = rm, mod == 0 and rm == 5
    if not no_base and disp == 0:
        # an ebp base can't go without one
        mod, size = (1, 1) if base == 5 else (0, 0)
    out = head + bytes([mod << 6 | reg << 3 | (4 if sib is not None else base)])
    if sib is not None:
        out += bytes([scale << 6 | index << 3 | base])
    if size == 1:
        out += struct.pack("<b", disp)
    elif size == 4:
        out += struct.pack("<i", disp)
    return out + rest


def decode(code, address):
    found = list(_md.disasm(code, address))
    if sum(i.size for i in found) != len(code):
        raise Unpredictable(f"{address:x}: capstone decodes {sum(i.size for i in found)} of {len(code)} bytes")
    return found


def internal_references(found, start, end):
    """Absolute references into the code itself: jump tables and the like, which the pass doesn't move."""
    for i in found:
        if i.bytes[0] in (0xE8, 0xE9, 0xEB) or i.bytes[0] in JCC_SHORT or i.bytes[0] in SHORT_ONLY or \
                (i.bytes[0] == 0x0F and 0x80 <= i.bytes[1] < 0x90):
            continue
        for op in i.operands:
            value = op.imm if op.type == 2 else op.mem.disp if op.type == 3 else None
            if value is not None and start <= value & 0xFFFFFFFF < end:
                raise Unpredictable(f"{i.address:x} refers to {value & 0xFFFFFFFF:x}, inside the function")


def branch_of(i):
    """(kind, condition, target) of a relative branch, or None."""
    b = bytes(i.bytes)
    if b[0] in JCC_SHORT:
        return "jcc", b[0] & 0x0F, i.address + i.size + signed(b[1:2])
    if b[0] == 0x0F and 0x80 <= b[1] < 0x90:
        return "jcc", b[1] & 0x0F, i.address + i.size + signed(b[2:6])
    if b[0] == 0xEB:
        return "jmp", None, i.address + i.size + signed(b[1:2])
    if b[0] == 0xE9:
        return "jmp", None, i.address + i.size + signed(b[1:5])
    if b[0] == 0xE8:
        return "call", None, i.address + i.size + signed(b[1:5])
    if b[0] in SHORT_ONLY:
        return "short", b[0], i.address + i.size + signed(b[1:2])
    return None


def branch_bytes(kind, condition, near, displacement):
    if kind == "call":
        return b"\xe8" + struct.pack("<i", displacement)
    if kind == "short":
        return bytes([condition]) + struct.pack("<b", displacement)
    if kind == "jmp":
        return b"\xe9" + struct.pack("<i", displacement) if near else b"\xeb" + struct.pack("<b", displacement)
    return bytes([0x0F, 0x80 | condition]) + struct.pack("<i", displacement) if near else \
        bytes([0x70 | condition]) + struct.pack("<b", displacement)


def branch_size(kind, near):
    if kind == "call":
        return 5
    if kind == "short" or not near:
        return 2
    return 5 if kind == "jmp" else 6


def layout(code, address, sequences=()):
    """A moved function's code, cl's linked bytes, as SecuROM re-assembled it at the same address, with SecuROM's
    sequences (parse_sequences) put in: a branch it laid out near, and cl's instructions from one offset to another
    replaced by bytes it had there (the function's asm object's), nothing for a dropped pad, or put in before an
    instruction. Returns the bytes and the items, [cl's address, bytes or None, branch, cl's end] and the sequence's
    index for what a sequence put in, with their new offsets."""
    found = decode(code, address)
    end = address + len(code)
    internal_references(found, address, end)
    items = []  # [original address, bytes or None, branch, original end]
    skip_until = None
    for n, i in enumerate(found):
        if skip_until is not None and i.address < skip_until:
            continue
        skip_until = None
        branch = branch_of(i)
        if branch and branch[0] == "jmp" and i.bytes[0] == 0xEB and branch[2] > i.address + i.size:
            skipped = [j for j in found[n + 1 :] if j.address < branch[2]]
            if skipped and skipped[-1].address + skipped[-1].size == branch[2] and all(is_padding(j) for j in skipped):
                # the padding a jmp skips is nops, the jmp as it was
                items.append([i.address, bytes(i.bytes) + bytes([NOP]) * (branch[2] - i.address - i.size), None, branch[2]])
                skip_until = branch[2]
                continue
        if branch:
            items.append([i.address, None, list(branch) + [False], i.address + i.size])
        else:
            items.append([i.address, reencode(i), None, i.address + i.size])
    starts = {item[0] for item in items}
    for item in items:
        if item[2] and address <= item[2][2] < end and item[2][2] not in starts:
            raise Unpredictable(f"{item[0]:x} branches to {item[2][2]:x}, which isn't an instruction")
    for n, sequence in enumerate(sequences):
        if sequence[0] == NEAR:
            item = next((item for item in items if item[0] == address + sequence[1]), None)
            if item is None or not item[2] or item[2][0] not in ("jmp", "jcc"):
                raise Unpredictable(f"{address + sequence[1]:x} isn't a branch SecuROM can lay out near")
            item[2][3] = True
            continue
        _, low, high, spliced = sequence
        first = next((n for n, item in enumerate(items) if item[0] == address + low), None)
        last = next((n for n, item in enumerate(items) if item[3] == address + high), None) if high > low else None
        if first is None or (high > low and (last is None or last < first)):
            raise Unpredictable(f"{address + low:x}-{address + high:x} isn't whole instructions of cl's")
        # a branch to what's replaced goes to the start of what's put there, and to what something's put in before
        # goes to what's put in
        key = address + low
        items[first : last + 1 if high > low else first] = [[key, spliced, None, address + high if high > low else None, n]]
    keyed = [item for item in items if item[0] is not None]
    for item in items:
        if item[2] and address <= item[2][2] < end and item[2][2] not in {k[0] for k in keyed}:
            raise Unpredictable(f"{item[0]:x} branches to {item[2][2]:x}, which a sequence replaces")

    def moved_to(target):
        """Where a branch's target is once the code is laid out again: the code's own end is its new end."""
        return new.get(target, new_end if target == end else target) if address <= target <= end else target

    # short wherever it fits: start short and make near what doesn't, until nothing changes
    while True:
        new = {}
        at = address
        offsets = []
        for item in items:
            if item[0] is not None:
                new.setdefault(item[0], at)
            offsets.append(at)
            at += len(item[1]) if item[1] is not None else branch_size(item[2][0], item[2][3])
        new_end = at
        changed = False
        for n, item in enumerate(items):
            if not item[2] or item[2][3] or item[2][0] in ("call", "short"):
                continue
            if not fits8(moved_to(item[2][2]) - (offsets[n] + 2)):
                item[2][3] = True
                changed = True
        if not changed:
            break
    out = bytearray()
    placed = []
    for n, item in enumerate(items):
        placed.append((item, offsets[n] - address))
        if item[1] is not None:
            out += item[1]
            continue
        kind, condition, target, near = item[2]
        displacement = moved_to(target) - (offsets[n] + branch_size(kind, near))
        if kind == "short" and not fits8(displacement):
            raise Unpredictable(f"{item[0]:x}: a loop or jecxz doesn't reach")
        out += branch_bytes(kind, condition, near, displacement)
    return bytes(out), placed


def rewrite_moved(code, address, sequences=()):
    """A moved function's code, cl's linked bytes, as SecuROM re-assembled it at the same address."""
    return layout(code, address, sequences)[0]


def rewrite_patched(code, address, ranges):
    """A patched function's code with the instructions in its patched ranges re-encoded, the rest left as cl's."""
    out = bytearray(code)
    # cl puts a function's jump tables after its code, where capstone stops, and the crack only patched code
    found = list(_md.disasm(code, address))
    decoded = address + sum(i.size for i in found)
    if any(high > decoded for low, high in ranges):
        raise Unpredictable(f"{address:x}: a patched range is past what decodes as code, at {decoded:x}")
    for i in found:
        start, end = i.address, i.address + i.size
        if not any(low < end and start < high for low, high in ranges):
            continue
        if branch_of(i):
            raise Unpredictable(f"{start:x}: a patched branch")
        offset = start - address
        if is_padding(i):
            out[offset : offset + i.size] = bytes([NOP]) * i.size
            continue
        new = reencode(i)
        if len(new) > i.size:
            raise Unpredictable(f"{start:x}: SecuROM's form is longer than cl's")
        # it starts where the crack's jmp did, or ends where cl's did if it can't, with nops round it
        at = max(start, min(low for low, high in ranges if low < end and start < high))
        at = min(at, end - len(new)) - address
        out[offset : offset + i.size] = bytes([NOP]) * i.size
        out[at : at + len(new)] = new
    return bytes(out)


def read_rewritten():
    """config/rewritten.csv by address: (kind, [(start, end)])."""
    found = {}
    with open(REWRITTEN) as f:
        for row in csv.DictReader(f):
            ranges = []
            for part in row["ranges"].split():
                low, _, high = part.partition("-")
                ranges.append((int(low, 16), int(high, 16)))
            found[int(row["address"], 16)] = (row["kind"], ranges)
    return found


def read_table():
    return {int(row["address"], 16): row for row in build.read_file(TABLE)}


def candidates():
    """The rewritten functions with source that's cl's code but for SecuROM's encodings: dual and equivalent."""
    return {
        int(row["address"], 16): row for row in build.read_rows(build.MATCHED)
        if row["status"] in (build.DUAL, build.EQUIVALENT)
    }



def stale(table):
    """What doesn't agree between config/securom.csv and config/matched/, which securom.py puts right."""
    rows = candidates()
    problems = [f"{address:x} is {rows[address]['status']} and config/securom.csv has no row for it"
                for address in sorted(set(rows) - set(table))]
    problems += [f"config/securom.csv has {address:x}, which isn't dual or equivalent" for address in sorted(set(table) - set(rows))]
    return problems


def passed(table):
    """The addresses the pass gives the compact exe's bytes for, which the matching build links from src/ where the
    compact exe is there."""
    return {address for address, row in table.items() if not row["refused"]}


def linked(table):
    """The rows the pass links from src/, by address: all that aren't refused."""
    return {address: row for address, row in table.items() if not row["refused"]}


def parse_range(text):
    low, _, high = text.partition("-")
    return int(low, 16), int(high, 16)


def parse_sequences(text):
    """The sequences column: near@<offset> for a branch SecuROM laid out near, and <low>-<high>=<low>-<high> for cl's
    bytes from one offset of its code to another replaced by the asm object's between two offsets of the slot."""
    found = []
    for part in text.split():
        m = SEQUENCE.match(part)
        if not m:
            raise Unpredictable(f"config/securom.csv's sequence {part!r} isn't one")
        if m[1]:
            found.append((NEAR, int(m[1], 16)))
        else:
            found.append((SPLICE, int(m[2], 16), int(m[3], 16), int(m[4], 16), int(m[5], 16)))
    return found


def format_sequences(sequences):
    return " ".join(
        f"near@{s[1]:x}" if s[0] == NEAR else f"{s[1]:x}-{s[2]:x}={s[3]:x}-{s[4]:x}" for s in sequences
    )


def asm_objects(addresses):
    """The assembled asm/ object of each of these functions, by address: what the build assembles anyway."""
    found = {}
    for path in build.sources():
        name = os.path.basename(path)
        if path.endswith(build.ASM) and re.match(r"[0-9a-f]{8}_", name) and int(name[:8], 16) in addresses:
            found[int(name[:8], 16)] = build.object_path(path)
    missing = set(addresses) - set(found)
    if missing:
        sys.exit(f"no asm/ file for {', '.join(f'{a:x}' for a in sorted(missing))}")
    return found


def external_names(objects):
    """What the objects' relocations refer to that they don't define, which a link's map has the address of."""
    names = set()
    for path in objects.values():
        obj = coff.Object(path)
        for section in obj.sections:
            for _, symbol, _ in section["relocations"]:
                if obj.symbols[symbol]["section"] <= 0:
                    names.add(obj.symbols[symbol]["name"])
    return names


def read_map(path_map, names):
    """How much of each placed function is cl's code, by its address, and the addresses of those names, from a link's
    map."""
    sizes, symbols = {}, {}
    with open(path_map, errors="replace") as f:
        for line in f:
            m = PLACED.match(line)
            if m:
                sizes[int(m[1], 16)] = int(m[2], 16)
                continue
            m = MAP_SYMBOL.match(line)
            if m:
                # the script's assignments are as the objects name them, and of one name to another give the other's
                # address too; ld shows an object's symbol without its leading underscore, if it has one
                for name in ((m[2], m[4]) if m[3] else ("_" + m[2], m[2])):
                    if name in names:
                        symbols.setdefault(name, set()).add(int(m[1], 16))
    # a name that could be two things is none
    return sizes, {name: found.pop() for name, found in symbols.items() if len(found) == 1}


def asm_slot(path, address, symbols):
    """The function's slot as its asm object has it, which is the compact exe's: the object's code at the function's
    address, with its relocations done against what the link put where."""
    obj = coff.Object(path)
    code = [n for n, section in enumerate(obj.sections) if section["flags"] & coff.EXECUTE]
    if len(code) != 1:
        raise Unpredictable(f"{os.path.basename(path)} has {len(code)} code sections")
    section = obj.sections[code[0]]
    data = bytearray(section["data"])
    for offset, index, kind in section["relocations"]:
        symbol = obj.symbols[index]
        if symbol["section"] == code[0] + 1:
            target = address + symbol["value"]
        elif symbol["section"] <= 0 and symbol["name"] in symbols:
            target = symbols[symbol["name"]] + symbol["value"]
        else:
            raise Unpredictable(f"{os.path.basename(path)} refers to {symbol['name']}, which the link doesn't have")
        addend = struct.unpack_from("<i", data, offset)[0]
        if kind == REL32:
            value = target + addend - (address + offset + 4)
        elif kind == DIR32:
            value = target + addend
        else:
            raise Unpredictable(f"{os.path.basename(path)} has a relocation of type {kind}")
        struct.pack_into("<I", data, offset, value & 0xFFFFFFFF)
    return bytes(data)


def is_pad(i, placed, address):
    """One of cl's pads: padding, or the short jmp over padding the rules keep with nops after it."""
    if is_padding(i):
        return True
    item = next((item for item, at in placed if at == i.address - address), None)
    return bool(item and item[2] is None and item[1] and item[1][0] == 0xEB and len(item[1]) > 2)


def key(i):
    """What has to be the same in both for two instructions to be the same one: not a branch's size or displacement."""
    return ("branch", i.mnemonic) if branch_of(i) else (i.mnemonic, i.op_str)


def find_sequences(code, address, asm):
    """Where SecuROM's code, the function's asm object's, differs from what the rules make of cl's: its sequences, as
    parse_sequences has them. The two are aligned instruction by instruction; each place they differ has to be one
    sequence of a known kind, or the function is refused."""
    ours, placed = layout(code, address)
    mine = decode(ours, address)
    theirs = list(_md.disasm(asm[: len(asm.rstrip(bytes([NOP])))], address))
    starts = {at: item for item, at in placed}
    ends = {at + (len(item[1]) if item[1] is not None else branch_size(item[2][0], item[2][3])): item
            for item, at in placed}

    def cl_span(low, high):
        """cl's offsets of the items that are ours between two offsets."""
        if low not in starts or (high > low and high not in ends):
            raise Unpredictable(f"SecuROM's code differs from the rules' at +{low:x} inside one of cl's instructions")
        return starts[low][0] - address, (ends[high][3] - address if high > low else starts[low][0] - address)

    sequences = []
    matcher = difflib.SequenceMatcher(None, [key(i) for i in mine], [key(i) for i in theirs], autojunk=False)
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag == "equal":
            for a, b in zip(mine[i1:i2], theirs[j1:j2]):
                if branch_of(a):
                    if a.size == b.size:
                        continue
                    if a.size != 2 or b.size not in (5, 6) or branch_of(a)[0] not in ("jmp", "jcc"):
                        raise Unpredictable(f"+{a.address - address:x}: a branch SecuROM laid out other than short or near")
                    sequences.append((NEAR, starts[a.address - address][0] - address))
                elif bytes(a.bytes) != bytes(b.bytes):
                    # a long push of a small value, and the like
                    low, high = cl_span(a.address - address, a.address - address + a.size)
                    sequences.append((SPLICE, low, high, b.address - address, b.address + b.size - address))
            continue
        if i1 == len(mine):
            # what's after the code: the tail
            break
        low = mine[i1].address - address
        high = mine[i2 - 1].address + mine[i2 - 1].size - address if i2 > i1 else low
        if any(branch_of(i) and not is_pad(i, placed, address) for i in mine[i1:i2]):
            raise Unpredictable(f"+{low:x}: a sequence in place of one of cl's branches")
        taken = [i for i in mine[i1:i2] if not is_pad(i, placed, address)]
        a_low = theirs[j1].address - address if j1 < len(theirs) else len(asm)
        a_high = theirs[j2 - 1].address + theirs[j2 - 1].size - address if j2 > j1 else a_low
        before = starts.get(low - 2)
        if low not in starts and before and is_pad(mine[i1 - 1], placed, address) and j1 and \
                bytes(theirs[j1 - 1].bytes[:1]) == b"\xeb" and theirs[j1 - 1].size == 2:
            # the pad a short jmp skips, dropped: SecuROM's jmp goes in with it (eb 00, #2526)
            low, a_low = low - 2, theirs[j1 - 1].address - address
        if len(taken) > 1 or a_high - a_low > MOST_SPLICED:
            raise Unpredictable(f"SecuROM's code differs from the rules' at +{low:x} by more than a sequence: "
                                f"{len(taken)} of cl's instructions, {a_high - a_low} bytes of its own")
        sequences.append((SPLICE, *cl_span(low, high), a_low, a_high))
    return sequences


def slot_bytes(code, address, kind, ranges, asm, row):
    """A function's slot as the pass makes it: cl's code re-encoded by the rules, with SecuROM's sequences the table
    has from the asm object, and the tail it has. Checked byte for byte against the asm object's slot: an Unpredictable
    says where it isn't."""
    if kind != MOVED:
        out = rewrite_patched(code, address, ranges)
        if out != asm[: len(out)]:
            raise Unpredictable("the rules' code isn't SecuROM's")
        return out
    sequences = []
    for s in parse_sequences(row["sequences"]):
        if s[0] == SPLICE and not (0 <= s[3] <= s[4] <= len(asm)):
            raise Unpredictable(f"a sequence at +{s[3]:x}-{s[4]:x} is outside the slot")
        sequences.append(s if s[0] == NEAR else (SPLICE, s[1], s[2], asm[s[3] : s[4]]))
    out, placed = layout(code, address, sequences)
    # each spliced range is where the asm has it
    at = {item[4]: offset for item, offset in placed if len(item) > 4}
    for n, s in enumerate(parse_sequences(row["sequences"])):
        if s[0] == SPLICE and at.get(n) != s[3]:
            raise Unpredictable(f"the sequence from +{s[3]:x} isn't where SecuROM had it")
    if out != asm[: len(out)]:
        first = next((n for n in range(len(out)) if n >= len(asm) or out[n] != asm[n]), len(out))
        raise Unpredictable(f"SecuROM's bytes differ from the rules' at +{first:#x}"
                            + (": one of its sequences" if not row["sequences"] else ""))
    # SecuROM's own bytes after the code go as far as cl's code did, with nops after them
    end = max(len(out), len(code))
    if asm[end:] != bytes([NOP]) * (len(asm) - end):
        raise Unpredictable(f"the slot isn't nops after +{end:x}, where cl's code ends")
    tail = f"{len(out):x}-{end:x}" if asm[len(out) : end].strip(bytes([NOP])) else ""
    if tail != row["tail"]:
        raise Unpredictable(f"the bytes after the code are {tail or 'nops'}, where config/securom.csv has "
                            f"{row['tail'] or 'nops'}")
    return out + asm[len(out) :]


def apply(path, path_map, table, functions):
    """Rewrites the functions the table has in a linked exe, in place. functions has their config/functions.csv size by
    address. Returns why it couldn't for those it couldn't."""
    with open(path, "rb") as f:
        data = bytearray(f.read())
    ranges = build.file_ranges(data)
    objects = asm_objects(set(table))
    sizes, symbols = read_map(path_map, external_names(objects))
    rewritten = read_rewritten()
    failed = {}
    for address, row in sorted(table.items()):
        slot = functions[address]
        offset = build.file_offset(ranges, address)
        kind, patched = rewritten[address]
        try:
            asm = asm_slot(objects[address], address, symbols)
            if len(asm) != slot:
                raise Unpredictable(f"its asm object is {len(asm)} bytes, and its slot {slot}")
            code = slot_bytes(bytes(data[offset : offset + sizes[address]]), address, kind, patched, asm, row)
        except Unpredictable as e:
            failed[address] = str(e)
            continue
        data[offset : offset + len(code)] = code
    with open(path, "wb") as f:
        f.write(data)
    return failed


def function_sizes():
    with open(os.path.join(build.ROOT, "config", "functions.csv")) as f:
        return {int(row["address"], 16): int(row["size"]) for row in csv.DictReader(f)}


def generate(write):
    """Links the original build with every dual and equivalent function from src/, finds each one's sequences and tail
    against its asm object, rewrites them, and says which come out as the asm's bytes. The compact exe isn't needed;
    where it's there, the whole build is compared with it too."""
    compact = build.read_original()
    rows = candidates()
    functions = function_sizes()
    rewritten = read_rewritten()
    files = build.sources()
    build.assemble(build.asm_files(files, build.read_placed()))
    table = {}
    for address, row in sorted(rows.items()):
        out = {"address": row["address"], "tail": "", "sequences": "", "funclet_fill": row["funclet_fill"] if row["funclets"] else "",
               "refused": ""}
        if address not in rewritten:
            out["refused"] = "it isn't in config/rewritten.csv"
        table[address] = out
    trial = {address: row for address, row in table.items() if not row["refused"]}
    linked_exe = os.path.join(build.OBJ, "gta_sa_securom.exe")
    output = os.path.join(build.OBJ, "gta_sa_securom_headers.exe")
    build.link(files, build.read_placed(rewritten=trial), linked_exe, output, "securom")
    with open(output, "rb") as f:
        result = f.read()
    ours = build.file_ranges(result)
    funclets = {address: [int(a, 16) for a in rows[address]["funclet_files"].split()] for address in trial}
    objects = asm_objects(set(trial) | {a for found in funclets.values() for a in found})
    sizes, symbols = read_map(linked_exe[:-4] + ".map", external_names(objects))
    for address, row in trial.items():
        kind = rewritten[address][0]
        offset = build.file_offset(ours, address)
        code = result[offset : offset + sizes[address]]
        try:
            asm = asm_slot(objects[address], address, symbols)
            if kind == MOVED:
                row["sequences"] = format_sequences(find_sequences(code, address, asm))
                out, _ = layout(code, address, [
                    s if s[0] == NEAR else (SPLICE, s[1], s[2], asm[s[3] : s[4]]) for s in parse_sequences(row["sequences"])
                ])
                end = max(len(out), len(code))
                if asm[len(out) : end].strip(bytes([NOP])):
                    row["tail"] = f"{len(out):x}-{end:x}"
            slot_bytes(code, address, kind, rewritten[address][1], asm, row)
            for start in funclets[address]:
                theirs = asm_slot(objects[start], start, symbols)
                at = build.file_offset(ours, start)
                if result[at : at + len(theirs)] != theirs:
                    raise Unpredictable(f"its funclets at {start:x} aren't the asm's")
        except Unpredictable as e:
            row["refused"] = str(e)
    for row in table.values():
        if row["refused"]:
            row["tail"] = row["sequences"] = ""
    done = {address: row for address, row in table.items() if not row["refused"]}
    failed = apply(output, linked_exe[:-4] + ".map", done, functions)
    if failed:
        sys.exit("the pass doesn't make what it was checked to: " + "; ".join(f"{a:x} {why}" for a, why in failed.items()))
    if compact is not None:
        # nothing may differ from the compact exe, as something that refers into the middle of a slot would
        with open(output, "rb") as f:
            result = f.read()
        if len(result) != len(compact):
            sys.exit(f"the build is {len(result)} bytes, and the compact exe {len(compact)}")
        theirs = build.file_ranges(compact)
        spans = [(start, start + functions[start]) for start in trial]
        spans += [(int(rows[a]["funclets"], 16), int(rows[a]["funclets"], 16) + int(rows[a]["funclet_size"]))
                  for a in trial if rows[a]["funclets"]]
        outside = []
        for i in (i for i in range(len(result)) if result[i] != compact[i]):
            at = next((s + i - r for s, e, r in ours if r <= i < r + e - s), None)
            if at is None or address_of(at, done, functions, rows) is None:
                outside.append(f"{at:x}" if at is not None else f"file offset {i:x}")
        if outside:
            sys.exit(f"{len(outside)} bytes differ from the compact exe outside what the pass refused, the first at "
                     f"{', '.join(outside[:8])}: nothing was written")
    print(f"{len(done)} of {len(table)} dual and equivalent functions come out of the pass as SecuROM's bytes: "
          f"{sum(bool(row['sequences']) for row in done.values())} with sequences from asm/, "
          f"{sum(bool(row['tail']) for row in done.values())} with SecuROM's bytes after the code from asm/"
          + ("" if compact is not None else " (not compared with the compact exe, which isn't there)"))
    for address, row in sorted(table.items()):
        if row["refused"]:
            print(f"  {address:x} {rows[address]['symbol']} ({rows[address]['status']}) stays asm: {row['refused']}")
    if write:
        with open(TABLE, "w", newline="") as f:
            writer = csv.DictWriter(f, FIELDS, lineterminator="\n")
            writer.writeheader()
            writer.writerows(table[a] for a in sorted(table))
        print(f"wrote {os.path.relpath(TABLE, build.ROOT)}")
    return table


def address_of(at, done, functions, rows):
    """The refused function whose slot or funclets an address is in: it's linked from src/ in the trial, so it may
    differ; or None."""
    for start, row in rows.items():
        if start in done:
            continue
        if start <= at < start + functions[start]:
            return start
        if row["funclets"] and int(row["funclets"], 16) <= at < int(row["funclets"], 16) + int(row["funclet_size"]):
            return start
    return None


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true")
    options = parser.parse_args()
    generate(not options.check)


if __name__ == "__main__":
    main()
