# PC's DrawRadarSectionMap and DrawBlips take fewer arguments than Android's

Family: game

**Symptom:** a call to `CRadar::DrawRadarSectionMap` cleans up 0x18 bytes (x, y and the 16-byte `CRect`), and one to
`CRadar::DrawBlips` pushes nothing, where Android's take a float opacity and a float circleSize; and a call to
`CPad::GetRightMouseButtonJustDown` goes out of line to `572e70` (labelled `CPlayerControlData__isRMBJustPressed`), right
before Frontend.cpp's range. Seen in `CMenuManager::PrintMap` and `AdditionalOptionInput` (#181).

**Try:** declare `DrawRadarSectionMap(int32 x, int32 y, CRect Pos)` and `DrawBlips()` (the matched DrawRadarSectionMap
never read the opacity, and DrawBlips never reads `[ebp+8]`). The `572e70` function is Frontend.cpp's out-of-line copy of
the inline, which cl doesn't inline at that call either: it needs only an alias row to that label.
