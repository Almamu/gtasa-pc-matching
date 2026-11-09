# An if/else around the work saves a register late

Family: locals

**Symptom:** the original pushes `ebx` in the middle of the function (`push ebx` just before `xor bl, bl` for a
`bool`), keeps a pointer in `esi` and in a stack slot before that, and pops `ebx` on the early way out; yours pushes all
four registers in the prologue and keeps the pointer in `ebx` throughout, so every slot and register differs. Seen in
`CAutomobile::UpdateMovingCollision` (`6a1460`, #273), with an early `if (!...) { ...; return bMovedStuff; }` in front of
the work.

**Try:** Android's shape: `if (cond) { the work; bMovedStuff = true; } else { ...; } return bMovedStuff;`. cl then saves
`ebx` only for that region, as the original does (2206 bytes off went to 1214, and the rest was other fixes).
