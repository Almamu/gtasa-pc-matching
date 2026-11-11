# A `GetModelInfo` call per test keeps each flag test's own load of `m_flags`

Family: locals

**Symptom:** two inlined flag getters of the same model info share one load of `m_flags` in yours (`movzx eax, word ptr
[eax + 12h]`, then `mov ecx, eax` and 32-bit masks), where the original loads the flags again for each test, the first
one 16-bit (`mov ax, [ecx + 12h]; and ax, 7800h; cmp ax, 800h`), with the model pointer itself loaded once. Seen in
`CEntity::HasPreRenderEffects` (532b70, the tree test against the crane test's `movzx`) and
`CEntity::DoesNotCollideWithFlyers` (532d40, the tree test against `xor eax, eax; mov ax, [ecx + 12h]; shr eax, 0Ah;
and al, 1`). Both drafts had one local, `CAtomicModelInfo *pModel = (CAtomicModelInfo *)CModelInfo::GetModelInfo(m_nModelIndex);`,
and a uint16 local, casts, a bitfield and a union for `m_flags` didn't help (the drafts' comments).

**Try:** Android's form, a `CModelInfo::GetModelInfo(m_nModelIndex)` for each getter. cl still keeps the pointer in one
register, but not the flags: both matched (#4). `HasPreRenderEffects` with Android's `||` of the two, or as two `if`s.
`DoesNotCollideWithFlyers` needed `if (...GetIsAnyTree()) return true; return ...GetDontCollideWithFlyer();`: Android's
`return a || b;` was 17 bytes off. A bitfield for the flyer bit, read through a cast pointer, matched as well, which is
what pointed at the load being shared; it isn't needed, as cl turns `m_flags & 0x400` returned as a bool into the same
`shr` and `and`.
