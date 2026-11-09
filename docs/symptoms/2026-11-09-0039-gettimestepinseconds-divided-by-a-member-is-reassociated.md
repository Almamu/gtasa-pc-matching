# GetTimeStepInSeconds() divided by a member is reassociated

Family: floats

**Symptom:** the original has `fld ms_fTimeStep; fmul [0.02]; fdiv [member]; fmul [255.0]`, and with
`CTimer::GetTimeStepInSeconds()` (`return ms_fTimeStep / 50.0f;`) in any arrangement cl divides by the member first and
multiplies by 0.02 after, or folds 0.02 and 255 into one constant. `CCamera::ProcessFade` (50b5d0) and `ProcessMusicFade`
(50b6d0), #26.

**Try:** the division written out in place, in parentheses of its own: `255.0f * ((CTimer::ms_fTimeStep / 50.0f) /
m_fTimeToFadeOut)`, and `(CTimer::ms_fTimeStep / 50.0f) / m_fTimeToFadeMusic`. `ms_fTimeStep * 0.02f` doesn't work. It's
a FAKEMATCH (#1173) until the getter can be spelled so that it gives the same.
