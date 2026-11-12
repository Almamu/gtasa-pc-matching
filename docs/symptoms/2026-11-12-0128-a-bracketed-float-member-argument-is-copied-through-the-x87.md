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

The same holds for a local initialised from a float member: `CRadar::DrawEntityBlip` (587000) copies the map runway's
`airstrip_table[airstrip_location].direction` into `dir` with `fld`/`fstp` where `float dir = ...direction;` gives
`mov edx`, and every register cl picks after it moves along by one; `float dir = (...direction);` gives the original's
copy and puts the rest of that part back (81 bytes off to 15). VC10 gives Steam's 5a44b0 either way.
