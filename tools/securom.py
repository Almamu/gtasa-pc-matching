#!/usr/bin/env python3
"""SecuROM's re-encoding of the functions it rewrote, applied to cl 13's code, so the matching build can link them from
src/ and still be the compact exe byte for byte, with no game exe there.

usage: securom.py            writes config/securom.csv: which dual and equivalent functions the pass links from src/,
                             with SecuROM's sequences and tails it takes from their asm objects, and why the others
                             stay linked from asm/
       securom.py --check    says the same without writing anything

SecuROM moved 500 functions into its own section and patched single instructions of 707 more, and our base's maker put
them back. The moved code is a disassembly of cl's re-assembled by an ML 6/7-era MASM (docs/decompiling.md#securoms-re-
encoding-pass), so the pass does just that: capstone's text of cl's linked code, as MASM spells it, with a label for
each instruction and the branches to labels, assembled in one run of deps/vc7/BIN/ML.EXE, the ML that assembles asm/.
ML is what turns a scale-1 [base + index] round (it takes the second register as the base), drops a zero displacement
but an ebp base's, encodes cmp r8, r8 as 38 /r and test r, r with its operands the other way round, a 16-bit immediate
that fits in a byte as 66 83 /x ib, and sizes the branches, short where they fit. Two things are SecuROM's own, not
ML's, and stay here: the padding a short jmp skips is nops, and so is padding in a patched range.

That's the whole function in a moved one. In a patched one, only the instructions config/rewritten.csv's ranges touch
are re-assembled, each on its own: an instruction that gets shorter starts where the range does (where the crack's jmp
to SecuROM's stub was), or ends where cl's did if it doesn't fit from there, with nops round it.

What ML doesn't give comes from the function's own asm object, which the build assembles anyway and which is the
compact exe's slot byte for byte (its relocations done against the link's map). Nothing comes from a game exe:
- SecuROM's inline sequences, which the maker collapsed: a long push of a small value, a branch it laid out near, a pad
  it dropped or put in, 470510's folded cmp, 49af10's shr ebp, 0. find_sequences() aligns ML's output with the asm's
  instruction by instruction, and each place they differ has to be one such sequence: one of cl's instructions at
  most, pads aside, for at most MOST_SPLICED bytes of SecuROM's. The table's sequences column has them as offsets:
  near@<cl's offset> for a branch laid out near (ML's near ptr), and <low>-<high>=<low>-<high> for cl's bytes between
  two offsets of its code replaced by the asm's between two offsets of the slot (put in as db; a pad dropped has an
  empty asm range, one put in an empty cl range). The function's own code is still cl's, and ML lays it out round them.
- the bytes after a moved function's code where SecuROM's code doesn't fill its slot: SecuROM's own (its stubs), which
  go exactly as far as cl's code does (as the original's did), with nops after them. The tail column has their offsets.
Each slot is checked against the asm object byte for byte, in the build too, and a function that isn't is refused, as
one with a jump table or another absolute reference into its own code is (nothing moves those). No byte of the game is
kept in config/securom.csv. The compact exe is only an extra check here: where it's there, securom.py compares the
whole build with it.
"""
import argparse
import csv
import difflib
import hashlib
import os
import re
import shutil
import struct
import sys

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import coff
import vc7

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
JCC_SHORT = range(0x70, 0x80)
SHORT_ONLY = range(0xE0, 0xE4)
# a function placed from src/, in a link's map
PLACED = re.compile(r"^ \.f[0-9a-f]{6}\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) ")
# a symbol and its address, in a link's map
MAP_SYMBOL = re.compile(r"^\s+0x([0-9a-f]+)\s+([^\s=]+)(\s+=\s+(?:([^\s()+]+)$)?)?")
# ML's batch: asm/'s header, and where its objects are kept, by the text's hash, as asm/'s are by theirs
ML_HEADER = [
    ".686p", ".xmm", "option dotname", "option casemap:none",
    "assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing",
]
ML_OBJECTS = os.path.join(build.OBJ, "securom")
# objects kept: one for the build's table, and a few for securom.py's own runs
ML_KEPT = 8
ML_ERROR = re.compile(r"\.asm\((\d+)\) : (?:fatal )?error (A\d+: .*)")
HEX = re.compile(r"0x[0-9a-f]+")
# a memory operand with no register, which MASM takes as an immediate without a segment
ABSOLUTE = re.compile(r"(?<![a-z]s:)\[(0x[0-9a-f]+)\]")
STRING = re.compile(r"(rep |repne |repe )?(stos|movs|scas|cmps|lods)[bwd]")
FPU_ARITHMETIC = ("fadd", "fmul", "fsub", "fsubr", "fdiv", "fdivr")

_md = Cs(CS_ARCH_X86, CS_MODE_32)
_md.detail = True


class Unpredictable(Exception):
    """The pass can't give this function's bytes."""


def signed(data):
    return int.from_bytes(data, "little", signed=True) if data else 0


def is_padding(i):
    """cl's padding: nop, mov edi, edi and the leas of a register to itself."""
    b = bytes(i.bytes)
    if b in (b"\x90", b"\x8b\xff"):
        return True
    return i.mnemonic == "lea" and len(i.operands) == 2 and i.operands[1].mem.index == 0 and \
        i.operands[1].mem.disp == 0 and i.operands[0].reg == i.operands[1].mem.base


def masm(i):
    """An instruction that isn't a relative branch, as a disassembler prints it for MASM: capstone's text, with MASM's
    numbers, ds: on an absolute memory operand, and what ML spells otherwise (as gen-asm.py has it, but with no *1
    to keep cl's base and index, and so no size on a branch: what ML makes of that is SecuROM's)."""
    mnemonic, ops = i.mnemonic, i.op_str
    mnemonic = {"pushal": "pushad", "popal": "popad"}.get(mnemonic, mnemonic)
    if mnemonic == "int3":
        return "int 3"
    if STRING.fullmatch(mnemonic):
        ops = ""
    if re.fullmatch(r"st\(\d\)", ops):
        if mnemonic in FPU_ARITHMETIC:
            ops = "st(0), " + ops
        elif mnemonic[:-1] in FPU_ARITHMETIC and mnemonic.endswith("p"):
            ops += ", st(0)"
    ops = ABSOLUTE.sub(r"ds:[\1]", ops.replace("xword ptr", "tbyte ptr"))
    return f"{mnemonic} {HEX.sub(lambda m: f'0{int(m[0], 16):X}h', ops)}".strip()


def db(data):
    return ["db " + ",".join(f"0{b:X}h" for b in data[n : n + 16]) for n in range(0, len(data), 16)]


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


class Item:
    """One of cl's instructions as the pass puts it back, or one of SecuROM's sequences put in for some. address is
    cl's, what a branch to it goes to, and end cl's end (None for what's put in before an instruction); text is its
    MASM, or branch [kind, mnemonic, target, near] it, and pads the nops after a short jmp over cl's padding. Once ML
    has assembled it, offset is where it is in the function and data its bytes."""

    def __init__(self, address, end, text=(), branch=None, pads=0, sequence=None):
        self.address, self.end, self.text, self.branch, self.pads, self.sequence = \
            address, end, list(text), branch, pads, sequence
        self.offset = self.data = None


def plan(code, address, sequences=()):
    """A moved function's code, cl's linked bytes, as items for ML, with SecuROM's sequences (parse_sequences) put in:
    a branch it laid out near, and cl's instructions from one offset to another replaced by bytes it had there (the
    function's asm object's), nothing for a dropped pad, or put in before an instruction."""
    found = decode(code, address)
    end = address + len(code)
    internal_references(found, address, end)
    items = []
    skip_until = None
    for n, i in enumerate(found):
        if skip_until is not None and i.address < skip_until:
            continue
        skip_until = None
        branch = branch_of(i)
        if branch and branch[0] == "jmp" and i.bytes[0] == 0xEB and branch[2] > i.address + i.size:
            skipped = [j for j in found[n + 1 :] if j.address < branch[2]]
            if skipped and skipped[-1].address + skipped[-1].size == branch[2] and all(is_padding(j) for j in skipped):
                # the padding a jmp skips is nops: SecuROM's, as ML would shorten the leas
                items.append(Item(i.address, branch[2], branch=["jmp", "jmp", branch[2], False],
                                  pads=branch[2] - i.address - i.size))
                skip_until = branch[2]
                continue
        if branch:
            items.append(Item(i.address, i.address + i.size, branch=[branch[0], i.mnemonic, branch[2], False]))
        else:
            items.append(Item(i.address, i.address + i.size, [masm(i)]))
    starts = {item.address for item in items}
    for item in items:
        if item.branch and address <= item.branch[2] < end and item.branch[2] not in starts:
            raise Unpredictable(f"{item.address:x} branches to {item.branch[2]:x}, which isn't an instruction")
    for n, sequence in enumerate(sequences):
        if sequence[0] == NEAR:
            item = next((item for item in items if item.address == address + sequence[1]), None)
            if item is None or not item.branch or item.pads or item.branch[0] not in ("jmp", "jcc"):
                raise Unpredictable(f"{address + sequence[1]:x} isn't a branch SecuROM can lay out near")
            item.branch[3] = True
            continue
        _, low, high, spliced = sequence
        first = next((n for n, item in enumerate(items) if item.address == address + low), None)
        last = next((n for n, item in enumerate(items) if item.end == address + high), None) if high > low else None
        if first is None or (high > low and (last is None or last < first)):
            raise Unpredictable(f"{address + low:x}-{address + high:x} isn't whole instructions of cl's")
        # a branch to what's replaced goes to the start of what's put there, and to what something's put in before
        # goes to what's put in
        items[first : last + 1 if high > low else first] = \
            [Item(address + low, address + high if high > low else None, db(spliced), sequence=n)]
    keys = {item.address for item in items}
    for item in items:
        if item.branch and address <= item.branch[2] < end and item.branch[2] not in keys:
            raise Unpredictable(f"{item.address:x} branches to {item.branch[2]:x}, which a sequence replaces")
    return items


def masm_function(address, end, items, externs):
    """A moved function's MASM: F<address> at its start, E<address> at its end, and I<address>_<n> at each item, so
    their offsets are in the object; a branch out of the function goes to X<target>, which reassemble() resolves."""
    first = {}
    for n, item in enumerate(items):
        first.setdefault(item.address, n)

    def label(target):
        # a branch to the code's own end goes to its new end
        if target == end:
            return f"E{address:x}"
        if address <= target < end:
            return f"I{address:x}_{first[target]:x}"
        externs.add(f"X{target:x}")
        return f"X{target:x}"

    lines = [f"F{address:x}:"]
    for n, item in enumerate(items):
        lines.append(f"I{address:x}_{n:x}:")
        if not item.branch:
            lines += item.text
            continue
        kind, mnemonic, target, near = item.branch
        if item.pads:
            lines += [f"jmp short {label(target)}"] + db(bytes([NOP]) * item.pads)
        elif kind in ("jmp", "jcc") and near:
            lines.append(f"{mnemonic} near ptr {label(target)}")
        else:
            lines.append(f"{mnemonic} {label(target)}")
    return lines + [f"E{address:x}:"]


def run_ml(lines):
    """Assembles a batch with ML, or takes its object from an earlier run of the same text. Returns the object's path,
    or None, and what ML printed."""
    text = "\n".join(lines) + "\n"
    key = hashlib.sha256(text.encode()).hexdigest()[:32]
    os.makedirs(ML_OBJECTS, exist_ok=True)
    obj = os.path.join(ML_OBJECTS, key + ".obj")
    cached = os.path.join(build.OBJECT_CACHE, "securom", key + ".obj") if build.OBJECT_CACHE else None
    if not os.path.exists(obj) and cached and os.path.exists(cached):
        shutil.copyfile(cached, obj)
    if os.path.exists(obj):
        os.utime(obj)
        return obj, ""
    source = os.path.join(ML_OBJECTS, key + ".asm")
    with open(source, "w", newline="\n") as f:
        f.write(text)
    # a partial object from a run that died is never kept
    partial = os.path.join(ML_OBJECTS, key + ".partial.obj")
    result = vc7.run("ML.EXE", vc7.ML_FLAGS + [f"/Fo{key}.partial.obj", key + ".asm"], ML_OBJECTS)
    os.remove(source)
    if result.returncode or not os.path.exists(partial):
        if os.path.exists(partial):
            os.remove(partial)
        return None, result.stdout + result.stderr
    os.replace(partial, obj)
    if cached:
        build.store_in_cache(obj, cached)
    kept = sorted((os.path.join(ML_OBJECTS, name) for name in os.listdir(ML_OBJECTS) if name.endswith(".obj")),
                  key=os.path.getmtime)
    for old in kept[:-ML_KEPT]:
        os.remove(old)
    return obj, result.stdout


def resolved(section, symbols, low, high, address):
    """The object's bytes from one offset to another, placed at an address, with its branches out resolved."""
    data = bytearray(section["data"][low:high])
    for offset, index, kind in section["relocations"]:
        if not low <= offset < high:
            continue
        name = symbols[index]["name"]
        if kind != REL32 or not name.startswith("X"):
            raise Unpredictable(f"ML's object refers to {name} with a relocation of type {kind}")
        at = offset - low
        displacement = int(name[1:], 16) + struct.unpack_from("<i", data, at)[0] - (address + at + 4)
        struct.pack_into("<I", data, at, displacement & 0xFFFFFFFF)
    return bytes(data)


def reassemble(moved, patched):
    """One ML run for everything: moved has (items, end) by a function's address, patched the instructions to
    re-assemble by its. Fills in each moved item's offset and data. Returns the moved functions' bytes by address, the
    patched instructions' by theirs, and why ML refused a function, by address. A function ML has an error in is
    taken out of the batch, which is run again without it."""
    failed = {}
    while True:
        externs, body, spans = set(), [], []
        for address, (items, end) in sorted(moved.items()):
            if address not in failed:
                start = len(body)
                body += masm_function(address, end, items, externs)
                spans.append((start, len(body), address))
        for address, found in sorted(patched.items()):
            if address not in failed:
                start = len(body)
                for i in found:
                    body += [f"P{i.address:x}:", masm(i), f"Q{i.address:x}:"]
                spans.append((start, len(body), address))
        if not spans:
            return {}, {}, failed
        labels = [line[:-1] for line in body if line.endswith(":")]
        head = ML_HEADER + [f"extern {name}:near" for name in sorted(externs)] + [f"public {name}" for name in labels]
        head.append(".text segment byte public use32 'CODE'")
        obj, printed = run_ml(head + body + [".text ends", "end"])
        if obj:
            break
        errors = [(int(m[1]) - 1 - len(head), m[2]) for m in ML_ERROR.finditer(printed)]
        found = {address: why for line, why in errors for start, stop, address in spans if start <= line < stop}
        if not found:
            sys.exit(f"ML assembled nothing for the SecuROM pass: {printed[-500:]}")
        for address, why in found.items():
            failed[address] = f"ML: {why}"
    o = coff.Object(obj)
    code = next(n for n, section in enumerate(o.sections) if section["flags"] & coff.EXECUTE)
    section = o.sections[code]
    offsets = {s["name"]: s["value"] for s in o.symbols.values() if s["section"] == code + 1}
    functions, instructions = {}, {}
    for address, (items, end) in moved.items():
        if address in failed:
            continue
        low = offsets[f"F{address:x}"]
        try:
            data = resolved(section, o.symbols, low, offsets[f"E{address:x}"], address)
        except Unpredictable as e:
            failed[address] = str(e)
            continue
        starts = [offsets[f"I{address:x}_{n:x}"] - low for n in range(len(items))] + [len(data)]
        for n, item in enumerate(items):
            item.offset, item.data = starts[n], data[starts[n] : starts[n + 1]]
        functions[address] = data
    for address, found in patched.items():
        if address in failed:
            continue
        for i in found:
            instructions[i.address] = resolved(section, o.symbols, offsets[f"P{i.address:x}"],
                                               offsets[f"Q{i.address:x}"], i.address)
    return functions, instructions, failed


def patched_instructions(code, address, ranges):
    """The instructions of a patched function's code that its ranges touch and ML re-assembles: all but padding."""
    # cl puts a function's jump tables after its code, where capstone stops, and the crack only patched code
    found = list(_md.disasm(code, address))
    decoded = address + sum(i.size for i in found)
    if any(high > decoded for low, high in ranges):
        raise Unpredictable(f"{address:x}: a patched range is past what decodes as code, at {decoded:x}")
    touched = []
    for i in found:
        if not any(low < i.address + i.size and i.address < high for low, high in ranges):
            continue
        if branch_of(i):
            raise Unpredictable(f"{i.address:x}: a patched branch")
        touched.append(i)
    return touched


def rewrite_patched(code, address, ranges, touched, instructions):
    """A patched function's code with the instructions in its patched ranges as ML re-assembled them, the rest left as
    cl's."""
    out = bytearray(code)
    for i in touched:
        start, end = i.address, i.address + i.size
        offset = start - address
        if is_padding(i):
            # SecuROM's, as ML would shorten the leas
            out[offset : offset + i.size] = bytes([NOP]) * i.size
            continue
        new = instructions[start]
        if len(new) > i.size:
            raise Unpredictable(f"{start:x}: SecuROM's form is longer than cl's")
        # it starts where the crack's jmp did, or ends where cl's did if it can't, with nops round it
        at = max(start, min(low for low, high in ranges if low < end and start < high))
        at = min(at, end - len(new)) - address
        out[offset : offset + i.size] = bytes([NOP]) * i.size
        out[at : at + len(new)] = new
    return bytes(out)


def rewrite(functions):
    """Each function's code as SecuROM had it, in one ML run: functions has (code, kind, ranges, sequences) by address,
    sequences as plan() takes them. Returns (bytes, items) by address, items None for a patched function, or the
    Unpredictable that says why it can't."""
    results, moved, patched = {}, {}, {}
    for address, (code, kind, ranges, sequences) in functions.items():
        try:
            if kind == MOVED:
                moved[address] = plan(code, address, sequences), address + len(code)
            else:
                patched[address] = patched_instructions(code, address, ranges)
        except Unpredictable as e:
            results[address] = e
    done, instructions, failed = reassemble(moved, patched)
    for address, why in failed.items():
        results[address] = Unpredictable(why)
    for address in done:
        results[address] = done[address], moved[address][0]
    for address, touched in patched.items():
        if address in failed:
            continue
        code, _, ranges, _ = functions[address]
        try:
            results[address] = rewrite_patched(code, address, ranges, touched, instructions), None
        except Unpredictable as e:
            results[address] = e
    return results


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
    """The addresses the pass gives the compact exe's bytes for, which the matching build links from src/."""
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


def is_pad(i, starts, address):
    """One of cl's pads: padding, or the short jmp over padding kept with nops after it."""
    if is_padding(i):
        return True
    item = starts.get(i.address - address)
    return bool(item and item.pads)


def key(i):
    """What has to be the same in both for two instructions to be the same one: not a branch's size or displacement."""
    return ("branch", i.mnemonic) if branch_of(i) else (i.mnemonic, i.op_str)


def find_sequences(address, asm, ours, items):
    """Where SecuROM's code, the function's asm object's, differs from ML's re-assembly of cl's (ours and its items,
    with no sequences): its sequences, as parse_sequences has them. The two are aligned instruction by instruction;
    each place they differ has to be one sequence of a known kind, or the function is refused."""
    mine = decode(ours, address)
    theirs = list(_md.disasm(asm[: len(asm.rstrip(bytes([NOP])))], address))
    starts = {item.offset: item for item in items}
    ends = {item.offset + len(item.data): item for item in items}

    def cl_span(low, high):
        """cl's offsets of the items that are ours between two offsets."""
        if low not in starts or (high > low and high not in ends):
            raise Unpredictable(f"SecuROM's code differs from ML's at +{low:x} inside one of cl's instructions")
        return starts[low].address - address, (ends[high].end - address if high > low else starts[low].address - address)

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
                    sequences.append((NEAR, starts[a.address - address].address - address))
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
        if any(branch_of(i) and not is_pad(i, starts, address) for i in mine[i1:i2]):
            raise Unpredictable(f"+{low:x}: a sequence in place of one of cl's branches")
        taken = [i for i in mine[i1:i2] if not is_pad(i, starts, address)]
        a_low = theirs[j1].address - address if j1 < len(theirs) else len(asm)
        a_high = theirs[j2 - 1].address + theirs[j2 - 1].size - address if j2 > j1 else a_low
        before = starts.get(low - 2)
        if low not in starts and before and is_pad(mine[i1 - 1], starts, address) and j1 and \
                bytes(theirs[j1 - 1].bytes[:1]) == b"\xeb" and theirs[j1 - 1].size == 2:
            # the pad a short jmp skips, dropped: SecuROM's jmp goes in with it (eb 00, #2526)
            low, a_low = low - 2, theirs[j1 - 1].address - address
        if len(taken) > 1 or a_high - a_low > MOST_SPLICED:
            raise Unpredictable(f"SecuROM's code differs from ML's at +{low:x} by more than a sequence: "
                                f"{len(taken)} of cl's instructions, {a_high - a_low} bytes of its own")
        sequences.append((SPLICE, *cl_span(low, high), a_low, a_high))
    return sequences


def spliced(row, asm):
    """The table's sequences of a function, as plan() takes them: with the asm object's bytes for each splice."""
    found = []
    for s in parse_sequences(row["sequences"]):
        if s[0] == SPLICE and not (0 <= s[3] <= s[4] <= len(asm)):
            raise Unpredictable(f"a sequence at +{s[3]:x}-{s[4]:x} is outside the slot")
        found.append(s if s[0] == NEAR else (SPLICE, s[1], s[2], asm[s[3] : s[4]]))
    return found


def slot_bytes(code, address, kind, asm, row, out, items):
    """A function's slot as the pass makes it from what rewrite() made of cl's code (out, and its items), with the tail
    the table has. Checked byte for byte against the asm object's slot: an Unpredictable says where it isn't."""
    if kind != MOVED:
        if out != asm[: len(out)]:
            raise Unpredictable("ML's code isn't SecuROM's")
        return out
    # each spliced range is where the asm has it
    at = {item.sequence: item.offset for item in items if item.sequence is not None}
    for n, s in enumerate(parse_sequences(row["sequences"])):
        if s[0] == SPLICE and at.get(n) != s[3]:
            raise Unpredictable(f"the sequence from +{s[3]:x} isn't where SecuROM had it")
    if out != asm[: len(out)]:
        first = next((n for n in range(len(out)) if n >= len(asm) or out[n] != asm[n]), len(out))
        raise Unpredictable(f"SecuROM's bytes differ from ML's at +{first:#x}"
                            + (": one of its sequences" if not row["sequences"] else ""))
    # SecuROM's own bytes after the code go as far as cl's code did, with nops after them
    end = max(len(out), len(code))
    if asm[end:] != bytes([NOP]) * (len(asm) - end):
        raise Unpredictable(f"the slot isn't nops after +{end:x}, where cl's code ends")
    tail = tail_of(code, asm, out)
    if tail != row["tail"]:
        raise Unpredictable(f"the bytes after the code are {tail or 'nops'}, where config/securom.csv has "
                            f"{row['tail'] or 'nops'}")
    return out + asm[len(out) :]


def tail_of(code, asm, out):
    """The tail column: the slot's offsets of SecuROM's bytes after its code, as far as cl's code goes."""
    end = max(len(out), len(code))
    return f"{len(out):x}-{end:x}" if asm[len(out) : end].strip(bytes([NOP])) else ""


def apply(path, path_map, table, functions):
    """Rewrites the functions the table has in a linked exe, in place, with one ML run. functions has their
    config/functions.csv size by address. Returns why it couldn't for those it couldn't."""
    with open(path, "rb") as f:
        data = bytearray(f.read())
    ranges = build.file_ranges(data)
    objects = asm_objects(set(table))
    sizes, symbols = read_map(path_map, external_names(objects))
    rewritten = read_rewritten()
    failed, jobs, asms = {}, {}, {}
    for address, row in sorted(table.items()):
        offset = build.file_offset(ranges, address)
        kind, patched = rewritten[address]
        try:
            asm = asm_slot(objects[address], address, symbols)
            if len(asm) != functions[address]:
                raise Unpredictable(f"its asm object is {len(asm)} bytes, and its slot {functions[address]}")
            jobs[address] = bytes(data[offset : offset + sizes[address]]), kind, patched, spliced(row, asm)
            asms[address] = asm
        except Unpredictable as e:
            failed[address] = str(e)
    for address, result in rewrite(jobs).items():
        code, kind = jobs[address][:2]
        try:
            if isinstance(result, Unpredictable):
                raise result
            out = slot_bytes(code, address, kind, asms[address], table[address], *result)
        except Unpredictable as e:
            failed[address] = str(e)
            continue
        offset = build.file_offset(ranges, address)
        data[offset : offset + len(out)] = out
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
    codes, asms = {}, {}
    for address, row in trial.items():
        offset = build.file_offset(ours, address)
        codes[address] = result[offset : offset + sizes[address]]
        try:
            asms[address] = asm_slot(objects[address], address, symbols)
        except Unpredictable as e:
            row["refused"] = str(e)
    # ML's re-assembly of each moved one as it is, whose differences from the asm's are SecuROM's sequences
    plain = rewrite({address: (codes[address], MOVED, (), ()) for address in asms if rewritten[address][0] == MOVED})
    for address, found in plain.items():
        try:
            if isinstance(found, Unpredictable):
                raise found
            trial[address]["sequences"] = format_sequences(find_sequences(address, asms[address], *found))
        except Unpredictable as e:
            trial[address]["refused"] = str(e)
    jobs = {}
    for address in asms:
        row = trial[address]
        if not row["refused"]:
            try:
                jobs[address] = codes[address], rewritten[address][0], rewritten[address][1], spliced(row, asms[address])
            except Unpredictable as e:
                row["refused"] = str(e)
    for address, found in rewrite(jobs).items():
        row, kind = trial[address], rewritten[address][0]
        try:
            if isinstance(found, Unpredictable):
                raise found
            if kind == MOVED:
                row["tail"] = tail_of(codes[address], asms[address], found[0])
            slot_bytes(codes[address], address, kind, asms[address], row, *found)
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
