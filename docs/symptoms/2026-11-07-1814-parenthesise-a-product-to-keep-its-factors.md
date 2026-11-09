# Parenthesise a product to keep its factors

Family: floats

**Symptom:** `x * 0.2f * GLOBAL` (or `x / 5.0f * GLOBAL`) of a float member comes out as `fld [0.2]; fmul [x]; fmul
[GLOBAL]`, or with the global's `fmul` before the literal's, where the original loads `x` first and multiplies by the
literal and then the global; the data check says two constants are swapped. Seen in
`CAEVehicleAudioEntity::GetFreqForPlayerEngineSound` (`4f8070`, #137), for the wheel-spin terms of every case.

**Try:** put the expression and the literal in parentheses after the global: `AE_MAX_ACC_SLIDE_FREQ * (vp.fWheelSpin *
0.2f)` and `AE_WHEELSPIN_FREQ_RANGE * ((vp.fWheelSpin - 5.0f) * 0.2f)` matched, as one statement each. It's the
one-statement form of the two-statement fix in [two factors of a product](2026-11-07-1501-two-factors-of-a-product-in-two-statements.md).
`0.2f * x * GLOBAL` and two statements with a `double` 0.2 didn't.

Seen again in `CFireManager::ExtinguishPointWithWater` (`5394c0`, #155): `m_Strength -= fStrength / 50.0f *
CTimer::GetTimeStep();` loads the 0.02 first (`fld [0.02]; fmul fStrength`), and parenthesising just the quotient,
`(fStrength / 50.0f) * CTimer::GetTimeStep()`, gives the original's `fld fStrength; fmul [0.02]`, which also moved a
bitfield store and two `__ftol2` calls further down back into the original's order.
