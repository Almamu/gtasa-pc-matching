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
       --keep DIR             also copy the objects it compiled (and --frame's listing) to DIR

Each run compiles into a folder of its own under build/tmp, removed when it ends, so runs on one source at once can't
read each other's objects: build/src is only ever build.py's (docs/symptoms/2026-11-15-0251-*).

SOURCE can be a .asm file, for a function that was assembly in the original (docs/decompiling.md, hand-written
assembly): it's assembled as the build does, and compared and accepted as cl's code is.

Run build.py first, as the original's bytes and labels come from its output: build/gta_sa_original.exe, the build that
links dual functions from asm/, which is the compact exe byte for byte.

Bytes have to be the same other than what the linker fills in, and that has to be right too: each reference is followed
to where the original's goes, a function has to go to one address everywhere, and a constant has to hold the same data.
A function with exception handling is compared with its funclets and table too. Globals can be defined in src/: what's
linked is the asm's, under the same name, and the definition has to have the same initial value. References in data are
followed like those in code, so each entry of a vtable has to go to the right function.

Accepting records where it goes in config/matched/ and what its references are called in config/aliases/. It also keeps
what other code calls its labels in config/labels/, so the build can link it. Each has one file per source file, as
Game/Core/KeyGen.csv for src/Game/Core/KeyGen.cpp. Rows are only ever added, where they sort, and printed: one the file
has already stays as it is, and if the function's reference goes somewhere else than the row says, nothing is recorded,
as the file's other functions link with the row. A new row takes the label other files use for the name, as a name with
two labels is contested, and failing that one with the name in it. A draft's references can't be worked out from the
bytes, so what the link says is missing goes in its config/aliases/ file by hand, but for its strings and floats: each
gets the label of the one address its asm reads that holds the same bytes, unless another file has it already. A draft
config/matched/ has already is only compared by --draft, and nothing is written: its row stays as it is, the fill too, and
so do its aliases, which the non-matching link doesn't need (a constant with no row stays the object's own). Comparing,
--diff included, writes nothing either; config/ only changes for what's recorded.

cl names a dynamic initialiser and what it hands atexit _$E<n>, counting through the file, headers included, so
they're recorded by the global they're for, which doesn't change: _$E[?g@@3HA] for the initialiser whose last reference
to data is g, _$Ed[?g@@3HA] for the function it hands atexit (coff.Object.initialiser_keys; one with no data either
way, as an empty destructor's bare ret, by the file compiled at /Od, build.keyed_object). Either name works for
--symbol, and accepting one writes the key. The function an initialiser hands atexit can have a label named after the
global or its class (_ZN8CIdleCamD2Ev for gIdleCam's), which the name check takes, and one recorded under a name already
is that function, whatever its label.

An equivalent function is one config/rewritten.csv says the crack rewrote (find-rewritten.py), whose bytes are cl's
but for the forms the crack's assembler chose. It's compared instruction by instruction, only where the crack rewrote
it, and everything else is held to the bytes as before. There, a push r1; mov r1, imm; cmp r2, r1; pop r1 with nothing
but padding between is taken for cl's cmp r2, imm, as SecuROM put one for the other (fold_compares). Its row says
equivalent, and the build still links its asm.

A dual function is an equivalent one whose source VC10 also compiles to the Steam re-release's bytes (tools/dual.py says
how that's compared). Where the crack nopped one of SecuROM's checks (config/crack-nops.csv, find-rewritten.py), a dual
function's cl 13 side leaves out the code the check stood for, which the compact exe has nothing of, and its Steam pair
has to be certain, as VC10's side is then all that vouches for that code (cut_nopped). --all compares its VC10 side only where deps/vc10 and the Steam exe are, and says if it didn't.
The build links a dual function from src/, by way of a patch to the compact exe: recording one runs make-patch.py, which
writes the patch again, or says why it couldn't and fails, as build.py does then until it's run. The matching build
links dual and equivalent functions from src/ too, through the SecuROM pass: recording a dual one, or anything that
changes which functions are dual or equivalent, runs securom.py, which writes config/securom.csv and asm/securom/ again.
A function in the table has no asm/text/ file any more: once one is recorded and securom.py takes it, its asm can go.
"""
import argparse
import bisect
import csv
import glob
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys

import pefile
from capstone import CS_ARCH_X86, CS_GRP_BRANCH_RELATIVE, CS_MODE_32, Cs
from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG, X86_REG_ESP

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import coff
import dual
import securom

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
# where the crack nopped one of SecuROM's checks, which only a dual function may differ by (find-rewritten.py)
NOPPED = os.path.join(build.ROOT, "config", "crack-nops.csv")
# equivalent, and VC10's code for it is the Steam exe's byte for byte (dual.py)
DUAL = "dual"
FUNCLET = re.compile(r"eh_(?:unwind|handler)_([0-9a-f]+)")
DECORATED = re.compile(r"\?(\w+)@(?:(\w+)@)?@")
PLACEHOLDER = re.compile(r"(sub|loc|unk|nullsub|unknown_libname|dummy|C(Task|Event)_[0-9A-Fa-f]+_)_")
# a virtual known by its class and vtable slot, whose class can be checked even if its name can't
SLOT = re.compile(r"__m[0-9A-Fa-f]+$")
MAP_LINE = re.compile(r"\s+0x([0-9a-f]{8,16})\s+(\S+)\s*$")
MAP_ASSIGNMENT = re.compile(r"\s+0x([0-9a-f]{8,16})\s+(\S+) = ")
# an initialiser's key, and the class of the global in it, as ?gIdleCam@@3VCIdleCam@@A has
INITIALISER_KEY = re.compile(r"_\$Ed?\[(.+)\]$")
GLOBAL_CLASS = re.compile(r"@@[23][UV](\w+)@@")
BUILT_IN = ("__fltused", "__except_list")


class Original:
    def __init__(self):
        pe = pefile.PE(build.REFERENCE, fast_load=True)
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
        # the map leaves out a name's first underscore, and only the asm can tell if it had one. Both can be there, as
        # _max at 404330 and the float max at 8d322c, so it's the file the address is in that says
        public = {}
        for path in glob.glob(os.path.join(build.ROOT, "asm", "*", "*.asm")):
            names = public.setdefault(int(os.path.basename(path)[:8], 16), set())
            with open(path, errors="replace") as f:
                for line in f:
                    if line.startswith("public "):
                        names.add(line.split()[1])
        anywhere = set().union(*public.values())
        starts = sorted(public)
        self.labels = {}
        # those that are the asm's, where the rest are compiled code's own names
        self.asm_labels = set()
        # what the script set a name to, with the address it came to: an alias, or a label of compiled code
        self.assigned = {}
        with open(MAP, errors="replace") as f:
            for line in f:
                m = MAP_LINE.match(line)
                if m and not m[2].startswith(("__placed_", "0x")):
                    address = int(m[1], 16)
                    i = bisect.bisect_right(starts, address) - 1
                    own = public[starts[i]] if i >= 0 else set()
                    # a name of compiled code is cl's, which only C's start with an underscore
                    if m[2] in own or ("_" + m[2] not in own and (m[2] in anywhere or m[2].startswith("?"))):
                        name = m[2]
                    else:
                        name = "_" + m[2]
                    self.labels.setdefault(address, []).append(name)
                    if name in anywhere:
                        self.asm_labels.add(name)
                m = MAP_ASSIGNMENT.match(line)
                if m:
                    self.assigned.setdefault(m[2], int(m[1], 16))
        self.addresses = sorted(self.labels)
        self.where = {}
        for address, names in self.labels.items():
            for name in names:
                self.where.setdefault(name, address)
        # what's compiled, or proven the same as its asm, under which name: a name that went there is that function
        self.recorded = {
            # by the stem of its object, which is what a static's name has in it
            int(row["address"], 16): (row["source"].replace("/", "_").rsplit(".", 1)[0], row["symbol"])
            for row in build.read_rows(build.MATCHED) if row["status"] in (MATCHING, EQUIVALENT, DUAL)
        }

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

    def address_of(self, label):
        """Where a label of config/aliases/ is, as label() writes it, or None if the last link didn't have it."""
        name, _, offset = label.partition(" + ")
        address = self.where.get(name, self.assigned.get(name))
        return None if address is None else address + int(offset or 0)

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
    if name.startswith(build.CONSTANTS) or target in original.libraries:
        return
    # one recorded under the same name is that function, whatever its asm's label said
    stable = obj.stable.get(name, name)
    recorded = original.recorded.get(target)
    if recorded and recorded[1] == stable and (symbol["storage"] != coff.STATIC or recorded[0] == obj.stem):
        return
    labels = [label.lstrip("_") for label in original.labels.get(target, [])]
    alternatives = name_parts(stable)
    if labels and alternatives and not any(PLACEHOLDER.match(label) or agrees(parts, label) for label in labels for parts in alternatives):
        problems.append(f"{where}: {name} went to {labels[0]}")


def name_parts(name):
    """What a label needs in it to be what a name says, as lists any one of which will do: each part of a decorated name,
    or for the function an initialiser hands atexit, the global it's for or its class (gIdleCam's goes to
    _ZN8CIdleCamD2Ev). Nothing for a name the check can't read."""
    key = INITIALISER_KEY.match(name)
    if key:
        decorated = DECORATED.match(key[1])
        alternatives = [[decorated[1] if decorated else key[1].lstrip("_")]]
        of = GLOBAL_CLASS.search(key[1])
        return alternatives + ([[of[1]]] if of else [])
    decorated = DECORATED.match(name)
    parts = [part for part in decorated.groups() if part] if decorated else [name.lstrip("_")]
    return [] if "@" in parts[-1] else [parts]


def agrees(parts, label):
    # a slot's label only has its class to go by
    return all(part in label for part in parts[SLOT.search(label) is not None:])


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
    way round, as the crack's assembler turned them round, and so can a test of two registers (85 f8 for cl's 85 c7)."""
    if a.mnemonic != b.mnemonic or list(a.prefix) != list(b.prefix) or len(a.operands) != len(b.operands):
        return False
    if a.mnemonic == "test" and all(x.type == X86_OP_REG for x in list(a.operands) + list(b.operands)):
        return [x.reg for x in a.operands] in ([y.reg for y in b.operands], [y.reg for y in reversed(b.operands)])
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


def folded_compare(insns, real, k, loose):
    """Whether the k-th of the real instructions starts SecuROM's push r1; mov r1, imm; cmp r2, r1; pop r1, with only
    padding between, all of it rewritten: what it put for cl's cmp r2, imm (470510). r1 and r2 are two 32-bit registers,
    neither esp. Gives (r2, imm) and the four instructions, or None."""
    if k + 4 > len(real):
        return None
    push, mov, cmp, pop = (i for _, i in real[k:k + 4])
    if any(not loose(i) for i in insns[real[k][0]:real[k + 3][0] + 1]):
        return None
    if any(any(i.prefix) for i in (push, mov, cmp, pop)):
        return None
    if [i.mnemonic for i in (push, mov, cmp, pop)] != ["push", "mov", "cmp", "pop"]:
        return None
    if [len(i.operands) for i in (push, mov, cmp, pop)] != [1, 2, 2, 1]:
        return None
    r1 = push.operands[0]
    if r1.type != X86_OP_REG or r1.size != 4 or r1.reg == X86_REG_ESP:
        return None
    for op, type_ in (
        (mov.operands[0], X86_OP_REG), (mov.operands[1], X86_OP_IMM), (cmp.operands[1], X86_OP_REG),
        (pop.operands[0], X86_OP_REG),
    ):
        if op.type != type_ or (type_ == X86_OP_REG and op.reg != r1.reg):
            return None
    r2 = cmp.operands[0]
    if r2.type != X86_OP_REG or r2.size != 4 or r2.reg in (r1.reg, X86_REG_ESP):
        return None
    return (r2.reg, mov.operands[1].imm & 0xffffffff), (push, mov, cmp, pop)


def is_compare(a, r2, imm):
    """Whether cl's instruction is cmp r2, imm, of 32 bits."""
    ops = a.operands
    return (
        a.mnemonic == "cmp" and not any(a.prefix) and len(ops) == 2 and ops[0].type == X86_OP_REG and ops[0].size == 4
        and ops[0].reg == r2 and ops[1].type == X86_OP_IMM and not (ops[1].imm - imm) & 0xffffffff
    )


def fold_compares(ours_real, theirs, theirs_real, theirs_where, fields, loose):
    """The original's real instructions with each of SecuROM's push r1; mov r1, imm; cmp r2, r1; pop r1 that stands
    where cl has cmp r2, imm (not one the linker fills in) taken as that one instruction, and where each address is
    then. An address inside one, past its push, is nowhere, so a branch, a table entry or a reference to it doesn't
    match."""
    folded = set()
    real = []
    renumber = {}
    inside = set()
    k = 0
    for n, a in ours_real:
        if k >= len(theirs_real):
            break
        found = folded_compare(theirs, theirs_real, k, loose)
        if found and n not in fields and is_compare(a, *found[0]):
            push, _, _, pop = found[1]
            folded.add(len(real))
            renumber.update({k + d: len(real) for d in range(4)})
            inside.update(at for at in theirs_where if push.address < at < pop.address + pop.size)
            real.append(theirs_real[k + 2])
            k += 4
        else:
            renumber[k] = len(real)
            real.append(theirs_real[k])
            k += 1
    # the rest, and the end
    shift = len(real) - k
    real += theirs_real[k:]
    renumber.update({j: j + shift for j in range(k, len(theirs_real) + 1)})
    where = {at: renumber[j] for at, j in theirs_where.items() if at not in inside}
    return real, where, folded


def code_end(obj, index):
    """How much of a compiled function's section is its code. cl puts a switch's tables after the code, its addresses
    first: the code ends where the first table of this function's own addresses starts, which is somewhere the function
    refers to that holds one of them."""
    section = obj.sections[index]
    relocated_at = {offset for offset, _, _ in section["relocations"]}
    to_self = {
        obj.symbols[symbol]["value"] + struct.unpack_from("<i", section["data"], offset)[0]
        for offset, symbol, _ in section["relocations"] if obj.symbols[symbol]["section"] - 1 == index
    }
    return min(to_self & relocated_at, default=obj.code_size(index))


def original_code_end(want, address, end):
    """Where the original's code of a function that ends at end stops: a switch's tables come after the code, in both,
    and the original's start where its first table reference goes."""
    table_starts = [
        op.mem.disp & 0xffffffff for i in decode(want, address) for op in i.operands
        if op.type == X86_OP_MEM and not op.mem.base and op.mem.index and address < op.mem.disp & 0xffffffff < end
    ] + [
        op.mem.disp & 0xffffffff for i in decode(want, address) for op in i.operands
        if op.type == X86_OP_MEM and op.mem.base and not op.mem.index and i.mnemonic == "movzx" and address < op.mem.disp & 0xffffffff < end
    ]
    return min(table_starts, default=end)


def read_nopped():
    """Where the crack nopped one of SecuROM's checks in a moved function, and our base's maker then dropped the nops
    (find-rewritten.py): {function: the compact exe's address of the instruction the nops stood before}."""
    if not os.path.exists(NOPPED):
        return {}
    with open(NOPPED) as f:
        return {int(row["address"], 16): int(row["at"], 16) for row in csv.DictReader(f)}


def cut_nopped(ours_real, ours_where, theirs_real, theirs_where, at, fields, start, code_end_, end, problems):
    """cl's real instructions with the run SecuROM's check took the place of left out: what the crack nopped, and the
    compact exe doesn't have at all. It's where the nops were, at, and as long as it takes for what follows to line up
    with the original's again. Only plain code may go: no relocation, no branch, and nothing anywhere refers into it,
    its first instruction included. Gives (real, where) as real_instructions does, or None with why in problems."""
    k0 = theirs_where.get(at)
    if k0 is None or k0 >= len(theirs_real) or theirs_real[k0][1].address != at:
        problems.append(f"the crack's nops were before {at:x}, where the original has no instruction")
        return None
    # the shortest run after which the next instructions are the original's again, as same_operands has it
    found = None
    for n in range(1, len(ours_real) - k0):
        after = list(zip(ours_real[k0 + n:], theirs_real[k0:]))[:16]
        if after and all(same_operands(a, b, fields.get(m, {}), {}, {}, start, end) or local_target(a, start, code_end_) is not None
                         for (m, a), (_, b) in after):
            found = n
            break
    if found is None:
        problems.append(f"nothing after cl's +{ours_real[k0][1].address - start:x} lines up with the original at {at:x}")
        return None
    gap = ours_real[k0:k0 + found]
    first, last = gap[0][1].address, gap[-1][1].address + gap[-1][1].size
    for m, i in gap:
        if m in fields or local_target(i, start, code_end_) is not None or i.group(CS_GRP_BRANCH_RELATIVE):
            problems.append(f"+{i.address - start:x}: {i.mnemonic} {i.op_str} is in what the crack nopped, and only plain code can be")
            return None
    where = {}
    for a, j in ours_where.items():
        if first <= a < last:
            # a reference into it, or to it, has nothing in the original to go to
            where[a] = None
        else:
            where[a] = j if j < k0 or (j == k0 and a < first) else j - found
    print(f"  the crack's nopped check at {at:x} stands for cl's +{first - start:x} to +{last - start:x}, "
          f"{found} instructions, which only the VC10 side checks")
    return ours_real[:k0] + ours_real[k0 + found:], where


def compare_equivalent(obj, index, address, size, rewritten, original, targets, homes, problems, nopped=None):
    """compare_section for a function the crack rewrote: instruction by instruction, where the rewritten ones only have
    to do what cl's do, and padding doesn't count. Everything the crack didn't touch has to be the same bytes. nopped is
    where the crack nopped one of SecuROM's checks (read_nopped), only for a dual function: cl's code that the check took
    the place of has no counterpart, and is left out (cut_nopped)."""
    kind, ranges = rewritten
    section = obj.sections[index]
    data = section["data"][:obj.code_size(index)]
    code = data[:code_end(obj, index)]
    end = address + size
    ours = decode(code, address)
    if sum(i.size for i in ours) != len(code):
        problems.append("cl's code doesn't decode")
        return
    want = original.bytes_at(address, size)
    theirs_end = original_code_end(want, address, end)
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

    if nopped is not None:
        cut = cut_nopped(ours_real, ours_where, theirs_real, theirs_where, nopped, fields, address, address + len(code),
                         end, problems)
        if cut is None:
            return
        ours_real, ours_where = cut
    theirs_real, theirs_where, folded = fold_compares(ours_real, theirs, theirs_real, theirs_where, fields, loose)
    tables = []
    for k, ((n, a), (_, b)) in enumerate(zip(ours_real, theirs_real)):
        where = f"+{a.address - address:x}"
        relocated = fields.get(n, {})
        if k in folded:
            # fold_compares has compared it, and nothing in it is filled in by the linker
            ok = True
        elif loose(b):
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


def compare(obj, symbol, address, original, targets, rewritten=None, nopped=None):
    """Returns what's wrong with the function, which is nothing if it matches, or if it's equivalent when the crack's
    rewriting of it is given. nopped, for a dual function only, is where the crack nopped a check (read_nopped)."""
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
        compare_equivalent(obj, index, address, original.sizes[address][0], rewritten, original, targets, homes, problems,
                           nopped)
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
        # git keeps no empty folder, and asm/rwcseg went when the last of its routines matched
        path = os.path.join(build.ROOT, "asm", directory)
        CACHE[directory] = sorted(os.listdir(path)) if os.path.isdir(path) else []
    return CACHE[directory]


def alias_label(name, target, original, elsewhere):
    """The label a new row of config/aliases/ gives a name: of those at its address, the one other files use for it, as a
    name with two labels is contested and every file then needs its own row, else one that agrees with the name."""
    here = original.labels.get(target, [])
    # by where they are, as the script's own labels for compiled code are in the map too, as assignments
    others = {}
    for label in elsewhere.get(name, ()):
        others.setdefault(original.address_of(label), []).append(label)
    for at, labels in others.items():
        if at != target and not name.startswith(build.CONSTANTS):
            there = f"{at:x}" if at is not None else "nowhere the last link had"
            print(f"  warning: {len(labels)} other files have {name} as {labels[0]}, at {there}, and here it goes to {target:x}. "
                  "Unless the original has two copies of it, one of them is declared wrong: an array new without "
                  "#include <new>, or a class's operator new that isn't declared")
    used = others.get(target)
    if used:
        return max(set(used), key=used.count)
    alternatives = name_parts(name)
    return next((label for label in here for parts in alternatives if agrees(parts, label.lstrip("_"))), original.label(target))


def add_rows(path, fields, rows, new):
    """Writes a list's file with new rows where they sort, leaving those it had as they were and where they were, so
    that its diff only adds. Nothing is written if there's nothing new."""
    if not new:
        return
    for row in sorted(new, key=lambda r: r[fields[0]]):
        rows.insert(bisect.bisect_right([r[fields[0]] for r in rows], row[fields[0]]), row)
        print(f"  {os.path.relpath(path, build.ROOT)}: + " + ",".join(str(row[f]) for f in fields))
    rewrite(path, fields, rows)


def draft_constants(obj, symbol, address, original):
    """Where a draft's strings and floats are, as its bytes don't say: the one address its asm reads that holds the same
    bytes. Without a row they'd read address 0 in the non-matching build."""
    section = obj.sections[obj.functions()[symbol]]
    read = set()
    for i in decode(original.bytes_at(address, original.sizes[address][0]), address):
        for op in i.operands:
            if op.type == X86_OP_MEM and not op.mem.base and not op.mem.index:
                read.add(op.mem.disp & 0xffffffff)
            elif op.type == X86_OP_IMM:
                read.add(op.imm & 0xffffffff)
    found = {}
    seen = set()
    for _, index, _ in section["relocations"]:
        constant = obj.symbols[index]
        if not constant["name"].startswith(build.CONSTANTS) or constant["section"] <= 0 or constant["name"] in seen:
            continue
        seen.add(constant["name"])
        home = constant["section"] - 1
        data = obj.sections[home]["data"][constant["value"]:obj.extent(home, constant["value"])]
        at = sorted(a for a in read if data and original.bytes_at(a, len(data)) == data)
        # a variable can hold the same bytes, a zero most of all, but constants are read-only but for RenderWare's strings
        at = [a for a in at if not original.writable(a)] or at
        at = [a for a in at if any(start <= a < end for start, end, _ in original.sections)]
        if len(at) == 1:
            found[constant["name"]] = at[0]
        elif at:
            print(f"  {constant['name']} has no row: its asm reads the same bytes at " + ", ".join(f"{a:x}" for a in at))
        else:
            # a value the asm doesn't have means the draft's off
            print(f"  {constant['name']} has no row: its asm reads no such bytes")
    return found


def cause_of_change(name, label, there, wanted, target):
    """Why a row would have to change: another function of the file reaches something else under the same name."""
    was = f"{there:x}" if there is not None else "nowhere the last link had"
    why = (f"REFUSED: the file's row has {name} as {label}, at {was}, and this function's {name} goes to {target:x}, {wanted}. "
           "One name can't go to two places in a file, and the row is what the file's other functions link with, so nothing "
           "was recorded. Most likely the two references aren't one function and one of them is declared wrong")
    array = {"??2@YAPAXI@Z": ("new", "??_U@YAPAXI@Z"), "??3@YAXPAX@Z": ("delete[]", "??_V@YAXPAX@Z")}.get(name)
    if array:
        why += f": without #include <new>, cl 13 calls an array {array[0]} {name} too, and {array[1]} with it"
    return why + ". If the row is what's wrong, fix it by hand and run build.py."


def record(obj, symbol, address, source, original, targets, status, matched):
    """Writes down what the build needs to link a function in place of its asm, and takes the asm away if it matches.
    Rows of config/aliases/ and config/labels/ are only added: one that would have to change is why it's refused, which
    is what it returns."""
    aliases_file = build.list_file(build.ALIASES, source)
    alias_rows = build.read_file(aliases_file)
    own = {r["name"]: r["label"] for r in alias_rows}
    elsewhere = {}
    for r in build.read_rows(build.ALIASES):
        elsewhere.setdefault(r["name"], []).append(r["label"])
    for r in alias_rows:
        elsewhere[r["name"]].remove(r["label"])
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
    refused = []
    new_aliases = []
    for name, target in targets.items():
        # a function compiled in another file goes by its own name already, but a draft is still its asm's
        compiled = any(r["status"] == MATCHING and int(r["address"], 16) <= target < int(r["address"], 16) + int(r["size"]) for r in matched)
        if compiled or name in BUILT_IN or name in {x for _, x, _ in labels}:
            continue
        # a draft's constant that one label has elsewhere is that label's already, and the same bytes; a second would make
        # it contested, which takes a row in every file that uses it
        if status == NONMATCHING and name not in own and len(set(elsewhere.get(name, ()))) == 1:
            continue
        if name in own:
            # a row that already goes there stays as it is, under whichever label
            there = original.address_of(own[name])
            if there == target:
                common = [label for label in elsewhere.get(name, ()) if original.address_of(label) == target]
                if common and own[name] not in common:
                    print(f"  warning: {name} is {own[name]} here and {common[0]} in other files, so it's contested and every file "
                          f"referring to it needs a row: make this one {common[0]} by hand")
            elif status == NONMATCHING:
                print(f"  {name} keeps its row, {own[name]}, though the draft's asm reads it at {target:x}")
            else:
                refused.append(cause_of_change(name, own[name], there, original.label(target), target))
            continue
        label = alias_label(name, target, original, elsewhere)
        if label not in (name, f"_{name}"):
            new_aliases.append({"name": name, "label": label})
    labels_file = build.list_file(build.LABELS, source)
    label_rows = build.read_file(labels_file)
    known_labels = {r["label"]: r for r in label_rows}
    new_labels = []
    for label, base, offset in labels:
        # a function that's compiled already has its own names in the map, which are no label of the asm's
        if label not in original.asm_labels:
            continue
        if label not in known_labels:
            new_labels.append({"label": label, "base": base, "offset": offset})
        elif (known_labels[label]["base"], int(known_labels[label]["offset"])) != (base, offset):
            refused.append(f"config/labels/ has {label} at {known_labels[label]['base']} + {known_labels[label]['offset']}, "
                           f"where it's {base} + {offset} here: nothing was recorded")
    if refused:
        return refused
    matched[:] = [r for r in matched if r["address"] != row["address"]] + [row]
    add_rows(aliases_file, ["name", "label"], alias_rows, new_aliases)
    add_rows(labels_file, ["label", "base", "offset"], label_rows, new_labels)
    if status == MATCHING:
        for start in files:
            path = asm_path(start)
            if path:
                os.remove(path)
    return []


def already_draft(matched, address, source, symbol):
    """Whether config/matched/ has the function as this draft already: --draft then only compares it, as recording it
    again would only churn its row (the fill goes by how long the draft compiles to) and add aliases nothing asked for."""
    return any(
        int(r["address"], 16) == address and r["status"] == NONMATCHING and r["source"] == source and r["symbol"] == symbol
        for r in matched
    )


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
    parser.add_argument("--keep", help="also copy the objects it compiled, and --frame's listing, to this folder")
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
    nopped = read_nopped()
    targets = {}
    if options.all:
        sources = sorted({row["source"] for row in matched})
    elif options.source:
        sources = [os.path.relpath(os.path.abspath(options.source), build.ROOT).replace(os.sep, "/")]
    else:
        parser.error("a source file or --all")
    failed = 0
    recorded = 0
    # the sources a row was recorded for, whose config/matched/ file is written again
    changed = set()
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
                if options.keep:
                    os.makedirs(options.keep, exist_ok=True)
                    name = os.path.basename(path)[:-4] + (".nonmatching" if nonmatching else "") + ".obj"
                    shutil.copyfile(path, os.path.join(options.keep, name))
                objects[nonmatching] = build.keyed_object(os.path.join(build.ROOT, source), path, nonmatching, extra)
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
            gap = None
            if status in (EQUIVALENT, DUAL):
                if address not in rewritten:
                    problems = ["the crack didn't rewrite it (config/rewritten.csv), so it has to match"]
                elif (options.equivalent or options.dual) and not compare(obj, symbol, address, original, {}):
                    problems = ["it matches byte for byte: --accept it instead"]
                else:
                    # what the crack nopped has nothing to compare cl's code with, so only VC10's side vouches for it
                    gap = nopped.get(address) if status == DUAL else None
                    problems = compare(obj, symbol, address, original, targets_now, rewritten[address], gap)
            else:
                problems = compare(obj, symbol, address, original, targets_now)
            side = ""
            if status == DUAL and not problems:
                if checker:
                    problems = checker.check(source, symbol, address, targets_now, certain=gap is not None)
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
            refused = []
            if options.accept and not problems:
                refused = record(obj, symbol, address, source, original, targets_now, MATCHING, matched)
            elif options.equivalent and not problems:
                # the asm stays what's linked, and what other code calls it by goes to the asm's labels
                refused = record(obj, symbol, address, source, original, targets_now, EQUIVALENT, matched)
            elif options.dual and not problems:
                refused = record(obj, symbol, address, source, original, targets_now, DUAL, matched)
                recorded += not refused
            elif options.draft and already_draft(matched, address, source, obj.stable.get(symbol, symbol)):
                # a draft recorded already is only compared: its row, fill and all, and its aliases stay as they are
                print(f"  {address:x} is recorded as a draft already, so nothing was written; to record it anew, take its "
                      f"row out of {os.path.relpath(build.list_file(build.MATCHED, source), build.ROOT)} first")
                continue
            elif options.draft:
                constants = draft_constants(obj, symbol, address, original)
                refused = record(obj, symbol, address, source, original, constants, NONMATCHING, matched)
            else:
                continue
            for problem in refused:
                print(f"  {problem}")
            failed += bool(refused)
            if not refused:
                changed.add(source)
    # only the files of what was recorded, so that a comparison leaves config/ as it was
    if changed:
        for source in sorted(changed):
            rows = sorted((row for row in matched if row["source"] == source), key=lambda row: int(row["address"], 16))
            rewrite(build.list_file(build.MATCHED, source), MATCHED_FIELDS, rows)
    if options.frame and options.symbol:
        path = os.path.join(build.ROOT, sources[0])
        for offset, name in build.frame_table(path, options.symbol, options.draft, extra, options.keep):
            print(f"  {offset:6} {name}")
    if not options.all:
        for name, target in sorted(targets.items(), key=lambda item: item[1]):
            print(f"  {name} -> {target:x} {original.label(target)}")
    if skipped:
        print(f"the VC10 side of {skipped} dual functions wasn't compared: {dual.missing()}")
    if options.dual and recorded:
        # the build places what config/dual-patch.csv says, and fails until it has every dual function
        sys.stdout.flush()
        result = subprocess.run([sys.executable, os.path.join(build.ROOT, "tools", "make-patch.py")])
        if result.returncode:
            print("config/dual-patch.csv wasn't made again: build.py fails until tools/make-patch.py is run")
            failed += 1
    if (options.dual and recorded) or securom.stale(securom.read_table()):
        # the matching build links the dual and equivalent functions the SecuROM pass gives the compact exe's bytes for
        sys.stdout.flush()
        result = subprocess.run([sys.executable, os.path.join(build.ROOT, "tools", "securom.py")])
        if result.returncode:
            print("config/securom.csv wasn't made again: build.py fails until tools/securom.py is run")
            failed += 1
    print(f"{failed} failed")
    sys.exit(1 if failed and not options.draft else 0)


if __name__ == "__main__":
    main()
