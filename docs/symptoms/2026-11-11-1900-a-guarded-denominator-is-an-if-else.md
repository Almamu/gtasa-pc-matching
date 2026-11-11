# A guarded denominator is an if/else on the difference

Family: floats

**Symptom:** for `d = a - b; if (d == 0.0) d = tiny;` cl stores the difference first (`fld st(0); fst [d]; fcomp`)
where the original compares first and stores in the else arm (`fcom; jp; mov [d], const; jmp; fst [d]`), and the
registers of what follows differ.

**Try:** `if (a - b == 0.0) d = tiny; else d = a - b;` (cl computes the difference once). Both denominators of
`ProcessCommands1400To1499`'s case 1456 (48eaa0) written so took the 8976-byte function from 3691 bytes off to a match;
one alone left 46-80 bytes.
