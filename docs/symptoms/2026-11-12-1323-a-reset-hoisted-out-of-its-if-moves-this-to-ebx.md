# A reset hoisted out of the `if` that uses it moves the whole function's registers

Family: locals

**Symptom:** the code is the original's instruction for instruction, but `this` stays in ecx and ebx is saved late, where
the original moves `this` to ebx in the prologue and keeps it there (CTaskComplexFollowPatrolRoute::CreateFirstSubTask,
670e20, 464 bytes; Android resets `fMinDist = FLT_MAX;` as the first statement of `if (-1 == iBestProgress) { ... }`).

**Try:** move such a reset in front of the `if`, as a store that is dead on the path that skips it
(`fMinDist = FLT_MAX; if (-1 == iBestProgress) { for ... }`): 670e20 matched. Found by the `hoist` generator of
`helpers/gp3a/sv.py`, which tries this for every arm's first assignment.
