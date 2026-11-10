# A loop counter cleared at its declaration moves a callee-saved push past the early returns

Family: locals

**Symptom:** the original saves `edi` only after a function's early returns (`push edi` just before the first call
inside the `if`, and a `pop edi` on the returns from inside it), and clears it (`xor edi, edi`) right after that first
call, long before the loop that uses it as its counter. Ours pushes `edi` in the prologue and clears it just before
the loop. Seen in `CVehicle::DoSunGlare` (6dd6f0, #22), with Android's `Int32 TranglesDone;` and
`for (TranglesDone = 0; ...)`.

**Try:** give the counter its 0 where it's declared, at the top of the block: `Int32 TranglesDone = 0, PointsNotShared;`
with `for (; TranglesDone <= ...; TranglesDone += 2)`, or a `TranglesDone = 0;` statement there. Both moved the push
and the clear to where the original has them, and nothing else changed.
