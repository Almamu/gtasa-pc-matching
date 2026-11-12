# A no-op float cast works like redundant brackets

Family: floats

**Symptom:** a matched function carries a `(float)` cast on an expression that is already `float` (the "float cast moves
a product's store" symptom of 2026-11-08-1520): without it one x87 store comes a place later.

**Try:** drop the cast and keep its brackets, or use Android's macro whose outer brackets do the same. `(float)(e)`
compiles like `(e)`, so the brackets are what cl 13 reacts to (as in #1706's redundant-parentheses symptom). On main of
2026-11-12 this removed every such cast: `(fEventVolume - 2.0f)` and `(fEventVolume + fBonnetVolume)` as
`CAESound::Initialise` arguments in AEVehicleAudioEntity.cpp (4f6420, 4f7580, #1276); `fUse = DEGTORAD(fUse);` with
`DEGTORAD(x) ((x) * PI / 180.0f)` in ADD_ATTRACTOR (490db0, #1129); `SetRotateZ(DEGTORAD(temp_float))` in ROTATE_OBJECT
(481300), and bracketed per-frame velocity terms `(NewX / 50.0f)` and screen-stretched X products in
ADD_TO_OBJECT_VELOCITY / DRAW_SPRITE / DRAW_RECT (483bd0, #1103).

Brackets in one place can undo brackets in another place in the same function: in 483bd0, bracketing all three velocity
terms works with the two X products bracketed or with MinX alone, and all four rectangle values bracketed works with
only the x velocity term, but not all seven at once. Try the bracket sets together, not one at a time.

Related: a pair of brackets round `(a + b) * 0.5f` stops cl folding the 0.5 with a following `/ 50.0f` (as the
2026-11-07-1311 bracketed-product symptom has it), which removed CEntity::LivesInThisNonOverlapSector's two middle
locals (533050, #869).
