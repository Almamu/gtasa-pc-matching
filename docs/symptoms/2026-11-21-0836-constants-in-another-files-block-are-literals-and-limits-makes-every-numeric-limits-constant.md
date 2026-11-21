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
