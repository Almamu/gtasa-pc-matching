# A flag compared with `== TRUE` keeps TRUE in a register, set again after anything that takes it

Family: registers

**Symptom:** a RenderWare draft built with VC6 has the original's flow, but the original holds 1 in a callee-saved
register all through: `mov edi, 1` after a lock call and again on the path that skips it, `mov edi, 1` after each
`rep movsd` (which uses edi), the flags stored from it (`mov [esp+10h], edi`), the unlock tests as `cmp eax, edi` /
`jne` and the result as `mov eax, edi`. VC6 with `if (unlockPalette)` tests the flags with `test` and never sets edi to 1.
Seen in `_rwD3D9ImageGetFromRaster` (7ff270, d3d9convrt.c), 336 bytes off.

**Try:** compare the flags with TRUE, `if (unlockPalette == TRUE)` / `if (unlockPixels == TRUE)`. VC6 then keeps TRUE in
edi for the stores, the tests and the `return TRUE`, and sets it again after the copies, as the original does. With that,
and the image depths as an if chain with 32 first (the original tests 32, then 8, where a `switch` tests 8 first), the
function matched. Without the `== TRUE` it stays 328 bytes off.

A `cmp reg, reg` against a register that the code keeps setting to 1 is the sign: the source compared with TRUE.
