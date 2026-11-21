# Constants in a file's COMDAT block are its literals, and `<limits>` makes every numeric_limits constant

Family: data

**Symptom:** a file's own `.rdata` straddles the asm (data-coverage.py `straddles`): ours is longer than the original's,
and the extra values turn up later, among the file's `__real@` constants, after its vtable and strings (Planes.cpp's
twelve no-plane-zone floats at 871a78-871ab0, with two of them placed from fluff.cpp's copies). Or an unnamed run of
small ints and bools that nothing reads (-307, -1021, 308, 1024, 15, 53, ..., 01 01 01 01) sits between two game files'
`.rdata` (859f90, after script7.cpp's).

**Try:** for the first, the original wrote literals where we have named file-scope constants: written as Android's
literals they become `__real@` COMDATs, each function's last used first (AreWeInNoPlaneZone's second test's four, its
first test's four, then the CVector's two). In AreWeInNoBigPlaneZone this also let Android's own form match, which with
the named constants had been 103 bytes off (#3464), as the literals' symbol numbers aren't the constants'. For the
second, VC7's `<limits>` defines every specialisation's static constants and `_Num_base`'s, `_Num_int_base`'s and
`_Num_float_base`'s as COMDATs wherever it's included (98 sections, read or not), and the first file in link order to
include it has them, after its own `.rdata` when it's included ahead of the game headers. The 1-byte ones can't be told
apart by their bytes, so lay the object's sections out in order at their alignment and compare (dat13, 2026-11-21).

The same holds for a literal that only a dynamic initialiser reads. Init_overlay.cpp's two never-read distances worked
out at startup had invented named constants (`CAM_UNUSED_DIST_1/2`) for their 3.35f and 5.85f. The original has those
two as `__real@40566666` and `__real@40bb3333` at 86ab80 and 86ab84, after the file's last string, not among its named
constants at 86a45c-86a470, and libGTASA's DWARF names no float constants in the file but `MIN_REAL_GROUND_DIST` and
`INIT_TARGET_ZM_CLOSE_IN`. Written as literals in the initialisers (`3.35f - MIN_REAL_GROUND_DIST`,
Init_overlay.cpp:139-141) they land there, with rows of their own (datH, #3687).

**A value two units read is a literal, not one unit's static (datJ, #3702).** PedIntelligence.cpp had an invented
function static `fMinCollisionDot` for 0.923f at 86cd98, but TaskGoTo.cpp's code reads the same address. Only a
COMDAT is shared that way, so it's the `__real@3f6c49ba` of Android's literal `fDot >= 0.923f`
(PedIntelligence.cpp:3286, TaskGoTo.cpp:2533). Written as the literal, it got a row of its own
(config/data/Game/Peds/PedIntelligence.csv:33). Object.cpp's 0.0225f at 866fc0 is the same case: PedFight.cpp reads
that copy too, and Object.cpp's literal (Object.cpp:1169) only needed a row (`__real@3cb851ec`).
