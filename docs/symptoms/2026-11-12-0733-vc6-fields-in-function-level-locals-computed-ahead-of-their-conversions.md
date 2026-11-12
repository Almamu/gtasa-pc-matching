# VC6: fields held in function-level locals are all computed ahead of their conversions

Family: locals

**Symptom:** a RenderWare case that unpacks several bit fields and converts each to float: the original masks every
field into a register (eax, ecx, edx) before the first `fild`, and with three fields keeps the unsigned conversions'
zero high word in esi, pushed ahead of the whole switch; VC6 masks each field just before its own `fild` (and has no
esi). Seen in the UDEC3 cases of `_rpD3D9VertexDeclarationUnInstV2d` (7555e0, 43 bytes) and `UnInstV3d` (7551f0, 89
instructions, where every other case differed only through the esi push).

**Try:** declare the fields as function-level locals (`RwUInt32 x, y, z;` at the top of the function) and assign them in
the case, each read from the source: `x = *((const RwUInt32 *)src) & 0x3ff; y = (*((const RwUInt32 *)src) >> 10) &
0x3ff; ...; dst->x = (RwReal)x;`. That matched both functions; the same locals declared in the case's block, a single
`value` local (at the top or in the block), a temporary vector or a bitfield struct don't.
