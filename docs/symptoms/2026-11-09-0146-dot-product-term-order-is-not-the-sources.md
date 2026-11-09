# A dot product's term order doesn't follow the source

Family: floats

**Symptom:** in an unrolled loop over a ped's twelve collision spheres, the original adds a dot product's three
products in another order than ours (z, x, y where ours gives y, z, x, or the first two swapped), copy after copy:
CCamera::ImproveNearClip (516b20) and GetNearestDistanceOfPedSphereToCameraNearClip (50d590).

**Try:** not the source's term order: in ImproveNearClip cl gave byte-identical code for all six orders of the products
written out by hand and for DotProduct either way round, so cl picks the order itself. Indexing m_pSphereArray directly,
a reference to the sphere and reading Front through TheCamera didn't change it either. In GetNearestDistance, taking
`- planeD` out into a statement of its own (`pdtp -= planeD;`) fixed one copy of six. Both are drafts; the same
difference keeps Find3rdPersonCamTargetVector and Process_Cam_TwoPlayer_Separate_Cars drafts.
