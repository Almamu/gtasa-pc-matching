# Parenthesise a compound assignment's quotient

Family: floats

**Symptom:** `x *= a / CONST;` with a `static const float` divisor comes out as `fld x; fdiv CONST; fmul a` (x divided
first), where the original loads `a`, divides it and multiplies x by the quotient (`fld a; fdiv CONST; fmulp`). Seen in
`CBike::DoBurstAndSoftGroundRatios` (`6b6950`, #274), for Android's `fBumpAngle *= fForwardSpeed /
BIKE_RATIO_RAILTRACK_BUMP_DIST_SPEED;`.

**Try:** parentheses around the right-hand side, `fBumpAngle *= (fForwardSpeed / BIKE_RATIO_RAILTRACK_BUMP_DIST_SPEED);`,
which matched. `fBumpAngle = fForwardSpeed / ... * fBumpAngle;` didn't. It's the compound-assignment form of
[parenthesise a product](2026-11-07-1814-parenthesise-a-product-to-keep-its-factors.md).

The same for an unsigned integer added to: in `CTimer::Update` (`561b10`, #481), Android's
`m_snTimeInMillisecondsPauseMode += timeElapsed / timerDef.millisecondRatio;` converts the member before the `fdivr`, and
`m_snTimeInMillisecondsPauseMode += (timeElapsed / timerDef.millisecondRatio);` divides first, as the original does.
