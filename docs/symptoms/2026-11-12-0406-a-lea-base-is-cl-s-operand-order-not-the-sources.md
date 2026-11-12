# A lea's base and index follow cl's own operand order, not the source's

Family: order

**Symptom:** a sum of a call's result and a local comes out as `lea eax, [eax + edi - 36h]` where the original has
`[edi + eax - 36h]` (`CPlayerPed::ProcessAnimGroups`, 6098f0), and no order of the sum, bracketing, cast, separate
statement or local for the call's result changes it.

**Seen:** in small files compiled with the logging copy of cl at `/O2` (it only logs inlining, so the test files are what
show it), `x + g() - 54` with `x` a local always put the call's result in the base, whether `x` was a parameter, set in
branches, copied from another local, a member, a ternary or an inline's parameter. Two named locals put the one defined
later in the base, whatever their declaration order. Two call results (`h(a) + g() + 2`) are the only case seen to give
the other register the base: the first call's result, kept across the second call. So when the original's base is the
local, it wasn't a plain local at that add in its source, or the call's result was in a local defined earlier.
`CTaskComplexFollowNodeRoute::CalcGoToTaskType` (66ebe0) is the same kind of one-byte draft. PR #1917's fix (one loop given
its own counter) is the place to start on loops; neither draft moved with it.
