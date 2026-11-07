# A 16-bit test of the model flags that isn't shared with a 32-bit one

Family: flow

**Symptom:** CEntity::HasPreRenderEffects and DoesNotCollideWithFlyers test for a tree with `mov cx, [edx + 0x12]`,
`and cx, 0x7800` and 16-bit compares, then load the flags again for the next test, with `xor ecx, ecx; mov cx`, `and ecx, 0x7800`.
The same source here shares the first `and` with the next test, which changes the registers of the whole function.

**Try:** nothing found. A uint16 local, casts, a bitfield in a union with m_flags and a second union member all gave other code.
The other atomic flag tests (CEntity::PreRenderForGlassWindow, SetModelIndexNoCreate) match in the 32-bit form from Android's header.
