# Pad.h inlines libGTASA has flip Camera.cpp's 519810 in every form tried

Family: classes

**Symptom:** libGTASA inlines `CPad::GetFunctionKeyJustDown(int)` into `CPad::EditCodesForControls` (Pad.cpp:4482), and
`CPad::EnableControlsCamera()` into `CCamera::CamControl` (Camera.cpp:9028, 10785); our Pad.h has neither, and our text
does the work by hand (`NewKeyState.kFunc[C] && !OldKeyState.kFunc[C]`, and Camera.cpp's file-local
`static inline void EnableControlsCamera(CPad *)` / `DisableControlsCamera(CPad *)`). Each form is exact in its own
function (`GetPad(0)->GetFunctionKeyJustDown(C)` with PC's body `NewKeyState.kFunc[n] && !OldKeyState.kFunc[n]`,
541490 matches, as Android's text has it), but the full build fails in every placement tried, on 2be6020b1:

| Pad.h change | flips |
| --- | --- |
| `GetFunctionKeyJustDown` in-class body after `GetTabJustDown` | 519810, 52f110, 5bccd0 |
| it as a bodyless declaration, inline body in Pad.cpp | 519810, 52f110, 55a210 |
| `DisableControlsCamera`/`EnableControlsCamera` in-class before `DisableControlsGarages`, Camera.cpp's statics gone | 519810, 5bccd0 |
| the two as bodyless declarations, inline bodies in Camera.cpp | 519810, 52f110, 55a210 (the same exe as row 2) |
| all three in-class | 519810, 52f110, 55a210 and one more byte group |

519810 is `CCam::Process_Cam_TwoPlayer_InCarAndShooting`, 52f110 `CControllerConfigManager::GetIsMouseButtonJustUp`,
55a210 is in Stats.cpp, 5bccd0 `CStreaming::ReadIniFile` (Init_overlay.cpp). Rows 2 and 4 are byte-identical builds, so
two bodyless declarations in Pad.h cost the same whichever they are.

**After #2997** (de03a09f2, dec9's Camera.h stubs as members and gHCM at the DWARF's place), the in-class
`GetFunctionKeyJustDown` of row 1 gives a 16-byte difference starting in 517ea0 (`CCam::Process_1stPerson`) instead.

**Not tried:** `/FI` sweeps for the window of each; renaming an existing member is free (`LeftShockJustDown` to
libGTASA's `ShockButtonLJustDown` matched), so a rename doesn't move symbol numbers.
