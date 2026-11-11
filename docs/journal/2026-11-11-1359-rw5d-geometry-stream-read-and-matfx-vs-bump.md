# RpGeometryStreamRead and the vertex shader bump map pass

## Done

- `RpGeometryStreamRead` (`74d190`, #338) is written and a draft. It was the last of bageomet.c still in asm.
- `_rpMatFXD3D9VertexShaderAtomicBumpMapRender` (`8172f0`, #341) is written and a draft, 8 bytes of branches off
  (one load's place, which is also what keeps `_rpMatFXD3D9AtomicMatFXBumpMapRender` a draft).

## Learned

- The SDK compiler's inlining isn't cl's: it inlines a function's source, leaving its calls out of line, where cl
  inlines a callee with its own inlining already done. `#pragma inline_depth` can't separate the two (symptoms file).
  That's what keeps `RpGeometryStreamRead` and `MatFXMaterialCopy` far off. The original also keeps four copies of the
  geometry's destroy where cl merges every identical one.
- A chained assignment from the last entry down gets the original's `fld`/`fst` copy of a float (symptoms file).
- Copying an argument to a local (#563's trick) got the original's frame in both.

## Next

- `_rpMatFXD3D9VertexShaderAtomicEnvRender` and `DualRender` (`816310`, `816a80`) are likely to look like the bump map
  pass and are still in asm.
