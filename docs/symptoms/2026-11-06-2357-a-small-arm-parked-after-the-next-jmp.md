# A two-instruction arm parked after a later `jmp` is a merged tail

Family: flow

**Symptom:** the original has `fld K1`, then `fmul st(1)` and the rest, and much further down, just after some unrelated
`jmp`, a lone `fld K2 / jmp` back to that `fmul`. Ours has both constants together, `fld K1 / jmp L / fld K2 / L:`, whether it's
a ternary, an if/else on a float local or an inline with two returns. Seen in `CDoor::Process` (`6f4040`).

**Try:** write the whole statement in both arms, with the constant first: `if (c) x += K2 * v; else x += K1 * v;`. The constant
on the left is what gives `fld K / fmul st(1)` instead of `fmul K`, and with that the arms' tails are the same and get merged, which
leaves the short arm to be moved as an else is. The arm that falls through in the original has to be the first in the source.
