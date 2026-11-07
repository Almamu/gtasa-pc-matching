# A negated dot product that is a multiply

Family: floats

**Symptom:** the original sums a dot product and then has `fmul dword ptr [fMinusOne]`, where Android's
`-DotProduct(a, b)` gives `fchs`, and `-1.0f * DotProduct(a, b)` or `DotProduct(a, b) * -1.0f` spread the -1 over the
sum's terms (`fmul [-1.0]` on one product, `fsubp` for the others). Seen in `CTaskComplexGoToPointAiming::ControlSubTask`
(`6689e0`), for the gun strafe's y.

**Try:** two statements, `v.y = DotProduct(a, b); v.y *= -1.0f;`, which matched.
