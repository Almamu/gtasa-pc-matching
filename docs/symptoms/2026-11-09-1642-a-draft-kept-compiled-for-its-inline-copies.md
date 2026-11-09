# Unreferenced setters before a file are its inline copies, in first-use order

Family: calls

**Symptom:** a few tiny unreferenced placeholders sit just before a file's first function and set one member each
(`mov [ecx + 71ah], al`, `mov [ecx + 55ch], eax`, `mov [ecx + 558h], eax`). Seen at `4438f0`, `443900` and `443910`,
filed under gamelogic.cpp, right before gangwars.cpp's `443920`.

**Try:** find which of the next file's functions uses the matching inlines: `CGangWars::CreateAttackWave` uses
`CPed::SetShootingAccuracy` and `CreateDefendingGroup` uses `SetDesiredHeading` and `SetCurrentHeading`, in that order,
and gangwars.cpp's object then has the three COMDATs, which `try-func.py` accepts under their decorated names (#42). The
copies only exist while their user compiles, so `CreateDefendingGroup`, still a draft, is kept outside `NONMATCHING`.
In the same way `sub_446F70`/`sub_446F80` (`or`/`and` of the 4 bit at `+10eh`) are `CPad::DisableControlsGarages` and
`EnableControlsGarages`, garages.cpp's.
