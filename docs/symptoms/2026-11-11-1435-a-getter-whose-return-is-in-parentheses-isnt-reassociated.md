# A getter whose return is in parentheses isn't reassociated into the caller's product

Family: floats

**Symptom:** an inline getter that divides by a constant (`return SpeedX / 16383.5f;`, `return ms_fTimeStep / 50.0f;`)
used in a product or quotient, `GetSpeedX() * Interp` or `GetTimeStepInSeconds() * 255.0f / t`, where the original
multiplies by the reciprocal first and then by the other operand (`fld; fmul [1/k]; fmul [Interp]`), and ours multiplies by
the other operand first, or folds the reciprocal into another constant. Writing the getter's body out in parentheses at
the call matched, which left FAKEMATCHes #1510 (`CVehicleRecording::InterpolateInfoForCar`, 459b30), #1136
(`CBike::ProcessRiderAnims`, 6b7280) and #1173 (`CCamera::ProcessFade` and `ProcessMusicFade`, 50b5d0 and 50b6d0).

**Seen:** the same parentheses in the getter's own return, `float GetSpeedX() { return (SpeedX / 16383.5f); }` and
`static float GetTimeStepInSeconds() { return (ms_fTimeStep / 50.0f); }` (and `...NonClipped`), make Android's calls
match at all four places: `pCarState->GetSpeedX() * Interp`, `CTimer::GetTimeStepInSecondsNonClipped() *
pAnim->GetBlendDelta()`, `CTimer::GetTimeStepInSeconds() * 255.0f / m_fTimeToFadeOut` and
`CTimer::GetTimeStepInSeconds() / m_fTimeToFadeMusic`. `return (float)(SpeedX / 16383.5f);` does the same. A `const`
getter, `(float)SpeedX / 16383.5f`, and a local returned (`float f = ...; return f;`, 127 bytes off) don't. With Timer.h's
two getters changed, the full build still matches and `try-func.py --all` has nothing failing, so none of their 23 other
users depended on the reassociation.

So cl keeps the parentheses of an inline's return expression when it substitutes the body, the same way written
parentheses keep a chain of constants apart in docs/symptoms/2026-11-08-1445-parentheses-keep-a-float-constant-chain-apart.md.

**Try:** where a getter's body has been written out at a call to keep the original's order of a product, put the
getter's return in parentheses instead, then check every other file that includes its header.
