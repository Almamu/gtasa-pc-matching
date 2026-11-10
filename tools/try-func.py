#!/usr/bin/env python3
"""Compiles a source file and compares its functions against the original's, which is how a function gets matched.

usage: try-func.py SOURCE                                  what it compiled to, and how its recorded functions do
       try-func.py SOURCE ADDRESS --symbol DECORATED       compare one function
       try-func.py SOURCE ADDRESS --symbol DECORATED --accept   and if it matches, replace its asm with it
       try-func.py SOURCE ADDRESS --symbol DECORATED --draft    keep it for --nonmatching builds, leaving the asm alone
       try-func.py SOURCE --draft                          the same as the first, with what's under NONMATCHING
       try-func.py SOURCE ADDRESS --symbol DECORATED --equivalent   for one the crack rewrote: record it if it's cl's
                                                           but for how the crack encoded it, leaving the asm alone
       try-func.py SOURCE ADDRESS --symbol DECORATED --dual   the same, if VC10 also gives the Steam exe's bytes (dual.py)
       try-func.py --all                                   check everything in config/matched/

       --flags '/d2inlS100'   try extra compiler flags, which records nothing
       --frame                print the function's stack slots from cl's listing, lowest first
       --diff                 show the whole function side by side, not just where it first differs

Run build.py first, as the original's bytes and labels come from its output.

Bytes have to be the same other than what the linker fills in, and that has to be right too: each reference is followed
to where the original's goes, a function has to go to one address everywhere, and a constant has to hold the same data.
A function with exception handling is compared with its funclets and table too. Globals can be defined in src/: what's
linked is the asm's, under the same name, and the definition has to have the same initial value. References in data are
followed like those in code, so each entry of a vtable has to go to the right function.

Accepting records where it goes in config/matched/ and what its references are called in config/aliases/. It also keeps
what other code calls its labels in config/labels/, so the build can link it. Each has one file per source file, as
Game/Core/KeyGen.csv for src/Game/Core/KeyGen.cpp. A draft's references can't be worked out from the bytes, so what the
link says is missing goes in its config/aliases/ file by hand.

cl names a dynamic initialiser and what it hands atexit _$E<n>, counting through the file, headers included, so
they're recorded by the global they're for, which doesn't change: _$E[?g@@3HA] for the initialiser whose last reference
to data is g, _$Ed[?g@@3HA] for the function it hands atexit (coff.Object.initialiser_keys). Either name works for
--symbol, and accepting one writes the key.

An equivalent function is one config/rewritten.csv says the crack rewrote (find-rewritten.py), whose bytes are cl's
but for the forms the crack's assembler chose. It's compared instruction by instruction, only where the crack rewrote
it, and everything else is held to the bytes as before. Its row says equivalent, and the build still links its asm.

A dual function is an equivalent one whose source VC10 also compiles to the Steam re-release's bytes (tools/dual.py says
how that's compared). --all compares its VC10 side only where deps/vc10 and the Steam exe are, and says if it didn't.
"""
import argparse
import bisect
import csv
import glob
import os
import re
import shlex
import struct
import sys

import pefile
from capstone import CS_ARCH_X86, CS_GRP_BRANCH_RELATIVE, CS_MODE_32, Cs
from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import coff
import dual

MATCHED_FIELDS = [
    "address", "source", "symbol", "status", "size", "fill", "funclets", "funclet_size", "funclet_fill", "funclet_files",
]
FUNCTIONS = os.path.join(build.ROOT, "config", "functions.csv")
MAP = os.path.join(build.OBJ, "gta_sa.map")
DIR32 = 6
REL32 = 20
# what pads a function up to the next one
PADDING = (0xcc, 0x90, 0x00)
STRING_PREFIX = "??_C@"
FLOAT_PREFIX = "__real@"
FULL_DIFF = False
CONTEXT = 3
MATCHING = "matching"
NONMATCHING = "nonmatching"
# right but for bytes the crack reassembled, so the asm is what's linked (find-rewritten.py)
EQUIVALENT = "equivalent"
REWRITTEN = os.path.join(build.ROOT, "config", "rewritten.csv")
# equivalent, and VC10's code for it is the Steam exe's byte for byte (dual.py)
DUAL = "dual"
FUNCLET = re.compile(r"eh_(?:unwind|handler)_([0-9a-f]+)")
DECORATED = re.compile(r"\?(\w+)@(?:(\w+)@)?@")
PLACEHOLDER = re.compile(r"(sub|loc|unk|nullsub|unknown_libname|dummy|C(Task|Event)_[0-9A-Fa-f]+_)_")
# a virtual known by its class and vtable slot, whose class can be checked even if its name can't
SLOT = re.compile(r"__m[0-9A-Fa-f]+$")
MAP_LINE = re.compile(r"\s+0x([0-9a-f]{8,16})\s+(\S+)\s*$")
BUILT_IN = ("__fltused", "__except_list")


class Original:
    def __init__(self):
        pe = pefile.PE(build.OUTPUT, fast_load=True)
        self.image = bytes(pe.get_memory_mapped_image())
        self.base = pe.OPTIONAL_HEADER.ImageBase
        self.sections = [
            (self.base + s.VirtualAddress, self.base + s.VirtualAddress + s.Misc_VirtualSize, bool(s.Characteristics & coff.WRITE))
            for s in pe.sections
        ]
        with open(FUNCTIONS) as f:
            rows = list(csv.DictReader(f))
        self.sizes = {int(row["address"], 16): (int(row["size"]), row["name"]) for row in rows}
        # their labels come from Android's libraries, which don't always call them what these do
        self.libraries = {int(row["address"], 16) for row in rows if row["unit"].startswith("Libraries/")}
        self.funclets = {}
        for row in rows:
            m = FUNCLET.match(row["name"])
            if m:
                self.funclets.setdefault(int(m[1], 16), []).append(int(row["address"], 16))
        # the map leaves out a name's first underscore, and only the asm can tell if it had one
        public = set()
        for path in glob.glob(os.path.join(build.ROOT, "asm", "*", "*.asm")):
            with open(path, errors="replace") as f:
                for line in f:
                    if line.startswith("public "):
                        public.add(line.split()[1])
        self.labels = {}
        with open(MAP, errors="replace") as f:
            for line in f:
                m = MAP_LINE.match(line)
                if m and not m[2].startswith(("__placed_", "0x")):
                    self.labels.setdefault(int(m[1], 16), []).append(m[2] if m[2] in public else "_" + m[2])
        self.addresses = sorted(self.labels)

    def writable(self, address):
        return any(start <= address < end and writable for start, end, writable in self.sections)

    def bytes_at(self, address, size):
        return self.image[address - self.base : address - self.base + size]

    def label(self, address):
        """A name for an address, from the closest label before it if nothing's right there."""
        if address in self.labels:
            return self.labels[address][0]
        i = bisect.bisect_right(self.addresses, address) - 1
        # code that differs can make a reference look like any number
        if i < 0:
            return f"{address:x}, which isn't anything"
        start = self.addresses[i]
        return f"{self.labels[start][0]} + {address - start}"

    def labels_between(self, start, end):
        a, b = bisect.bisect_left(self.addresses, start), bisect.bisect_left(self.addresses, end)
        return [(address, label) for address in self.addresses[a:b] for label in self.labels[address]]


def show(code, address):
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    return [f"{i.address:08x} {i.bytes.hex():16} {i.mnemonic} {i.op_str}" for i in md.disasm(code, address)]


def follow(obj, symbol, target, where, original, targets, homes, problems):
    """Checks that something referred to is where the original's reference goes, and what it holds if it's data."""
    name, value = symbol["name"], symbol["value"]
    home = symbol["section"] - 1
    if symbol["section"] > 0 and home in homes:
        if target != homes[home] + value:
            problems.append(f"{where}: {name} is at {homes[home] + value:x}, the original's at {target:x}")
        return
    if symbol["section"] > 0 and not obj.sections[home]["flags"] & coff.EXECUTE:
        if symbol["storage"] == coff.EXTERNAL:
            targets.setdefault(name, target)
        elif obj.sections[home]["name"] != coff.TABLE:
            targets.setdefault(obj.local_name(name), target)
        compare_data(obj, home, value, target, original, targets, homes, problems)
        return
    linked = obj.local_name(name) if symbol["storage"] == coff.STATIC else name
    if targets.setdefault(linked, target) != target:
        problems.append(f"{where}: {name} went to {targets[linked]:x} before, and to {target:x} here")
    # names that disagree mean the right bytes call the wrong function, which nothing else here can see
    labels = [label.lstrip("_") for label in original.labels.get(target, [])]
    decorated = DECORATED.match(name)
    parts = [part for part in decorated.groups() if part] if decorated else [name.lstrip("_")]
    if not name.startswith(build.CONSTANTS) and labels and "@" not in parts[-1] and target not in original.libraries:
        if not any(PLACEHOLDER.match(label) or all(part in label for part in parts[SLOT.search(label) is not None:])
                   for label in labels):
            problems.append(f"{where}: {name} went to {labels[0]}")


def compare_data(obj, index, value, address, original, targets, homes, problems):
    """Compares what's at an offset of a data section, following what it refers to, as vtables are all references."""
    seen = homes.setdefault("data", {})
    if (index, value) in seen:
        if seen[index, value] != address:
            problems.append(f"data at {value:x} of {obj.sections[index]['name']} is at both {seen[index, value]:x} and {address:x}")
        return
    seen[index, value] = address
    section = obj.sections[index]
    end = obj.extent(index, value)
    data = section["data"][value:end]
    want = original.bytes_at(address, len(data))
    if len(want) < len(data):
        problems.append(f"data at {value:x} of {section['name']} goes to {address:x}, which isn't data")
        return
    # the same bytes in the wrong kind of section aren't the same thing: a constant isn't a variable that happens to agree.
    # RenderWare was built without /GF, so its strings are writable there and read-only here, and the asm's copy is what's used
    if bool(section["flags"] & coff.WRITE) != original.writable(address) and build.RENDERWARE not in obj.stem:
        problems.append(f"data at {value:x} of {section['name']} goes to {address:x}, in a section that's the other kind")
    masked = set()
    for offset, symbol_index, kind in section["relocations"]:
        if value <= offset < end:
            at = offset - value
            masked.update(range(at, at + 4))
            if kind != DIR32:
                problems.append(f"{address + at:x}: relocation type {kind} in data")
                continue
            addend = struct.unpack_from("<i", section["data"], offset)[0]
            target = (struct.unpack_from("<I", want, at)[0] - addend) & 0xffffffff
            follow(obj, obj.symbols[symbol_index], target, f"{address + at:x}", original, targets, homes, problems)
    different = [i for i in range(len(data)) if i not in masked and data[i] != want[i]]
    if different:
        problems.append(f"data at {address:x} differs: {data[:16].hex()} against {want[:16].hex()}")


def compare_section(obj, index, address, size, original, targets, homes, problems):
    section = obj.sections[index]
    code = section["data"][:obj.code_size(index)]
    if len(code) > size:
        # still worth seeing where it goes wrong
        problems.append(f"{len(code):#x} bytes against the original's {size:#x}")
    want = original.bytes_at(address, len(code))
    masked = set()
    for offset, symbol_index, kind in section["relocations"]:
        masked.update(range(offset, offset + 4))
        addend = struct.unpack_from("<i", code, offset)[0]
        stored = struct.unpack_from("<I", want, offset)[0]
        if kind == DIR32:
            target = (stored - addend) & 0xffffffff
        elif kind == REL32:
            target = (address + offset + 4 + stored - addend) & 0xffffffff
        else:
            problems.append(f"+{offset:x}: relocation type {kind}")
            continue
        follow(obj, obj.symbols[symbol_index], target, f"+{offset:x}", original, targets, homes, problems)
    different = [i for i in range(len(code)) if i not in masked and code[i] != want[i]]
    if different:
        problems.append(f"{len(different)} bytes differ, the first at +{different[0]:x}")
        ours = show(code, address)
        theirs = show(want, address)
        at = next((i for i, line in enumerate(ours) if int(line[:8], 16) - address >= different[0]), 0)
        start, end = (0, max(len(ours), len(theirs))) if FULL_DIFF else (max(0, at - CONTEXT), at + CONTEXT + 1)
        for line in range(start, min(max(len(ours), len(theirs)), end)):
            a = ours[line] if line < len(ours) else ""
            b = theirs[line] if line < len(theirs) else ""
            problems.append(f"  {'>' if a != b else ' '} {a:58} | {b}")
    # the script pads with one value
    rest = set(original.bytes_at(address + len(code), max(size - len(code), 0)))
    if len(rest) > 1 or not rest <= set(PADDING):
        problems.append(f"{len(code):#x} bytes against the original's {size:#x}")


def read_rewritten():
    """What the crack rewrote, by function: ("moved", []) for all of it, or ("patched", [(start, end), ...])."""
    rewritten = {}
    with open(REWRITTEN) as f:
        for row in csv.DictReader(f):
            ranges = [tuple(int(a, 16) for a in r.split("-")) for r in row["ranges"].split()]
            rewritten[int(row["address"], 16)] = (row["kind"], ranges)
    return rewritten


def decode(code, address):
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    return list(md.disasm(code, address))


def does_nothing(i):
    """Padding: a nop, or an instruction that leaves everything as it was, as the reassembled loops are aligned with."""
    ops = i.operands
    if i.mnemonic in ("nop", "int3"):
        return True
    if i.mnemonic == "lea" and len(ops) == 2 and ops[1].type == X86_OP_MEM:
        m = ops[1].mem
        return ops[0].reg == m.base and not m.index and not m.disp and not m.segment
    if i.mnemonic in ("shl", "shr", "sar", "sal") and len(ops) == 2 and ops[1].type == X86_OP_IMM:
        return ops[1].imm == 0
    if i.mnemonic == "mov" and len(ops) == 2 and ops[0].type == ops[1].type == X86_OP_REG:
        return ops[0].reg == ops[1].reg
    return False


def local_target(i, start, end):
    """Where a relative branch to somewhere in the function goes, or None."""
    if i.group(CS_GRP_BRANCH_RELATIVE) and i.mnemonic != "call" and i.operands and i.operands[0].type == X86_OP_IMM:
        target = i.operands[0].imm & 0xffffffff
        if start <= target < end:
            return target
    return None


def real_instructions(insns, start, end, relocated):
    """The instructions that do something, and which of them each address is at or before: padding, and a jmp over
    nothing but padding, count as the next one. relocated is the indices of instructions the linker fills in, as an
    lea's displacement of 0 there is only a placeholder."""
    padding = {n for n, i in enumerate(insns) if n not in relocated and does_nothing(i)}
    at = {i.address: n for n, i in enumerate(insns)}
    for n, i in enumerate(insns):
        if i.mnemonic == "jmp" and n not in relocated:
            target = local_target(i, start, end)
            if target is not None and target > i.address and target in at and all(k in padding for k in range(n + 1, at[target])):
                padding.add(n)
    real = [(n, i) for n, i in enumerate(insns) if n not in padding]
    # padding lands on the real instruction after it, as does the end
    where = {}
    k = 0
    for n, i in enumerate(insns):
        where[i.address] = k
        if n not in padding:
            k += 1
    if insns:
        where[insns[-1].address + insns[-1].size] = len(real)
    return real, where


def field_value(i, field):
    """A displacement or immediate of an instruction as the bytes have it, unsigned."""
    if field == "disp":
        return next(op.mem.disp for op in i.operands if op.type == X86_OP_MEM) & 0xffffffff
    return next(op.imm for op in i.operands if op.type == X86_OP_IMM) & 0xffffffff


def same_operands(a, b, relocated_fields, ours_where, theirs_where, start, end):
    """Whether two instructions do the same thing, other than where the linker fills in: the same mnemonic, prefixes,
    registers, values and branch targets, however they're encoded. The two registers of a [base + index] can be either
    way round, as the crack's assembler turned them round."""
    if a.mnemonic != b.mnemonic or list(a.prefix) != list(b.prefix) or len(a.operands) != len(b.operands):
        return False
    a_target, b_target = local_target(a, start, end), local_target(b, start, end)
    if "imm" not in relocated_fields and (a_target is None) != (b_target is None):
        return False
    for x, y in zip(a.operands, b.operands):
        if x.type != y.type or x.size != y.size:
            return False
        if x.type == X86_OP_REG and x.reg != y.reg:
            return False
        if x.type == X86_OP_IMM and "imm" not in relocated_fields:
            if a_target is not None:
                if ours_where.get(a_target) is None or ours_where.get(a_target) != theirs_where.get(b_target):
                    return False
            elif (x.imm - y.imm) & ((1 << (8 * x.size)) - 1):
                return False
        if x.type == X86_OP_MEM:
            m, n = x.mem, y.mem
            if m.segment != n.segment or m.scale != n.scale:
                return False
            if "disp" not in relocated_fields and (m.disp - n.disp) & 0xffffffff:
                return False
            if m.scale == 1 and m.index and n.index:
                if {m.base, m.index} != {n.base, n.index}:
                    return False
            elif (m.base, m.index) != (n.base, n.index):
                return False
    return True


def compare_equivalent(obj, index, address, size, rewritten, original, targets, homes, problems):
    """compare_section for a function the crack rewrote: instruction by instruction, where the rewritten ones only have
    to do what cl's do, and padding doesn't count. Everything the crack didn't touch has to be the same bytes."""
    kind, ranges = rewritten
    section = obj.sections[index]
    data = section["data"][:obj.code_size(index)]
    # cl puts a switch's tables after the code, its addresses first: the code ends where the first table of this
    # function's own addresses starts, which is somewhere the function refers to that holds one of them
    relocated_at = {offset for offset, _, _ in section["relocations"]}
    to_self = {
        obj.symbols[symbol]["value"] + struct.unpack_from("<i", section["data"], offset)[0]
        for offset, symbol, _ in section["relocations"] if obj.symbols[symbol]["section"] - 1 == index
    }
    code = data[:min(to_self & relocated_at, default=len(data))]
    end = address + size
    ours = decode(code, address)
    if sum(i.size for i in ours) != len(code):
        problems.append("cl's code doesn't decode")
        return
    want = original.bytes_at(address, size)
    # a switch's tables come after the code, in both: the original's start where its first table reference goes
    table_starts = [
        op.mem.disp & 0xffffffff for i in decode(want, address) for op in i.operands
        if op.type == X86_OP_MEM and not op.mem.base and op.mem.index and address < op.mem.disp & 0xffffffff < end
    ] + [
        op.mem.disp & 0xffffffff for i in decode(want, address) for op in i.operands
        if op.type == X86_OP_MEM and op.mem.base and not op.mem.index and i.mnemonic == "movzx" and address < op.mem.disp & 0xffffffff < end
    ]
    theirs_end = min(table_starts, default=end)
    theirs = decode(want[:theirs_end - address], address)
    # where each relocation goes in our instructions: the displacement or the immediate
    fields = {}
    first = {i.address - address: n for n, i in enumerate(ours)}
    starts = sorted(first)
    own = {}
    for offset, symbol, kind_ in section["relocations"]:
        if offset >= len(code):
            # an entry of a table, to code of this function
            if obj.symbols[symbol]["section"] - 1 != index or kind_ != DIR32:
                problems.append(f"+{offset:x}: a reference after the code that isn't to this function's own code")
                return
            own[offset] = struct.unpack_from("<i", data, offset)[0] + obj.symbols[symbol]["value"]
            continue
        n = first[starts[bisect.bisect_right(starts, offset) - 1]]
        i = ours[n]
        at = offset - (i.address - address)
        field = "disp" if (i.disp_size == 4 and at == i.disp_offset) else "imm" if (i.imm_size == 4 and at == i.imm_offset) else None
        if field is None:
            problems.append(f"+{offset:x}: a relocation in the middle of an instruction")
            return
        fields.setdefault(n, {})[field] = (symbol, kind_, struct.unpack_from("<i", code, offset)[0], offset)
    ours_real, ours_where = real_instructions(ours, address, address + len(code), set(fields))
    theirs_real, theirs_where = real_instructions(theirs, address, end, set())

    def loose(i):
        return kind == "moved" or any(i.address < e and i.address + i.size > s for s, e in ranges)

    tables = []
    for (n, a), (_, b) in zip(ours_real, theirs_real):
        where = f"+{a.address - address:x}"
        relocated = fields.get(n, {})
        if loose(b):
            ok = same_operands(a, b, relocated, ours_where, theirs_where, address, end)
        else:
            # what the crack didn't touch is cl's, byte for byte but for what the linker fills in
            masked = {relocated[f][3] - (a.address - address) + k for f in relocated for k in range(4)}
            ok = a.size == b.size and all(a.bytes[k] == b.bytes[k] for k in range(a.size) if k not in masked)
        if not ok:
            problems.append(f"{where}: {a.mnemonic} {a.op_str} against the original's {b.mnemonic} {b.op_str} at {b.address:x}")
            return
        for field, (symbol, kind_, addend, offset) in relocated.items():
            if kind_ not in (DIR32, REL32):
                problems.append(f"+{offset:x}: relocation type {kind_}")
                continue
            if (kind_ == REL32) != bool(field == "imm" and b.group(CS_GRP_BRANCH_RELATIVE)):
                problems.append(f"{where}: a relative reference against an absolute one")
                continue
            # capstone gives a relative branch's target, which is what the linker's sum comes to
            target = (field_value(b, field) - addend) & 0xffffffff
            if obj.symbols[symbol]["section"] - 1 == index:
                # into this function, which moved about: code by instruction, a table by its entries
                at = obj.symbols[symbol]["value"] + addend
                if at < len(code):
                    if ours_where.get(address + at) is None or ours_where.get(address + at) != theirs_where.get(field_value(b, field)):
                        problems.append(f"{where}: a reference to +{at:x} isn't to the same instruction")
                else:
                    tables.append((at, field_value(b, field)))
                continue
            follow(obj, obj.symbols[symbol], target, f"+{offset:x}", original, targets, homes, problems)
    bounds = sorted({at for at, _ in tables}) + [len(data)]
    for at, there in tables:
        stop = bounds[bounds.index(at) + 1]
        k = at
        while k < stop:
            if k in own:
                entry = struct.unpack_from("<I", want, there - address + k - at)[0]
                if ours_where.get(address + own[k]) is None or ours_where.get(address + own[k]) != theirs_where.get(entry):
                    problems.append(f"table entry at +{k:x} goes to another instruction than the original's at {there + k - at:x}")
                    return
                k += 4
            else:
                if there - address + k - at >= size or data[k] != want[there - address + k - at]:
                    problems.append(f"table byte at +{k:x} differs from the original's at {there + k - at:x}")
                    return
                k += 1
    if len(ours_real) > len(theirs_real):
        problems.append(f"cl's goes on past the original's end, at +{ours_real[len(theirs_real)][1].address - address:x}")
        return
    # what's left of the original is junk the crack left after a ret, which nothing may jump to
    rest = theirs_real[len(ours_real):]
    if rest:
        last = ours_real[-1][1].mnemonic if ours_real else ""
        branched = {theirs_where.get(local_target(i, address, end)) for _, i in theirs_real if local_target(i, address, end) is not None}
        if last not in ("ret", "jmp") or any(not loose(i) for _, i in rest) or any(k is not None and k >= len(ours_real) for k in branched):
            problems.append(f"the original goes on at {rest[0][1].address:x}: {rest[0][1].mnemonic} {rest[0][1].op_str}")
    decoded = (theirs[-1].address + theirs[-1].size - address) if theirs else 0
    # up to the tables, which were compared above
    for k in range(decoded, theirs_end - address):
        if not (kind == "moved" or any(s <= address + k < e for s, e in ranges)) and want[k] not in PADDING:
            problems.append(f"the original has bytes that aren't code at {address + k:x}")
            break


def funclet_range(original, address):
    """The address of a function's funclets and how far they go, with the files they're in, or None."""
    starts = sorted(original.funclets.get(address, ()))
    if not starts:
        return None
    return starts[0], sum(original.sizes[start][0] for start in starts), starts


def compare(obj, symbol, address, original, targets, rewritten=None):
    """Returns what's wrong with the function, which is nothing if it matches, or if it's equivalent when the crack's
    rewriting of it is given."""
    if address not in original.sizes:
        return [f"nothing starts at {address:x}"]
    index = obj.functions()[symbol]
    homes = {index: address}
    problems = []
    funclets = obj.funclets(index)
    known = funclet_range(original, address)
    if (funclets is None) != (known is None):
        problems.append("exception handling on one side only")
    elif funclets is not None:
        homes[funclets] = known[0]
    if rewritten:
        compare_equivalent(obj, index, address, original.sizes[address][0], rewritten, original, targets, homes, problems)
    else:
        compare_section(obj, index, address, original.sizes[address][0], original, targets, homes, problems)
    if funclets is not None and known:
        compare_section(obj, funclets, known[0], known[1], original, targets, homes, problems)
    return problems


def fill_after(original, address, used, size):
    # a draft of another size can land in the middle of the code, where the byte there isn't padding
    byte = original.bytes_at(address + used, 1)[0] if used < size else 0x90
    return f"{byte if byte in PADDING else 0x90:02x}"


def rewrite(path, fields, rows):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", newline="") as f:
        writer = csv.DictWriter(f, fields, lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def asm_path(address):
    prefix = f"{address:08x}_"
    for directory in ("text", "rwcseg"):
        for name in names_in(directory):
            if name.startswith(prefix):
                return os.path.join(build.ROOT, "asm", directory, name)
    return None


CACHE = {}


def names_in(directory):
    if directory not in CACHE:
        CACHE[directory] = sorted(os.listdir(os.path.join(build.ROOT, "asm", directory)))
    return CACHE[directory]


def record(obj, symbol, address, source, original, targets, status, matched):
    """Writes down what the build needs to link a function in place of its asm, and takes the asm away if it matches."""
    index = obj.functions()[symbol]
    size = original.sizes[address][0]
    used = obj.code_size(index)
    # an initialiser's number changes with what's above it, and its key doesn't
    row = {
        "address": f"{address:x}", "source": source, "symbol": obj.stable.get(symbol, symbol), "status": status, "size": size,
        "fill": fill_after(original, address, used, size),
        "funclets": "", "funclet_size": "", "funclet_fill": "", "funclet_files": "",
    }
    labels = [(label, f"__placed_{build.section_name(address)[1:]}", at - address) for at, label in original.labels_between(address, address + size)]
    funclets = obj.funclets(index)
    known = funclet_range(original, address)
    files = [address]
    if funclets is not None and known:
        start, total, starts = known
        funclet_used = obj.code_size(funclets)
        row.update({
            "funclets": f"{start:x}", "funclet_size": total, "funclet_fill": fill_after(original, start, funclet_used, total),
            "funclet_files": " ".join(f"{a:x}" for a in starts),
        })
        labels += [(label, f"__placed_{build.funclet_name(address)[1:]}", at - start) for at, label in original.labels_between(start, start + total)]
        files += starts
    matched[:] = [r for r in matched if r["address"] != row["address"]] + [row]
    aliases_file = build.list_file(build.ALIASES, source)
    aliases = {r["name"]: r["label"] for r in build.read_file(aliases_file)}
    for name, target in targets.items():
        label = original.label(target)
        # a function compiled in another file goes by its own name already, but a draft is still its asm's
        compiled = any(r["status"] == MATCHING and int(r["address"], 16) <= target < int(r["address"], 16) + int(r["size"]) for r in matched)
        if not compiled and name not in BUILT_IN and label not in (name, f"_{name}") and name not in {x for _, x, _ in labels}:
            aliases[name] = label
    rewrite(aliases_file, ["name", "label"], [{"name": k, "label": v} for k, v in sorted(aliases.items())])
    labels_file = build.list_file(build.LABELS, source)
    known_labels = {r["label"]: r for r in build.read_file(labels_file)}
    for label, base, offset in labels:
        known_labels[label] = {"label": label, "base": base, "offset": offset}
    rewrite(labels_file, ["label", "base", "offset"], sorted(known_labels.values(), key=lambda r: r["label"]))
    if status == MATCHING:
        for start in files:
            path = asm_path(start)
            if path:
                os.remove(path)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("source", nargs="?")
    parser.add_argument("address", nargs="?")
    parser.add_argument("--all", action="store_true")
    parser.add_argument("--symbol")
    parser.add_argument("--accept", action="store_true")
    parser.add_argument("--draft", action="store_true")
    parser.add_argument("--equivalent", action="store_true",
                        help="record a function the crack rewrote as equivalent, if it's cl's but for how the crack encoded it")
    parser.add_argument("--dual", action="store_true", help="record it as dual, if it's equivalent and VC10's is Steam's")
    parser.add_argument("--flags", default="", help="extra compiler flags to try, as in '/d2inlS100 /Oy-'; nothing is recorded")
    parser.add_argument("--frame", action="store_true", help="also print the function's stack slots from cl's listing")
    parser.add_argument("--diff", action="store_true", help="show the whole function side by side, not just where it first differs")
    options = parser.parse_args()
    extra = shlex.split(options.flags)
    global FULL_DIFF
    FULL_DIFF = options.diff
    if extra and (options.accept or options.draft or options.equivalent or options.dual):
        sys.exit("--flags is for trying things, and what it compiles isn't what the build compiles")
    if options.draft and options.source and not options.address:
        sys.exit("--draft takes an address, or it records every function in the file as a draft")
    if options.equivalent and (not options.address or options.accept or options.draft):
        sys.exit("--equivalent takes an address, and isn't --accept or --draft")
    if options.dual and (not options.address or options.accept or options.draft or options.equivalent):
        sys.exit("--dual takes an address, and isn't --accept, --draft or --equivalent")
    if (options.accept or options.equivalent or options.dual) and os.path.exists(build.LINK_FAILED):
        sys.exit("the last link failed, so its labels can't be trusted: get build.py to \"matches\" first")
    if os.path.exists(build.DOESNT_MATCH):
        if options.accept or options.equivalent or options.dual or options.all:
            sys.exit("the last build didn't match, and comparing against it says nothing: get build.py to \"matches\" first")
        print("the last build didn't match, so this compares against that, not the original", file=sys.stderr)
    original = Original()
    matched = build.read_rows(build.MATCHED)
    rewritten = read_rewritten()
    targets = {}
    if options.all:
        sources = sorted({row["source"] for row in matched})
    elif options.source:
        sources = [os.path.relpath(os.path.abspath(options.source), build.ROOT).replace(os.sep, "/")]
    else:
        parser.error("a source file or --all")
    failed = 0
    # the VC10 side of dual functions, where there's VC10 and the Steam exe to compare it with
    dual_sides = sorted({row["source"] for row in matched if row["status"] == DUAL and row["source"] in sources})
    checker = None if dual.missing() or not (dual_sides or options.dual) else dual.Checker()
    skipped = 0
    if options.all:
        # compiled at the same time first, so the loop below finds each in the compile cache
        build.compile_sources(sorted({(row["source"], row["status"] == NONMATCHING) for row in matched}))
        if checker:
            checker.prepare(dual_sides)
    for source in sources:
        objects = {}

        def compiled(nonmatching):
            if nonmatching not in objects:
                path = build.compile_source(os.path.join(build.ROOT, source), nonmatching, extra)
                if not path:
                    sys.exit(f"{source} didn't compile, so nothing was compared")
                objects[nonmatching] = coff.Object(path)
            return objects[nonmatching]

        jobs = [(int(r["address"], 16), r["symbol"], r["status"]) for r in matched if r["source"] == source]
        if options.address:
            if not options.symbol:
                sys.exit("--symbol says which function to compare it against")
            address = int(options.address, 16)
            # one that's equivalent already is compared that way, unless it's to be accepted
            was = next((r["status"] for r in matched if int(r["address"], 16) == address), None)
            equivalent = options.equivalent or (was == EQUIVALENT and not options.accept and not options.dual)
            both = options.dual or (was == DUAL and not options.accept and not options.equivalent)
            jobs = [(address, options.symbol, DUAL if both else EQUIVALENT if equivalent else MATCHING)]
        elif not options.all:
            obj = compiled(options.draft)
            # initialisers by their keys only
            print("\n".join(sorted(set(obj.functions()) - set(obj.stable) - {symbol for _, symbol, _ in jobs})))
        for address, symbol, status in jobs:
            # accepting one goes by the matching build, which doesn't define NONMATCHING, so it has to have left its #ifdef
            obj = compiled(options.draft or (status == NONMATCHING and not options.accept))
            if symbol not in obj.functions():
                why = obj.missing(symbol)
                print(f"{symbol} isn't in {source}" + (f": {why}" if why else ""))
                failed += 1
                continue
            targets_now = {}
            if status in (EQUIVALENT, DUAL):
                if address not in rewritten:
                    problems = ["the crack didn't rewrite it (config/rewritten.csv), so it has to match"]
                elif (options.equivalent or options.dual) and not compare(obj, symbol, address, original, {}):
                    problems = ["it matches byte for byte: --accept it instead"]
                else:
                    problems = compare(obj, symbol, address, original, targets_now, rewritten[address])
            else:
                problems = compare(obj, symbol, address, original, targets_now)
            side = ""
            if status == DUAL and not problems:
                if checker:
                    problems = checker.check(source, symbol, address, targets_now)
                elif options.dual:
                    problems = [f"its VC10 side can't be compared: {dual.missing()}"]
                else:
                    side, skipped = f", VC10 side skipped: {dual.missing()}", skipped + 1
            # a draft's references can't be told from bytes that don't match
            if status != NONMATCHING or options.accept:
                for name, target in targets_now.items():
                    # the original can keep identical constants in different objects at different addresses
                    if not name.startswith((STRING_PREFIX, FLOAT_PREFIX)) and targets.setdefault(name, target) != target:
                        problems.append(f"{name} goes to {target:x}, and to {targets[name]:x} from another function")
            verdict = "DIFFERS" if problems else status if status in (EQUIVALENT, DUAL) else "matches"
            print(f"{address:08x} {original.sizes.get(address, (0, '?'))[1]}: {verdict}{side}")
            if status == NONMATCHING and not options.accept:
                continue
            for problem in problems:
                print(f"  {problem}")
            failed += bool(problems)
            if options.accept and not problems:
                record(obj, symbol, address, source, original, targets_now, MATCHING, matched)
            elif options.equivalent and not problems:
                # the asm stays what's linked, and what other code calls it by goes to the asm's labels
                record(obj, symbol, address, source, original, targets_now, EQUIVALENT, matched)
            elif options.dual and not problems:
                record(obj, symbol, address, source, original, targets_now, DUAL, matched)
            elif options.draft:
                record(obj, symbol, address, source, original, {}, NONMATCHING, matched)
    if options.accept or options.draft or options.equivalent or options.dual:
        for source in sources:
            rows = sorted((row for row in matched if row["source"] == source), key=lambda row: int(row["address"], 16))
            rewrite(build.list_file(build.MATCHED, source), MATCHED_FIELDS, rows)
    if options.frame and options.symbol:
        path = os.path.join(build.ROOT, sources[0])
        for offset, name in build.frame_table(path, options.symbol, options.draft, extra):
            print(f"  {offset:6} {name}")
    if not options.all:
        for name, target in sorted(targets.items(), key=lambda item: item[1]):
            print(f"  {name} -> {target:x} {original.label(target)}")
    if skipped:
        print(f"the VC10 side of {skipped} dual functions wasn't compared: {dual.missing()}")
    print(f"{failed} failed")
    sys.exit(1 if failed and not options.draft else 0)


if __name__ == "__main__":
    main()
