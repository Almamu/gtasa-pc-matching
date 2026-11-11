# Parentheses round a compared product put the `fcomp` ahead of the call's `add esp`

Family: floats

**Symptom:** `call f; fmul [0.5]; add esp, 4; fcomp [ebp + 44h]` where the original has `fcomp` before `add esp, 4`.
`CTaskSimpleSwim::ProcessPed` (68b1c0, #264): `m_fBreath < CStats::GetFatAndMuscleModifier(...) * 0.5f`. Turning the
comparison round, `/ 2.0f`, a local for the product, a local for the player data and 0 to 6 probe locals didn't move it,
so it looked like 2026-11-11-1230's integer-ahead-of-x87 case.

**Try:** `m_fBreath < (CStats::GetFatAndMuscleModifier(...) * 0.5f)`, the #1706 parentheses, matched. Parentheses round the
whole comparison, round the call alone or round `m_fBreath` didn't.
