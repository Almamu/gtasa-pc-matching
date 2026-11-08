# A float copy through a nested assignment uses the FPU

Family: floats

**Symptom:** copying one float member to another and passing it on is `fld [a]; fst [esp+N]; mov eax, [esp+N]; push eax;
fstp [b]` in the original, where ours moves it through `eax` (`mov eax, [a]; push; mov [b], eax`). Seen in
`CTaskSimpleCarJumpOut::ProcessPed` (`64dd60`, #255), from Android's `pPed->m_fCurrentHeading = pPed->m_fDesiredHeading;
pPed->SetHeading(pPed->m_fDesiredHeading);`.

**Try:** pass the assignment itself, `pPed->SetHeading(pPed->m_fCurrentHeading = pPed->m_fDesiredHeading);`, which
matched: its value is a float expression, so `cl` loads it on the x87 stack instead of copying the bits.
