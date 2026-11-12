# Memsets hoisted to the top of a one-block function

Family: order

**Symptom:** a function that is one basic block of global resets (`CHud::ReInitialise`, 588880) starts with all its
`rep stosd` memsets and a few zero stores from eax, then stores the remaining zeroes from edx in source order. The
draft wrote the memsets first (where the asm shows them) and was 2-4 instructions off: `xor eax, eax` before `xor edx,
edx`, and some float zeroings stored from eax at the wrong place. Single statement moves from that order (two greedy
rounds, ~10000 variants) never reached it.

**Cause:** cl's scheduler moves each `rep stosd` and the zero stores next to it ahead of the plain stores, so the
asm's order is not the source order. Which stores borrow the memset's eax, and which zero register is set up first,
follow where the memsets were in the source.

**Try:** write the statements in Android's order, with the PC-only ones where they belong (the help-message memsets
with the other help-message resets, the odd-job floats after `OddJob2Timer`), and let cl hoist the memsets. Search
whole block orders (place each memset group and loose zeroing among the fixed blocks) rather than moving one statement
at a time from the asm's order.
