# A random range with constant bounds folds to a negated span

Family: floats

**Symptom:** an inlined random number comes out as `mov ecx, 117h; sub ecx, eax` after `fmul dword ptr [__real@c1000000]`
(-8.0) and `__ftol2`, that is `279 - ftol(num * -8)`, where the source looks like it adds `num * 8`. Seen in
`CTaskComplexGangLeader::GetRandomGangAmbientAnim` (`65e730`) and its inlined copies in `CTaskComplexSignalAtPed::CreateNextSubTask`,
`CTaskGangHasslePed::ControlSubTask` and `CTaskComplexStareAtPed::ControlSubTask` (#259).

**Try:** nothing: it's what `General.h`'s `CGeneral::GetRandomNumberInRange(int32, int32)`, Android's
`min + (int32)(num * (max - min))`, gives with constant bounds. `ANIM_GANG_TALK_A + CGeneral::GetRandomNumberInRange(0, 8)`
matched as written. With bounds read from members (`CTaskGangHasslePed::CreateFirstSubTask`, `664380`) the same inline gives
`sub edi, ebx` for `max - min`, the multiply, `__ftol2` and `add eax, ebx`. So a negated span in the asm doesn't by itself mean
another form of the function: check whether the bounds are constants first (see the `CClouds::VolumetricClouds_Create` row in
`calls`, which leaves that open).

In `CEventDamage::ComputeDamageAnim` (`4b3fc0`) only the first arm (`UPPERARM_L`) folds this way, to
`0xab - ftol(num * -3.0)`, while the next four arms, written the same way, call the out-of-line copy at `407180`. The
function is still a `NONMATCHING` draft, so it's open whether that's an inline budget running out after the first
expansion or a different source form for that arm.
