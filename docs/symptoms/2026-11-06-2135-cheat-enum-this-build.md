# The cheat enum is shorter here than on Android

Family: game

**Symptom:** `CCheat::IsCheatActive(FASTWEATHER_CHEAT)` with Android's enum reads the wrong byte of `m_aCheatsActive`, and the
compare shows a different displacement.

**Try:** this build has fewer cheats, so take the index from the asm, as the offset from `m_aCheatsActive` (0x969130). `CClock::Update`
reads +11 for FASTWEATHER_CHEAT, and +55 and +56 for MIDNIGHT_CHEAT and DUSK_CHEAT, where Android has 21, 66 and 67. The two gaps differ
too (44 here, 45 there), so it's not a constant shift: `src/Game/Control/cheat.h` gives each value by hand.
