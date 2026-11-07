# CWeaponInfo's flags are read through an inline returning bool

Family: classes

**Symptom:** a flag test on `CWeaponInfo::m_nFlags` is `mov edx, [eax + 18h]; shr edx, 1; test dl, 1` in the original, or, with two
of them together, the first `test` is on `cl` and the shift's still there. `m_nFlags & WEAPONINFO_AIMWITHARM` gives `mov cl, [eax +
18h]; test bl, cl`, with `mov bl, 2` shared by both tests, and so do `(UInt32)m_nFlags >> 1 & 1` and a plain bit-field read in an `if`.

**Try:** declare the low flags as bit-fields in a union with `m_nFlags`, and read them through an inline, `bool GetAimWithArm() {
return bAimWithArm; }`. Going through the `bool` keeps the shift. `(m_nFlags >> 1) & 1` in an inline gives `sar`, so the type is
unsigned. Seen in `CPlayerPed::DoesPlayerWantNewWeapon`, `CanIKReachThisTarget` and `MakeChangesForNewWeapon`. Bit 0 comes out as
`test byte ptr [edi + 18h], 1`, as there's nothing to shift.
