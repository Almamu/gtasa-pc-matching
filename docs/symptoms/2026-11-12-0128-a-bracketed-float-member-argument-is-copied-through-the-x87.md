# A bracketed float member argument is copied through the x87

Family: floats

**Symptom:** the original passes float members to a call with `fld dword ptr [esi + N]` / `fstp dword ptr [esp]` (after a
`push ecx` or `sub esp, 8` for the slots), where ours pushes them with `mov eax, [esi + N]; push eax`. Integer arguments of
the same call go by `mov` on both sides. Seen in `CAESound::GetRelativePlaybackFrequencyWithDoppler` (`4ef400`, #131).

**Try:** parentheses round each float argument, `GetDopplerRelativeFrequency((m_fDistanceFromCameraLastFrame),
(m_fDistanceFromCamera), ..., (m_Doppler))`: `cl` then treats each as a float expression and copies it on the x87, as for a
nested assignment ([a-float-copy-through-a-nested-assignment-uses-the-fpu](2026-11-07-1733-a-float-copy-through-a-nested-assignment-uses-the-fpu.md)).
Android's getters (`GetDoppler()`) spill instead, and bracketing only some of the arguments changes the push order. It's a
FAKEMATCH (#1873) until a natural form turns up.
