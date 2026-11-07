# PC calls an out-of-line CPlaceable::TransformIntoWorldSpace

Family: calls

**Symptom:** a call to `?transformFromObjectSpace@CPlaceable@@QAEPAVRwV3D@@PAV2@PAV2@@Z` (`5334f0`, `ret 8`), with the result
and an effect's position pushed and the entity in `ecx`. That label isn't Android's, so the name check fails. Its body is
Android's inline `void TransformIntoWorldSpace(RwV3d &result, const RwV3d &vec) const` (`*m_pMat * vec`, else
`TransformPoint`), and it sits among `Entity.cpp`'s used inlines.

**Try:** the label is renamed to `_ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_` across `asm/` (15 files, #291), and
`Placeable.h` has Android's inline body: `cl` doesn't inline it into `CEntity::ProcessLightsForEntity`, which calls the copy
and matched.
