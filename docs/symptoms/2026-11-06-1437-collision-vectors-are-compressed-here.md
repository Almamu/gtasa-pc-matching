# Collision vectors are compressed here

Family: game

**Symptom:** Android's `CompressTranslationVector` is an inline copy, as its `CollisionVector` is a `CVector`, but here
`CAutomobile::UpdateMovingCollision` calls a function, `dummy_536E90`, that multiplies each of three floats by `128.0f` and
stores them as shorts at 0, 2 and 4, with the destination as the first `cdecl` argument.

**Try:** `CollisionVector` is a `CompressedVector` (three `int16`s, 1/128 of a unit each) and `CompressTranslationVector`
is an ordinary function, `src/Game/Collision/CompressedFloat.h`. `cv.x = v.x * 128.0f;` for each matched straight away.
Expect `DecompressTranslationVector` to divide by 128 the same way.
