# 2026-11-11: FromSubtract for three written-out dot products and squares

**Done:** sa_modern#733 (`CEntity::ProcessLightsForEntity`), sa_modern#891 (`CAutomobile::ScanForCrimes`) and the vDir part of sa_modern#873
(`CTaskComplexFleePoint::CreateNextSubTask`) take Android's `DotProduct` / `MagnitudeSqr` calls on a difference built with
`FromSubtract`.

**Learned:** docs/symptoms/2026-11-11-1716-fromsubtract-sets-an-inlined-dot-products-term-order.md. A parenthesised or
reordered `DotProduct` in Vector.h isn't the answer for sa_modern#454 and sa_modern#907: it flips natural users elsewhere.

**Next:** sa_modern#454's three sites and sa_modern#907 still need a form; sa_modern#454's IntersectRay matches with `CVector vp; vp = v - p;`, which
is another workaround, so it wasn't taken.
