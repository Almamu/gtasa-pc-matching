# A store next to a case's compare-flag tail decides which tails cl merges

Family: flow

**Symptom:** in a big `ProcessCommands` switch, the `LatestCmpFlagResult = TRUE; UpdateCompareFlag(...); return 0;`
tails of several cases are cross-jumped into other cases' copies in another pattern than the original's (a case keeps
its own tail where the original jumps into a later one's, or the other way round), shifting everything after.

**Try:** look at the statement just before the flag's `= TRUE` in each case with that tail: if it sits between the
`mov byte ptr [esp + N], 1` and the tail in one version but not the other, the tails stop being identical. In
`CRunningScript::ProcessCommands2000To2099`'s HAS_OBJECT_BEEN_PHOTOGRAPHED (472310, #60) the original sets the flag
before clearing `bHasBeenPhotographed`; Android's order made IS_THIS_MODEL_A_BOAT's tail merge into it and moved four
other merges.
