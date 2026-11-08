# cl reorders a float sum's terms whatever order the source has them in

Family: floats

**Symptom:** a RenderWare function whose SDK object (48 build 9044) has the game's bytes adds three or four products in an
order that changes from element to element (`a.x * b.x + a.z * b.at.x + b.up.x * a.y`, then another order for the next),
and loads the other operand of some products first. Seen in #341's `_rwD3D9MatrixMultiplyTranspose`,
`_rpD3D9SkinGenericMatrixBlend1Weight` and `_rpD3D9SkinGenericMatrixBlend1Matrix` (rpskin's `skind3d9generic.obj`).

**Try:** nothing found. Rewriting two elements' sums in the original's exact term and operand order gave byte-identical
output to the natural order: cl 13 at `/O2` puts the terms of a float sum in an order of its own. All three are drafts.
Sums whose order happens to agree (`_rpD3D9VertexShaderUpdateLightsColors`, the vertex shader matrices) match as written.
