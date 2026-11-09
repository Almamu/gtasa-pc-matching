# A 2D magnitude kept on the x87 stack from a copy-initialised CVector2D

Family: floats

**Symptom:** the original loads x and y, squares x into x's stack slot (`fld st(1); fmulp st(2)`) and then y
(`fld st(0); fmul st(1); faddp st(2)`), with `fxch st(1); fsqrt; fstp st(1)`, where `CVector2D v(m_vecMoveSpeed);
v.Magnitude()`, two float locals with `Sqrt(x * x + y * y)` and the same written y first all square y first
(`fld st(0); fmul st(1); fld st(2); fmul st(3); faddp`).

**Try:** copy-initialise it, `CVector2D vec2DMoveSpeed = m_vecMoveSpeed;` (Android's `ConvertTo2D` form), or use the
temporary, `CVector2D(m_vecMoveSpeed).Magnitude()`. Both matched in `CPlayerPed::ProcessControl` (`60ea90`). Compare
`docs/symptoms/2026-11-09-0655-a-2d-distance-kept-on-the-fpu-is-two-float-locals.md`, where it was the two locals that
matched.
