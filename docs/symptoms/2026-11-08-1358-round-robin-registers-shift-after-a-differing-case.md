# One case's extra temporary shifts the registers of every case after it

Family: locals

**Symptom:** in a big `ProcessCommands` switch, otherwise identical cases use other scratch registers from some point on,
in a fixed rotation: where the original has `ecx` ours has `eax`, where it has `edx` ours has `ecx`, and `eax` for `edx`.
Tails that the original keeps apart then merge in ours (or the reverse), as a shared `mov [ScriptParams], eax; push 1;
call StoreParameters` tail only takes cases whose value is in the same register. In
`CRunningScript::ProcessCommands1600To1699` (493fe0, #70) it started at the effect commands, which pushed the type
argument of `GetActualScriptThingIndex(CollectNextParameterWithoutIncreasingPC(), 1)` before the call, where the original
calls first.

**Try:** fix the first case where the registers go off, not the later ones. Reading the parameter into a variable first
(`FXSystemIndex = CollectNextParameterWithoutIncreasingPC(); ActualIndex = GetActualScriptThingIndex(FXSystemIndex, 1);`,
as script2's blip commands do) put every later case back on the original's registers and tails; in
`ProcessCommands1700To1799` (496e00) the same happened after `LatestCmpFlagResult = FALSE; if (...)
LatestCmpFlagResult = TRUE;` replaced an `if`/`else` that set it both ways.
