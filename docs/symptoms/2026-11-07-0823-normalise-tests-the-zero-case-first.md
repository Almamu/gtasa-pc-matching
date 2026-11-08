# Normalise tests the zero case first

Family: flow

**Symptom:** an inlined `CVector2D::Normalise` has its `x = 1.0f` branch first, as `fcom fZero; test ah, 41h; jp` over
`fstp st(0); fld fOne`, where Android's `if (MagSqr > 0.0f) ... else x = 1.0f` compiles to `jne` with the scaling
first. The out-of-line copy at `sub_44e480` has the same layout.

**Try:** `if (MagSqr <= 0.0f) x = 1.0f; else *this *= CMaths::RecipSqrt(MagSqr);`, the order `CVector::Normalise` already
has in `Vector.cpp`. This matched `IsVecIn2dAngledArea` (`477da0`).
