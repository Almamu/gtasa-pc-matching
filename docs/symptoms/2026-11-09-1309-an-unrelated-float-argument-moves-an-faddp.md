# An unrelated float argument moves an faddp

Family: floats

**Symptom:** one `faddp` sits a slot away from the original's, next to the `push ecx` that makes room for a float argument
or the `mov dl` of another argument, and the rest of a long function is right. In `CDarkel::DrawMessages` (43cec0, #35)
the original has `xor edx, edx` / `mov dl, [PlayerInFocus]` / `faddp` / `push ecx` for
`GetYPosBasedOnHealth(CWorld::PlayerInFocus, HUD_Y(148.0f) + HUD_Y(20.0f), 12)`. With an earlier, unrelated
`CFont::SetScale(HUD_X(0.5f), HUD_Y(1.0f))` cl gives `push ecx` before the `faddp`; with
`RsGlobal.screenHeight / 448.0f` there (the same bytes for that call) it puts the `faddp` before the `mov dl` instead.

**Try:** nothing found yet. A local for the sum, the terms the other way round, the locals declared first, `+ 0.0f`, and
0 to 65 forward declarations at the top of the file left it or made it worse, so it isn't the symbol count of #693.
`CHud::DrawMissionTimers` (58b180) computes the same two positions and is a draft too.
