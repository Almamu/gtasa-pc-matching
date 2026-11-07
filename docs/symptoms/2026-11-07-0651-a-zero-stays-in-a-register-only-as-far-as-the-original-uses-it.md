# The original's zero leaves its register part way through a function

Family: locals

**Symptom:** in `CHeli::ProcessControl` the original does `xor ebp, ebp` after the first call, uses ebp for every zero down to
the choice of a target pointer, puts the target in ebp, and from there on compares pointers with `test r, r`. Ours keeps the
zero in a register of its own for the whole function, `cmp r, edi`, which takes a register from the rest and moves much of it.

**Try:** unsolved, and the function is a draft. Declaring the target with `= NULL` at the top of the function kept the zero in
edi. The original has no store to the target's stack slot before the choice, so it wasn't initialised there.
