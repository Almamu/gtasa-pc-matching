# VC6 lays out an if/else's arms in source order

Family: flow

**Symptom:** a RenderWare function built with VC6 has an if/else with its arms swapped against the original: the original
falls through into the other arm (`je` over a short `NULL` store, then a `jmp` past the long arm), where ours falls
into Android's first arm. `HAnimRead` (7c4a00) under VC6: Android's `if (!(flags & rpHANIMHIERARCHYNOMATRICES))
{ RwMalloc... } else { NULLs }`, 46 bytes off.

**Try:** write the test the other way round, with the arm the original falls into first: `if (flags &
rpHANIMHIERARCHYNOMATRICES) { NULLs } else { RwMalloc... }` matched. The same in an inlined helper:
`_rwStreamReadSingleUVAnim`'s `if (*anim) RpUVAnimAddRef(*anim); else *anim = CreateDummyAnim(name);` (Android tests
`!*anim` first) was half of `UVAnimRead` (7cbc20) matching, the other half being its two reads nested, as in
docs/symptoms/2026-11-11-2318-vc6-gives-an-early-null-return-its-own-epilogue.md.

- `RpGeometryStreamWrite` (74ced0): its morph target loop's `if (RpGeometryGetFlags(geometry) & rpGEOMETRYNATIVE)
  { FALSE, FALSE } else { verts/normals ? TRUE : FALSE }` matched, where Android's `!(... & rpGEOMETRYNATIVE)` first was
  38 bytes off; the same for the discard case first in `RwD3D9DynamicVertexBufferLock`'s draft (nrw5).
