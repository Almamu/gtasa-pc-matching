# Setting a CVector's components one by one swaps a product's operands

Family: floats

**Symptom:** a vector built with `CVector v(-Sin(a), Cos(a), 0.0f); v *= r;` multiplies y as `cos * r` (cos loaded first)
where the original loads r first (`fld r; fmul cos`); the other components agree.

**Try:** `CVector v; v.x = -Sin(a); v.y = Cos(a); v.z = 0.0f; v *= r;`. That matched
`CEntitySeekPosCalculatorRadiusAngleOffset::ComputeEntitySeekPos` (6946f0), which no order of the multiply, radius local,
parentheses or valued-locals probe had moved; `CVector v; v = CVector(...)` was far worse and a temporary
`CVector(...) * r` stayed off.
