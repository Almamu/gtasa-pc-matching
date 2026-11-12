# Under VC6, a base and index the other way round don't follow the sum's source form

Family: order

**Symptom:** in a RenderWare draft built with VC6, a plugin-offset access comes out with base and index the other way
round from the original (`mov eax, [eax + ecx]` for `[ecx + eax]`), with the same registers loaded from the same
globals: `RASTEREXTFROMRASTER(zTopRaster)` in `_rwD3D9CameraClear` (7f7730), `*MATFXMATERIALGETDATA(material)` in
`_rpMatFXD3D9AtomicMatFXBumpMapRender` (814460), `RWTEXTUREGLOBAL(texDictList)` in `_rwTextureOpen` (7f3ea0, where the
registers are also loaded the other way round).

**Try:** nothing at the access itself: writing the sum the other way round (`offset + (RwUInt8 *)p`, in the macro or at
the site), as a subscript (`&((RwUInt8 *)p)[offset]` either way round), through a local for the pointer or the
material, with an unsigned offset, or the list's two stores split, all compile to the same bytes. VC6 picks the order
from its own register state, so it changes only with the rest of the function (registers, frame); treat it as a
consequence of the other differences, not a lead. For cl 13 game code the leads are a counter of the loop's own
(`2026-11-12-0315-*`) or, as in `CShadows::CastShadowEntityXY` (7086b0), how the element is reached: a reference to
the plane (`CColTrianglePlane &plane = pColData->m_pTrianglePlaneArray[Tri];`, as the triangle already was) took that
draft from 2084 bytes to 488. Scanner for these swaps over every draft: `/home/owner/.cache/gtasa-pc/helpers/bixscan.py`.
