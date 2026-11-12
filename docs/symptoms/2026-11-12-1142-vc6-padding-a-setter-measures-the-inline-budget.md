# VC6: padding a setter with dead statements measures how far its callers' inline budget is off

Family: calls

**Symptom:** a RenderWare caller of a small same-file setter inlines more or fewer of its calls than the original
(docs/symptoms/2026-11-12-0735-*, 2026-11-12-0018-*), and it isn't clear whether the setter's source or the caller's
differs.

**Try:** count the calls per callee in the compiled draft for a series of probes (`state = state + 0;` repeated n
times at the top of the setter, which VC6 compiles away), in every caller at once, before looking for a natural form.
The counts move monotonically with n, so one probe size that gives every caller the original's counts points at the
setter; when the callers want different sizes, the callers' own bodies differ too. In d3d9rendst.c,
`_rwD3D9RenderStateOpen` reaches the original's 18/8/6 calls of RwD3D9SetRenderState/SetSamplerState/
SetTextureStageState at five probes and `_rwD3D9RenderStateReset` its 21/7/6 at four (with RwD3D9SetRenderState
written through RENDERSTATESETCHANGED; without it, six and five), so the setter alone isn't it. Splitting
`RenderStateChanges[NumRenderStateChanges++] = state;` in two or a pointer to the cache entry make the setter
cheaper, not dearer; an early return or an explicit `return;` at the end change little. A counter is
`objdump -dr` on the draft object, counting DISP32 relocations per function, skipping VC6's `$L` labels, which split
the listing mid-instruction.
