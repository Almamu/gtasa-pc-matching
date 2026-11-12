# VC6 reassociates a signed chain of ORs, and keeps an unsigned one in source order

Family: expressions

**Symptom:** a function returns bytes masked, shifted and ORed together, and under VC6 `/O2 /G5 /Ob2` its loads and
ORs come in another order than the original's. No order of the operands changes it (all 24 for
`D3D9ConvR8G8B8A8ToA8R3G3B2`, 800a10, every one 18 bytes off), nor does a cast of the whole chain, `return (RwUInt32)(...)`.
The original takes the bytes in source order and folds shared shifts (`((alpha & 0xf0) << 4 | (red & 0xf0)) << 4`).

**Seen:** d3d9convrt.c's `D3D9ConvR8G8B8A8ToA4R4G4B4` (8009d0), `D3D9ConvR8G8B8A8ToA8R3G3B2` (800a10) and
`D3D9ConvR8G8B8A8ToR4G4B4` (800a40), #1891.

**Why:** the `RwUInt8` fields promote to `int`, so the chain is signed and VC6 reorders its terms. Made unsigned, VC6
keeps the source's order: for A8R3G3B2 each byte cast to `RwUInt32`, unsigned masks (`0xe0U`) and only the first byte
cast all match. Assigning the signed chain to a `RwUInt32` local before returning it happened to match too (the old
FAKEMATCH form).

**Try:** cast each byte to `RwUInt32` before masking and shifting. It's the SDK's own form for packing an `RwRGBA`
(`RxObjSpace3DVertexSetPreLitColor` and `RwIm2DVertexSetIntRGBA` in the d3d9 headers), so it isn't a FAKEMATCH.
