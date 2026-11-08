# A constant before the screen scale isn't folded

Family: floats

**Symptom:** the original scales by the screen in two multiplies, `fild RsGlobal.screenWidth / fmul 1/640 / fmul 10.0`, where
ours has one `fmul` by a folded constant (`10/640`). In `CMenuManager::DrawWindow`, `DrawWindowedText` and
`SmallMessageScreen` (Frontend.cpp, #181) `RsGlobal.screenWidth / 640.0f * 10.0f` and `RsGlobal.screenHeight / 448.0f * 1.4f`
both folded, and so did `10.0f * (RsGlobal.screenWidth / 640.0f) * 2.0f` into a 20.

**Try:** put the constant first and the scale in brackets, as Radar.cpp's `HUD_X` does: `10.0f * (RsGlobal.screenWidth /
640.0f)` keeps both multiplies. A doubled term is `2.0f * (10.0f * (...))`, which comes out as `fadd st(0), st(0)`
(`DrawWindowedText`'s `SetCentreSize`).
