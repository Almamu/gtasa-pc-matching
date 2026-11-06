# This build's HUD colours aren't Android's

Family: game

**Symptom:** `CHudColours`'s constructor here sets 15 colours (`__vector_constructor` with a count of `0Fh`, stores up to
`[esi + 03Bh]`), where Android's has 16. None is `100, 156, 204` (Android's `HUD_COLOUR_NEWBLUE`), and the fifth is
`225, 225, 225` where Android's `HUD_COLOUR_WHITE` is `255, 255, 255`.

**Try:** take the values from the constructor's stores, not Android's source. `src/Game/FrontEnd/hud_colour.h` has
Android's enum less `HUD_COLOUR_NEWBLUE`, so every index after `HUD_COLOUR_LIGHTBLUE` is one lower than Android's: check
any `HudColour.GetRGBA(n)` caller's constant against this enum, not Android's.
