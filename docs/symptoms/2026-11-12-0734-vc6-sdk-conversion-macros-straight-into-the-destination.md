# VC6: SDK conversion macros, into a local or straight into the destination

Family: floats

**Symptom:** RenderWare code that scales or unpacks a vector and stores it: the original has a 12-byte frame where VC6
has none, converts all components before storing the first (`fild x; movsx y; fmul; ...; fxch; fstp [dst]; fstp
[dst+4]`), or loads each colour channel and multiplies it by a scale on the stack where VC6 copies the scale (`fld
st(0); fmul [mem]`). Seen in `_rpD3D9VertexDeclarationInstV3dComp` (7531b0, 292 instructions) and `RepresentativeColor`
(80b490, 30).

**Try:** the SDK's macro for the conversion, written the way the original would: `RPV3DFROMVERTEXNORMAL(normal, *src);`
into an `RwV3d` local for the formats that use the components separately (gives the frame), and
`RPV3DFROMVERTEXNORMAL(*((RwV3d *)dst), *src);` straight into the vertex for FLOAT3/FLOAT4 (the struct copy goes);
`RwRGBARealScale(&ac, &Leaf->ac, scale);` for the channel products. Both matched. In RepresentativeColor the byte clamps
`(RwUInt8)((x < 255) ? x : 255)` also had to be `color->red = 255; if (red < 255) color->red = (RwUInt8)red;` (the
original stores 255 first, from a register, then the value if smaller).
