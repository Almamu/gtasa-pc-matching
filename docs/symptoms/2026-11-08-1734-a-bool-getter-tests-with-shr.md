# A bit read as shr and test 1 is a bool getter, not the bitfield

Family: order

**Symptom:** the original tests a flag bit as `mov ecx, eax; shr ecx, 1; test cl, 1` (or `mov edx, [eax+18h]; shr edx, 1;
test dl, 1`) where reading the bitfield or masking it gives `test al, 2` / `test byte ptr [eax+18h], 2`.

**Try:** an inline returning `bool`: `GetCollisionProcessed()` (Android declares it in Entity.h; added there inline) for
`m_nFlags.bCollisionProcessed`, and `IsWeaponFlagSet(WEAPONINFO_AIMWITHARM)` for the weapon flag, in
`CPed::ProcessEntityCollision` (5e2530, #23).
