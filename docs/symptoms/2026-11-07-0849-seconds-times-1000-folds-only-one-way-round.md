# Time step in milliseconds folds one way round only

Family: floats

**Symptom:** the original has `fmul` by 0.02 and then `fmul` by 1000 on `ms_fTimeStepNonClipped`, and ours has one `fmul` by 20.
`CTimer::GetTimeElapsedInMillisecondsNonClipped` in `CPlayerPed::ProcessGroupBehaviour` (60d350, #243), when the inline was
`x / 50.0f * 1000.0f`.

**Try:** write the inline `1000.0f * (x / 50.0f)`, as its sibling `GetTimeElapsedInMilliseconds` already was, which doesn't fold. The
header has that form now. Calling `GetTimeStepInSecondsNonClipped() * 1000.0f` inside `+=` on a `UInt16` isn't the same either: it
converts the short to float and adds there (`fiadd`).
