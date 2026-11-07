# One value in two stack slots is two variables

Family: locals

**Symptom:** the original stores one result twice, `fst [esp+a]; fstp [esp+b]`, and the frame is a slot bigger than ours.
In `CGlass::GeneratePanesForWindow` (71b620) `UpLength / UpRepetitions` goes to two slots: one is `UpScale`, the other is
read only for `pNewPane->ScaleShatteredTexture`, where Android assigns `UpScale`.

**Try:** write the expression again where the second slot is read (`ScaleShatteredTexture = UpLength / UpRepetitions`):
`cl` computes it once, outside the loop, and keeps both homes. The frame and the function matched.
