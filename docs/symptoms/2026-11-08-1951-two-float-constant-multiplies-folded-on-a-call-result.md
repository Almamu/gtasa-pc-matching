# Two constant multiplies of a call's result are folded into one

Family: floats

**Symptom:** the original multiplies a function's float result by two constants in turn (`fmul 0.001` then `fmul 100.0`),
where cl emits a single `fmul` by their product. In `CHud::DrawVitalStats` (`589650`, #185),
`CStats::GetStatValue(STAMINA) * 0.001f * 100.0f` and `CStats::GetStatValue(STAMINA) / 1000.0f * 100.0f` both came out as
one multiply, 6 bytes short in each of its six stat bars. The same pair after an `fild` (`m_HelpMessageTimer * 0.001f *
200.0f` in `CHud::DrawHelpText`) keeps both.

**Try:** put the division in brackets with the other constant first: `100.0f * (CStats::GetStatValue(STAMINA) / 1000.0f)`
gives `fmul 0.001` then `fmul 100.0`, as the original has.
