# xor between two bools is `^`, not `!=`

Family: flow

**Symptom:** `mov cl, [a]; mov bl, [b]; xor cl, bl; je` (or `xor bl, byte ptr [c]` with one kept in `bl`) where
`a != b` on two `bool`s gives `cmp al, byte ptr [b]; je`. Twelve tests of `bFaceFacingCamera` in
`COccluder::ProcessOneOccluder`.

**Try:** `(a ^ b) && ...`. All twelve became `xor` (#308). The order of the operands made no difference in 32 combinations,
and `Bool8` or `Int8` for the array changed the code that fills it.
