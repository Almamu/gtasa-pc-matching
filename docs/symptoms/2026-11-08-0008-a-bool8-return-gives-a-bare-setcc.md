# A Bool8 return gives a bare setcc

Family: flow

**Symptom:** a one-line test ends in `cmp byte ptr [global], 1 / setne al / ret`, where `bool f() { return g != 1; }`
gives `mov cl, [global] / xor eax, eax / cmp cl, 1 / setne al`. Seen in `replayNotInProgress` (`45c440`, #50), whose
label has no decoration to give its return type.

**Try:** return the game's `Bool8` (an `unsigned char`): `Bool8 replayNotInProgress() { return CReplay::Mode != 1; }`
matched. For a `bool` function, decompiling.md's `if (x != y) return true; return false;` is the other way to the same
bytes.
