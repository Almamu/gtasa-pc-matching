# VC6: where a statement sits decides pointer steps, zero registers and CSE

Family: order

**Symptom:** RenderWare drafts whose registers, a pointer's `add reg, n` or a zero register differ, with every
instruction otherwise the original's, where expression forms (brackets, operand order) change nothing. Seen in
bameshop.c, baresour.c, linear.c and d3d9vertexdeclaration.c.

**Try:** move whole statements, not expressions. Fixes that matched (each in a batch of whole-function variants): the
pointer step before a call (`meshEl++` before `RwFree`, TriStripMeshGenerate); `lastMat = ...; numMats++;` in that
order; a list initialised again at the end of each arm instead of once after the if/else, and the second global read
first (`_rwResourcesPurge`); copying a buffer before working out the values that use it, with a duplicate value
assigned in a chain (`uvInv[3] = uvInv[2] = -uvStart[2] * invDet;`) so VC6 shares and factors it
(`RpUVAnimLinearKeyFrameMulRecip`); a fixed-size array of lists initialised element by element rather than in a loop,
`edge = next;` before `test` is taken from it, `bestDir = j;` before `bestLength = length;`, `curr = polygon;` before
`prev = NULL;` (`RpTriStripMeshQuick`); locals left uninitialised where the original never stores their `NULL` (frees
the zero register), copies at fixed offsets then one step (`indices[0] = ...; indices[1] = ...; indices += 2;`) and
`if (winding && curr == end)` (`_rpTriStripMeshCreateOutput`); a remainder stored after the values it is made from
(InstWeights' SHORT4N cases).
