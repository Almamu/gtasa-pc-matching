# Early returns jump to the end: the original returns constants, not the flag

Family: flow

**Symptom:** the original's early `return false`/`return true` are long jumps to two epilogues at the end of the
function (`xor al, al` and `mov al, 1`), which the success paths share, where `cl` gives each early return its own
epilogue in place and ends with `mov al, [flag]` or a `setne`.

**Try:** end the paths with `return true;` and `return false;` instead of setting a flag and returning it once.
`CPed::PositionPedOutOfCollision` (5e0820, #23) went from 2506 to 949 bytes off with Android's `return bDone` written as
a `return true` at the end of each success block and `return false` at the bottom.
