#!/usr/bin/env python3
"""Ranks the drafts by how far each is from the original, by the masked sequence diff of the two instruction streams.

usage: rank-drafts.py                          every nonmatching row of config/matched/, closest first
       rank-drafts.py ADDRESS ...              only these
       rank-drafts.py --part Game              only the game's (or RenderWare's)
       rank-drafts.py --unit Game/Core/Camera.cpp   only one unit: a source file without src/, or a unit of functions.csv
       rank-drafts.py --prefix Game/Vehicles/  only units that start with this
       rank-drafts.py --status matching        rows of another status instead, which should all count 0

       --stack       mask the offsets of [esp + N] and [ebp +- N], so that a frame laid out another way doesn't count
       --registers   mask the general registers but esp and ebp, so that only the instructions' shapes count
       --no-relocations   don't mask what the linker fills in, so that every reference counts as a difference
       --show N      also print each function's first N hunks as compared, ours with -, the original's with +
       --context N   with --show, print up to N matching instructions on each side of a hunk

Each file is compiled the way try-func.py compiles it, /DNONMATCHING for a draft, into build/ and its compile cache,
and nothing tracked is changed. Run build.py first, as the original's bytes come from build/gta_sa_original.exe.

Both sides are disassembled whole: ours to the end of its code, the original's to the end of its size in
config/functions.csv, each side's switch tables and the padding at the end left out, with no cut at a ret. Each
instruction becomes a line of text, a relative jump, call or loop as its mnemonic alone and padding as PAD. By default
what the linker fills in is masked: our relocated fields, and any displacement or immediate that is an address in the
exe, on either side, as that's all the original's references are known by. The two lists of lines go through difflib's sequence matcher, and the count is the larger of
the two sides' differing lines, so an instruction more or less is one difference and not a shift of all that follow it.

The columns: the count; ours and the original's differing lines and the hunks they make; try-func.py's count of bytes
that differ; our code's size and the original's, in bytes and instructions; R if config/rewritten.csv says the crack
rewrote it, which can count differences cl can't remove. A function's exception-handling funclets aren't compared.
"""
import argparse
import contextlib
import csv
import difflib
import importlib.util
import os
import re
import struct
import sys

from capstone import CS_GRP_BRANCH_RELATIVE
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build

spec = importlib.util.spec_from_file_location("try_func", os.path.join(build.ROOT, "tools", "try-func.py"))
try_func = importlib.util.module_from_spec(spec)
spec.loader.exec_module(try_func)

# what a relocated field of ours is set to before it's decoded, so that it can be found in the text: it never changes
# an instruction's length, and as a positive number it's printed as one
SENTINEL = 0x7E5E7E5E
STACK = [(re.compile(r"\[esp\]"), "[esp + S]"), (re.compile(r"\[(esp|ebp) [+-] 0x[0-9a-f]+\]"), r"[\1 + S]")]
REGISTERS = re.compile(r"\b(e[abcd]x|[abcd]x|[abcd][lh]|esi|edi|si|di)\b")
BYTES_DIFFER = re.compile(r"(\d+) bytes differ")


def stream(insns, mask_relocations, stack, registers, addresses):
    """The masked text of each instruction, without the padding at the end. addresses is the range of values that are
    addresses in the exe, which are masked on both sides, as the original's references are only known by their values:
    a constant of ours that would be one is masked too, so that the two stay alike."""
    lines = []
    for i in insns:
        if try_func.does_nothing(i):
            lines.append("PAD")
            continue
        if i.group(CS_GRP_BRANCH_RELATIVE) and i.operands and i.operands[0].type == X86_OP_IMM:
            lines.append(f"{i.mnemonic} T")
            continue
        text = f"{i.mnemonic} {i.op_str}".strip()
        if mask_relocations:
            text = text.replace(f"{SENTINEL:#x}", "G")
            for op in i.operands:
                value = op.imm if op.type == X86_OP_IMM else op.mem.disp if op.type == X86_OP_MEM else None
                if value is not None and (value & 0xffffffff) in addresses:
                    text = re.sub(rf"{value & 0xffffffff:#x}\b", "G", text)
        if stack:
            for pattern, replacement in STACK:
                text = pattern.sub(replacement, text)
        if registers:
            text = REGISTERS.sub("R", text)
        lines.append(text)
    while lines and lines[-1] == "PAD":
        lines.pop()
    return lines


def ours(obj, index, address, mask_relocations):
    """Our function's code, decoded, with its relocated fields set to SENTINEL if they're masked, but for those to a
    name the build gives a value outside the exe (__except_list, which is 0, so fs:[0] stays as it is)."""
    section = obj.sections[index]
    code = bytearray(section["data"][:try_func.code_end(obj, index)])
    if mask_relocations:
        for offset, symbol, _ in section["relocations"]:
            if offset + 4 <= len(code) and obj.symbols[symbol]["name"] not in try_func.BUILT_IN:
                struct.pack_into("<I", code, offset, SENTINEL)
    return try_func.decode(bytes(code), address)


def theirs(original, address):
    size = original.sizes[address][0]
    want = original.bytes_at(address, size)
    end = try_func.original_code_end(want, address, address + size)
    insns = try_func.decode(want[:end - address], address)
    # the padding up to the next function, which may not decode as padding
    while insns and (insns[-1].mnemonic in ("int3", "nop") or try_func.does_nothing(insns[-1])):
        insns.pop()
    return insns


def counted(a, b):
    """(ours differing, the original's differing, hunks), and the hunks."""
    ops = [op for op in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes() if op[0] != "equal"]
    return sum(i2 - i1 for _, i1, i2, _, _ in ops), sum(j2 - j1 for _, _, _, j1, j2 in ops), ops


def wanted(row, units, options):
    source = row["source"]
    unit = source[len("src/"):] if source.startswith("src/") else source
    names = {unit, units.get(int(row["address"], 16), "")}
    if options.addresses and int(row["address"], 16) not in options.addresses:
        return False
    if options.part and source.split("/")[1] != options.part:
        return False
    if options.unit and options.unit not in names:
        return False
    if options.prefix and not any(name.startswith(options.prefix) for name in names):
        return False
    return row["status"] == options.status


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("addresses", nargs="*", help="only these addresses")
    parser.add_argument("--part", choices=["Game", build.RENDERWARE])
    parser.add_argument("--unit")
    parser.add_argument("--prefix")
    parser.add_argument("--status", default=try_func.NONMATCHING,
                        choices=[try_func.NONMATCHING, try_func.MATCHING, try_func.EQUIVALENT, try_func.DUAL])
    parser.add_argument("--no-relocations", dest="relocations", action="store_false")
    parser.add_argument("--stack", action="store_true")
    parser.add_argument("--registers", action="store_true")
    parser.add_argument("--show", type=int, default=0, metavar="N")
    parser.add_argument("--context", type=int, default=0, metavar="N",
                        help="with --show, include up to N matching instructions before and after each hunk")
    options = parser.parse_args()
    if options.context < 0:
        parser.error("--context must be nonnegative")
    if options.context and options.show <= 0:
        parser.error("--context requires --show N with N greater than zero")
    options.addresses = {int(a, 16) for a in options.addresses}
    if options.unit and options.unit.startswith("src/"):
        options.unit = options.unit[len("src/"):]
    if options.prefix and options.prefix.startswith("src/"):
        options.prefix = options.prefix[len("src/"):]
    if os.path.exists(build.DOESNT_MATCH):
        print("the last build didn't match, so this compares against that, not the original", file=sys.stderr)

    original = try_func.Original()
    rewritten = try_func.read_rewritten()
    with open(try_func.FUNCTIONS) as f:
        units = {int(row["address"], 16): row["unit"] for row in csv.DictReader(f)}
    rows = [row for row in build.read_rows(build.MATCHED) if wanted(row, units, options)]
    if not rows:
        sys.exit("no rows to rank")
    draft = options.status == try_func.NONMATCHING
    jobs = sorted({(row["source"], draft) for row in rows})
    # what cl prints isn't part of the table
    with contextlib.redirect_stdout(sys.stderr):
        paths = build.compile_sources(jobs)
    objects = {}
    for source, nonmatching in jobs:
        if paths[source, nonmatching]:
            path = os.path.join(build.ROOT, source)
            with contextlib.redirect_stdout(sys.stderr):
                objects[source] = build.keyed_object(path, paths[source, nonmatching], nonmatching)

    image = range(original.base, original.base + len(original.image))
    ranked = []
    failed = []
    for row in rows:
        address, source, symbol = int(row["address"], 16), row["source"], row["symbol"]
        unit = source[len("src/"):]
        obj = objects.get(source)
        if obj is None or symbol not in obj.functions():
            failed.append(f"{address:08x} {symbol} ({unit}): " + ("didn't compile" if obj is None else "not in the object"))
            continue
        if address not in original.sizes:
            failed.append(f"{address:08x} {symbol} ({unit}): nothing starts there in config/functions.csv")
            continue
        index = obj.functions()[symbol]
        ours_insns = ours(obj, index, address, options.relocations)
        theirs_insns = theirs(original, address)
        a = stream(ours_insns, options.relocations, options.stack, options.registers, image)
        b = stream(theirs_insns, options.relocations, options.stack, options.registers, image)
        nl, nr, ops = counted(a, b)
        problems = try_func.compare(obj, symbol, address, original, {})
        byte_count = next((int(m[1]) for m in map(BYTES_DIFFER.search, problems) if m), 0)
        ours_size = try_func.code_end(obj, index)
        theirs_size = (theirs_insns[-1].address + theirs_insns[-1].size - address) if theirs_insns else 0
        ranked.append(((max(nl, nr), byte_count, address), row, nl, nr, ops, byte_count, ours_size, theirs_size,
                       ours_insns, theirs_insns, a, b))

    ranked.sort(key=lambda entry: entry[0])
    print("count | ours | orig | hunks | bytes | size | orig size | instr | orig instr | R | address | unit | symbol")
    for (count, _, address), row, nl, nr, ops, byte_count, ours_size, theirs_size, oi, ti, a, b in ranked:
        mark = "R" if address in rewritten else "-"
        print(" | ".join(str(x) for x in (count, nl, nr, len(ops), byte_count, ours_size, theirs_size, len(a), len(b), mark,
                                          f"{address:x}", row["source"][len("src/"):], row["symbol"][:60])))
        for hunk, (_, i1, i2, j1, j2) in enumerate(ops[:options.show]):
            at_ours = f"{oi[i1].address:x}" if i1 < len(oi) else "end"
            at_theirs = f"{ti[j1].address:x}" if j1 < len(ti) else "end"
            print(f"  @@ ours {at_ours}  original {at_theirs}")
            previous_end = ops[hunk - 1][2] if hunk else 0
            next_start = ops[hunk + 1][1] if hunk + 1 < len(ops) else len(a)
            for line in a[max(previous_end, i1 - options.context):i1]:
                print(f"      {line}")
            for i in range(i1, i2):
                print(f"    - {a[i]}")
            for j in range(j1, j2):
                print(f"    + {b[j]}")
            for line in a[i2:min(next_start, i2 + options.context)]:
                print(f"      {line}")
        if options.show and len(ops) > options.show:
            print(f"  ... {len(ops) - options.show} more hunks")
    for line in failed:
        print(line, file=sys.stderr)
    print(f"{len(ranked)} ranked, {len(failed)} not", file=sys.stderr)
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
