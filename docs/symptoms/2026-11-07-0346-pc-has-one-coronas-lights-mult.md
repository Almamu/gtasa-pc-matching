# PC's CCoronas has one float where Android has LightsMult and ScreenMult

Family: game

**Symptom:** `CCoronas::Update` and `CRegisteredCorona::Update` read and write `_ZN8CCoronas10LightsMultE` (`8d4b5c`), doing
what Android does to `ScreenMult` (`+= TimeStep * 0.03f` up to 1, and `-= TimeStep * 0.06f` down to 0.6 for the sun), while
`lights.cpp` and `CTimeCycle::CalcColoursForPoint` read the same address as `LightsMult`. `.data` has one `1.0f` there, between
`_coronasAlphaNames` and `MoonSize`.

**Try:** use `CCoronas::LightsMult` in both. The PC build also has `CTimeCycle::GetSunSize()` as `m_fSunSize / 10.0f` (its
out-of-line copy at `6fa9f0` multiplies by 0.1, and `DoSunAndMoon`'s sizes are `m_fSunSize` times 2.7335 and 6, Android's
`/ 10.0f * 27.335f` and `* 60.0f` folded), and `ProcessLightsForEntity` stores a static shadow per light
(`CShadows::StoreStaticShadow`) that Android's lacks.
