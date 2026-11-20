#!/usr/bin/env python3
"""Places the data sections data-coverage.py finds with the original's bytes, by address, as try-func.py --accept places
functions (#2746): writes their rows in config/data/, the labels the asm had inside them in config/labels/, and takes
them out of asm/.

usage: data-rows.py [<folder>] [--check] [--aliases]
       data-rows.py --grow <source>... [--check]

The folder is one of asm/'s data folders (rdata, the default). Run build.py first: it has to end in matches, as
data-coverage.py reads its map. A section is placed if:
- it's found with the original's bytes, every relocation worked out (data-coverage.py's "match");
- its object is a source with a function placed from it as matching (or a unit with only data, which has a file in
  config/data/ from the start: build.data_sources), and a name finds it in that object every time the
  source is compiled: a COMDAT's (a string, a __real@, a vtable, throw info, a function's static) by its symbol, a
  function's EH table by the function's, which then has to be placed as matching, and a file's own section by its
  first named symbol, in a source with a draft only if compiling it with its drafts gives the same section (#ifdef
  NONMATCHING can change what that section has);
- what it refers to of its own object, statics of another data section, is placed too.

Sections then make runs: from one to the next there may only be zeros, less than 16 bytes (or the section's
alignment) and with no label of the asm's. Each run is cut out of the asm files it's in (cut at those bytes, not at the
asm's labels, as library-data.py does), its rows each run to the next one and the last to the run's end, which takes
the zeros after it up to the next label if there are fewer than 16, and every label of the asm inside it gets a row of
config/labels/ for what's still asm. --check only says what it would do. --aliases instead adds rows to
config/aliases/ for what found sections refer to and the build has no name for, from the original's pointers; run
build.py after it, then this again.

--grow is for a file's own section placed already that has grown at its front (a global defined ahead of the row's
symbol, as hd68's TKLists were): build.py then stops with "<symbol>'s section ... is n bytes, and config/data/ has m".
It needs no matching build. For each row of the sources' config/data/ whose symbol isn't at the start of its section in
the compiled object, it checks that the bytes in front of it are in asm/ (in the row's folder) with the original's
values (relocations aside), then moves the row there under the section's first named symbol, moves the labels on its
base, gives the asm's labels in front rows of config/labels/, cuts those bytes out of asm/ and drops config/link.txt's
entry for the old start. build.py next.
"""
import bisect
import collections
import csv
import importlib
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import coff

coverage = importlib.import_module("data-coverage")
library_data = importlib.import_module("library-data")

ROOT = build.ROOT
OUTPUT = {"rdata": ".rdata", "data": ".data", "bss": ".bss"}
PADDING = 16
COMDAT_KINDS = ("string", "constant", "vtable", "rtti", "comdat")
DATA_FIELDS = ["address", "source", "symbol", "size", "fill"]
LABEL_FIELDS = ["label", "base", "offset"]
# a draft's conditional, which can change what a file's own section has (not the word in a comment)
DRAFT = re.compile(r"^[ \t]*#[ \t]*(?:if|ifdef|ifndef|elif)\b.*\bNONMATCHING\b", re.M)


def alignment(section):
    n = section["flags"] >> 20 & 0xf
    return 1 << (n - 1) if n else PADDING


def section_of(obj, name):
    """The section a symbol is defined in: its name, flags, bytes and relocations by target name, or None."""
    found = [s for s in obj.symbols.values() if s["name"] == name and s["section"] > 0]
    if len(found) != 1:
        return None
    section = obj.sections[found[0]["section"] - 1]
    return (section["name"], section["flags"], found[0]["value"], bytes(section["data"]),
            [(offset, obj.symbols[index]["name"], kind) for offset, index, kind in section["relocations"]])


_drafts = {}


def same_with_drafts(source, obj, index, name):
    """Whether a source with a draft gives the same section with its drafts compiled in (build.py --nonmatching), so
    the row finds what it places in both builds (rpmatfx.c's, whose draft is code only)."""
    if source not in _drafts:
        _drafts[source] = build.compile_source(source, nonmatching=True)
    path = _drafts[source]
    if not path:
        return False
    return section_of(coff.Object(path), name) == section_of(obj, name) is not None


# from here to the end of .bss the original's linker put the commons (data-map.py's COMMONS, dat5)
COMMONS = 0xc9b0a8


def row_symbol(entry, key, matching):
    """The name that finds a section in its object however the source is compiled, or None."""
    obj, index = entry["obj"], entry["index"]
    if entry["kind"] == "common":
        # C's common has no section in its object: its row names the symbol, and the script gives it room there
        return key[1]
    section = obj.sections[index]
    if entry["kind"] == "eh" and section["parent"] is not None:
        # a table's $T symbols are numbered through the file: it goes by its function, which has to be placed
        return key[1] if (entry["source"], key[1]) in matching else None
    symbols = [s for s in obj.symbols.values() if s["section"] == index + 1 and s["name"] != section["name"]]
    if entry["kind"] in COMDAT_KINDS + ("eh",):
        named = [s for s in symbols if s["value"] == 0 and not s["name"].startswith("$")]
    else:
        named = sorted((s for s in symbols if not s["name"].startswith(("$", "."))),
                       key=lambda s: (s["value"], s["storage"] != coff.EXTERNAL))
        if named and DRAFT.search(open(os.path.join(ROOT, entry["source"]), errors="replace").read()) \
                and not same_with_drafts(entry["source"], obj, index, named[0]["name"]):
            return None
    if not named:
        return None
    name = named[0]["name"]
    # a name of one section only
    if sum(1 for s in obj.symbols.values() if s["name"] == name and s["section"] > 0) != 1:
        return None
    return name


def add_aliases(found, output, stems, placed_sources, check):
    """Rows of config/aliases/ for what a section otherwise found refers to and the build has no name for: what the
    original's pointer there goes to, as try-func.py --accept gives a function's (a vtable's ??_E, a deleting destructor
    still in asm/)."""
    try_func = importlib.import_module("try-func")
    original = try_func.Original()
    results, sections, asm_range, read = found["results"], found["sections"], found["asm_range"], found["read"]
    new = collections.defaultdict(dict)
    for key, result in results.items():
        if result[0] != "match" or len(result) < 5 or not asm_range(result[1]) or asm_range(result[1])[3] != output:
            continue
        entry = next((e for e in sections[key] if stems.get(e["stem"]) in placed_sources), None)
        if entry is None:
            continue
        section = entry["obj"].sections[entry["index"]]
        for offset, index, kind in section["relocations"]:
            symbol = entry["obj"].symbols[index]
            if kind != coverage.DIR32 or symbol["storage"] != coff.EXTERNAL or found["target"](entry, index) is not None:
                continue
            addend = struct.unpack_from("<I", section["data"], offset)[0]
            target = (struct.unpack_from("<I", read(result[1] + offset, 4))[0] - addend) & 0xffffffff
            if target in original.labels:
                new[stems[entry["stem"]]][symbol["name"]] = target
    elsewhere = collections.defaultdict(list)
    for r in build.read_rows(build.ALIASES):
        elsewhere[r["name"]].append(r["label"])
    total = 0
    for source, names in sorted(new.items()):
        path = build.list_file(build.ALIASES, source)
        rows = build.read_file(path) if os.path.exists(path) else []
        have = {r["name"] for r in rows}
        add = [{"name": name, "label": try_func.alias_label(name, target, original, elsewhere)}
               for name, target in sorted(names.items()) if name not in have]
        total += len(add)
        if not check and add:
            os.makedirs(os.path.dirname(path), exist_ok=True)
            try_func.add_rows(path, ["name", "label"], rows, add)
    print(f"{total} aliases for what found sections refer to" + (", build.py next" if total and not check else ""))


def grow(sources, check):
    """Moves placed rows whose file's own section has grown at its front to the section's new start (--grow)."""
    read = coverage.read_exe(coverage.EXE)[0]
    files = library_data.asm_data()[0]
    total = 0
    for source in sources:
        path = build.list_file(build.DATA, source)
        if not os.path.exists(path):
            sys.exit(f"{source} has no rows in config/data/")
        rows = build.read_file(path)
        compiled = build.compile_source(os.path.join(ROOT, source))
        if compiled is None:
            sys.exit(f"{source} doesn't compile")
        obj = coff.Object(compiled)
        functions = obj.functions()
        for row in rows:
            if row["symbol"] in functions:
                continue
            found = [s for s in obj.symbols.values() if s["name"] == row["symbol"] and s["section"] > 0]
            if len(found) != 1 or not found[0]["value"]:
                continue
            index = found[0]["section"] - 1
            section = obj.sections[index]
            if section["flags"] & (coff.LNK_COMDAT | coff.EXECUTE) or section["name"] not in OUTPUT.values():
                continue
            old, front = int(row["address"], 16), found[0]["value"]
            new = old - front
            folder = next(k for k, v in OUTPUT.items() if v == section["name"])
            here = sorted((f for f in files if f.folder == folder and f.start < old and new < f.end),
                          key=lambda f: f.start)
            covered = [(max(f.start, new), min(f.end, old)) for f in here]
            if not covered or covered[0][0] != new or covered[-1][1] != old \
                    or any(a[1] != b[0] for a, b in zip(covered, covered[1:])):
                print(f"{source}: {row['symbol']} ({old:x}) has {front} bytes in front of it that aren't all "
                      f"asm/{folder}'s")
                continue
            want, got = bytearray(section["data"][:front]), bytearray(read(new, front))
            for offset, _, _ in section["relocations"]:
                for i in range(offset, min(offset + 4, front)):
                    want[i] = got[i] = 0
            if want != got:
                print(f"{source}: the {front} bytes in front of {row['symbol']} aren't the original's at {new:x}")
                continue
            symbol = row_symbol({"obj": obj, "index": index, "kind": "global", "source": source}, None, set())
            if symbol is None:
                print(f"{source}: no name finds {row['symbol']}'s section in every build")
                continue
            print(f"{source}: {row['symbol']} {old:x} -> {symbol} {new:x}, {front} bytes in front")
            total += 1
            if check:
                continue
            row.update(address=f"{new:x}", symbol=symbol, size=str(int(row["size"]) + front))
            write(path, DATA_FIELDS, rows)
            labels_path = build.list_file(build.LABELS, source)
            labels = build.read_file(labels_path) if os.path.exists(labels_path) else []
            base = f"__placed_{build.data_section_name(new)[1:]}"
            for r in labels:
                if r["base"] == f"__placed_{build.data_section_name(old)[1:]}":
                    r.update(base=base, offset=str(int(r["offset"]) + front))
            known = {r["label"] for r in labels}
            asm_labels = [(a, label) for f in here for a, label in f.labels() if new <= a < old]
            labels += [{"label": label, "base": base, "offset": str(a - new)} for a, label in asm_labels
                       if label not in known]
            write(labels_path, LABEL_FIELDS, labels)
            first = {new: next((label for a, label in asm_labels if a == new), "")}
            library_data.cut_asm([(f, lo, hi) for f, (lo, hi) in zip(here, covered)], first)
            # the old start's entry, which the script placed the row from, now that the run starts in front of it
            with open(library_data.LINK) as f:
                link = f.read().split("\n")
            link = [e for e in link if not (e.startswith(f"{folder}/{old:08x}")
                                            and not os.path.exists(os.path.join(ROOT, "asm", e)))]
            with open(library_data.LINK, "w", newline="\n") as f:
                f.write("\n".join(link))
            files = library_data.asm_data()[0]
    print(f"{total} rows grown at their front" + (", build.py next" if total and not check else ""))


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    check = "--check" in sys.argv
    if "--grow" in sys.argv:
        grow(args, check)
        return
    folder = args[0] if args else "rdata"
    output = OUTPUT[folder]
    found = coverage.measure()
    results, sections, asm_range, read = found["results"], found["sections"], found["asm_range"], found["read"]
    stems = {}
    matching = set()
    for row in build.read_rows(build.MATCHED):
        stems[row["source"].replace("/", "_").rsplit(".", 1)[0]] = row["source"]
        # dual and equivalent functions are placed in every build too (build.read_placed), so their tables can be
        if row["status"] in (build.MATCHING, build.DUAL, build.EQUIVALENT):
            matching.add((row["source"], row["symbol"]))
    placed_sources = {source for source, _ in matching}
    # a unit with only data has no function, and no draft to change its sections (build.data_sources)
    for source in build.data_sources():
        if not any(stems.get(stem) == source for stem in stems):
            stems[source.replace("/", "_").rsplit(".", 1)[0]] = source
            placed_sources.add(source)
    if "--aliases" in sys.argv:
        add_aliases(found, output, stems, placed_sources, check)
        return

    files = [f for f in library_data.asm_data()[0] if f.folder == folder]
    asm_at = collections.defaultdict(list)
    for f in files:
        for a, label in f.labels():
            asm_at[a].append(label)
    file_starts = sorted(f.start for f in files)
    by_start = {f.start: f for f in files}

    def asm_file(address):
        i = bisect.bisect_right(file_starts, address) - 1
        if i >= 0 and address < by_start[file_starts[i]].end:
            return by_start[file_starts[i]]
        return None

    # the sections that can be placed, by address
    why = collections.Counter()
    candidates = {}
    for key, result in results.items():
        if result[0] != "match":
            continue
        where = asm_range(result[1])
        if not where or where[3] != output:
            continue
        base = result[1]
        size = sections[key][0]["size"]
        if asm_file(base) is None or asm_file(base + size - 1) is None:
            why["not in asm/" + folder] += 1
            continue
        if len(result) > 4:
            why["a relocation not worked out"] += 1
            continue
        choice = None
        for entry in sections[key]:
            entry["source"] = stems.get(entry["stem"])
            if entry["source"] not in placed_sources:
                continue
            symbol = row_symbol(entry, key, matching)
            if symbol:
                choice = (entry, symbol)
                break
        if not choice:
            why["no name finds it in every build"] += 1
            continue
        if choice[0]["kind"] == "common" and base < COMMONS:
            # the original's file had it in its own .bss (an initialised global), where ours is a common
            why["a common outside the linker's commons area"] += 1
            continue
        candidates[base] = {"key": key, "entry": choice[0], "symbol": choice[1], "size": size}

    # what a section refers to of its own object's data has to be placed with it
    while True:
        homes = {(id(c["entry"]["obj"]), c["entry"]["index"]) for c in candidates.values()}
        dropped = []
        for base, c in candidates.items():
            obj, index = c["entry"]["obj"], c["entry"]["index"]
            for _, symbol_index, _ in obj.sections[index]["relocations"]:
                s = obj.symbols[symbol_index]
                if s["storage"] != coff.STATIC or s["section"] <= 0 or s["section"] - 1 == index:
                    continue
                home = obj.sections[s["section"] - 1]
                if home["flags"] & coff.EXECUTE:
                    continue
                if (id(obj), s["section"] - 1) not in homes:
                    dropped.append(base)
                    break
        if not dropped:
            break
        for base in dropped:
            del candidates[base]
            why["refers to its object's data that isn't placed"] += 1

    def zeros(lo, hi):
        return not read(lo, hi - lo).strip(b"\0")

    # runs: sections with only padding between them, in one asm file or across them
    order = sorted(candidates)
    runs = []
    for base in order:
        c = candidates[base]
        section = c["entry"]["obj"].sections[c["entry"]["index"]]
        if runs:
            run = runs[-1]
            end = run["end"]
            if base < end:
                why["overlaps another"] += 1
                continue
            gap_labels = [x for x in range(end, base) if x in asm_at]
            if not gap_labels and base - end < max(PADDING, alignment(section)) and zeros(end, base) \
                    and all(asm_file(x) is not None for x in range(end, base)):
                run["sections"].append(base)
                run["end"] = base + c["size"]
                continue
        runs.append({"start": base, "end": base + c["size"], "sections": [base]})

    # the zeros after a run, up to the next label, are its last section's
    labels_sorted = sorted(asm_at)
    for run in runs:
        end = run["end"]
        i = bisect.bisect_left(labels_sorted, end)
        nxt = labels_sorted[i] if i < len(labels_sorted) else end
        later = [b for b in order if b >= end]
        if later:
            nxt = min(nxt, later[0])
        f = asm_file(end - 1)
        if nxt > end and nxt - end < PADDING and nxt <= f.end and zeros(end, nxt):
            run["cut"] = nxt
        elif end < f.end and f.end - end < PADDING and zeros(end, f.end) and not [x for x in range(end, f.end) if x in asm_at]:
            # or to the end of the asm file, where the next one starts
            run["cut"] = f.end
        else:
            run["cut"] = end

    # rows, and the labels inside each section
    data_rows = collections.defaultdict(list)
    label_rows = collections.defaultdict(list)
    problems = []
    for run in runs:
        for i, base in enumerate(run["sections"]):
            c = candidates[base]
            nxt = run["sections"][i + 1] if i + 1 < len(run["sections"]) else run["cut"]
            source = c["entry"]["source"]
            data_rows[source].append({"address": f"{base:x}", "source": source, "symbol": c["symbol"],
                                      "size": nxt - base, "fill": "00"})
            for x in range(base, nxt):
                for label in asm_at.get(x, ()):
                    if x >= base + c["size"]:
                        problems.append(f"{label} ({x:x}) is in the padding after {c['symbol']}")
                    label_rows[source].append({"label": label, "base": f"__placed_{build.data_section_name(base)[1:]}",
                                               "offset": x - base})

    total = sum(run["cut"] - run["start"] for run in runs)
    print(f"{len(candidates)} sections in {len(runs)} runs, {total:#x} bytes of asm/{folder}; not placed: "
          + ", ".join(f"{n} {reason}" for reason, n in why.most_common()))
    if problems:
        print("\n".join(problems))
        sys.exit(f"{len(problems)} problems: nothing written")
    if check:
        for run in runs:
            print(f"  {run['start']:x}-{run['cut']:x} {len(run['sections'])} sections")
        return

    # rows of config/data/ and config/labels/, with what's there already
    for source, rows in data_rows.items():
        path = build.list_file(build.DATA, source)
        old = build.read_file(path) if os.path.exists(path) else []
        have = {int(r["address"], 16) for r in rows}
        merged = [r for r in old if int(r["address"], 16) not in have] + rows
        write(path, DATA_FIELDS, sorted(merged, key=lambda r: int(r["address"], 16)))
    for source, rows in label_rows.items():
        path = build.list_file(build.LABELS, source)
        old = build.read_file(path) if os.path.exists(path) else []
        known = {r["label"] for r in old}
        write(path, LABEL_FIELDS, old + [r for r in rows if r["label"] not in known])

    # the asm, cut
    cuts = []
    first_label = {}
    for run in runs:
        for f in files:
            if f.start < run["cut"] and run["start"] < f.end:
                cuts.append((f, run["start"], run["cut"]))
        first_label[run["start"]] = (asm_at.get(run["start"]) or [""])[0]
    library_data.cut_asm(cuts, first_label)


def write(path, fields, rows):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=fields, lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


if __name__ == "__main__":
    main()
