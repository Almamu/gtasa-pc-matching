# CPad::ClearMouseHistory is a member function on PC

Family: game

**Symptom:** a caller of `CPad::ClearMouseHistory` has a `mov ecx, eax` (the pad `GetPad` returned) before the call that
ours doesn't, as the function was declared `static` from Android. All four callers do it: `CCam::Process_FollowPedWithMouse`,
`CCam::Process_FollowPed_SA` and twice `CMenuManager::SwitchMenuOnAndOff` (#181).

**Try:** declare it non-static, `void ClearMouseHistory();`. Its own body (`541bd0`, Pad.cpp) compiles the same, as it never
reads `this`; it was accepted again under `?ClearMouseHistory@CPad@@QAEXXZ`.
