# A flag bit tested with shr is an inline flag test

Family: data

**Symptom:** the original tests one bit of a flags word as `mov edx, [eax + 18h]; shr edx, 0Dh; test dl, 1; jne`, where a
bitfield (`pWeaponInfo->bCrouchFire`) gives the shorter `mov ecx, [eax + 18h]; test ch, 20h; jne`. Seen in
`CTaskSimpleDuck::CanPedDuck` (692610, #266), 4 bytes longer in the original.

**Try:** the class's inline flag test, as Android has it: `pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_CROUCHFIRE)`, whose
body is `return (m_nFlags & flag) != 0;`. It matched. The `bool` it returns is what turns the `and` into a shift and a
test of the low bit. `CPedIK::IsFlagSet(0x10)` in `IKChainManager_c::CanAcceptLookAt` gives the same `shr eax, 4; test al, 1`.
