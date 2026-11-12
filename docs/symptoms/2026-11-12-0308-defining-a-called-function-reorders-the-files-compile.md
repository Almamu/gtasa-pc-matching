# Defining a function its callers only knew by declaration reorders the file's compile

Family: calls

**Symptom:** A draft matches on its own (`try-func`), but taking it out of `#ifdef NONMATCHING` breaks an unrelated
matched function in the same file: one that inlined a same-file helper defined after it now calls it, and shrinks.
The logging compiler shows the helper scored `cost78=0` (not compiled yet) before, and its real cost (706) after: the
helper is now compiled before its caller. `CWaterLevel::SplitWaterTriangleAlongXLine` (6ecf00) did this to
`RenderWaterRectangle` (6ec5d0, 0x930 -> 0x2d8 bytes, `SplitWaterRectangleAlongYLine` no longer inlined). Two earlier
functions call `SplitWaterTriangleAlongXLine`; while it was only declared they compiled at once, and once defined (after
them) they wait for it, which changes the order cl works through the waiting functions. Moving the new definition
anywhere else in the file didn't help.

**Try:** Android's definition order for the functions involved. With `RenderWaterTriangle` before
`RenderWaterRectangle` and `SplitWaterRectangleAlongYLine` after the triangle splits (Android's order), both
`SplitWaterTriangleAlongXLine` and `RenderHighDetailWaterRectangle` (6eb810, which also has the helper's body in place)
matched and nothing else moved. The original's order of the emitted functions (their addresses) shows which ones cl
compiled first.
