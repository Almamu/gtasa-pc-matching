#!/usr/bin/env python3
"""Writes the progress report for decompilati.onl.

usage: report.py [-o OUTPUT] [--format objdiff|native] [--summary] [--no-fuzzy]

A function is matching once it's in config/matched/ as such, which the pipeline only reports after the game built
byte-identical with it. config/functions.csv says what there is and where it belongs. It's frozen: tools/gen-units.py
wrote it once from the asm/ tree and Android's, and both went in #4886.

Only the game and RenderWare get decompiled. Libraries are to be linked in where they can be found, so they're left out
of the figures and only shown by --summary. Exception funclets go with the function they unwind, in bytes, and aren't functions of their own.

objdiff's format is what decompilati.onl's GitHub App imports: one category per area and one unit per file, which is two
levels. native is its own format, for its API, with the whole tree.

The fuzzy figure counts a draft by how much of it is the original's: its code compiled with NONMATCHING against the
original's, instruction by instruction with addresses left out, as a share of the original's size. That compiles every
file with drafts, which the compile cache makes quick after build.py --nonmatching. It needs build/gta_sa_original.exe,
so build.py first; --no-fuzzy leaves drafts out of it, for when there's no build.
"""
import difflib
import argparse
import collections
import csv
import json
import os
import struct
import sys

import pefile
from capstone import CS_ARCH_X86, CS_GRP_BRANCH_RELATIVE, CS_MODE_32, Cs
from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import coff
import securom

FUNCTIONS = os.path.join(build.ROOT, "config", "functions.csv")
REPORT = os.path.join(build.BUILD, "report.json")
LIBRARIES = "Libraries"
# the one library still assembled from asm/ (HASP4), which isn't imported
HASP = "Libraries/HASP"
FUNCLET = "eh_"

# what a relocated field is set to before a draft's code is read, an address anywhere in the image
RELOCATED = 0x00500000


def instructions(code, address, low, high):
    """Code as instructions to compare, with what the link decides left out: a relative branch is its mnemonic, and an
    address in the image is ADDR, as the original's code and a draft's land in different places."""
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    found = []
    for i in md.disasm(code, address):
        if i.group(CS_GRP_BRANCH_RELATIVE):
            found.append(i.mnemonic)
            continue
        operands = []
        for op in i.operands:
            if op.type == X86_OP_REG:
                operands.append(i.reg_name(op.reg))
            elif op.type == X86_OP_IMM:
                operands.append("ADDR" if low <= op.imm & 0xffffffff < high else hex(op.imm))
            elif op.type == X86_OP_MEM:
                m = op.mem
                disp = "ADDR" if low <= m.disp & 0xffffffff < high else hex(m.disp)
                base = i.reg_name(m.base) if m.base else ""
                index = f"{i.reg_name(m.index)}*{m.scale}" if m.index else ""
                operands.append(f"{op.size}[{base}+{index}+{disp}]")
        found.append(f"{i.mnemonic} {','.join(operands)}")
    return found


def draft_scores(rows, sizes):
    """How much of each draft is the original's, by address, from 0 to 1."""
    pe = pefile.PE(build.REFERENCE, fast_load=True)
    image = pe.get_memory_mapped_image()
    low = pe.OPTIONAL_HEADER.ImageBase
    high = low + pe.OPTIONAL_HEADER.SizeOfImage
    drafts = [row for row in rows if row["status"] == "nonmatching"]
    objects = build.compile_sources(sorted({(row["source"], True) for row in drafts}))
    loaded = {}
    scores = {}
    for row in drafts:
        address = int(row["address"], 16)
        path = objects.get((row["source"], True))
        if path and path not in loaded:
            loaded[path] = coff.Object(path)
        obj = loaded.get(path)
        index = obj.functions().get(row["symbol"]) if obj else None
        if index is None or address not in sizes:
            print(f"{row['address']} {row['symbol']}: no draft to compare, so it counts as none of it", file=sys.stderr)
            scores[address] = 0.0
            continue
        section = obj.sections[index]
        code = bytearray(section["data"][:obj.code_size(index)])
        for offset, _, _ in section["relocations"]:
            struct.pack_into("<I", code, offset, RELOCATED)
        size = sizes[address]
        ours = instructions(bytes(code), address, low, high)
        theirs = instructions(image[address - low : address - low + size], address, low, high)
        scores[address] = difflib.SequenceMatcher(None, ours, theirs, autojunk=False).ratio()
    return scores


def read_units(fuzzy=True):
    """Each unit's totals: code and matched bytes, and functions and matched ones. A function is complete when the
    matching build, the one held to the compact exe, links it from src/: a matching one, and a dual or equivalent one
    the SecuROM pass gives the compact exe's bytes for (securom.py, tools/securom/securom.csv). A dual or equivalent
    function (try-func.py --dual, --equivalent) is matched either way, as its source is cl's code but for how SecuROM
    encoded it, and one the pass leaves to asm/ is matched but not complete. One whose code is cl's with only
    SecuROM's inline sequences spliced in from asm/securom/ is complete, and --summary counts those apart. An
    import thunk is imported: LINK makes it from the import libraries, and it's complete, in a unit of Libraries/, which
    the figures leave out. So is a function linked from a library's own object (libraries.py): every function of
    Libraries/ but HASP4's, which is still asm/ (import thunks counted from config/import-thunks.csv until #4886)."""
    rows = build.read_rows(build.MATCHED)
    table = securom.read_table()
    rewritten = securom.passed(table)
    # complete, as their code is cl's, but with SecuROM's own inline sequences spliced in from asm/securom/
    sequenced = {address for address in rewritten if table[address]["sequences"]}
    drafts = {int(row["address"], 16) for row in rows if row["status"] == "nonmatching"}
    # funclets go with their function
    equivalent = {
        int(a, 16) for row in rows if row["status"] == "equivalent"
        for a in [row["address"]] + row["funclet_files"].split()
    }
    dual = {
        int(a, 16) for row in rows if row["status"] == "dual"
        for a in [row["address"]] + row["funclet_files"].split()
    }
    finished = [row for row in rows if row["status"] == build.MATCHING or (
        row["status"] in (build.DUAL, build.EQUIVALENT) and int(row["address"], 16) in rewritten)]
    scores = {}
    if fuzzy:
        with open(FUNCTIONS) as f:
            sizes = {int(row["address"], 16): int(row["size"]) for row in csv.DictReader(f)}
        scores = draft_scores(rows, sizes)
    # what's still assembled from asm/, by the address its file starts at (HASP4's code and data)
    remaining = {int(os.path.basename(path)[:8], 16) for path in build.asm_files()}
    remaining -= {int(row["address"], 16) for row in finished}
    remaining -= {int(a, 16) for row in finished for a in row["funclet_files"].split()}
    with open(FUNCTIONS) as f:
        imported = {int(row["address"], 16) for row in csv.DictReader(f)
                    if row["unit"].startswith(LIBRARIES + "/") and row["unit"] != HASP}
    imported -= {int(row["address"], 16) for row in finished}
    remaining -= imported
    units = collections.defaultdict(collections.Counter)
    with open(FUNCTIONS) as f:
        for row in csv.DictReader(f):
            unit = units[row["unit"]]
            size = int(row["size"])
            address = int(row["address"], 16)
            complete = address not in remaining
            done = complete or address in equivalent or address in dual
            unit["total"] += size
            unit["matching"] += size * done
            unit["complete"] += size * complete
            unit["non_matching"] += size * (address in drafts)
            unit["fuzzy"] += round(size * scores.get(address, 0.0)) if not done else 0
            if not row["name"].startswith(FUNCLET):
                unit["functions"] += 1
                unit["functions_matching"] += done
                unit["functions_complete"] += complete
                unit["functions_equivalent"] += address in equivalent
                unit["functions_dual"] += address in dual
                unit["functions_imported"] += address in imported
                unit["functions_sequences"] += address in sequenced
    return units


def measures(c):
    total = c["total"]
    return {
        "fuzzy_match_percent": 100.0 * (c["matching"] + c["fuzzy"]) / total if total else 0.0,
        "total_code": total,
        "matched_code": c["matching"],
        "complete_code": c["complete"],
        "total_functions": c["functions"],
        "matched_functions": c["functions_matching"],
    }


def summed(counters):
    total = collections.Counter()
    for c in counters:
        total.update(c)
    return total


def objdiff_report(units):
    areas = collections.defaultdict(dict)
    for path in sorted(units):
        area, _, unit = path.partition("/")
        areas[area][unit or area] = units[path]
    return {
        "measures": measures(summed(units.values())),
        "units": [
            {"name": name, "measures": measures(c), "metadata": {"progress_categories": [area.lower()]}}
            for area, members in areas.items() for name, c in members.items()
        ],
        "categories": [
            {"id": area.lower(), "name": area, "measures": measures(summed(members.values()))}
            for area, members in areas.items()
        ],
    }


def native_area(name, tree):
    """An area of the site's own format. Its totals are left for the site to add up from the children."""
    if isinstance(tree, collections.Counter):
        return {"name": name, "code": {"total": tree["total"], "matching": tree["matching"], "non_matching": tree["non_matching"]}}
    return {"name": name, "children": [native_area(child, tree[child]) for child in sorted(tree)]}


def native_report(units):
    tree = {}
    for path, counts in units.items():
        parts = path.split("/")
        # a directory can also hold files of its own, and the site goes four levels deep
        parts = parts[:3] + ["/".join(parts[3:])] if len(parts) > 4 else parts
        node = tree
        for part in parts[:-1]:
            node = node.setdefault(part, {})
        node[parts[-1]] = counts
    total = summed(units.values())
    return {
        "unit": "bytes",
        "code": {"total": total["total"], "matching": total["matching"], "non_matching": total["non_matching"]},
        "functions": {"total": total["functions"], "matching": total["functions_matching"]},
        "areas": [native_area(area, tree[area]) for area in sorted(tree)],
    }


def summary(units):
    groups = collections.defaultdict(list)
    for path, c in units.items():
        parts = path.split("/")
        groups[parts[0] if parts[0] != LIBRARIES else "/".join(parts[:2])].append(c)
    for name in sorted(groups):
        c = summed(groups[name])
        kinds = [f"{c['functions_' + kind]} {kind}" for kind in ("equivalent", "dual", "imported") if c["functions_" + kind]]
        if c["functions_sequences"]:
            kinds.append(f"{c['functions_sequences']} complete with SecuROM sequences from asm/securom/")
        equivalent = f" ({', '.join(kinds)})" if kinds else ""
        print(
            f"{name:28} {c['matching']:>8} of {c['total']:>8} bytes, {c['functions_matching']:>5} of "
            f"{c['functions']:>5} functions{equivalent}, complete {c['complete']:>8} bytes and "
            f"{c['functions_complete']:>5} functions, {len(groups[name])} files"
            + (f", {100.0 * (c['matching'] + c['fuzzy']) / c['total']:.2f}% fuzzy" if c["fuzzy"] else "")
        )


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("-o", "--output", default=REPORT)
    parser.add_argument("--format", choices=("objdiff", "native"), default="objdiff")
    parser.add_argument("--summary", action="store_true")
    parser.add_argument("--no-fuzzy", action="store_true")
    options = parser.parse_args()
    units = read_units(not options.no_fuzzy)
    if options.summary:
        summary(units)
    counted = {path: c for path, c in units.items() if path.split("/")[0] != LIBRARIES}
    report = objdiff_report(counted) if options.format == "objdiff" else native_report(counted)
    os.makedirs(os.path.dirname(options.output), exist_ok=True)
    with open(options.output, "w") as f:
        json.dump(report, f, indent=1)
    print(f"wrote {options.output}")


if __name__ == "__main__":
    main()
