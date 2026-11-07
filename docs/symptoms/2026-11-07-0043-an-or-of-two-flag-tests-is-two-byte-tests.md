# An or of two flag tests is two byte tests

Family: flow

**Symptom:** `test ebx, 0x880` where the original has `test bl, bl; js ...; test bh, 8; je ...`, in `CCullZones::AddCullZone`.
Android's source has the one mask.

**Try:** `if ((ArgFlags & 0x80) || (ArgFlags & 0x800))`. In `CCullZones::Update`, the same way, the order of
`!bMilitaryZonesDisabled && (CurrentFlags_Player & 0x1000)` set which test came first, and that the flag is loaded before the
result's stored, against Android's order.
