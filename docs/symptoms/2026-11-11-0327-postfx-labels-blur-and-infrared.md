# CPostEffects' blur labels are Android's manual SpeedFX, and the two infrared colours' labels were swapped

Family: game

**Seen** while matching `CPostEffects::Render` (7046e0):

- `_setBlurLevel` (700be0), `_blurLevel` (c402c8) and `_forceBlur` (c402c7) are Android's
  `CPostEffects::SpeedFXManualSpeedForThisFrame`, `m_fSpeedFXManualSpeedCurrentFrame` and `m_bSpeedFXTestMode`: Render
  uses them exactly where Android's does (`if (m_bSpeedFXTestMode) SpeedFXManualSpeedForThisFrame(1.0f)`, the
  `== 0.0f` test and the nitro path's `goto`). PC's `SpeedFXManualSpeedForThisFrame` is out of line and clamps to 0..1,
  where Android's inline only clamps at 0. The Android names were added as second labels in the asm.
- The labels `_ZN12CPostEffects19m_InfraredVisionColE` and `_ZN12CPostEffects23m_InfraredVisionMainColE` sat on each
  other's data: the one called `m_InfraredVisionMainCol` held (110, 40, 60, 255), Android's `m_InfraredVisionCol`, and
  Render passes it first, as Android's `InfraredVision(m_InfraredVisionCol, m_InfraredVisionMainCol)` does. Only Render
  read them, so the two names were swapped in asm/data and the function matched with Android's call.
- The radiosity call's `if` is the other way round on PC (`if (!m_bRadiosityBypassTimeCycleIntensityLimit)` first),
  and the water ripple's x offset matched only with Android's `m_xoffset * fXoffsetFactor * (RsGlobal.screenWidth /
  640.0f)`, not with the file's `SCREEN_SCALE_X` macro around the product.

**Try:** when a name check says a reference went to a label whose data doesn't fit the use, read the data before
renaming anything: a pair of mislabelled neighbours shows as each one's value matching the other's Android
initialiser.
