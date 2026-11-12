# VC6 inlines a static with one call site whatever its size

Family: calls

**Symptom:** a static helper the original calls out of line from a single site is inlined under VC6 `/Ob2`, and
padding its body doesn't stop it. `D3D9Raster24_32LinearSetFromImage` (d3d9convrt.c, 801390) has one caller,
`_rwD3D9RasterSetFromImage`. With 1, 4 or 16 extra statements at its top it was still inlined there and dropped.
Helpers with several call sites do respond to padding: `SkinFindNumUsedBones` (six calls) was kept out of line with one
statement more, and `D3D9DynamicVertexBufferManagerCreate` (two calls) with four
([2026-11-12-0018](2026-11-12-0018-vc6-inlines-a-helper-whose-body-is-a-few-statements-smaller.md)).

**Try:** for a single-call static, look at the caller rather than the helper. What the caller inlines before reaching
the call, or how big it is, decides it, as with `RpClumpStreamWrite`'s `RpClumpForAllLights`
([2026-11-12-0030](2026-11-12-0030-vc6-list-walk-returns-from-inside-the-loop.md)). Match the caller first.
