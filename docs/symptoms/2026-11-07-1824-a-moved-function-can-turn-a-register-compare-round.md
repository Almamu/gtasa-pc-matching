# A moved function can have a register compare turned round

Family: tools

**Symptom:** a function right but for one `cmp` between two byte registers, which the original encodes `38 C2` where cl
gives `3A D0` (both read `cmp dl, al`). `CPathFind::SwitchOffNodeAndNeighbours` (`452160`, #25) has it in its
`SwitchedOff != bWhatToSwitchTo` test, and the cracked exe has a `jmp` into `.HOODLUM` at its start, so it's one of the
moved functions. In functions that weren't moved cl's `3A D0` is what's there (`FindNodeClosestInRegion`, `44f2c0`, whose
asm has it as `db 03Ah,0D0h`).

**Try:** nothing in the source: it's the reg/rm direction bit flipped, the register-register form of the swapped base and
index of docs/decompiling.md's moved functions. Draft it with that said, after comparing the two exes at the function.
