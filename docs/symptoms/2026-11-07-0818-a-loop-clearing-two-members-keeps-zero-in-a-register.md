# A two-iteration loop clears members through a register

Family: loops

**Symptom:** the original has `xor ecx, ecx`, then two stores of `ecx` to neighbouring members, with other statements scheduled
between them, where `a[0] = a[1] = NULL` or two assignments give two `mov dword ptr [...], 0`, and everything after them takes other
registers. Seen in `CCover::AddCoverPoint` (`698f30`), 5 bytes longer without it.

**Try:** `for (Int32 C = 0; C < 2; C++) a[C] = NULL;`, which `cl` unrolls.
