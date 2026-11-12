# A float cast moves a product's store ahead of the next instruction

Family: floats

**Symptom:** the same instructions as the original's, but one x87 store of a `float * constant` product is scheduled one
place later in ours: `lea ecx, [this]` before `fstp dword ptr [esp]` for a float argument, `fadd` before the copy of a
vector's other two members, or `xor ecx, ecx` (a byte argument's zero-extension) before the `fstp` of a member.

**Try:** brackets round the product or Android's DEGTORAD macro (see 2026-11-12-1331): the cast, `(float)(x * c)`,
only worked through its brackets, and every cast below has been replaced that way. Seen three times in script4.cpp (#66): `ProcessCommands800To899`'s ROTATE_OBJECT
(`SetRotateZ((float)(temp_float * (PI / 180.0f)))`, 481300), and `ProcessCommands900To999`'s ADD_TO_OBJECT_VELOCITY (only
the x member's `+= (float)(NewX / 50.0f)`) and DRAW_SPRITE/DRAW_RECT (only `ScriptRectMinX`), 483bd0. Locals, other
constant forms and operand orders changed nothing or moved the frame.

Also seen for a sum or difference passed as `CAESound::Initialise`'s volume, where the original's `mov edx, esp` (for
the `CVector` argument's copy) comes before the `fstp [esp + 0xc]`: `(float)(fEventVolume - 2.0f)` twice in
`CAEVehicleAudioEntity::AddAudioEvent(int, float)` (`4f6420`) and `(float)(fEventVolume + fBonnetVolume)` in
`AddAudioEvent(int, CEntity *)` (`4f7580`, a draft until then), FAKEMATCH #1276 (#137). A local for the difference moved
the frame, and `float(...)`, `- 2.0` and `+ -2.0f` changed nothing.
