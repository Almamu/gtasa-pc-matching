# An inline's product is reassociated

Family: floats

**Symptom:** `CTimer::GetTimeStepInSecondsNonClipped() * pAnim->GetBlendDelta()` comes out as `fld [anim+1Ch]`,
`fmul [ms_fTimeStepNonClipped]`, `fmul 0.02`, where the original has `fld [ms_fTimeStepNonClipped]`, `fmul 0.02`,
`fmul [anim+1Ch]`. The inline is `ms_fTimeStepNonClipped / 50.0f`. Seen three times in `CBike::ProcessRiderAnims`
(`6b7280`, #274). The delta first, parentheses around the whole product, and `GetTimeStepNonClipped() * 0.02f * delta`
all came out the same.

**Try:** the inline written out in parentheses, `(CTimer::GetTimeStepNonClipped() / 50.0f) * pAnim->GetBlendDelta()`,
which matched as a FAKEMATCH (#1136).

**Later:** `GetTimeStepInSecondsNonClipped()` with its return in parentheses in Timer.h matches with Android's call, which closed #1136: docs/symptoms/2026-11-11-1435-a-getter-whose-return-is-in-parentheses-isnt-reassociated.md.
