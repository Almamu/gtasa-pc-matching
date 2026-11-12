# A bracketed DotProduct replaces lone-call brackets

Family: floats

**Symptom:** a matched function needs redundant parentheses round a lone `DotProduct(...)` call (`x = (DotProduct(a, b));`,
`CMaths::Abs((DotProduct(a, b)))`): without them the dot product's terms come out in another order, or a dead value
of an argument (LookDir.z in CGlass::CalcAlphaWithNormal, the z difference in SteerAICarBlockingPlayerForwardAndBack) is
consumed with `fxch`/`fstp st(1)` where the original copies it (`fld st(n)`) and pops it after the sum.

**Try:** Vector.h's `DotProduct` with its returned sum in parentheses, `return (v1.x * v2.x + v1.y * v2.y + v1.z * v2.z);`
(RenderWare's `RwV3dDotProductMacro` is bracketed the same way). It removed all 38 call brackets (18 matched functions:
glass, carctrl, Heli, World, Physical, Collision RayPolyPOP, occlusion, TaskCollisionResponse, six in Camera.cpp), and
Android's own text then matched where PC had been changed: `const float f = DotProduct(vPos, normals[i]) + ds[i];` and
`FromSubtract` in LiesInsideBoundingBox, `dot_dists[s] = DotProduct(...) + dists[s];` in ComputeRouteRoundSmallCar (no
FAKEMATCH local), and ProcessControl's damping quotient without its extra parentheses. Two of the five functions it broke
took other forms (IsPointBehindOccluder's two `- FaceOffset[Face]` as their own statements, ProcessBikeWheel's
`(fBurstBikeTyreMod * -1.0f)`); ProcessSuspension still needs one unbracketed copy (#1985). The same parentheses in
`MagnitudeSqr` or `Magnitude` change 43 and 15 matched functions (those five included), and other DotProduct shapes (`__forceinline`, by value,
`static`, `RwV3d` parameters, a result local, term brackets, a member, the RW macro, double brackets) each leave most of
the call sites unmatched; `return (float)(...)` compiles like the brackets.

The earlier trial that rejected this header form (#1830, "8 broke") left the call brackets in place: a bracketed call of
the bracketed DotProduct is a double bracket, which compiles differently again (#1940).
