#!/usr/bin/env python3
"""Compiles a source file and compares its functions against the original's, which is how a function gets matched.

usage: try-func.py SOURCE                                  what it compiled to, and how its recorded functions do
       try-func.py SOURCE ADDRESS --symbol DECORATED       compare one function
       try-func.py SOURCE ADDRESS --symbol DECORATED --accept   and if it matches, replace its asm with it
       try-func.py SOURCE ADDRESS --symbol DECORATED --draft    keep it for --nonmatching builds, leaving the asm alone
       try-func.py SOURCE --draft                          the same as the first, with what's under NONMATCHING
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
from capstone import CS_ARCH_X86, CS_MODE_32, Cs

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import coff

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


def funclet_range(original, address):
    """The address of a function's funclets and how far they go, with the files they're in, or None."""
    starts = sorted(original.funclets.get(address, ()))
    if not starts:
        return None
    return starts[0], sum(original.sizes[start][0] for start in starts), starts


def compare(obj, symbol, address, original, targets):
    """Returns what's wrong with the function, which is nothing if it matches."""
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
    row = {
        "address": f"{address:x}", "source": source, "symbol": symbol, "status": status, "size": size,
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
    parser.add_argument("--flags", default="", help="extra compiler flags to try, as in '/d2inlS100 /Oy-'; nothing is recorded")
    parser.add_argument("--frame", action="store_true", help="also print the function's stack slots from cl's listing")
    parser.add_argument("--diff", action="store_true", help="show the whole function side by side, not just where it first differs")
    options = parser.parse_args()
    extra = shlex.split(options.flags)
    global FULL_DIFF
    FULL_DIFF = options.diff
    if extra and (options.accept or options.draft):
        sys.exit("--flags is for trying things, and what it compiles isn't what the build compiles")
    if options.draft and options.source and not options.address:
        sys.exit("--draft takes an address, or it records every function in the file as a draft")
    if options.accept and os.path.exists(build.LINK_FAILED):
        sys.exit("the last link failed, so its labels can't be trusted: get build.py to \"matches\" first")
    if os.path.exists(build.DOESNT_MATCH):
        if options.accept or options.all:
            sys.exit("the last build didn't match, and comparing against it says nothing: get build.py to \"matches\" first")
        print("the last build didn't match, so this compares against that, not the original", file=sys.stderr)
    original = Original()
    matched = build.read_rows(build.MATCHED)
    targets = {}
    if options.all:
        sources = sorted({row["source"] for row in matched})
    elif options.source:
        sources = [os.path.relpath(os.path.abspath(options.source), build.ROOT).replace(os.sep, "/")]
    else:
        parser.error("a source file or --all")
    failed = 0
    if options.all:
        # compiled at the same time first, so the loop below finds each in the compile cache
        build.compile_sources(sorted({(row["source"], row["status"] == NONMATCHING) for row in matched}))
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
            jobs = [(int(options.address, 16), options.symbol, MATCHING)]
        elif not options.all:
            print("\n".join(sorted(set(compiled(options.draft).functions()) - {symbol for _, symbol, _ in jobs})))
        for address, symbol, status in jobs:
            # accepting one goes by the matching build, which doesn't define NONMATCHING, so it has to have left its #ifdef
            obj = compiled(options.draft or (status == NONMATCHING and not options.accept))
            if symbol not in obj.functions():
                print(f"{symbol} isn't in {source}")
                failed += 1
                continue
            targets_now = {}
            problems = compare(obj, symbol, address, original, targets_now)
            # a draft's references can't be told from bytes that don't match
            if status != NONMATCHING or options.accept:
                for name, target in targets_now.items():
                    # the original can keep identical constants in different objects at different addresses
                    if not name.startswith((STRING_PREFIX, FLOAT_PREFIX)) and targets.setdefault(name, target) != target:
                        problems.append(f"{name} goes to {target:x}, and to {targets[name]:x} from another function")
            print(f"{address:08x} {original.sizes.get(address, (0, '?'))[1]}: {'matches' if not problems else 'DIFFERS'}")
            if status == NONMATCHING and not options.accept:
                continue
            for problem in problems:
                print(f"  {problem}")
            failed += bool(problems)
            if options.accept and not problems:
                record(obj, symbol, address, source, original, targets_now, MATCHING, matched)
            elif options.draft:
                record(obj, symbol, address, source, original, {}, NONMATCHING, matched)
    if options.accept or options.draft:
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
    print(f"{failed} failed")
    sys.exit(1 if failed and not options.draft else 0)


if __name__ == "__main__":
    main()
