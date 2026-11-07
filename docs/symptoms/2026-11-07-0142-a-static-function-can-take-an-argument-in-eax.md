# A static function can take an argument in eax

Family: calls

**Symptom:** the asm calls a function with `mov eax, dword ptr [esp + 0x48]`, one `push` and `add esp, 4`, and the function
reads `eax` on entry, as `sub_4d1680` and `sub_4d1570` do. It looks hand-written, or built with whole-program optimisation.

**Try:** nothing special: declare it `static` and take the address of no copy of it. `cl` at `/O2` moved `pData` to `eax` by
itself in `FrameUpdateCallBackWithVelocityExtractionSkinned` and `pAnimBlendUpdateData` in `RpAnimBlendNodeUpdateKeyframes`,
with the same parameters as Android. Look for the arguments with no `push` to get their order right.
