#!/usr/bin/env python3
"""SecuROM's re-encoding of the functions it rewrote, applied to cl 13's code, so the matching build can link them from
src/ and still be the compact exe byte for byte.

usage: securom.py            writes config/securom.csv: which dual and equivalent functions the pass gives the compact
                             exe's bytes for, and why the others stay linked from asm/
       securom.py --check    says the same without writing anything

SecuROM moved 500 functions into its own section and patched single instructions of 707 more, and our base's maker put
them back. What it did to cl's code is a deterministic reassembly (docs/decompiling.md#securoms-re-encoding-pass,
#2526), so rewrite() turns cl's linked bytes of a function into SecuROM's:

- a scale-1 [base + index] has its base and index swapped (esp, which can't be an index, stays the base);
- a zero displacement is dropped, but an ebp base keeps (or takes) a zero disp8: cl's padding leas get shorter;
- cmp r8, r8 is 38 /r, not cl's 3a /r, and test r, r has its ModRM fields swapped;
- a 16-bit immediate that fits in a signed byte is 66 83 /x ib;
- the bytes a short jmp skips, cl's padding, are nops;
- relative branches are laid out again, short where the displacement fits and near otherwise.

That's the whole function in a moved one. In a patched one, only the instructions config/rewritten.csv's ranges touch
are re-encoded: padding becomes nops, and an instruction that gets shorter starts where the range does (where the
crack's jmp to SecuROM's stub was), or ends where cl's did if it doesn't fit from there, with nops round it.

What no rule gives is left out of the pass, and those functions stay linked from asm/:
- SecuROM's inline sequences, which the maker collapsed (a long push of a small value, a near branch across one,
  dropped nops): the function's rewritten bytes aren't the compact exe's, so the row says so and nothing is predicted;
- jump tables or other absolute references into the function's own code, which the rules don't move.
The bytes after a moved function's ret are nops when SecuROM's code filled its slot, and otherwise the cracked exe's own
(SecuROM's stubs): those come from deps/compact/gta_sa_compact.exe at build time (the tail column), and without it those
functions stay linked from asm/ too. No byte of the game is kept in config/securom.csv.
"""
import argparse
import csv
import os
import re
import struct
import sys

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build

TABLE = os.path.join(build.ROOT, "config", "securom.csv")
FIELDS = ["address", "tail", "funclet_fill", "refused"]
REWRITTEN = os.path.join(build.ROOT, "config", "rewritten.csv")
# the tail of a slot after SecuROM's code is the compact exe's own
COMPACT_TAIL = "compact"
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


def rewrite_moved(code, address):
    """A moved function's code, cl's linked bytes, as SecuROM re-assembled it at the same address."""
    found = decode(code, address)
    end = address + len(code)
    internal_references(found, address, end)
    items = []  # [original address, bytes or None, branch]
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
                items.append([i.address, bytes(i.bytes) + bytes([NOP]) * (branch[2] - i.address - i.size), None])
                skip_until = branch[2]
                continue
        if branch:
            items.append([i.address, None, list(branch) + [False]])
        else:
            items.append([i.address, reencode(i), None])
    starts = {item[0] for item in items}
    for item in items:
        if item[2] and address <= item[2][2] < end and item[2][2] not in starts:
            raise Unpredictable(f"{item[0]:x} branches to {item[2][2]:x}, which isn't an instruction")
    def moved_to(target):
        """Where a branch's target is once the code is laid out again: the code's own end is its new end."""
        return new.get(target, new_end if target == end else target) if address <= target <= end else target

    # short wherever it fits: start short and make near what doesn't, until nothing changes
    while True:
        new = {}
        at = address
        for item in items:
            new[item[0]] = at
            at += len(item[1]) if item[1] is not None else branch_size(item[2][0], item[2][3])
        new_end = at
        changed = False
        for item in items:
            if not item[2] or item[2][3] or item[2][0] in ("call", "short"):
                continue
            if not fits8(moved_to(item[2][2]) - (new[item[0]] + 2)):
                item[2][3] = True
                changed = True
        if not changed:
            break
    out = bytearray()
    for item in items:
        if item[1] is not None:
            out += item[1]
            continue
        kind, condition, target, near = item[2]
        displacement = moved_to(target) - (new[item[0]] + branch_size(kind, near))
        if kind == "short" and not fits8(displacement):
            raise Unpredictable(f"{item[0]:x}: a loop or jecxz doesn't reach")
        out += branch_bytes(kind, condition, near, displacement)
    return bytes(out)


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


def rewrite(code, address, kind, ranges):
    return rewrite_moved(code, address) if kind == MOVED else rewrite_patched(code, address, ranges)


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


def linked(table, compact):
    """The rows the pass gives the compact exe's bytes for, by address: all that aren't refused, but those whose tail is
    the compact exe's where it isn't there."""
    return {
        address: row for address, row in table.items()
        if not row["refused"] and (row["tail"] != COMPACT_TAIL or compact is not None)
    }


def code_sizes(path_map):
    """How much of each placed function is cl's code, by its address, from a link's map."""
    sizes = {}
    with open(path_map, errors="replace") as f:
        for line in f:
            m = PLACED.match(line)
            if m:
                sizes[int(m[1], 16)] = int(m[2], 16)
    return sizes


def apply(path, path_map, table, compact, functions):
    """Rewrites the functions the table has in a linked exe, in place. functions has their config/functions.csv size by
    address. Returns why it couldn't for those it couldn't, and how long SecuROM's code is for the others."""
    with open(path, "rb") as f:
        data = bytearray(f.read())
    ranges = build.file_ranges(data)
    compact_ranges = build.file_ranges(compact) if compact is not None else None
    sizes = code_sizes(path_map)
    rewritten = read_rewritten()
    failed = {}
    lengths = {}
    for address, row in sorted(table.items()):
        slot = functions[address]
        offset = build.file_offset(ranges, address)
        kind, patched = rewritten[address]
        try:
            code = rewrite(bytes(data[offset : offset + sizes[address]]), address, kind, patched)
        except Unpredictable as e:
            failed[address] = str(e)
            continue
        if len(code) > slot:
            failed[address] = f"SecuROM's form is {len(code)} bytes, and its slot {slot}"
            continue
        lengths[address] = len(code)
        if kind == MOVED:
            # SecuROM's code fills the slot with nops, or the cracked exe's bytes are there
            if row["tail"] == COMPACT_TAIL:
                at = build.file_offset(compact_ranges, address)
                code += compact[at + len(code) : at + slot]
            else:
                code += bytes([NOP]) * (slot - len(code))
        data[offset : offset + len(code)] = code
    with open(path, "wb") as f:
        f.write(data)
    return failed, lengths


def function_sizes():
    with open(os.path.join(build.ROOT, "config", "functions.csv")) as f:
        return {int(row["address"], 16): int(row["size"]) for row in csv.DictReader(f)}


def slot_fill(compact, ranges, address, size):
    """The byte the compact exe pads a slot with, as make-patch.py has it: its last byte if that's padding, else 90."""
    last = compact[build.file_offset(ranges, address + size - 1)]
    return f"{last if last in (NOP, 0xCC) else NOP:02x}"


def generate(write):
    """Links the original build with every dual and equivalent function from src/, rewrites them, and says which come
    out as the compact exe's bytes."""
    compact = build.read_original()
    if compact is None:
        sys.exit(f"config/securom.csv is made against {os.path.relpath(build.ORIGINAL, build.ROOT)}, which isn't there")
    theirs = build.file_ranges(compact)
    rows = candidates()
    functions = function_sizes()
    rewritten = read_rewritten()
    files = build.sources()
    build.assemble(build.asm_files(files, build.read_placed()))
    table = {}
    for address, row in sorted(rows.items()):
        out = {"address": row["address"], "tail": COMPACT_TAIL, "funclet_fill": "", "refused": ""}
        if address not in rewritten:
            out["refused"] = "it isn't in config/rewritten.csv"
        if row["funclets"]:
            out["funclet_fill"] = slot_fill(compact, theirs, int(row["funclets"], 16), int(row["funclet_size"]))
        table[address] = out
    trial = {address: row for address, row in table.items() if not row["refused"]}
    linked_exe = os.path.join(build.OBJ, "gta_sa_securom.exe")
    output = os.path.join(build.OBJ, "gta_sa_securom_headers.exe")
    build.link(files, build.read_placed(rewritten=trial), linked_exe, output, "securom")
    failed, lengths = apply(output, linked_exe[:-4] + ".map", trial, compact, functions)
    with open(output, "rb") as f:
        result = f.read()
    if len(result) != len(compact):
        sys.exit(f"the build is {len(result)} bytes, and the compact exe {len(compact)}")
    ours = build.file_ranges(result)
    for address, why in failed.items():
        table[address]["refused"] = why

    def slot(start, size):
        a, b = build.file_offset(ours, start), build.file_offset(theirs, start)
        return result[a : a + size], compact[b : b + size]

    spans = []
    for address in trial:
        spans.append((address, address + functions[address]))
        if rows[address]["funclets"]:
            start = int(rows[address]["funclets"], 16)
            spans.append((start, start + int(rows[address]["funclet_size"])))
    for address, row in table.items():
        if row["refused"]:
            continue
        got, want = slot(address, functions[address])
        if got != want:
            first = next(n for n in range(len(got)) if got[n] != want[n])
            row["refused"] = f"SecuROM's bytes differ from the rules' at +{first:#x}: one of its sequences"
            continue
        length = lengths[address]
        if rewritten[address][0] != MOVED or want[length:] == bytes([NOP]) * (len(want) - length):
            row["tail"] = ""
        if rows[address]["funclets"]:
            got, want = slot(int(rows[address]["funclets"], 16), int(rows[address]["funclet_size"]))
            if got != want:
                row["refused"] = "its funclets aren't the compact exe's"
    for row in table.values():
        if row["refused"]:
            row["tail"] = ""
    # nothing outside them may differ, as something that refers into the middle of a slot would
    outside = []
    for i in (i for i in range(len(result)) if result[i] != compact[i]):
        at = next((s + i - r for s, e, r in ours if r <= i < r + e - s), None)
        if at is None or not any(low <= at < high for low, high in spans):
            outside.append(f"{at:x}" if at is not None else f"file offset {i:x}")
    if outside:
        sys.exit(f"{len(outside)} bytes differ outside the rewritten functions, the first at {', '.join(outside[:8])}: "
                 "nothing was written")
    done = [a for a, row in table.items() if not row["refused"]]
    print(f"{len(done)} of {len(table)} dual and equivalent functions come out of the pass as the compact exe's bytes, "
          f"{sum(table[a]['tail'] == COMPACT_TAIL for a in done)} of them with the cracked exe's bytes after the code")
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


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true")
    options = parser.parse_args()
    generate(not options.check)


if __name__ == "__main__":
    main()


