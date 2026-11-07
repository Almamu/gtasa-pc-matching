# Two dot products in one loop swap their operands together

Family: floats

**Symptom:** in `CActiveOccluder::IsPointBehindOccluder`, the last product of the second dot product loads the face normal
and multiplies by the camera's x (`fld [ecx - 4]; fmul [eax]`), where the original loads the camera first. Swapping that
dot product's arguments alone changes nothing, nor does swapping the first one's alone.

**Try:** swap both, `DotProduct(Pos, FaceNormals[Face])` and `DotProduct(TheCamera.GetPosition(), FaceNormals[Face])`.
It matched (#308).
