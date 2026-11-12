# A `mov` between two counters means the shift loop has a counter of its own

Family: locals

**Symptom:** a search loop finds an index, and a second loop shifts the array down from there with struct copies
(`rep movsd`). The original keeps the found index in edi (or esi) during the search and has a `mov edx, edi` just before
the shift loop, which then counts in edx; cl, with one variable for both, can't give it edi or esi (the `rep movsd`
needs them), so it takes another register for the whole function and something else gets spilled.
`CMessages::ClearThisBigPrint` (69ebe0) spilled RowIndex to the stack (frame 8 bytes where the original's is 4, 330
bytes off), `CMessages::ClearThisPrint` (69ea30) kept Index in ebp and pText on the stack (296 bytes off). The
allocator log shows the spilled variable split into ranges of negative weight (`memory`), and the shared index
coloured early with only `edx ebx ebp` free.

**Try:** shift with a second variable copied from the first (`CopyIndex = Index; while (CopyIndex < 7 && ...)`, the
variable the function already uses for the other arm's shift). Both functions matched with that, ClearThisPrint at once;
ClearThisBigPrint also needed its four flags and indexes reset in ClearThisPrint's order (bAStringHasBeenCleared,
bStringsMatch, RowIndex, Index) and `Index = 0;` ahead of `RowIndex++;`, which the original's `xor edi, edi; inc edx`
shows. A register-to-register `mov` of a counter just before a loop is worth reading as a copy in the source, not as
something the allocator did.
