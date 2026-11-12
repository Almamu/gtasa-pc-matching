# Float zeroes stored from the memset's register

Family: locals

**Symptom:** a function that clears arrays with `memset`/zeroing loops (cl's `xor eax, eax; rep stosd`) and also sets
ints to 0 (from `xor edx, edx`): the original stores some `float = 0.0f` globals from eax, right after the rep stosd
blocks, where cl stores them from edx among the ints.

**Try:** write those float assignments right after the first memsets in the source: cl then stores them from eax next to
the rep stosd blocks. Placed anywhere else (after the other memsets, after the loops, chained) they go back to edx.
`CHud::ReInitialise` (588880) went from 158 bytes to 12 (2026-11-11 p2e).
