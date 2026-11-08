# A loop bound compared with jle is a <= test

Family: loops

**Symptom:** the original ends a loop with `cmp edi, 0x1f; jle`, where Android's `i < PEDTYPE_LAST_PEDTYPE` (32) gives
`cmp edi, 0x20; jl`.

**Try:** `i <= PEDTYPE_MISSION8`, the last value. cl keeps the comparison as written. Seen in both ped type loops of
`CMissionCleanup::Process` (468560, #57).
