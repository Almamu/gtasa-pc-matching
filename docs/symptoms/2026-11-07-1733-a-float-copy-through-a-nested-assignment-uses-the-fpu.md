# A float copy through a nested assignment uses the FPU

Family: floats

**Symptom:** copying one float member to another and passing it on is `fld [a]; fst [esp+N]; mov eax, [esp+N]; push eax;
fstp [b]` in the original, where ours moves it through `eax` (`mov eax, [a]; push; mov [b], eax`). Seen in
`CTaskSimpleCarJumpOut::ProcessPed` (`64dd60`, #255), from Android's `pPed->m_fCurrentHeading = pPed->m_fDesiredHeading;
pPed->SetHeading(pPed->m_fDesiredHeading);`.

**Try:** pass the assignment itself, `pPed->SetHeading(pPed->m_fCurrentHeading = pPed->m_fDesiredHeading);`, which
matched: its value is a float expression, so `cl` loads it on the x87 stack instead of copying the bits.

**Also seen:** `CRadar::DrawEntityBlip` (`587000`, #184) copies the map runway's direction into a local with `fld`/`fstp`
before a conditional `-= 90.0f`, where ours goes through `edx`. The extra integer register then shifts which of
`eax`/`ecx`/`edx` cl picks for everything after it. A nested assignment inside the `if`'s condition, `dir = cond ? dir : dir
- 90.0f`, `-=` or `= dir -` didn't help. It's still a draft.
