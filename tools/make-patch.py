#!/usr/bin/env python3
"""Makes the patch that puts our dual functions into the compact exe, which is what build.py holds its default build to.

usage: make-patch.py              writes config/dual-patch.csv and config/gta_sa_patched.sha256
       make-patch.py --apply OUT  writes the compact exe with the patch applied to OUT

A dual function (try-func.py --dual) is cl 13's code but for what SecuROM re-encoded, so the compact exe can't have cl's
bytes for it. This links the build with every dual function compiled, as a matching one is, the equivalent ones
through the SecuROM pass (securom.py), as the matching build links them, and diffs that against deps/compact/gta_sa_compact.exe. Every byte that differs has to be inside a dual function's slot
(its address and size in config/functions.csv) or its funclets', or nothing is written. Each dual function gets a row of
config/dual-patch.csv: its slot as our build fills it, which is cl's output and the padding only, and its funclets' if it
has any, or why it was refused. config/gta_sa_patched.sha256 is the compact exe with all of it applied.

A function is refused, which leaves it to the SecuROM pass (securom.py) in the patched build, as in the matching one,
and its row without bytes, when
- what cl gives for it, or for its funclets, is longer than the original's slot, or it has funclets and the original
  hasn't or the other way round: the rest of a slot is padded with the byte the original pads it with, 90 or cc, or 90
  where the original's code runs to the end;
- something other than its own code and funclets refers to an address strictly inside its slot: a relocation of any
  other object linked, asm or compiled, code or data (jump tables, vtables, exception tables), as it would go to the
  middle of our code. Its funclets' slot is held to the same, unless our funclets are the original's bytes, as the
  exception table refers to each of them;
and the links go on without it until nothing more is refused. Only the dual functions are compared, not the rest.

--apply checks the compact exe's sha256 before and the patched one's after.
"""
import argparse
import hashlib
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import coff
import securom

LINKED = os.path.join(build.OBJ, "gta_sa_patch.exe")
OUTPUT = os.path.join(build.OBJ, "gta_sa_patch_headers.exe")
MAP = LINKED[:-4] + ".map"
RSP = build.SCRIPT[:-3] + "_patch.rsp"
# what the original pads its functions with, and what cl's code is padded with where it says nothing
PADDING = (0x90, 0xCC)
DEFAULT_FILL = 0x90
DIR32 = 6
DIR32NB = 7
REL32 = 20
MAP_START = "Linker script and memory map"
INPUT_SECTION = re.compile(r"^ (\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+)$")
SECTION_NAME = re.compile(r"^ (\S+)$")
CONTINUED = re.compile(r"^\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+)$")
ASSIGNMENT = re.compile(r"^\s+0x([0-9a-f]+)\s+(\S+) = ")


class Image:
    """An executable's bytes by address."""

    def __init__(self, data):
        self.data = data
        self.ranges = build.file_ranges(data)

    def at(self, address, size):
        offset = build.file_offset(self.ranges, address)
        return self.data[offset : offset + size]

    def address_of(self, offset):
        for start, end, raw in self.ranges:
            if raw <= offset < raw + end - start:
                return start + offset - raw
        return None


def slot_fill(image, address, size):
    """The byte the original pads a slot with: what its last byte is, if that's padding."""
    last = image.at(address + size - 1, 1)[0]
    return f"{last if last in PADDING else DEFAULT_FILL:02x}"


def fits(row, obj, image):
    """Why a function can't go in its slot, or None, with the fills it gets."""
    symbol = row["symbol"]
    functions = obj.functions()
    if symbol not in functions:
        return f"{symbol} isn't in {row['source']}", None
    index = functions[symbol]
    used, size = obj.code_size(index), int(row["size"])
    if used > size:
        return f"cl's code is {used} bytes, and its slot {size}", None
    fills = {"fill": slot_fill(image, int(row["address"], 16), size), "funclet_fill": ""}
    funclets = obj.funclets(index)
    if (funclets is None) != (not row["funclets"]):
        return "it has funclets on one side only", None
    if funclets is not None:
        used, size = obj.code_size(funclets), int(row["funclet_size"])
        if used > size:
            return f"cl's funclets are {used} bytes, and their slot {size}", None
        fills["funclet_fill"] = slot_fill(image, int(row["funclets"], 16), size)
    return None, fills


def read_map(path):
    """Where each input section went, as {(object, section name): [addresses in order]}, and what the script assigned."""
    placed = {}
    assigned = {}
    with open(path, errors="replace") as f:
        lines = iter(f.read().splitlines())
    for line in lines:
        if line.startswith(MAP_START):
            break
    pending = None
    for line in lines:
        m = INPUT_SECTION.match(line)
        if m:
            placed.setdefault((m[4], m[1]), []).append(int(m[2], 16))
            pending = None
            continue
        m = CONTINUED.match(line)
        if m and pending:
            placed.setdefault((m[3], pending), []).append(int(m[1], 16))
            pending = None
            continue
        m = SECTION_NAME.match(line)
        if m and "(" not in m[1]:
            pending = m[1]
            continue
        pending = None
        m = ASSIGNMENT.match(line)
        if m and m[2] != ".":
            assigned[m[2]] = int(m[1], 16)
    return placed, assigned


def references(rsp, path_map):
    """Every relocation of the link, as (object, section name, offset, target), the target being the address it refers
    to, offsets of a reference included."""
    with open(rsp) as f:
        paths = [line.strip() for line in f if line.strip()]
    placed, assigned = read_map(path_map)
    objects = {}
    homes = {}
    for path in paths:
        obj = coff.Object(os.path.join(build.ROOT, path))
        objects[path] = obj
        queues = {key: list(addresses) for key, addresses in placed.items() if key[0] == path}
        homes[path] = {}
        for i, section in enumerate(obj.sections):
            queue = queues.get((path, section["name"]))
            if queue:
                homes[path][i] = queue.pop(0)
    defined = {}
    for path, obj in objects.items():
        for symbol in obj.symbols.values():
            if symbol["storage"] == coff.EXTERNAL and symbol["section"] > 0 and symbol["section"] - 1 in homes[path]:
                defined[symbol["name"]] = homes[path][symbol["section"] - 1] + symbol["value"]
    defined.update(assigned)
    unresolved = set()
    found = []
    for path, obj in objects.items():
        for i, home in homes[path].items():
            section = obj.sections[i]
            for offset, index, kind in section["relocations"]:
                if kind not in (DIR32, DIR32NB, REL32):
                    continue
                symbol = obj.symbols[index]
                if symbol["section"] > 0:
                    base = homes[path].get(symbol["section"] - 1)
                    if base is None:
                        continue
                    target = base + symbol["value"]
                elif symbol["section"] == 0 and symbol["name"] in defined:
                    target = defined[symbol["name"]]
                else:
                    unresolved.add(symbol["name"])
                    continue
                addend = int.from_bytes(section["data"][offset : offset + 4], "little", signed=True)
                found.append((path, section["name"], offset, home, (target + addend) & 0xFFFFFFFF))
    return found, unresolved


def link(files, placed, rewritten):
    """The link, with the dual and equivalent functions it takes through the SecuROM pass rewritten (securom.py), as
    their asm is gone."""
    build.link(files, placed, LINKED, OUTPUT, "patch")
    failed = securom.apply(OUTPUT, MAP, rewritten, securom.function_sizes())
    if failed:
        sys.exit("the SecuROM pass can't rewrite " + "; ".join(f"{a:x}: {why}" for a, why in sorted(failed.items())))
    with open(OUTPUT, "rb") as f:
        return f.read()


def generate():
    original = build.read_original()
    if original is None:
        sys.exit(f"the patch is made against {os.path.relpath(build.ORIGINAL, build.ROOT)}, which isn't there")
    image = Image(original)
    files = build.sources()
    passed = securom.linked(securom.read_table())
    base = build.read_placed(rewritten=passed)
    duals = {int(row["address"], 16): row for row in build.read_rows(build.MATCHED) if row["status"] == build.DUAL}
    build.assemble(build.asm_files(files, base))
    sources = sorted({row["source"] for row in duals.values()})
    paths = build.compile_sources([(source, False) for source in sources])
    refused = {}
    fills = {}
    objects = {}
    for address, row in sorted(duals.items()):
        if not paths[row["source"], False]:
            refused[address] = f"{row['source']} didn't compile"
            continue
        if row["source"] not in objects:
            objects[row["source"]] = coff.Object(paths[row["source"], False])
        why, fill = fits(row, objects[row["source"]], image)
        if why:
            refused[address] = why
        else:
            fills[address] = fill
    while True:
        candidates = {a: dict(duals[a], **fills[a]) for a in sorted(duals) if a not in refused}
        print(f"linking {len(candidates)} dual functions from src/")
        rest = {a: row for a, row in passed.items() if a not in candidates}
        patched = link(files, {**build.read_placed(rewritten=rest), **candidates}, rest)
        if len(patched) != len(original):
            sys.exit(f"the patched build is {len(patched)} bytes, and the compact exe {len(original)}")
        slots = {}
        for address, row in candidates.items():
            slots[address] = [(address, int(row["size"]))]
            if row["funclets"]:
                slots[address].append((int(row["funclets"], 16), int(row["funclet_size"])))
        differing = [i for i in range(len(original)) if original[i] != patched[i]]
        changed = set()
        outside = []
        starts = sorted((start, start + size, address) for address, ranges in slots.items() for start, size in ranges)
        for i in differing:
            at = image.address_of(i)
            owner = next((a for start, end, a in starts if at is not None and start <= at < end), None)
            if owner is None:
                outside.append(f"{at:x}" if at is not None else f"file offset {i:x}")
            else:
                changed.add((owner, next(start for start, end, a in starts if a == owner and start <= at < end)))
        if outside:
            sys.exit(f"{len(outside)} bytes differ outside every dual function, the first at {', '.join(outside[:8])}: "
                     "nothing was written")
        found, unresolved = references(RSP, MAP)
        own = {}
        for address in candidates:
            own[build.section_name(address)] = address
            own[build.funclet_name(address)] = address
        again = {}
        for path, section, offset, home, target in found:
            for start, end, address in starts:
                if not start < target < end:
                    continue
                if own.get(section) == address and path.endswith(".ready.obj"):
                    continue
                # the exception table goes to each funclet, which is fine where they're the original's bytes
                if start != address and (address, start) not in changed:
                    continue
                where = "its funclets" if start != address else "it"
                again.setdefault(address, f"{path}({section}) at {home + offset:x} refers to {where} at +{target - start:#x}")
        if not again:
            break
        for address, why in again.items():
            refused[address] = why
            print(f"{address:x} refused: {why}")
    if unresolved:
        print(f"{len(unresolved)} names no object or assignment defines weren't followed, as {sorted(unresolved)[:4]}")
    rows = []
    patch = {}
    for address, row in sorted(duals.items()):
        out = {field: "" for field in build.PATCH_FIELDS}
        out.update(address=row["address"], length=row["size"])
        if address in refused:
            out["refused"] = refused[address]
        else:
            size = int(row["size"])
            ranges = build.file_ranges(patched)
            offset = build.file_offset(ranges, address)
            out.update(fill=fills[address]["fill"], bytes=patched[offset : offset + size].hex())
            if row["funclets"]:
                start, size = int(row["funclets"], 16), int(row["funclet_size"])
                offset = build.file_offset(ranges, start)
                out.update(funclets=row["funclets"], funclet_length=size, funclet_fill=fills[address]["funclet_fill"],
                           funclet_bytes=patched[offset : offset + size].hex())
        rows.append(out)
        patch[address] = out
    # what the build will make of it, from the patch alone
    if build.apply_patch(original, patch) != patched:
        sys.exit("the compact exe with the patch applied isn't the patched build: nothing was written")
    build_rewrite(rows)
    digest = hashlib.sha256(patched).hexdigest()
    with open(build.PATCHED_TARGET, "w") as f:
        f.write(digest + "\n")
    print(f"{len(duals) - len(refused)} of {len(duals)} dual functions patched in, {len(differing)} bytes differ from the "
          f"compact exe, sha256 {digest}")
    for address in sorted(refused):
        print(f"  {address:x} {duals[address]['symbol']} refused: {refused[address]}")


def build_rewrite(rows):
    import csv

    with open(build.PATCH, "w", newline="") as f:
        writer = csv.DictWriter(f, build.PATCH_FIELDS, lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def apply(output):
    patched = build.patched_original()
    if patched is None:
        sys.exit(f"{os.path.relpath(build.ORIGINAL, build.ROOT)} isn't there")
    with open(output, "wb") as f:
        f.write(patched)
    print(f"wrote {output}, sha256 {hashlib.sha256(patched).hexdigest()}")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", metavar="OUT")
    options = parser.parse_args()
    if options.apply:
        apply(options.apply)
    else:
        generate()


if __name__ == "__main__":
    main()
