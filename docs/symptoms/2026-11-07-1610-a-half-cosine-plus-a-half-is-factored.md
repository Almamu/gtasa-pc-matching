# A half cosine plus a half is factored

Family: floats

**Symptom:** the original has `fcos; fmul [0.5]; fadd [0.5]`, and Android's `CMaths::Cos(s * PI) * 0.5f + 0.5f` gives
`fcos; fadd [1.0]; fmul [0.5]`: `cl` rewrites `x * 0.5f + 0.5f` as `(x + 1.0f) * 0.5f`. `0.5f + 0.5f * Cos(...)` and
`m = Cos(...); m = m * 0.5f + 0.5f;` come out factored too (`CTaskComplexFollowPointRoute::CalcBlendRatio`, `66e710`).

**Try:** two statements, `m = CMaths::Cos(s * PI) * 0.5f; m += 0.5f;`. It matched there and in
`CTaskComplexFollowNodeRoute::CalcBlendRatio` (`66edc0`), as FAKEMATCH #998.
