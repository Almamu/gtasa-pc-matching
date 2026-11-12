# VC6 keeps a single-call static out of line once its caller has inlined enough before it

Family: calls

**Symptom:** a static the original calls out of line from its one caller is inlined there under VC6 `/Ob2`, and padding
its body by a few statements changes nothing ([2026-11-12-0040](2026-11-12-0040-vc6-inlines-a-static-with-one-call-site-whatever-its-size.md)).
The caller's frame is bigger than the original's by the helper's locals. Seen with
`D3D9Raster24_32LinearSetFromImage` (d3d9convrt.c, 801390) in `_rwD3D9RasterSetFromImage` (8001e0).

**Try:** look for code in the caller that the original had in a helper of its own, inlined. VC6 seems to limit how
much it inlines into one caller, in source order: with the caller's 16-bit case moved into a static
`D3D9Raster16LinearSetFromImage(raster, image)` (a placeholder name, as it's inlined away and has no symbol in the SDK's
object), VC6 inlines that one and calls `D3D9Raster24_32LinearSetFromImage`. The caller's frame then came out at the
original's 0x220 (its 512-byte palette is the 16-bit helper's) and its size at the original's 0x630, where it had been
0xe95 with the 24/32-bit one inlined. The 16-bit and 24/32-bit cases then mirror each other, and the 4/8-bit case's
`D3D9RasterPalletizedSetFromImage`.

It isn't the helper's own size alone: between 120 and 200 statements of padding were needed before VC6 would stop inlining
`D3D9Raster24_32LinearSetFromImage` into the old caller, far more than any natural difference.
