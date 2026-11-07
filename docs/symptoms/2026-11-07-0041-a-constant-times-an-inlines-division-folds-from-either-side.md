# A constant times an inline's division folds from either side

Family: floats

**Symptom:** the original multiplies by `0.02f` and then `1000.0f` (`fld ms_fTimeStepNonClipped; fmul 0.02f; fmul 1000.0f`),
and yours by one `20.0f`; the comparison says the constant's data differs.

**Try:** when the division comes from an inline (`CTimer::GetTimeStepInSecondsNonClipped()`, `ms_fTimeStepNonClipped / 50.0f`),
putting the constant on the left doesn't help: `1000.0f * CTimer::GetTimeStepInSecondsNonClipped()` folds as well as
Android's `... * 1000.0f`. The inline's result in a local first, `float Step = CTimer::GetTimeStepInSecondsNonClipped();
m_fTimeElapsedFloat += Step * 1000.0f;`, keeps both multiplications, and so does writing the inline out,
`1000.0f * (CTimer::ms_fTimeStepNonClipped / 50.0f)` (`CCam::Process_FlyBy`, 5b25f0, a draft for another reason). The
written-out form is #578's, for a division that wasn't an inline.
