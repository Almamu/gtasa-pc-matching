# A lea nothing uses is an inline getter's this

Family: calls

**Symptom:** the original has `lea eax, [edi + eax + 5a0h]` right after `mov edx, [edi + eax + 5a0h]`, with eax overwritten before it's used, and then other registers across the whole function (CDarkel::StartFrenzy).

**Try:** read the member through its inline getter, `m_WeaponSlots[n].GetWeaponType()` rather than `.m_eWeaponType`. The address of the object stays behind as a dead lea, and that changed the register allocation of the whole function here, which then matched.
