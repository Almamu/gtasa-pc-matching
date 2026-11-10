# A first case that jumps to a block at the end is the else of a negated if

Family: flow

**Symptom:** the original tests a flag first (`cmp byte ptr [edi + 9], bl; jne <end>`) and jumps to a block at the end of
the function, which a later test of the chain jumps to as well (`test ah, 1; jne <end>`), so the block is there once.
Android's `if (flag) {X} else if (a) {...} else if (b) {X} else {...}` puts the first X inline with its own `ret`. Seen in
`CPedDamageResponseCalculator::ComputeWillKillPed` (`4b3210`, #36), where X is the killed response.

**Try:** negate the first test and move X to its else: `if (!flag) { if (a) {...} else if (b) {X} else {...} } else {X}`.
cl lays the else out last and merges the two copies of X there. The later test still has to give the original's mask:
here that was `!(health - damage >= 1.0f)` for `test ah, 1; jne`, as decompiling.md's x87 table says.
