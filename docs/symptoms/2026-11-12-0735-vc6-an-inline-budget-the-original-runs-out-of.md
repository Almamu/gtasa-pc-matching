# VC6: the original runs out of inline budget part-way through a long run of setter calls

Family: calls

**Symptom:** a RenderWare function made of dozens of calls to small same-file setters: under `/Ob2` VC6 inlines every
call, where the original inlines the first ones and calls the rest. `_rwD3D9RenderStateOpen` (7fcac0) has 34
`RwD3D9SetRenderState` calls; the original inlines the first 16 and calls the other 18, calls 8 of the 9
`RwD3D9SetSamplerState` and all 6 `RwD3D9SetTextureStageState` (0x640 bytes; VC6: 0x737). `_rwD3D9RenderStateReset`
(7fd100) and `_rwD3D9RWSetRenderState` (7fe420) are the same.

**Try:** not solved. `#pragma auto_inline(off)` round the setters gives no inlining at all (0x3c6 bytes), so the setters
are inlinable in the original too and only the budget differs: look for a source form of the setters or of the caller
that costs more (a larger body, more statements) before reaching for pragmas.
