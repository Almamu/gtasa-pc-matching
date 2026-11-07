# A null test of `GetWeapon()` that Android doesn't have

Family: game

**Symptom:** after `lea esi, [edx + eax + 05A0h]` (the address of `m_WeaponSlots[m_nCurrentWeapon]`, from `CPed::GetWeapon`)
comes `test esi, esi` and a branch to the end, in `CAEPedWeaponAudioEntity::AddAudioEvent` (`4e69f0`) and `Service`
(`4e6ae0`, `test ecx, ecx` before `cmp dword ptr [ecx], 025h`). Android's code uses the pointer without testing it, and
compiled as it is, the test and the bytes after it are missing.

**Try:** test it in the source: `if (pWeapon) { switch ... }` in `AddAudioEvent` and `if (pWeapon && pWeapon->m_eWeaponType ==
WEAPONTYPE_FLAMETHROWER)` in `Service`. Both matched (#126). `cl` doesn't drop the test of an array element's address, so a
test like this one is in the source.
