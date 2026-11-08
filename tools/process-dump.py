#!/usr/bin/env python3
"""Build a clean comparison exe from a SecuROM runtime dump of GTA SA 1.0 US.

Takes a memory dump of the decrypted retail exe (captured at the OEP after
SecuROM has finished) and produces an exe with the original cl bytes, free of
both SecuROM encryption and HOODLUM crack re-encodings.

The output is a drop-in replacement for deps/compact/gta_sa_compact.exe as the
matching target.  Functions the crack didn't touch are byte-identical to
compact; functions it did touch now carry cl's original encoding instead of
the crack's.

Usage:
    python3 tools/process-dump.py <dump>                           # PE dump
    python3 tools/process-dump.py <dump> --raw-text                # raw .text binary
    python3 tools/process-dump.py <dump> --verify-only             # check without writing
    python3 tools/process-dump.py <dump> -o path/to/output.exe     # custom output path

Inputs:
    PE dump      Output of pe-sieve (/imp 3), Scylla "Fix Dump", or any PE
                 whose .text section at VA 0x1000 holds the decrypted game code.
    Raw binary   A flat dump of VA 0x401000..0x856FFF (the .text region),
                 pass --raw-text.

Output:
    A PE identical to deps/compact/gta_sa_compact.exe except that .text
    carries the original bytes from the dump.
"""

import argparse
import csv
import hashlib
import os
import struct
import sys

# ── constants ────────────────────────────────────────────────────────────────

IMAGE_BASE = 0x400000
TEXT_VA = 0x1000
TEXT_START = IMAGE_BASE + TEXT_VA        # 0x401000
RETAIL_TEXT_VSIZE = 0x455C9A            # retail exe's .text VirtualSize
COMPACT_TEXT_RAWSIZE = 0x455E00         # compact exe's .text RawSize

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
COMPACT = os.path.join(ROOT, "deps", "compact", "gta_sa_compact.exe")
REWRITTEN = os.path.join(ROOT, "config", "rewritten.csv")
FUNCTIONS = os.path.join(ROOT, "config", "functions.csv")


def read_rewritten():
    """Read config/rewritten.csv → {address: {kind, ranges}}."""
    result = {}
    with open(REWRITTEN) as f:
        for row in csv.DictReader(f):
            addr = int(row["address"], 16)
            kind = row["kind"]
            ranges = []
            if row.get("ranges"):
                for r in row["ranges"].split():
                    lo, hi = r.split("-")
                    ranges.append((int(lo, 16), int(hi, 16)))
            result[addr] = {"kind": kind, "ranges": ranges}
    return result


def read_functions():
    """Read config/functions.csv → {address: size}."""
    result = {}
    with open(FUNCTIONS) as f:
        for row in csv.DictReader(f):
            result[int(row["address"], 16)] = int(row["size"])
    return result


def extract_text_from_pe(path):
    """Extract the .text section (VA 0x1000) from a PE file."""
    try:
        import pefile
    except ImportError:
        sys.exit("pefile is required: pip install pefile  (or use the devenv)")

    pe = pefile.PE(path)
    base = pe.OPTIONAL_HEADER.ImageBase

    for section in pe.sections:
        if section.VirtualAddress == TEXT_VA:
            data = section.get_data()
            print(f"  section at VA 0x{section.VirtualAddress:08X}, "
                  f"VSize=0x{section.Misc_VirtualSize:X}, "
                  f"data={len(data)} bytes")
            return data

        if base != IMAGE_BASE:
            if section.VirtualAddress == TEXT_START - base:
                data = section.get_data()
                print(f"  section at VA 0x{section.VirtualAddress:08X} "
                      f"(rebased from 0x{base:X}), data={len(data)} bytes")
                return data

    sys.exit(f"no .text section at VA 0x{TEXT_VA:X} found in {path}")


def extract_text_raw(path):
    """Read a raw binary as the .text section bytes."""
    with open(path, "rb") as f:
        data = f.read()
    print(f"  raw binary: {len(data)} bytes (0x{len(data):X})")
    return data


def build_rewritten_bitmap(rewritten, functions, length):
    """Build a byte bitmap: 1 = rewritten, 0 = must match compact."""
    bitmap = bytearray(length)
    for addr, info in rewritten.items():
        size = functions.get(addr, 0)
        start = addr - TEXT_START
        end = start + size
        if info["kind"] == "moved":
            for off in range(max(0, start), min(end, length)):
                bitmap[off] = 1
        elif info["kind"] == "patched":
            for lo, hi in info["ranges"]:
                for off in range(max(0, lo - TEXT_START),
                                 min(hi - TEXT_START, length)):
                    bitmap[off] = 1
    return bitmap


def validate_text(original, compact_text, rewritten, functions):
    """Compare original .text against compact and report.

    Returns (ok, stats) where ok is True if every difference falls inside
    a rewritten function.
    """
    min_len = min(len(original), len(compact_text))
    bitmap = build_rewritten_bitmap(rewritten, functions, min_len)

    total_diffs = 0
    diffs_in_rewritten = 0
    diffs_outside = 0
    rewritten_same = 0
    outside_addrs = []

    for i in range(min_len):
        is_rw = bitmap[i]
        if original[i] != compact_text[i]:
            total_diffs += 1
            if is_rw:
                diffs_in_rewritten += 1
            else:
                diffs_outside += 1
                if len(outside_addrs) < 20:
                    outside_addrs.append(TEXT_START + i)
        elif is_rw:
            rewritten_same += 1

    rewritten_total = sum(bitmap)
    stats = {
        "total_diffs": total_diffs,
        "diffs_in_rewritten": diffs_in_rewritten,
        "diffs_outside": diffs_outside,
        "rewritten_same": rewritten_same,
        "rewritten_total": rewritten_total,
        "outside_addrs": outside_addrs,
        "compared_bytes": min_len,
    }
    return diffs_outside == 0, stats


def validate_by_function(original, compact_text, rewritten, functions):
    """Per-function validation: which rewritten functions changed, which didn't."""
    moved_changed = 0
    moved_same = 0
    patched_changed = 0
    patched_same = 0
    clean_changed = 0
    min_len = min(len(original), len(compact_text))

    for addr, size in sorted(functions.items()):
        off = addr - TEXT_START
        if off < 0 or off + size > min_len:
            continue

        differs = any(original[off + i] != compact_text[off + i]
                      for i in range(size))

        rw = rewritten.get(addr)
        if rw is None:
            if differs:
                clean_changed += 1
        elif rw["kind"] == "moved":
            if differs:
                moved_changed += 1
            else:
                moved_same += 1
        elif rw["kind"] == "patched":
            if differs:
                patched_changed += 1
            else:
                patched_same += 1

    return {
        "moved_changed": moved_changed,
        "moved_same": moved_same,
        "patched_changed": patched_changed,
        "patched_same": patched_same,
        "clean_changed": clean_changed,
    }


def build_exe(original_text, output_path):
    """Build the output exe: compact's PE with the original .text bytes."""
    with open(COMPACT, "rb") as f:
        compact_data = bytearray(f.read())

    try:
        import pefile
        pe = pefile.PE(COMPACT)
    except ImportError:
        sys.exit("pefile is required: pip install pefile  (or use the devenv)")

    for section in pe.sections:
        if section.VirtualAddress == TEXT_VA:
            raw_off = section.PointerToRawData
            raw_size = section.SizeOfRawData
            break
    else:
        sys.exit("compact exe has no .text at VA 0x1000")

    text_bytes = original_text[:raw_size]
    if len(text_bytes) < raw_size:
        text_bytes = text_bytes + b"\x00" * (raw_size - len(text_bytes))

    compact_data[raw_off:raw_off + raw_size] = text_bytes

    os.makedirs(os.path.dirname(output_path) or ".", exist_ok=True)
    with open(output_path, "wb") as f:
        f.write(compact_data)

    sha = hashlib.sha256(compact_data).hexdigest()[:16]
    return sha


def main():
    parser = argparse.ArgumentParser(
        description="Build a clean comparison exe from a SecuROM runtime dump.")
    parser.add_argument("dump", help="PE dump or raw .text binary")
    parser.add_argument("--raw-text", action="store_true",
                        help="treat input as raw .text bytes (VA 0x401000)")
    parser.add_argument("-o", "--output", default=None,
                        help="output path (default: deps/compact/gta_sa_original.exe)")
    parser.add_argument("--verify-only", action="store_true",
                        help="validate the dump without writing an output exe")
    args = parser.parse_args()

    if args.output is None:
        args.output = os.path.join(ROOT, "deps", "compact", "gta_sa_original.exe")

    if not os.path.isfile(COMPACT):
        sys.exit(f"compact exe not found: {COMPACT}")
    if not os.path.isfile(REWRITTEN):
        sys.exit(f"rewritten.csv not found: {REWRITTEN}")

    # ── extract original .text ───────────────────────────────────────────

    print(f"reading dump: {args.dump}")
    if args.raw_text:
        original = extract_text_raw(args.dump)
    else:
        original = extract_text_from_pe(args.dump)

    if len(original) < RETAIL_TEXT_VSIZE:
        print(f"WARNING: dump is {len(original)} bytes, expected at least "
              f"{RETAIL_TEXT_VSIZE} (0x{RETAIL_TEXT_VSIZE:X})")

    # ── read compact .text for comparison ────────────────────────────────

    try:
        import pefile
        pe_c = pefile.PE(COMPACT)
    except ImportError:
        sys.exit("pefile is required")

    for section in pe_c.sections:
        if section.VirtualAddress == TEXT_VA:
            compact_text = section.get_data()
            break

    # ── validate ─────────────────────────────────────────────────────────

    print("reading config/rewritten.csv and config/functions.csv ...")
    rewritten = read_rewritten()
    functions = read_functions()

    print("validating dump against compact .text ...")
    ok, stats = validate_text(original, compact_text, rewritten, functions)
    func_stats = validate_by_function(original, compact_text, rewritten, functions)

    print()
    print("=== validation report ===")
    print(f"  compared:             {stats['compared_bytes']:,} bytes")
    print(f"  total diffs:          {stats['total_diffs']:,}")
    print(f"  in rewritten ranges:  {stats['diffs_in_rewritten']:,}")
    print(f"  outside rewritten:    {stats['diffs_outside']:,}")
    print()
    print(f"  rewritten bytes that are the same as compact: "
          f"{stats['rewritten_same']:,} / {stats['rewritten_total']:,}")
    print()
    print("  per-function breakdown:")
    print(f"    moved functions with diffs:    {func_stats['moved_changed']}")
    print(f"    moved functions identical:     {func_stats['moved_same']}")
    print(f"    patched functions with diffs:  {func_stats['patched_changed']}")
    print(f"    patched functions identical:   {func_stats['patched_same']}")
    print(f"    clean functions with diffs:    {func_stats['clean_changed']}")
    print()

    if not ok:
        print("FAILED: bytes differ outside rewritten function ranges.")
        print("first offending addresses:")
        for addr in stats["outside_addrs"]:
            off = addr - TEXT_START
            print(f"  0x{addr:08X}: original=0x{original[off]:02X} "
                  f"compact=0x{compact_text[off]:02X}")
        if not args.verify_only:
            print("\nthe output exe was NOT written.")
        return 1

    print("PASSED: every difference is inside a rewritten function.")

    if func_stats["clean_changed"] > 0:
        print(f"NOTE: {func_stats['clean_changed']} non-rewritten functions "
              f"differ — these are in rewritten byte ranges of adjacent "
              f"functions, or call-displacement diffs. Investigate if "
              f"the count is unexpected.")

    # ── write output ─────────────────────────────────────────────────────

    if args.verify_only:
        print("\n--verify-only: no output written.")
        return 0

    print(f"\nbuilding {args.output} ...")
    sha = build_exe(original, args.output)
    size = os.path.getsize(args.output)
    print(f"  wrote {size:,} bytes, sha256 prefix: {sha}")
    print(f"  done.")
    return 0


if __name__ == "__main__":
    sys.exit(main() or 0)
