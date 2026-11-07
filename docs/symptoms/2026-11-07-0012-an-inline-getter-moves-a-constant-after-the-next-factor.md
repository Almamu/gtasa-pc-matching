# An inline getter lets a constant move after the next factor

Family: floats

**Symptom:** `fld member; fmul k; fmul global` in the original, and yours has `fld member; fmul global; fmul k`, so the
comparison says a global went to a constant's address, or the reverse.

**Try:** Write the product out with the constant's part in brackets, with no inline around it. In
`SetLightsWithTimeOfDayColour`, `CCoronas::LightsMult * (CTimeCycle::m_CurrentColours.m_fDirectionalLightMultiplier * 255.0f /
256.0f)` matched. `CCoronas::LightsMult * CTimeCycle::GetDirectionalRed()`, where the getter returns that same bracket, didn't,
nor did `CMaths::MultNorm` with its arguments either way, `member * (255.0f / 256.0f) * LightsMult`, `member * 0.99609375f *
LightsMult`, or one to seven dead locals. It's a FAKEMATCH if the original had a getter (#602).
