# A store between the test and its jump

Family: order

**Symptom:** `test eax, eax; mov g, 1; je`: a store sits between a test and the jump that uses it.

**Try:** That's what comes of a store shared by both arms, and the asm can't say which way it was written. Measured on
13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. `state = 1; if (k) one(); else two();` and `if (k) { state = 1; one(); }
else { state = 1; two(); }` compile to the same bytes. They aren't the same for the frame, though: on a stack local, the
second counts as two references, as in [frame slot
references](2026-11-06-2246-slot-references-are-counted-before-merging.md).
