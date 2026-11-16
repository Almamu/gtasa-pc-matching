#!/usr/bin/env python3
"""Works out which part of the project each function belongs to, for tools/report.py.

usage: gen-units.py [ANDROID_PROJECT]

Writes config/functions.csv, which is committed: address, size, name and the unit, a path whose first part is the area.
The sizes have to be kept as they can't be told anymore once a function has left asm/, and the Android project isn't
around in pipelines.

The executable has no debug information, so address ranges tell the libraries apart, and the source tree comes from the
Android build, which has it: by the function's name, then by its class, and otherwise the file before it is taken, as
functions of an object are next to each other in the link order. The last prints how much that was needed.
"""
import bisect
import collections
import csv
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build

GAME = "Game"
RENDERWARE = "RenderWare"
LIBRARIES = "Libraries"
OUTPUT = os.path.join(build.ROOT, "config", "functions.csv")
ANDROID_LIBRARY = os.path.join("lib", "armeabi-v7a", "libGTASA.so")
END_OF_CODE = 0x858000
EXCEPTION_FUNCLETS = 0x837170
STATIC_INITIALIZERS = 0x849580
# whatever isn't here is the game's
RANGES = [
    # Aladdin's HASP dongle API, linked first and never called (docs/symptoms/2026-11-12-2053-*)
    (0x401000, 0x403d60, f"{LIBRARIES}/HASP"),
    (0x5c26b0, 0x5d0250, f"{LIBRARIES}/libjpeg"),
    (0x748f20, 0x765030, RENDERWARE),
    (0x765030, 0x7c45e0, f"{LIBRARIES}/D3DX"),
    (0x7c45e0, 0x7cfe00, RENDERWARE),
    (0x7cfe00, 0x7eb5c0, f"{LIBRARIES}/libpng and zlib"),
    (0x7eb5c0, 0x8174f0, RENDERWARE),
    (0x8174f0, 0x817530, f"{LIBRARIES}/Import thunks"),
    # dinput8.lib's c_rgodfDIMouse2 and c_rgodfDIJoy2 (dilib5.obj, dilib4.obj), data in .text, after DirectInput8Create
    (0x817530, 0x818020, f"{LIBRARIES}/dinput8"),
    (0x818020, 0x8180d0, f"{LIBRARIES}/Import thunks"),
    # QuickTime's SoundShim.obj (SysBeep, SndDoCommand) comes right after the import thunks
    (0x8180d0, 0x81e400, f"{LIBRARIES}/QuickTime"),
    (0x81e400, 0x81e720, f"{LIBRARIES}/Import thunks"),
    (0x81e720, 0x820cb0, RENDERWARE),
    (0x820cb0, EXCEPTION_FUNCLETS, f"{LIBRARIES}/C runtime"),
    (0x857000, END_OF_CODE, RENDERWARE),
]
# what's native to the PC has nothing to be found by on Android
D3D9 = re.compile(r"_?_?(rp|rw|Rw|Rp|Rx|rx|_rw)\w*D3D9|D3D9")
RENDERWARE_NAME = re.compile(r"_?_?(Rw|Rp|Rt|Rx|rw|rp|rt|rx)[A-Z]")
FUNCLET = re.compile(r"eh_(?:unwind|handler)_([0-9a-f]+)")
MANGLED = re.compile(r"_*ZN?K?(\d+)")
CLASS_METHOD = re.compile(r"_*([A-Za-z]\w*?)__")
SUFFIX = re.compile(r"_\d+$")


def class_of(name):
    m = MANGLED.match(name)
    if m:
        return name[m.end() : m.end() + int(m[1])]
    m = CLASS_METHOD.match(name)
    return m[1] if m else None


def source_path(unit):
    """The Android unit's path, as the area and the file in it."""
    parts = unit["source"].split("/")
    if unit["area"] == "game":
        return "/".join([GAME] + parts[parts[0] == "Code" :])
    if unit["area"] == "renderware":
        return "/".join([RENDERWARE] + parts[2 if parts[:2] == ["RWMBR", "SDK"] else 0 :])
    return None


def android_names(project):
    """Android's {function name: unit path} and {class: unit path}, the one with most of the class's functions."""
    with open(os.path.join(project, "config", "units.csv")) as f:
        ranges = []
        for unit in csv.DictReader(f):
            path = source_path(unit)
            for text in unit["text_ranges"].split():
                start, end = (int(x, 16) for x in text.split("-"))
                ranges.append((start, end, path))
    ranges.sort(key=lambda r: r[0])
    starts = [r[0] for r in ranges]
    symbols = subprocess.run(
        ["readelf", "-sW", os.path.join(project, ANDROID_LIBRARY)], capture_output=True, text=True, check=True
    ).stdout
    names = {}
    classes = collections.defaultdict(collections.Counter)
    for line in symbols.splitlines():
        field = line.split()
        if len(field) < 8 or field[3] != "FUNC" or field[6] == "UND":
            continue
        address = int(field[1], 16) & ~1
        i = bisect.bisect_right(starts, address) - 1
        if i >= 0 and address < ranges[i][1] and ranges[i][2]:
            names[field[7].lstrip("_")] = ranges[i][2]
            if class_of(field[7]):
                classes[class_of(field[7])][ranges[i][2]] += 1
    return names, {k: v.most_common(1)[0][0] for k, v in classes.items()}


def code_files():
    """The (address, size, name) of everything in the code sections, by address."""
    files = sorted(
        (int(os.path.basename(path)[:8], 16), os.path.basename(path)[9:-4])
        for path in build.sources() if path.startswith(("text/", "rwcseg/"))
    )
    ends = [address for address, _ in files[1:]] + [END_OF_CODE]
    return [(address, end - address, name) for (address, name), end in zip(files, ends)]


def area_at(address):
    for start, end, area in RANGES:
        if start <= address < end:
            return area
    return GAME


def main():
    project = sys.argv[1] if len(sys.argv) > 1 else os.path.join(build.ROOT, "..", "gtasa-android")
    names, classes = android_names(project)
    files = code_files()
    addresses = [address for address, _, _ in files]
    units = {}
    how = collections.Counter()
    previous = {GAME: f"{GAME}/Unknown", RENDERWARE: f"{RENDERWARE}/Unknown"}
    for address, size, name in files:
        area = area_at(address)
        if address >= EXCEPTION_FUNCLETS and FUNCLET.match(name):
            continue
        if address >= STATIC_INITIALIZERS and area == GAME:
            units[address] = f"{GAME}/Static initializers"
            how["static initializers"] += size
        elif area.startswith(LIBRARIES):
            units[address] = area
            how["address range"] += size
        else:
            plain = SUFFIX.sub("", name).lstrip("_")
            unit = names.get(plain) or classes.get(class_of(plain))
            if unit:
                how["Android"] += size
            elif area == RENDERWARE and D3D9.search(name):
                unit = f"{RENDERWARE}/driver/d3d9"
                how["D3D9 name"] += size
            else:
                unit = previous[area]
                how["neighbour"] += size
            # names can tell better than the ranges, as the game has its own RenderWare plugins
            if unit.split("/")[0] in previous:
                previous[unit.split("/")[0]] = unit
            units[address] = unit

    with open(OUTPUT, "w", newline="") as f:
        writer = csv.writer(f, lineterminator="\n")
        writer.writerow(["address", "size", "name", "unit"])
        for address, size, name in files:
            funclet = address >= EXCEPTION_FUNCLETS and FUNCLET.match(name)
            if funclet:
                # goes with the function it unwinds
                owner = addresses[bisect.bisect_right(addresses, int(funclet[1], 16)) - 1]
                unit = units.get(owner, f"{GAME}/Unknown")
                how["funclet's function"] += size
            else:
                unit = units[address]
            writer.writerow([f"{address:x}", size, name, unit])
    total = sum(how.values())
    for what, size in how.most_common():
        print(f"{what}: {size} bytes, {100 * size / total:.1f}%")


main()
