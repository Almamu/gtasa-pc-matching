# VC10 reads the matrix pointer twice through the pointer it was cast from

Family: locals

**Symptom:** an inlined `GetPosition()` comes out as `mov eax, [ecx + 0x14]` / `test eax, eax` / `je` in VC10, where
Steam's has `cmp dword ptr [ecx + 0x14], 0` / `je` and then `mov eax, [ecx + 0x14]` again, with every offset after it
moved. In `FireOneInstantHitRound` (73af00, Steam's 770fe0) the position was read through `pHitPed`, a `CPed *` copy of
`pHitEntity` made a line before (Android's form).

**Try:** read it through the pointer it was cast from: `CVector vecTarget = pHitEntity->GetPosition();`. VC10's side
went from 363 bytes to 50; cl 13's bytes didn't change either way, so only VC10 tells the two apart.
