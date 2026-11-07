# A memset and a zeroing loop weigh differently for the inliner

Family: calls

**Symptom:** both forms of clearing `LoadedMissionTextName` give the same two dword stores, as `cl` turns the loop into them, but
with `for (loop = 0; loop < 8; loop++) LoadedMissionTextName[loop] = 0;` `CText::LoadMissionPackText` inlines `ReadChunkHeader`, and
with `memset(LoadedMissionTextName, 0, 8)` it calls it, as the original does.

**Try:** when one call in a function inlines on one side only and the function clears a small array, swap the form. The original
uses the memset in `LoadMissionPackText`, and the loop in `LoadMissionText`, `Unload` and the constructor, where Android has the
loop everywhere. The form also moves what's scheduled around the stores, so it's worth trying when only those differ.
