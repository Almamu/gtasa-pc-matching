# `-= GetTimeElapsedInMilliseconds()` multiplies by -1000

Family: floats

**Symptom:** `fld ms_fTimeStep; fmul 0.02f; fmul -1000.0f; call __ftol2; add [timer], eax`, where a fade counts down. A
`-1000.0f` constant in `.rdata` (`859948`) with no `-1000` in the source. Seen in `CHud::DrawFadeState` (`58d580`),
`DrawVehicleName` and `DrawAreaName` (#185).

**Try:** Android's `timer -= CTimer::GetTimeElapsedInMilliseconds();`: `cl` folds the negation into the inline's
`1000.0f * (ms_fTimeStep / 50.0f)` before the conversion. The increments next to it keep `fmul 1000.0f; add`.
