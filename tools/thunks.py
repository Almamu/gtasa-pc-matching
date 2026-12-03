"""The import thunks the original has, by address: config/import-thunks.csv, as Microsoft's linker makes them from an
import library (LINK makes its own: link/gta_sa.rsp). An import library's members are short import entries, which
hold no code: the linker writes each DLL function's thunk itself, `jmp dword ptr [__imp_<name>]`, and for a
delay-loaded DLL a stub the IAT slot starts out pointing to, which hands the slot and the DLL's descriptor to
__delayLoadHelper2. Each row says which DLL's import it is, from the exe's import tables, its label, its size and the
fill after it. report.py counts them as done from here. Until #4869 this also wrote them as an object, one section per
thunk, for build.py's linker script to place.
"""
import csv
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
THUNKS = os.path.join(ROOT, "config", "import-thunks.csv")


def read():
    """config/import-thunks.csv by address."""
    with open(THUNKS) as f:
        return {int(row["address"], 16): row for row in csv.DictReader(f)}
