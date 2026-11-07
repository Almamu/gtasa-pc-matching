# A local const can be a static in .data here

Family: floats

**Symptom:** the original's `fmul dword ptr [8d24e0h]` loads from `.data`, not `.rdata`, and the operands of `fdivr` come out
swapped, where Android has `const float SCOPE_SHOTGUN_MULT = 1.0f;` and folds it. Three floats sit together at `8d24e0`, in
`CPlayerPed::GetWeaponRadiusOnScreen`, with the values of Android's three consts.

**Try:** make them `static float` in the same place, keeping Android's names. Dividing a constant by a member also needed Android's
getter, `0.5f / pWeaponInfo->GetAccuracy()`, and not the member itself: with the member `cl` loads the constant first and `fdiv`s,
and with the getter it's `fld [eax + 38h]; fdivr 0.5`.
