# Collision vertices are compressed here

Family: game

**Symptom:** a collision function multiplies a sign-extended `int16` by the float at `unk_858b88` (`0x3c000000`, 1/128):
`movsx`, `fild`, `fmul dword ptr ds:[unk_858b88]`, three times in `CCollisionData::GetTrianglePoint`, and once in the
unreferenced `sub_40EF90`. Android's `CompressedFloat.h` has `typedef class CVector CollisionVector;` with the comment
"collision vectors aren't compressed here", so its source has no such step.

**Try:** on PC a collision vertex is three `int16`s, 6 bytes apart (`lea eax, [eax + eax*2]; shl eax, 1`), and each component
is the value times 1/128. Don't take Android's `CollisionVector` for these: its layout and sizes aren't this build's. The
function and type names for the decompression aren't in Android, so keep placeholders.
