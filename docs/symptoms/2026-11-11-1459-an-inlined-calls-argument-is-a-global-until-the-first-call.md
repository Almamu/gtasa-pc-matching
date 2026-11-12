# A callee written out in place: the global argument is read again until the first call, then a local

Family: calls

**Symptom:** the original has a callee's body in place (here `SplitWaterRectangleAlongYLine(CameraRangeMinY, ...)` in
`RenderWaterRectangle`, 6ec5d0), with the global read again for the first call that uses it and a copy stored in a dead
parameter slot that's reloaded for the second call. Written out with a local everywhere, cl merges the two in-place copies
(the y split for the minimum and for the maximum); with the global everywhere, the store is missing (5 bytes).

**Try:** write it as cl substitutes an inlined parameter: `Int32 SplitY = CameraRangeMinY;`, the global in every use up to
the first call, `SplitY` after it. `RenderWaterRectangle` matched that way (FAKEMATCH #1685, as the original had the call
inlined, docs/symptoms/2026-11-08-1159-callee-body-in-place-*). In `RenderHighDetailWaterRectangle` (6eb810) the same
gets its registers right but a frame 0x18 bytes bigger.

**Update (2026-11-12, fm13):** RenderWaterRectangle now calls SplitWaterRectangleAlongYLine, defined after it, and cl's
inlined parameter gives the same global-then-slot reads by itself
([2026-11-12-0102](2026-11-12-0102-a-callee-defined-after-its-caller-is-inlined-before-its-own-inlines.md)).
