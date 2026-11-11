# A bracketed FOV scale keeps its two constants and is shared

Family: floats

**Symptom:** the original multiplies `FOV` by `0.0125` (1/80) once and keeps it for two statements (`fld st(1)`,
`fmul 0.0714` for the first, `fmul 0.0428` consuming it in the second), where Android's `... * (FOV / 80.0f * 0.0714285746f)`
folds `1/80 * 0.0714` into one constant in each statement. Seen in the stick offsets of `CCam::Process_FollowPed_SA`
(`522d40`) and `CCam::Process_AimWeapon` (`521500`, #26).

**Try:** brackets round the division: `... * ((FOV / 80.0f) * 0.0714285746f)` keeps both constants and shares `FOV / 80`
between the two lines, in Android's order of the other factors. In Process_AimWeapon, where `|x|` is worked out before
`FOV`, `((5.0f / 70.0f) * (FOV * 0.0125f)) * CMaths::Abs(fStickX) * fStickX * ...` matched instead.
