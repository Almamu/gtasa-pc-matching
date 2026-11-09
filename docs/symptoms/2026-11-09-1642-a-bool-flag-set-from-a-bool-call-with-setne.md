# A bool flag set from a bool call with test and setne

Family: flow

**Symptom:** the original stores a `bool` function's result into a `bool` global through `test al, al; setne al`, where
assigning the call's result stores `al` straight away. Seen in `CGangWars::Update` (`446610`, #42):
`bIsPlayerOnAMission = CTheScripts::IsPlayerOnAMission();`.

**Try:** `if (CTheScripts::IsPlayerOnAMission()) bIsPlayerOnAMission = true; else bIsPlayerOnAMission = false;` matched,
as did `!= false`, `!= 0` and `? true : false`.
