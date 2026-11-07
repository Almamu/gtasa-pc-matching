# CRGBA's constructor is a call, but CPostEffects builds colours in place

Family: game

**Symptom:** `CRGBA::CRGBA(UInt8, UInt8, UInt8, UInt8)` has its own copy at `7170c0` (`color.cpp`, matched), but
`CPostEffects::HeatHazeFX` sets its `colDummy`'s four bytes with `mov byte ptr [esp+N], 0` and `CPostEffects::Render`
stores each `ftol`ed post-effect channel straight into a stack byte, where Android constructs `CRGBA`s.

**Try:** in `HeatHazeFX`, `RwRGBA colDummy = {0, 0, 0, 0};` matches (#40). `Render` (`7046e0`) is still in asm: its two
`CRGBA`s will need the same treatment, or the constructor has to be inline somewhere this file can see.
