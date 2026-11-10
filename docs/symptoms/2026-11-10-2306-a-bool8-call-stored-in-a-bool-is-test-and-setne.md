# A bool8 call stored in a bool is test and setne

Family: data

**Symptom:** the original stores a call's result in a `bool` global with `test al, al; setne al; mov [g], al`, and ours
stores `al` as it is. Seen at the end of `CPedGroups::Process` (5fc800, #56): `ms_bIsPlayerOnAMission =
CTheScripts::IsPlayerOnAMission();`, with script.h declaring `bool IsPlayerOnAMission()`.

**Try:** the callee's return type. Android's is `Bool8`, and with `bool8 IsPlayerOnAMission()` the function matched and the
whole build still matched: `IsPlayerOnAMission` itself (464d50) gives the same bytes, and none of its 27 other callers
changed. Its decorated name changes from `SA_NXZ` to `SAEXZ`, so its row in config/matched and the four alias rows that
name it had to follow. `(bool8)CTheScripts::IsPlayerOnAMission() != 0` matches too, but that's a cast for the bytes.
