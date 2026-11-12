# VC6 inlines an __inline function defined after its caller, and keeps its copy in source order

Family: calls

**Symptom:** a RenderWare caller matches only with a callee inlined that the SDK's object also keeps out of line, after
the caller. As a plain function VC6 calls it; `__forceinline` (or `__inline`) defined ahead of the caller inlines it
but emits the copy ahead of the caller. Seen with `_rwD3D9LightDirectionalEnable` (756260), inlined into
`_rwD3D9LightsGlobalEnable` (756070, D3D9lights.c): plain, the caller is 120 bytes off.

**Try:** `__inline` on the definition, placed after the caller as the addresses have it, with a plain declaration
ahead. VC6 inlines it into the caller above and emits the external copy after it: the caller, the copy and
`_rwD3D9LightLocalEnable` after them all match, in the original's order (FAKEMATCH #1032, as the keyword is still a
hint the original may not have had).
