# A float cast moves a product's store ahead of the next instruction

Family: floats

**Symptom:** the same instructions as the original's, but one x87 store of a `float * constant` product is scheduled one
place later in ours: `lea ecx, [this]` before `fstp dword ptr [esp]` for a float argument, `fadd` before the copy of a
vector's other two members, or `xor ecx, ecx` (a byte argument's zero-extension) before the `fstp` of a member.

**Try:** cast the product, `(float)(x * c)`, a no-op that keeps it the original's order. It's a FAKEMATCH (#1103): no
natural form has been found. Seen three times in script4.cpp (#66): `ProcessCommands800To899`'s ROTATE_OBJECT
(`SetRotateZ((float)(temp_float * (PI / 180.0f)))`, 481300), and `ProcessCommands900To999`'s ADD_TO_OBJECT_VELOCITY (only
the x member's `+= (float)(NewX / 50.0f)`) and DRAW_SPRITE/DRAW_RECT (only `ScriptRectMinX`), 483bd0. Locals, other
constant forms and operand orders changed nothing or moved the frame.
