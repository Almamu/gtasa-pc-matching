# Script compares go straight to UpdateCompareFlag

Family: flow

**Symptom:** in a `ProcessCommands` switch the original ends each IS_..._GREATER_THAN case with `setg dl; mov ecx, esi;
push edx; call UpdateCompareFlag`, and ours stores the flag to a stack slot and jumps to one shared `mov eax, [esp + N];
push eax; call` tail, shortening the function.

**Try:** pass the comparison itself, `UpdateCompareFlag(*pGlobalVar > ScriptParams[0]);`, where Android goes through
`LatestCmpFlagResult` with an `if`/`else`. Cases where the original does keep the flag in its slot
(`mov byte ptr [esp + 0x10], 1` before the shared push) want the local. Seen in
`CRunningScript::ProcessCommands1200To1299` (48b590, #68), commands 1200 to 1207.
