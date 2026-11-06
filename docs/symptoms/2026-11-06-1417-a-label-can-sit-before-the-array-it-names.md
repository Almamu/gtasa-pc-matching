# A label can sit before the array it names

Family: data

**Symptom:** `asm/bss` has `_ZN6CMaths11ms_SinTableE` on a 4-byte slot at `bb3dfc`, with the 1024-byte `unk_bb3e00` after
it, while the table is the 256 floats at `bb3e00`. `CMaths::InitMathsTables` increments `i` before the store, so `cl` writes
`fstp [eax*4 + ms_SinTable - 4]`, and the label went to that displacement. `sub_84f8c0`, a static initialiser storing one
float at `bb3dfc`, refers to the same label, and it isn't the table.

**Try:** nothing: write the array as Android has it. `try-func.py` follows the relocation's symbol with its addend, sends
`?ms_SinTable@CMaths@@0PAMA` to `bb3e00 unk_bb3e00`, and `--accept` aliases it there. The misplaced label stays on `bb3dfc`, so
don't take it for the table when reading other asm that uses it.
