# RenderWare near misses: SDK macros Android writes out, and PC-only statements

Family: calls

**Symptom:** a RenderWare draft built with VC6 has a call, a store or a compare sequence Android's text doesn't explain:
`RpAtomicGetWorldBoundingSphere` (749330) pushes one argument fewer to the transform and compares the three scales with a
reload of the larger one; `RpAtomicCreate` (749c50) stores the render callback, tests it and stores it again;
`RpClumpCreateSpace` (749970) clears a flag byte of the atomic between the geometry calls.

**Try:** the SDK's own macro or function for what the code does, and the PC-only statement where the bytes show one.
749330 matched with `RwV3dTransformPoint` (not `RwV3dTransformPoints(..., 1, ...)`), `RwRealMax3(x, y, z)` for the two
ternaries, and the world radius stored in each branch; 749c50 with `RpAtomicSetRenderCallBack(atomic,
AtomicDefaultRenderCallBack)`, the bounding spheres' radius set before their centres and the morph targets before the
interpolator's position and flags; 749970 with `RpAtomicSetFlags(atomic, RpAtomicGetFlags(atomic) & ~rpATOMICRENDER)`
after `RpAtomicSetGeometry`. Elsewhere in the same pass, a call result read into a local before an unrelated store
(`usageFlags` in `_rxD3D9VertexShaderDefaultBeginCallBack`, 760df0), an iterator's entry read into a local before the
callback (`RtDictStreamWrite`, 7cf490, also in the inlined `RtDictStreamGetSize`), a sum added term by term with `+=`
(`SkinGeometrySize`, 7c6be0) and a store moved into each branch (`_rwD3D9VSGetInverseWorldMatrix`, 7647b0) each gave a
full match.
