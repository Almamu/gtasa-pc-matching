# A CVector blend whose (1 - t) product comes first is written with the t term first

Family: order

**Symptom:** a blend of two CVectors, `A * (1.0f - t) + B * t`, comes out with `B * t` worked out first (`fld [B.x];
fmul [t]` ...) and `1.0f - t` after it, where the original computes `fld [fOne]; fsub [t]` and the `A` product first. The
temporaries then land in other slots, so most of the function differs. `CCurves::CalcCurvePoint` (43c900) was 815 bytes
off for this.

**Why:** `operator+(const CVector &, const CVector &)` is a free function, and cl evaluates its arguments right to left,
so the right operand's product is computed first.

**Try:** the terms the other way round, `B * t + A * (1.0f - t)`. The sum's adds come out the same either way. In
CalcCurvePoint both blends needed it, and the bend arm also needed its two sides computed into the function's
`CoorsOnLine1`/`CoorsOnLine2` locals ahead of the blend (`CoorsOnLine1 = BendStartCoors + ...; CoorsOnLine2 =
BendEndCoors - ...; resultCoor = CoorsOnLine2 * BendInter + CoorsOnLine1 * (1.0f - BendInter);`), as the original works
out both sides before multiplying either. With both changes it went from 815 bytes to 11, two scheduling swaps in the
last arm. Writing `Interpol * CoorsOnLine2` (float first) made it worse (181).
