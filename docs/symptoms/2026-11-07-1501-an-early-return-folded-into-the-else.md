# An early return folded into the else

Family: flow

**Symptom:** the original's first test jumps to the end of the function (`jne` to the last block, which stores `0` and
returns), where yours stores and returns right after the test, and everything after it shifts. Seen in
`CAEVehicleAudioEntity::GetSirenState` (`4f62a0`, #137), whose Android code returns early when the vehicle is wrecked.

**Try:** fold the test into the condition whose `else` does the same thing: `if (!m_bWreckedVehicle && m_bUsesSiren)
{ if (bSirenOrAlarm) {...} else *pbSirenOn = FALSE; } else *pbSirenOn = FALSE;` matched, its two `else` blocks emitted in
that order at the end.
