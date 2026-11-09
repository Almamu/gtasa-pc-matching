# An else arm's call inlined at weighted 72, where the original calls it

Family: calls

**Symptom:** in `CPlayerPed::ProcessControl` (`60ea90`) the original inlines `HandleSprintEnergy(false, 0.3f)` for
`PEDMOVE_RUN` and calls `HandleSprintEnergy(false, 1.0f)` once, shared by the NONE case and every other state. Every
if/else chain (`if (NONE) ... else if (RUN || SPRINT) { if (RUN) ... } else ...`, in any order or nesting) gave the
right compares, but the logging compiler showed the else arm's call at `weighted=72` (inlT is 74), so it was inlined.
A switch gives its `default` 37 to 46 and a case with an `if` 124, and `case RUN: case SPRINT:` sharing a label turns the
`cmp 6; je; cmp 7; jne` into a range test (`cmp 5; jle; cmp 7; jg`). Weights don't change with what else the caller
inlines: they come from where the call sits (unconditional 26, under one `if` 32, in the `then` of an `||` 28, in the
`else` of an `||` 46, for a callee whose `early` is 23).

**Try:** one more test on the arm, even one that can't fail, takes its call from 72 to 124. Here
`switch { default: if (RUN || SPRINT) { if (RUN) ... } else if (state != SPRINT) HSE(1.0f); break; case NONE: ... }`
matched: the extra test keeps the call out of line, and with the NONE case after the default in the source cl merges the
two 1.0 calls into the NONE block's copy, as the original lays them out. It's FAKEMATCH #1208. To read the weights, run
`logging-cl.py` on the file and `grep 'caller <Class>::<Function>' | grep <callee>`; to tell call sites of one callee apart,
swap one site's callee for another function for a moment.
