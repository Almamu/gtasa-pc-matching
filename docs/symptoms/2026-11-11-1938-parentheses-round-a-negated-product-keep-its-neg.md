# Parentheses round a negated product keep its neg

Family: floats

**Symptom:** the original has `neg edx; fild; fmul 0.5; fadd x`, and yours `fild; fmul 0.5; fsubr x`, for
`-m_box->m_width * 0.5f + x`: cl turns the negated product added to `x` into a subtraction. decompiling.md's row for this
says a float local is the only way to keep the neg (`Interior_c::GetTileCentre`, FAKEMATCH #759), and that the locals
didn't bring back `PlaceObject`'s and `PlaceFurniture`'s schedule.

**Try:** parentheses round the negated product, `(-m_box->m_width * 0.5f) + x`. In Android's order (the product first)
that matched `Interior_c::PlaceObject` (5934e0) and `PlaceFurniture` (592aa0, which also needed parentheses round
`trans`'s two arguments for the try-level stores of its CMatrix temporaries), and `GetTileCentre` without #759's locals.
`(-a) * b`, `-(a * b)`, `(float)-a * b` and `-0.5f * a` don't keep it.
