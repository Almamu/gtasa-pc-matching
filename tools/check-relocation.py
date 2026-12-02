#!/usr/bin/env python3
"""Proves the game can move: links it with padding spread through every section and compares it against the original.

usage: check-relocation.py

Every byte of the moved image has to be the original's, or part of a pointer that moved with what it points to.
Addresses are mapped through the symbols of both link maps. Run build.py first for the matching map, then this needs
the original executable only to know what the bytes were, so it's a developer check rather than a pipeline one.
"""
import bisect
import collections
import os
import re
import shutil
import struct
import sys

import pefile
from capstone import CS_ARCH_X86, CS_MODE_32, CS_OP_IMM, CS_OP_MEM, Cs

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import imports
import libraries
import securom
import vc7

OBJ = build.OBJ
OUTPUT = os.path.join(build.BUILD, "gta_sa_moved.exe")
PADDING = os.path.join(build.BUILD, "padding")
# files between two paddings
SPACING = {"text": 40, "rwcseg": 2, "rdata": 1, "data": 1, "bss": 4, "text_ha": 1, "rwdseg": 1, "rsrc": 1}
# keeps the alignment of everything that follows, as it's not known what SSE data relies on
PADDING_SIZE = 0x10
SEGMENTS = {
    "text": (".text", "byte public use32 'CODE'"),
    "rwcseg": ("_rwcseg", "byte public use32 'CODE'"),
    "rdata": (".rdata", "byte public use32 READONLY 'CONST'"),
    "data": ("_DATA", "byte public use32 'DATA'"),
    "bss": ("_BSS", "byte public use32 'BSS'"),
    "text_ha": ("_TEXT_HA", "byte public use32 'DATA'"),
    "rwdseg": ("_rwdseg", "byte public use32 'DATA'"),
}
REPORT = 40
TABLE_REACH = 0x10000
# how far before or after its symbol a pointer may be computed: an array indexed from one element before its start, a
# loop's end past its last element. An indexed operand's index can have a constant taken off it (a key code's table
# from its first key), so its base may be further from its array
BASE_REACH = 0x100
# arrays whose loops end on a field of the element one past the last, further past the array than BASE_REACH: the
# symbol, the array's size and its element's. CRopes' loops compare with &aRopes[8].ID, 0x325 bytes past aRopes
# (CRope is 0x328 bytes; 555dd9 and 20 more bytes like it), so such a pointer may be up to one element past the end
LOOP_ENDS = {"_ZN6CRopes6aRopesE": (8 * 0x328, 0x328)}
INDEXED_REACH = 0x1000
ALIGNMENT = 16
UNMOVED_REPORT = os.path.join(build.BUILD, "unmoved.txt")
BRANCHES = {
    "jmp", "call", "je", "jne", "ja", "jae", "jb", "jbe", "jl", "jle", "jg", "jge", "js", "jns", "jo", "jno", "jp",
    "jnp",
}


def padding_file(index, directory, size):
    name, attributes = SEGMENTS[directory]
    path = os.path.join(PADDING, f"00000000_pad{index:05}.asm")
    fill = "?" if directory == "bss" else "0CCh"
    with open(path, "w") as f:
        f.write(
            f".686p\noption dotname\n{name} segment {attributes}\ndb {size} dup ({fill})\n{name} ends\nend\n"
        )
    return path


def may_be_inside_an_object(path):
    """Files are split at labels, and one without a real name can be an array's element, which padding would cut off."""
    directory, name = path.split("/")
    return directory in ("rdata", "data", "bss") and re.match(r"[0-9a-f]{8}(_unk_|_a[A-Z]|\.)", name)


def padded_files():
    """The link order with paddings of growing size, so no two parts of a section moved by the same distance."""
    os.makedirs(PADDING, exist_ok=True)
    files = []
    pads = []
    counts = collections.Counter()
    for path in build.nonmatching_sources():
        directory = path.split("/")[0]
        if directory in SEGMENTS and counts[directory] % SPACING[directory] == 0 and not may_be_inside_an_object(path):
            size = PADDING_SIZE * (1 + len(pads) % 7)
            pads.append(padding_file(len(pads), directory, size))
            files.append(f"{directory}/{os.path.basename(pads[-1])}")
        counts[directory] += 1
        files.append(path)
    print(f"{len(pads)} paddings")
    errors = vc7.assemble(pads, OBJ)
    if errors:
        sys.exit(f"padding didn't assemble: {errors[:4]}")
    return files


def file_address(path):
    return int(os.path.basename(path)[:8], 16)


def code_ranges(links, section, base):
    """Each code file's address range, decoded separately so data between functions can't throw the decoder off."""
    start = base + section.VirtualAddress
    end = start + section.SizeOfRawData
    inside = [file_address(path) for path in links if path.startswith(("text/", "rwcseg/"))]
    inside = [a for a in inside if start <= a < end]
    return list(zip(inside, inside[1:] + [end]))


def read_map(path):
    symbols = {}
    with open(path, errors="replace") as f:
        for line in f:
            # what's been compiled is only there as the linker script's definition of where it goes
            m = re.match(r"\s+0x([0-9a-f]{8,16})\s+(\S+)(\s*$| = )", line)
            if m and (m[3].strip() == "" or m[2].startswith("__placed_")):
                symbols[m[2]] = int(m[1], 16)
                continue
            # and where each asm file is, as one cut out of a bigger one can start with no label (data-rows.py)
            m = re.match(r"^ (\S+)\s+0x([0-9a-f]{8,16})\s+0x([0-9a-f]+) (build/obj/[0-9a-f]{8}\S*\.obj)$", line)
            if m and int(m[2], 16) and int(m[3], 16):
                symbols[f"{m[4]}({m[1]})"] = int(m[2], 16)
    return symbols


def map_addresses(path, names):
    """Where the map puts these symbols, a placed section's alias (`name = (__placed_... + n)`) included."""
    found = {}
    with open(path, errors="replace") as f:
        for line in f:
            m = re.match(r"\s+0x([0-9a-f]{8,16})\s+(\S+)", line)
            if m and m[2] in names:
                found[m[2]] = int(m[1], 16)
    return found


class Mapping:
    """Moves an original address, going by the closest symbol at or before it, or in its file if it's before them all."""

    def __init__(self, before, after, files):
        pairs = sorted((before[s], after[s]) for s in before if s in after and before[s])
        self.starts = [a for a, _ in pairs]
        self.shifts = [b - a for a, b in pairs]
        anchors = []
        for start in files:
            i = bisect.bisect_left(self.starts, start)
            if i < len(self.starts) and self.starts[i] != start:
                anchors.append((start, self.shifts[i]))
        pairs = sorted(list(zip(self.starts, self.shifts)) + anchors)
        self.starts = [a for a, _ in pairs]
        self.shifts = [b for _, b in pairs]

    def __call__(self, address):
        i = bisect.bisect_right(self.starts, address) - 1
        return address + self.shifts[i] if i >= 0 else None

    def near(self, address, reach=BASE_REACH):
        """The shifts of the symbols a pointer to this address may have been built from: the one it's in, and those
        within reach of it."""
        i = bisect.bisect_left(self.starts, address - reach)
        j = bisect.bisect_right(self.starts, address + reach)
        return set(self.shifts[max(i - 1, 0) : j])


def indexed_displacement(md, image, base, at):
    """Whether the dword at this address is the displacement of an instruction's indexed memory operand."""
    for start in range(at - 1, at - 12, -1):
        for i in md.disasm(image[start - base : start - base + 16], start, 1):
            if i.address + i.disp_offset == at and any(
                op.type == CS_OP_MEM and op.mem.index for op in i.operands
            ):
                return True
    return False


def main():
    if not shutil.which(build.LINKER):
        # the moved link is GNU ld's, by a script with the padding in it: LINK 7.0 has no such link (#3736)
        sys.exit(f"{build.LINKER} isn't on the PATH: the moved link is GNU ld's (on Windows, MSYS2's "
                 r"mingw-w64-cross-mingw32-binutils, with C:\msys64\opt\bin and C:\msys64\usr\bin on the PATH)")
    original = pefile.PE(build.ORIGINAL, fast_load=True)
    rewritten = securom.linked(securom.read_table())
    placed = build.read_placed(rewritten=rewritten)
    # drafts would be differences it can't explain, and so would NONMATCHING's declarations in a file with a dual or
    # equivalent function: Camera.h's move ControllerConfig.cpp's numbers, and 52fe10's arguments with them
    moved_exe = build.link_nonmatching(padded_files(), OUTPUT, placed, True, as_matching=True)
    symbols = read_map(os.path.join(OBJ, "gta_sa.map"))
    moved_symbols = read_map(OUTPUT[:-4] + ".map")
    links = build.asm_files(build.sources(), placed)
    starts = [file_address(path) for path in links if not path.startswith("imports/")]
    moves = Mapping(symbols, moved_symbols, starts)
    # the shift of each LOOP_ENDS array, for the pointers past its end
    arrays = map_addresses(os.path.join(OBJ, "gta_sa.map"), LOOP_ENDS)
    moved_arrays = map_addresses(OUTPUT[:-4] + ".map", LOOP_ENDS)
    loop_ends = [
        (arrays[name] + size, arrays[name] + size + element, moved_arrays[name] - arrays[name])
        for name, (size, element) in LOOP_ENDS.items()
        if name in arrays and name in moved_arrays
    ]
    # SecuROM's functions are linked from src/ as cl's code, so the pass rewrites them where they moved to, as build.py
    # does where they were
    failed = securom.apply(moved_exe, OUTPUT[:-4] + ".map", rewritten, securom.function_sizes(), moves=moves)
    for address, why in sorted(failed.items()):
        print(f"the SecuROM pass can't rewrite {address:x} where it moved to: {why}")
    print(f"the SecuROM pass rewrote {len(rewritten) - len(failed)} of {len(rewritten)} functions where they moved to")
    moved = pefile.PE(moved_exe, fast_load=True)
    base = original.OPTIONAL_HEADER.ImageBase
    before = bytes(original.get_memory_mapped_image())
    after = bytes(moved.get_memory_mapped_image())
    symbol_addresses = set(symbols.values())
    first, last = base + 0x1000, base + original.OPTIONAL_HEADER.SizeOfImage

    tables = [
        (file_address(path), file_address(links[i + 1])) for i, path in enumerate(links) if path.startswith("imports/")
    ]
    # and the tables imports.py writes, which this link leaves to ld (build.linked_library_rows), to the next file, as
    # the section's zeros after them are ld's too
    file_starts = sorted(file_address(path) for path in links)
    tables += [
        (address, next((a for a in file_starts if a > address), address + int(row["size"])))
        for address, row in libraries.read().items()
        if (row["library"], row["member"]) == (imports.LIBRARY, imports.TABLES)
    ]
    skipped = lambda address: any(a <= address < b for a, b in tables)

    unexplained = []
    unmoved = collections.defaultdict(list)
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    for section in original.sections:
        name = section.Name.rstrip(b"\0").decode()
        start = base + section.VirtualAddress
        end = start + min(section.SizeOfRawData, section.Misc_VirtualSize)
        code = bool(section.Characteristics & 0x20000000)
        pos = start
        while pos < end:
            if skipped(pos):
                pos += 1
                continue
            new = moves(pos)
            if new is None or new - base >= len(after):
                unexplained.append((name, pos, "unmapped"))
                pos += 1
                continue
            if before[pos - base] == after[new - base]:
                pos += 1
                continue
            # a dword holding a pointer or an RVA, which the differing byte may be in the middle of
            for back in range(4):
                at = pos - back
                value = struct.unpack_from("<I", before, at - base)[0]
                got = struct.unpack_from("<I", after, moves(at) - base)[0]
                target = moves(value) if first <= value < last else None
                rva = moves(value + base) if first <= value + base < last else None
                relative = moves((at + 4 + value) & 0xffffffff) if first <= (at + 4 + value) & 0xffffffff < last else None
                # a pointer past the end of its symbol's section, or before its start, moved with that symbol
                # rather than with whatever is at the address it comes to
                built = first <= value < last and (
                    got - value in moves.near(value)
                    or any(a <= value < b and got - value == shift for a, b, shift in loop_ends)
                    or code
                    and got - value in moves.near(value, INDEXED_REACH)
                    and indexed_displacement(md, before, base, at)
                )
                if (
                    target == got
                    or built
                    or (rva is not None and rva - base == got)
                    or (relative is not None and (relative - moves(at) - 4) & 0xffffffff == got)
                ):
                    pos = at + 4
                    break
            else:
                unexplained.append((name, pos, f"{before[pos - base]:02x} became {after[new - base]:02x}"))
                pos += 1

        # what didn't change but looks like an address
        if code:
            for function in code_ranges(links, section, base):
                for i in md.disasm(before[function[0] - base : function[1] - base], function[0]):
                    # a relative branch keeps its bytes if it moved along with its target, so comparing can't tell
                    if i.mnemonic in BRANCHES and i.size >= 5 and i.operands[0].type == CS_OP_IMM:
                        at = moves(i.address)
                        target = i.operands[0].imm & 0xffffffff
                        got = at + i.size + struct.unpack_from("<i", after, at + i.size - 4 - base)[0]
                        if first <= target < last and got != moves(target):
                            unexplained.append((name, i.address, f"{i.mnemonic} {i.op_str} goes to {got:x}"))
                    for op in i.operands:
                        value = None
                        if op.type == CS_OP_IMM and i.imm_size == 4 and i.mnemonic not in BRANCHES:
                            value = op.imm & 0xffffffff
                        elif op.type == CS_OP_MEM and i.disp_size == 4:
                            value = op.mem.disp & 0xffffffff
                        if value is not None and first <= value < last and moves(value) != value:
                            at = moves(i.address)
                            image = after[at - base : at - base + i.size]
                            if struct.pack("<I", value) in image:
                                unmoved[name].append((i.address, f"{i.mnemonic} {i.op_str}"))

        for pos in range((start + 3) & ~3, end - 3, 4):
            if skipped(pos):
                continue
            value = struct.unpack_from("<I", before, pos - base)[0]
            # plenty of text and colours fall in the address range, a symbol's exact address is a lot less likely.
            # jump tables go to addresses with no symbol, but they're runs of addresses close to themselves
            near = lambda at: abs(struct.unpack_from("<I", before, at - base)[0] - at) < TABLE_REACH
            run = code and near(pos) and (near(pos - 4) or near(pos + 4))
            if (run if code else value in symbol_addresses) and moves(value) != value:
                if struct.unpack_from("<I", after, moves(pos) - base)[0] == value:
                    unmoved[name].append((pos, f"dd {value:x}"))

    # a pointer to SSE data can be right and still fault. Imports are excluded as the linker lays them out, not us
    data = min(base + s.VirtualAddress for s in original.sections if not s.Characteristics & 0x20000000)
    misaligned = [
        name for name, address in symbols.items()
        if address >= data and address % ALIGNMENT == 0 and moved_symbols.get(name, 0) % ALIGNMENT
        and not name.lstrip("_").startswith("imp_")
    ]
    print(f"{len(misaligned)} aligned data labels lost their alignment: {misaligned[:8]}")
    print(f"{len(unexplained)} bytes differ with no pointer to explain them")
    for name, address, what in unexplained[:REPORT]:
        print(f"  {name} {address:x} {what}")
    with open(UNMOVED_REPORT, "w") as f:
        for name, items in unmoved.items():
            print(f"{name}: {len(items)} address-like values didn't move")
            for address, what in items:
                f.write(f"{name} {address:x} {what}\n")
    print(f"they're in {UNMOVED_REPORT}, for going through by hand as integers can look like addresses")
    if unexplained or misaligned or failed:
        sys.exit(1)


main()
