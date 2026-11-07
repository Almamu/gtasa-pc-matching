# CSprite::RenderOneXLUSprite takes thirteen arguments here

Family: game

**Symptom:** a call to `CSprite::RenderOneXLUSprite` (`70d000`) with two `push 0` too many before the alpha, as Android's
declaration ends with `bool8 FlipU, bool8 FlipV, float uvPad1, float uvPad2`. Seen in `CClouds::Render` (`713950`), whose
moon and star sprites push only two zeros after the alpha.

**Try:** declare it without `uvPad1` and `uvPad2` (`src/Game/Renderer/Sprite.h`); `CClouds::Render` then matched.
