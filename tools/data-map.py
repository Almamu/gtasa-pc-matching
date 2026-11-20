#!/usr/bin/env python3
"""Maps every byte still in asm/data, asm/rdata and asm/bss to the unit that owns it, its name and what keeps it in
asm (#2746).

usage: data-map.py [--section data|rdata|bss] [--unit TEXT] [--items | --all-items | --leads] [--bss-order]
                   [--markdown FILE]

Run build.py first: it has to end in matches, as this reads its map through data-coverage.py. The asm's data is cut
into items at its labels (the map's names inside asm/'s objects), and each item gets:

- **owner**, the first of these that says something:
  - `section`: a compiled data section data-coverage.py finds on the item's bytes (its unit is the owner);
  - `dwarf`: libGTASA's DWARF defines the label's name (a variable with a location) in one compile unit, matched
    to our source by its file name;
  - `readers`: the placed code (and placed data) whose relocations point into the item, all of one unit;
  - `position`: the placed input sections either side of the asm run in the output section are the same unit's;
  - `cu order`: they're two units', and libGTASA's compile-unit order has exactly one unit between them (fm9's
    lever: a mobile unit with no code sits where PC has PC-only code and data), or none, when the readers say which
    of the two;
  - else none;
- **name**: the label if it's a real one (not IDA's `unk_`/`byte_`/`dword_`... or a bare address), demangled;
- **status**, one of:
  - `placeable`: a compiled section has the original's bytes there (data-coverage.py's match; what still stops
    data-rows.py is in the detail: a draft in the file, a relocation into what isn't placed), or the name is
    declared in our headers and only lacks a definition, or it isn't declared and no count-fragile unit reads the
    header its class is declared in;
  - `order`: the owner's own section is found but its symbols aren't where the original has them, or its bytes
    differ (.data/.rdata); with --bss-order, bss-order.py's verdict on the owner (how many of its .bss symbols land
    in the original's order);
  - `count`: the name isn't declared in our headers, and its class's header is read by a count-fragile unit
    (count-windows.py's list): declaring it moves those functions' symbol numbers;
  - `inlines`: a .bss name a header's code reads, which under the precompiled header comes first in the owner's
    section whatever the definitions' order (#3382; the maintainer's rule keeps those bodies in their class's files);
  - `unknown`: no owner, or an owner and no name.

The tables are per owner, sorted by bytes, each item with its range, size, output section, name, status and the
evidence. --items prints the items that aren't blocked by order (--all-items every item, as --unit does; --leads only the placeable, count and inlines ones), --markdown writes the summary (and the per-unit tables) to a file, as
docs/data-map.md is.
"""
import argparse
import bisect
import collections
import concurrent.futures
import csv
import functools
import glob
import hashlib
import importlib
import json
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import coff

coverage = importlib.import_module("data-coverage")
windows = importlib.import_module("count-windows")

ROOT = build.ROOT
FOLDERS = {".data": "data", ".rdata": "rdata", ".bss": "bss"}
# what stays asm by the maintainer's ruling, and isn't counted: Stats.cpp's lists
KEPT = {"asm/data/008cd8a0_StatsPlayerList.asm"}
PLACEHOLDER = re.compile(r"^(unk|byte|word|dword|qword|xmmword|stru|flt|dbl|off|asc|L)_[0-9A-Fa-f]+$|^[0-9a-f]{8}$")
DWARF_CACHE = os.path.join(build.BUILD, "data-map-dwarf.json")
VERDICT_CACHE = os.path.join(build.BUILD, "data-map-bss-order.json")
# from here to the end of .bss the linker put the commons, which belong to no file's section (dat5, 2026-11-20)
COMMONS = 0xc9b0a8
STATUSES = ["placeable", "order", "count", "inlines", "unknown"]
DIR32 = 6
DRAFT = re.compile(r"^[ \t]*#[ \t]*(?:if|ifdef|ifndef|elif)\b.*\bNONMATCHING\b", re.M)
IDENT = re.compile(r"[A-Za-z_]\w*")


def android_root():
    if os.environ.get("GTASA_ANDROID"):
        return os.environ["GTASA_ANDROID"]
    folder = ROOT
    while os.path.dirname(folder) != folder:
        candidate = os.path.join(os.path.dirname(folder), "gtasa-android")
        if os.path.isdir(candidate):
            return candidate
        folder = os.path.dirname(folder)
    return None


def dwarf_variables(android):
    """libGTASA's variables with a location: [{cu, name, linkage, addr}], cached in build/."""
    library = os.path.join(android, "lib", "armeabi-v7a", "libGTASA.so")
    if os.path.exists(DWARF_CACHE) and os.path.getmtime(DWARF_CACHE) > os.path.getmtime(library):
        with open(DWARF_CACHE) as f:
            return json.load(f)
    dump = subprocess.Popen(["llvm-dwarfdump", "--debug-info", library], stdout=subprocess.PIPE, text=True,
                            errors="replace")
    out, cu, cur, tag = [], None, None, None
    for line in dump.stdout:
        m = re.match(r"^0x[0-9a-f]+:\s+(DW_TAG_\w+|NULL)", line)
        if m:
            if cur and cur.get("addr") is not None:
                out.append(cur)
            tag = m.group(1)
            cur = {"cu": cu} if tag == "DW_TAG_variable" else None
            if tag == "DW_TAG_compile_unit":
                cu = "?"
            continue
        if tag == "DW_TAG_compile_unit" and cu == "?" and "DW_AT_name" in line:
            cu = re.search(r'\("(.*)"\)', line).group(1).replace("\\\\", "/").replace("\\", "/")
            continue
        if cur is None:
            continue
        m = re.search(r"(DW_AT_\w+)\s+\((.*)\)\s*$", line)
        if not m:
            continue
        key, value = m.groups()
        if key == "DW_AT_name":
            cur["name"] = value.strip('"')
        elif key == "DW_AT_linkage_name":
            cur["linkage"] = value.strip('"')
        elif key == "DW_AT_specification" and '"' in value:
            cur["spec"] = re.search(r'"(.*)"', value).group(1)
        elif key == "DW_AT_location":
            a = re.search(r"DW_OP_addr 0x([0-9a-f]+)", value)
            if a:
                cur["addr"] = int(a.group(1), 16)
    dump.wait()
    if cur and cur.get("addr") is not None:
        out.append(cur)
    with open(DWARF_CACHE, "w") as f:
        json.dump(out, f)
    return out


def demangle(names):
    """Itanium names to C++, through llvm-cxxfilt; others as they are."""
    mangled = [n for n in names if n.startswith("_Z")]
    if not mangled:
        return {}
    result = subprocess.run(["llvm-cxxfilt"], input="\n".join(mangled), capture_output=True, text=True)
    return dict(zip(mangled, result.stdout.splitlines()))


def source_index():
    """Our sources by lowercased base name, and every header's text."""
    by_name = collections.defaultdict(list)
    headers = {}
    for path in glob.glob(os.path.join(ROOT, "src", "**", "*"), recursive=True):
        rel = os.path.relpath(path, ROOT).replace(os.sep, "/")
        if rel.endswith((".cpp", ".c")):
            by_name[os.path.basename(rel).lower()].append(rel)
        elif rel.endswith((".h", ".hpp", ".inl")):
            with open(path, errors="replace") as f:
                headers[rel] = f.read()
    return by_name, headers


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


class Headers:
    """What our headers declare and what their code reads, by identifier."""

    def __init__(self, headers):
        self.declared = collections.defaultdict(set)   # identifier -> headers that have it
        self.inline_reads = collections.defaultdict(set)  # identifier -> headers whose code (in braces of a body) has it
        self.classes = {}                              # class name -> header with its body
        self.externs = collections.defaultdict(set)    # identifier -> headers with an extern declaration of it
        for path, text in headers.items():
            clean = strip_comments(text)
            for m in re.finditer(r"\b(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?(\w+)\s*(?::[^;{]*)?\{", clean):
                self.classes.setdefault(m.group(1), path)
            for name in set(IDENT.findall(clean)):
                self.declared[name].add(path)
            for m in re.finditer(r"\bextern\b[^;{}]*?\b(\w+)\s*(?:\[[^\]]*\]\s*)*;", clean):
                self.externs[m.group(1)].add(path)
            # code: what's between the braces of a function body (a ')' then optional const, then '{')
            for m in re.finditer(r"\)\s*(?:const\s*)?\{", clean):
                depth, i = 1, m.end()
                while i < len(clean) and depth:
                    depth += {"{": 1, "}": -1}.get(clean[i], 0)
                    i += 1
                for name in set(IDENT.findall(clean[m.end():i])):
                    self.inline_reads[name].add(path)


def precompiled_headers(header_texts):
    """The headers src/Game/precompiled.h reaches (its own lines are found from src/, the others' from their folder):
    their inlines' reads don't touch a unit's statics (docs/decompiling.md#a-real-precompiled-header)."""
    reached = set()

    def walk(rel, base):
        path = os.path.normpath(os.path.join(base, rel)).replace(os.sep, "/")
        if path in reached or path not in header_texts:
            return
        reached.add(path)
        for m in re.finditer(r'^\s*#\s*include\s+"([^"]+)"', header_texts[path], re.M):
            walk(m.group(1), os.path.dirname(path))

    pch = "src/Game/precompiled.h"
    for m in re.finditer(r'^\s*#\s*include\s+"([^"]+)"', header_texts.get(pch, ""), re.M):
        walk(m.group(1), "src")
    return reached


def unit_of_object(obj, stems):
    base = os.path.basename(obj).split(".")[0]
    return stems.get(base)


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--section", choices=list(FOLDERS.values()))
    parser.add_argument("--unit")
    parser.add_argument("--items", action="store_true")
    parser.add_argument("--all-items", action="store_true")
    parser.add_argument("--leads", action="store_true")
    parser.add_argument("--bss-order", action="store_true")
    parser.add_argument("--markdown")
    options = parser.parse_args()

    found = coverage.measure()
    results, sections, names = found["results"], found["sections"], found["names"]
    asm_ranges, labels, inputs = found["asm_ranges"], found["labels"], found["inputs"]
    read, initialised = found["read"], found["initialised"]

    # what's asm: data, rdata, bss; the IAT (asm/imports) and Stats.cpp's lists stay, and aren't counted
    asm_files = {}
    for folder in FOLDERS.values():
        for path in glob.glob(os.path.join(ROOT, "asm", folder, "*.asm")):
            asm_files[os.path.basename(path)[:-4]] = f"asm/{folder}/{os.path.basename(path)}"
    ranges = []
    for address, size, obj, out in asm_ranges:
        stem = os.path.basename(obj).split(".")[0]
        if stem in asm_files and out in FOLDERS and asm_files[stem] not in KEPT:
            ranges.append((address, size, asm_files[stem], out))
    ranges.sort()

    # sources by object stem
    stems = {}
    for row in build.read_rows(build.MATCHED):
        stems[row["source"].replace("/", "_").rsplit(".", 1)[0]] = row["source"]
    for source in build.data_sources():
        stems.setdefault(source.replace("/", "_").rsplit(".", 1)[0], source)

    def owner_of_input(obj):
        unit = unit_of_object(obj, stems)
        if unit:
            return unit
        if obj.startswith("build/obj/") and re.match(r"build/obj/[0-9a-f]{8}", obj):
            return None
        return os.path.basename(obj)

    # items: each asm range cut at its labels
    label_starts = [a for a, _ in labels]
    items = []
    for address, size, path, out in ranges:
        end = address + size
        i = bisect.bisect_left(label_starts, address)
        cuts = []
        while i < len(labels) and labels[i][0] < end:
            if not cuts or cuts[-1][0] != labels[i][0]:
                cuts.append(labels[i])
            i += 1
        if not cuts or cuts[0][0] != address:
            cuts.insert(0, (address, None))
        for n, (start, label) in enumerate(cuts):
            stop = cuts[n + 1][0] if n + 1 < len(cuts) else end
            items.append({"start": start, "end": stop, "label": label, "file": path, "out": out, "readers": set()})
    item_starts = [it["start"] for it in items]

    def item_at(address):
        i = bisect.bisect_right(item_starts, address) - 1
        if i >= 0 and address < items[i]["end"]:
            return items[i]
        return None

    # readers: placed sections of the build's objects with a relocation into an item
    with open(coverage.MAP) as f:
        readies = [line.split()[1] for line in f if line.startswith("LOAD ") and line.strip().endswith(".ready.obj")]
    for ready_path in readies:
        unit = owner_of_input(ready_path)
        if not unit:
            continue
        ready = coff.Object(os.path.join(ROOT, ready_path))
        for section in ready.sections:
            if (ready_path, section["name"]) not in inputs or not section["data"]:
                continue
            for offset, index, kind in section["relocations"]:
                if kind != DIR32 or offset + 4 > len(section["data"]):
                    continue
                address = names.get(ready.symbols[index]["name"])
                if address is None:
                    continue
                item = item_at(address + struct.unpack_from("<I", section["data"], offset)[0])
                if item is not None:
                    item["readers"].add(unit)
    # and the asm text still linked (drafts' functions), by config/functions.csv's unit
    function_units = {}
    with open(os.path.join(ROOT, "config", "functions.csv"), newline="") as f:
        for row in csv.DictReader(f):
            function_units[int(row["address"], 16)] = row["unit"]
    by_label = {it["label"]: it for it in items if it["label"]}
    by_label.update({"_" + it["label"]: it for it in items if it["label"]})
    for path in glob.glob(os.path.join(ROOT, "asm", "text", "*.asm")):
        address = int(os.path.basename(path)[:8], 16)
        unit = function_units.get(address)
        if not unit:
            continue
        with open(path, errors="replace") as f:
            for name in set(IDENT.findall(f.read())):
                if name in by_label:
                    by_label[name]["readers"].add("asm:" + unit)

    # compiled sections found on the items
    for key, result in results.items():
        entry = sections[key][0]
        base, size = result[1], entry["size"]
        unit = stems.get(entry["stem"])
        # every item the section covers
        address = base
        while address < base + size:
            item = item_at(address)
            if item is None:
                address += 1
                continue
            if item.get("section") is None or (item["section"][0] != "match" and result[0] == "match"):
                item["section"] = (result[0], unit, entry["kind"], key, base, size, result[3:])
            address = item["end"]

    # neighbours: the input sections around each asm run in the output section, by address
    inputs_sorted = sorted((address, obj) for (obj, _), address in inputs.items()
                           if not re.match(r"build/obj/[0-9a-f]{8}", obj))
    input_starts = [a for a, _ in inputs_sorted]
    outputs = coverage.read_map(coverage.MAP)[0]

    def output_of(address):
        for name, (start, size) in outputs.items():
            if name in FOLDERS and start <= address < start + size:
                return name
        return None

    run_neighbours = {}
    for address, size, path, out in ranges:
        i = bisect.bisect_left(input_starts, address) - 1
        before = owner_of_input(inputs_sorted[i][1]) if i >= 0 and output_of(inputs_sorted[i][0]) == out else None
        j = bisect.bisect_left(input_starts, address + size)
        after = owner_of_input(inputs_sorted[j][1]) if j < len(inputs_sorted) and output_of(inputs_sorted[j][0]) == out \
            else None
        run_neighbours[address] = (before, after)
    run_starts = [a for a, *_ in ranges]

    # libGTASA: its variables by name and its unit order
    android = android_root()
    dwarf = dwarf_variables(android) if android else []
    by_dwarf_name = collections.defaultdict(set)
    for var in dwarf:
        for name in (var.get("linkage"), var.get("name"), var.get("spec")):
            if name:
                by_dwarf_name[name].add(var["cu"])
    cu_order = []
    if android:
        with open(os.path.join(android, "config", "units.csv"), newline="") as f:
            for row in csv.DictReader(f):
                if row["source"]:
                    cu_order.append(os.path.basename(row["source"]).lower())
    cu_position = {name: i for i, name in enumerate(cu_order)}
    by_name, header_texts = source_index()
    headers = Headers(header_texts)
    precompiled = precompiled_headers(header_texts)

    def ours(cu_path):
        base = os.path.basename(cu_path).lower()
        found_sources = by_name.get(base, [])
        return found_sources[0] if len(found_sources) == 1 else (found_sources[0] if found_sources else None)

    # count-fragile units and the headers they read
    fragile = windows.fragile_rows()
    fragile_reads = {unit: windows.includes(unit) for unit in fragile}

    def fragile_readers(header):
        path = os.path.join(ROOT, header).lower()
        return sorted(os.path.basename(u) for u, seen in fragile_reads.items() if path in seen)

    # the map leaves out a name's first underscore: an Itanium name's is put back
    for it in items:
        if it["label"] and re.match(r"^Z[NL]?\d|^ZN", it["label"]):
            it["label"] = "_" + it["label"]
    demangled = demangle([it["label"] for it in items if it["label"]])

    @functools.lru_cache(None)
    def inline_touched(key):
        """The names of a compiled .bss section that a header's inline code reads: under the precompiled header
        they come last of the plain globals whatever the definitions' order (#3382). A header the precompiled header
        reaches touches nothing in the unit, so its reads don't count."""
        entry = sections[key][0]
        obj = entry["obj"]
        found_names = []
        for symbol in obj.symbols.values():
            if symbol["section"] != entry["index"] + 1:
                continue
            m = re.match(r"^\?(\w+)@(\w+)@@[012]", symbol["name"])
            cls, ident = (m.group(2), m.group(1)) if m else (None, symbol["name"].lstrip("_"))
            if cls:
                home = headers.classes.get(cls)
                if home and home not in precompiled and home in headers.inline_reads.get(ident, ()):
                    found_names.append(f"{cls}::{ident} ({os.path.basename(home)})")
            elif ident in headers.externs:
                hit = sorted(h for h in headers.inline_reads.get(ident, ())
                             if h in headers.externs[ident] and h not in precompiled)
                if hit:
                    found_names.append(f"{ident} ({os.path.basename(hit[0])})")
        return found_names

    @functools.lru_cache(None)
    def android_missing(unit):
        """(class, name) of the variables libGTASA's compile unit of the same file name defines and the unit's
        source doesn't mention, data a name could come from."""
        base = os.path.basename(unit).lower()
        path = os.path.join(ROOT, unit)
        if not os.path.exists(path):
            return []
        with open(path, errors="replace") as f:
            ours_text = set(IDENT.findall(strip_comments(f.read())))
        found_names = []
        for var in dwarf:
            if os.path.basename(var["cu"]).lower() != base:
                continue
            linkage = var.get("linkage") or ""
            name = var.get("spec") or var.get("name")
            cls = None
            m = re.match(r"^_ZN(\d+)(\w+?)(\d+)(\w+)E$", linkage)
            if m and len(m.group(2)) == int(m.group(1)):
                cls = m.group(2)
            if name and name not in ours_text and not name.startswith("$") and (cls, name) not in found_names:
                found_names.append((cls, name))
        return found_names

    # bss-order's verdict, per unit, on demand
    verdict_cache = {}
    if os.path.exists(VERDICT_CACHE):
        with open(VERDICT_CACHE) as f:
            verdict_cache = json.load(f)
    @functools.lru_cache(None)
    def bss_verdict(unit):
        """How many of the file's own .bss symbols bss-order.py puts in the original's order (the longest rising run
        of their original addresses), and how many it has no original address for. Cached by the source's text."""
        with open(os.path.join(ROOT, unit), "rb") as f:
            key = unit + ":" + hashlib.sha1(f.read()).hexdigest()
        if key in verdict_cache:
            return verdict_cache[key]
        result = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "bss-order.py"), unit], cwd=ROOT,
                                capture_output=True, text=True, errors="replace")
        groups, last = [], None
        for line in result.stdout.splitlines():
            parts = line.split()
            if not parts or not re.fullmatch(r"[0-9a-f]+", parts[0]):
                continue
            offset = int(parts[0], 16)
            if last is None or offset <= last:
                groups.append([])  # each section's offsets start again: a function's static has one of its own
            last = offset
            groups[-1].append(int(parts[-2], 16) if len(parts) >= 3 and re.fullmatch(r"[0-9a-f]{6,8}", parts[-2])
                              else None)
        # the file's own section is the one with the most symbols
        own = max(groups, key=len) if groups else []
        rows = [a for a in own if a is not None]
        unknown = len(own) - len(rows)
        if not rows:
            verdict = "bss-order.py gave nothing"
        else:
            verdict = f"bss-order: {coverage.longest_in_order(rows)} of {len(rows)} in order" + (
                f", {unknown} not the original's" if unknown else "")
        verdict_cache[key] = verdict
        return verdict

    if options.bss_order:
        # two compiles at a time, as try-func's limit
        wanted = sorted({it["section"][1] for it in items if it["out"] == ".bss" and it.get("section")
                         and it["section"][0] != "match" and it["section"][1]})
        with concurrent.futures.ThreadPoolExecutor(2) as pool:
            list(pool.map(bss_verdict, wanted))
        with open(VERDICT_CACHE, "w") as f:
            json.dump(verdict_cache, f)

    for item in items:
        label = item["label"]
        real = bool(label) and not PLACEHOLDER.match(label)
        item["name"] = demangled.get(label, label) if real else None
        evidence = []
        owner, how = None, None
        section = item.get("section")
        if section and section[1]:
            owner, how = section[1], "section"
        if owner is None and real:
            cus = {ours(cu) for cu in by_dwarf_name.get(label, set()) | by_dwarf_name.get(item["name"] or "", set())}
            cus.discard(None)
            if len(cus) == 1:
                owner, how = cus.pop(), "dwarf"
        readers = {r[4:] if r.startswith("asm:") else r for r in item["readers"]}
        game_readers = {r for r in readers if r.startswith("src/") or "/" in r}
        if owner is None and len(readers) == 1:
            reader = next(iter(readers))
            owner, how = (reader if reader.startswith("src/") else reader), "readers"
        i = bisect.bisect_right(run_starts, item["start"]) - 1
        before, after = run_neighbours[run_starts[i]]
        if owner is None and before and before == after:
            owner, how = before, "position"
        if owner is None and before and after and before != after:
            a, b = cu_position.get(os.path.basename(before).lower()), cu_position.get(os.path.basename(after).lower())
            if a is not None and b is not None and a < b:
                between = cu_order[a + 1:b]
                if len(between) == 1:
                    found_source = by_name.get(between[0])
                    owner, how = (found_source[0] if found_source else between[0] + " (libGTASA, not in src/)"), \
                        "cu order"
                elif not between and readers & {before, after}:
                    owner, how = next(iter(readers & {before, after})), "cu order"
                elif between:
                    evidence.append(f"libGTASA has {len(between)} units between {os.path.basename(before)} and "
                                    f"{os.path.basename(after)}")
        item["owner"], item["how"] = owner, how
        if before or after:
            evidence.append(f"between {before and os.path.basename(before)} and {after and os.path.basename(after)}")
        if readers:
            evidence.append("read by " + ", ".join(sorted(os.path.basename(r) for r in readers)))

        # status
        status, detail = "unknown", ""
        if section and section[0] == "match" and section[2] == "common":
            # C's uninitialised global: no section in its object, the linker gives it room where it likes
            detail = "a C common found there: it has no section to place, the linker's commons area lays it out"
        elif section and section[0] == "match":
            status = "placeable"
            source = section[1]
            why = []
            if source and source.endswith((".cpp", ".c")) and os.path.exists(os.path.join(ROOT, source)):
                with open(os.path.join(ROOT, source), errors="replace") as f:
                    if DRAFT.search(f.read()) and section[2] in ("global", "bss"):
                        why.append("its file has a draft (data-rows.py takes a file's own section only without one)")
            if section[6] and len(section[6]) > 1:
                why.append(f"{section[6][1]} relocations not worked out")
            detail = f"{section[2]} section found with the original's bytes" + (": " + "; ".join(why) if why else "")
        elif section and section[0] in ("differ", "overlaps", "straddles"):
            status = "order"
            extra = section[6][1] if len(section[6]) > 1 else f"{section[6][0]} bytes differ" if section[6] else ""
            detail = f"{section[2]} section found, {section[0]}" + (f" ({extra})" if extra else "")
            if item["out"] == ".bss" and options.bss_order and section[1]:
                detail += "; " + bss_verdict(section[1])
            if item["out"] == ".bss":
                touched = inline_touched(section[3])
                if touched:
                    detail += "; header inlines touch " + ", ".join(touched) + " first (#3382)"
        elif real and owner:
            short = item["name"].split("::")[-1].split("(")[0].split("[")[0]
            cls = item["name"].split("::")[-2] if "::" in item["name"] else None
            home = headers.classes.get(cls) if cls else None
            if cls:
                declared = [home] if home and home in headers.declared.get(short, ()) else []
                inline_headers = sorted(h for h in headers.inline_reads.get(short, ())
                                        if h == home or h in headers.declared.get(cls, ()))
            else:
                declared = sorted(headers.externs.get(short, ()))
                inline_headers = sorted(h for h in headers.inline_reads.get(short, ()) if h in declared)
            if item["out"] == ".bss" and inline_headers:
                status, detail = "inlines", "read by inline code in " + ", ".join(inline_headers)
            elif declared:
                status, detail = "placeable", "declared in " + ", ".join(declared[:3]) + ", needs its definition"
            else:
                readers_of_home = fragile_readers(home) if home else []
                if readers_of_home:
                    status, detail = "count", f"not declared; {home} is read by fragile " + ", ".join(readers_of_home)
                else:
                    status = "placeable"
                    detail = "not declared" + (f"; {home} isn't read by a fragile unit" if home else
                                               f"; {cls} has no class in src/" if cls else "; a file-scope name")
        elif owner:
            missing = android_missing(owner)
            undeclared = [(cls, name) for cls, name in missing if cls and headers.classes.get(cls)
                          and headers.classes[cls] not in headers.declared.get(name, ())]
            fragile_homes = sorted({headers.classes[cls] for cls, _ in undeclared if fragile_readers(headers.classes[cls])})
            if missing:
                names_text = ", ".join(f"{c}::{n}" if c else n for c, n in missing[:6]) + (
                    f" and {len(missing) - 6} more" if len(missing) > 6 else "")
                detail = f"no name; libGTASA's unit defines {len(missing)} that src/ doesn't: {names_text}"
                if fragile_homes:
                    status = "count"
                    detail += "; declaring them moves fragile units through " + ", ".join(fragile_homes)
            else:
                detail = "no name: needs one under the naming rule (#3299), and the owner's section around it"
        elif item["out"] == ".bss" and item["start"] >= COMMONS:
            detail = "the linker's commons area (C's uninitialised globals of RenderWare and the CRT), in no file's section"
        else:
            detail = "no owner found"
        item["status"], item["detail"], item["evidence"] = status, detail, evidence

    report(items, options)


def report(items, options):
    chosen = [it for it in items
              if (not options.section or FOLDERS[it["out"]] == options.section)
              and (not options.unit or options.unit in (it["owner"] or ""))]
    lines = []
    out = lines.append
    totals = collections.defaultdict(collections.Counter)
    files = collections.defaultdict(set)
    for it in chosen:
        totals[it["out"]][it["status"]] += it["end"] - it["start"]
        files[it["out"]].add(it["file"])
    out("## Totals\n")
    out("Bytes still in asm/, by output section and status (asm/imports and Stats.cpp's lists aren't counted).\n")
    out("| section | files | " + " | ".join(STATUSES) + " | all |")
    out("|-|-|" + "-|" * len(STATUSES) + "-|")
    grand = collections.Counter()
    for section in FOLDERS:
        if section not in totals:
            continue
        t = totals[section]
        grand.update(t)
        out(f"| `{section}` | {len(files[section])} | " + " | ".join(f"{t[s]:#x}" for s in STATUSES)
            + f" | {sum(t.values()):#x} |")
    out("| all | " + str(sum(len(v) for v in files.values())) + " | "
        + " | ".join(f"{grand[s]:#x}" for s in STATUSES) + f" | {sum(grand.values()):#x} |")
    out("")
    owners = collections.defaultdict(list)
    for it in chosen:
        owners[it["owner"] or "(unknown)"].append(it)
    out("## By owner\n")
    out("| owner | bytes | " + " | ".join(STATUSES) + " | how | order |")
    out("|-|-|" + "-|" * len(STATUSES) + "-|-|")
    order = sorted(owners, key=lambda o: -sum(it["end"] - it["start"] for it in owners[o]))
    for owner in order:
        group = owners[owner]
        c = collections.Counter()
        for it in group:
            c[it["status"]] += it["end"] - it["start"]
        hows = collections.Counter(it["how"] for it in group if it["how"])
        verdicts = sorted({re.sub(r" \(\d+ of its symbols go elsewhere\)| \(\d+ bytes differ\)", "",
                                  it["detail"].split(", ", 1)[1])
                           for it in group if it["status"] == "order"})
        out(f"| {owner} | {sum(c.values()):#x} | " + " | ".join(f"{c[s]:#x}" if c[s] else "" for s in STATUSES)
            + " | " + ", ".join(h for h, _ in hows.most_common()) + " | " + "<br>".join(verdicts) + " |")
    out("")
    if options.items or options.all_items or options.unit or options.leads:
        out("## Items\n")
        out("Each item is a label's bytes. Those blocked by their owner's section order are left out unless "
            "--all-items: the order column above has their verdict.\n")
        for owner in order:
            group = sorted((it for it in owners[owner] if options.all_items or options.unit
                            or (it["status"] in ("placeable", "count", "inlines") if options.leads
                                else it["status"] != "order")), key=lambda it: -(it["end"] - it["start"]))
            if not group:
                continue
            out(f"### {owner}\n")
            out("| range | bytes | section | name | status | detail | evidence |")
            out("|-|-|-|-|-|-|-|")
            for it in group:
                name = it["name"] or (it["label"] or "")
                out(f"| {it['start']:x}-{it['end']:x} | {it['end'] - it['start']:#x} | `{it['out']}` | "
                    f"{('`' + name + '`') if name else ''} | {it['status']} | {it['detail']} | "
                    f"{'; '.join(it['evidence'])} ({it['how'] or 'no owner'}) |")
            out("")
    text = "\n".join(lines)
    if options.markdown:
        # the main commit it was made on, as a branch's own commits would name a hash main never has
        base = subprocess.run(["git", "merge-base", "HEAD", "origin/main"], cwd=ROOT, capture_output=True,
                              text=True).stdout.strip() or "HEAD"
        head = subprocess.run(["git", "rev-parse", "--short", base], cwd=ROOT, capture_output=True,
                              text=True).stdout.strip()
        command = " ".join(["data-map.py"] + sys.argv[1:])
        with open(options.markdown, "w") as f:
            f.write("# The data left in asm/\n\n"
                    f"Generated by `tools/{command}` on {head} (#2746); run it again after a matching build.py "
                    "rather than editing this file. What each status means is in the tool's docstring. Owners are "
                    "found from what the build already places (a compiled section on the bytes), libGTASA's DWARF, "
                    "the placed code that reads the bytes, and the units placed on either side (with libGTASA's "
                    "compile-unit order between two of them); `order`'s verdict is bss-order.py's, the longest run "
                    "of the file's own .bss symbols in the original's order.\n\n" + text + "\n")
    print(text)


if __name__ == "__main__":
    main()
