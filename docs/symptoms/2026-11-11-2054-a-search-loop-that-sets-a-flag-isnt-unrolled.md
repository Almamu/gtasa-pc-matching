# A search loop that sets a flag isn't unrolled, one whose index is tested after it is

Family: loops

**Symptom:** the inverse of [2026-11-10-1150](2026-11-10-1150-search-loop-break-then-test.md): the original walks a
16-entry search loop one entry at a time (`cmp byte ptr [ecx], 0ffh` / `jne`, `inc eax`, `add ecx, 4`,
`cmp eax, 10h` / `jl`), where ours is unrolled by 8 with an `inc esi` ... `add esi, 7` stub per copy, each jumping to a
`cmp esi, 10h` after the loop. Ours broke out and tested the index after the loop (`if (i < (1 << depth))`). Seen in
`_rwD3D9ImageFindFormat` (`7ffff0`, d3d9convrt.c), whose 4-bit palette search looks for an alpha other than 0xff.

**Try:** set a flag where the loop breaks and test the flag, so the index isn't used after the loop:
`for (i = 0; i < 16; i++) if (palette[i].alpha != 0xff) { paletteHasAlpha = TRUE; break; }`. The loop was no longer
unrolled and came out as the original's, and the function went from 581 bytes off to 385 (the rest is the 9044
compiler's register allocation, so it stays a draft).
