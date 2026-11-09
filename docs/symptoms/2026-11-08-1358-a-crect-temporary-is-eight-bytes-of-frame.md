# A CRect built as a temporary and copied

Family: locals

**Symptom:** the original's frame is 8 bytes bigger and every slot from some offset on is shifted; a case fills one
16-byte block from the four floats, then copies it to a second block whose address it passes on. Seen in
`CRunningScript::ProcessCommands1700To1799` (496e00, #70), commands 1794 and 1795, where Android assigns
`TempRect.left`, `top`, `right` and `bottom` one at a time.

**Try:** `TempRect = CRect(MinX, MinY, MaxX, MaxY);` (Rect.h's `left, bottom, right, top` constructor). It brought the
function to the original's frame and size and fixed every shifted slot but the cases' own.
