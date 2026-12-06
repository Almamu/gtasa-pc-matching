# 2026-12-06: a side mission's reward message goes with its mission text (GTA_FIXES, soakE, #4427)

A memory-safety fix of PC's own code, found by soakE's sanitizer run of the Linux port (#4427). The matching builds
don't define `GTA_FIXES`, so their bytes are unchanged.

**Found.** The vigilante and firefighter soak (COPCAR and FIRETRU in turn, started by the scene hook, fpsF's "End Of
The Line" save, x86-64 headless ASan+UBSan build) reported heap-use-after-free reads in
`CMessages::InsertNumberInString`, from `CMessages::Display`'s big-message rows, of memory allocated by
`CData::Load` and freed by `CText::LoadMissionText`. A scratch probe in `LoadMissionText` showed what was left: the
big message in row 4 (`BIG_MESSAGE_5`) still showing "THREAT~n~ELIMINATED:~n~~w~$~1~" (COPCAR's text) when FIRETRK
was loaded, and "Fire Fighter missions complete: $~1~" or "Fire Fighter mission ended." when COPCAR was.

**Cause.** `LoadMissionText` clears the messages with `ClearAllMessagesDisplayedByGame(true)`, which keeps the rows
of the mission title (`BIG_MESSAGE_TITLE` and `BIG_MESSAGE_5`), and then frees the old mission text. Vigilante and
Fire Fighter show their rewards and their end in row 4, as a pointer into their own mission text. So when another mission loads
its text while a reward is still on screen, the row points into freed memory, and `Display` reads it each frame
until the message times out: on PC, whatever the heap put there. Android has the same code.

**Fix.** Under `GTA_FIXES`, `LoadMissionText` drops any big message that points into the mission text it's about to
free, after the clear. A title from the main text stays, as before.

**Checked.** See the PR.
