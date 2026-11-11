# FromSubtract sets the term order of the dot product or squares that read the difference

Family: floats

**Symptom:** an inlined `DotProduct(a - b, v)` or `(a - b).MagnitudeSqr()` sums its terms in an order no written order of
the header's `x + y + z` gives (z before y, say), and the source has the sum written out by hand in some odd order to get
it. Seen in `CEntity::ProcessLightsForEntity` (6fc7a0, #733, Android's `DotProduct(TheCamera.GetPosition() - Pos,
DirR)`, 4 bytes off), `CAutomobile::ScanForCrimes` (6adff0, #891, Android's `Dist.MagnitudeSqr()`, 4 bytes off) and
`CTaskComplexFleePoint::CreateNextSubTask` (65d150, #873).

**Try:** the difference into a local through `FromSubtract`, then Android's call: `CVector ToCam;
ToCam.FromSubtract(TheCamera.GetPosition(), Pos); if (DotProduct(ToCam, DirR) < 0.0f)` and `CVector Dist;
Dist.FromSubtract(a, b); if (Dist.MagnitudeSqr() < ...)` matched, with either operand first in the dot product. It
didn't close `CColSphere::IntersectRay` (40ff20, 18 bytes worse), `CPedGeometryAnalyser::LiesInsideBoundingBox` (5f3880)
or `IsEntityBlockingTarget` (5f3970), nor the `Magnitude2DSqr` sites of #949 (62 bytes, unchanged).

**Not the header:** `DotProduct`'s return in parentheses (docs/symptoms/2026-11-11-1435) matches `IntersectRay` and
`CCover::DoLineCheckWithinObject` (698990, #907) with Android's calls, but flips five natural `DotProduct` users
(`CCollision::RayPolyPOP` 415620, `ComputeEntityBoundingBoxSegmentPlanesUncached` 5f1750, `LiesInsideBoundingBox`,
`CActiveOccluder::IsPointBehindOccluder` 71fa40, `CAutomobile::ProcessSuspension` 6afb10), and parentheses in
`MagnitudeSqr` flip three more. Written without parentheses, only whether z comes before y in the header's sum changes
anything among the 13 functions tried, and neither order closes more than #733.
