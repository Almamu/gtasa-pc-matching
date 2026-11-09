# A script flag cleared before the call it depends on

Family: flow

**Symptom:** in a `ProcessCommands` switch the original stores `mov byte ptr [esp + N], 0` into `LatestCmpFlagResult`
before (or among) a call's arguments, then `test al, al; je; mov byte ptr [esp + N], 1` after it, where Android's
`if (...) LatestCmpFlagResult = TRUE; else LatestCmpFlagResult = FALSE;` comes out as `setg`/`setne`.

**Try:** `LatestCmpFlagResult = FALSE; ...; if (...) LatestCmpFlagResult = TRUE;`. Where the original instead stores
`neg al; sbb al, al; inc al` or `setne` into the slot, keep Android's if/else (it gives the stored form, where a direct
`UpdateCompareFlag(!...)` pushes the register). Seen in `CRunningScript::ProcessCommands800To899` (825, 845, 854, 868,
870) and `ProcessCommands900To999` (906, 944, 945, 969, 970, 974 cleared first; 931, 976, 978 if/else), #66.
