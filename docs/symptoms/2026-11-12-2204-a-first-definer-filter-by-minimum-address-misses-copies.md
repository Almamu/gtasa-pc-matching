# A first-definer filter by a unit's minimum address misses copies

Family: tools

**Symptom:** ColModel.cpp's object emits the implicit `CSphere()` and `CBox()` (`mov eax, ecx; ret`), never placed, and
ColModel's run has exactly two unnamed `return this` slots (40f010, 40f020), yet ten sweep rounds offered no name for them.
Ranking objects by the lowest address accepted from them put Collision.cpp first (407260), because a shared-byte copy
(`CWorld::GetSector`) was accepted under Collision.cpp in streaming.cpp's run; Collision.cpp's own code starts at 4115f0.

**Try:** rank a unit by the median of its accepted addresses (helpers/nunt6/first.py does), or list every unplaced function
of the slot's neighbouring objects with no first-definer filter (/home/owner/.cache/gtasa-pc/helpers/asm0/cands2.py). Then
place by elimination as #1952 says.
