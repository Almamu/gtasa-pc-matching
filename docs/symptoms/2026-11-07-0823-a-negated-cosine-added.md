# A negated cosine, added

Family: floats

**Symptom:** `fcos; fmul [D]; fchs; fst [tmp]; fadd [y]`, with the stored value added again later, where
`y - D * CMaths::Cos(a)` gives `fstp; fld [y]; fsub`.

**Try:** `y + (D * -CMaths::Cos(a))` for each use. `-D * CMaths::Cos(a)` gives the same bytes, and `y + -(D * Cos)` doesn't.
This matched `IsVecIn2dAngledArea` (`477da0`)'s third and fourth corners.
