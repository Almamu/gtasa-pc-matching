# A float picked by a test loaded first and then replaced

Family: floats

**Symptom:** the original loads one float, tests, and on the other path drops it and loads the second (`fld [esi+48h]; jne
L; fstp st(0); fld [esi+54h]; L:`), where Android's `GetAnimFireTime(id == ANIM_WEAPON_THROW_HI)` (a `?:` inline) gives
`jne; fld [esi+54h]; jmp; fld [esi+48h]`. Seen in `CTaskSimpleThrowProjectile::ProcessPed` (`62af50`, #254). Writing the
inline as an `if` with two `return`s changed nothing.

**Try:** assign the first value, then overwrite it under the test: `float fFireTime = pWeaponInfo->GetAnimFireTime(false);
if (m_pAnim->GetAnimId() == ANIM_WEAPON_THROW_HI) fFireTime = pWeaponInfo->GetAnimFireTime(true);` matched.
