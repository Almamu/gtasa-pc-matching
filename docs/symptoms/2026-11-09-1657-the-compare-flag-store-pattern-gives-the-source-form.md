# The compare flag's stores in a script switch give the source form of each case

Family: flow

**Symptom:** a `ProcessCommandsNNNToNN99` case that ends in `UpdateCompareFlag` differs only in how the flag reaches the
call, and the cross-jumped tails and registers of unrelated cases differ with it. Seen across `ProcessCommands500To599`
(47e090), `700To799` (47fa30) and `2500To2599` (47a760), #65 and #63.

**Try:** read the flag's stores. `mov [esp+N], al / mov reg, [esp+N] / push reg` after a call returning `bool` is
`LatestCmpFlagResult = f(); UpdateCompareFlag(LatestCmpFlagResult);` (`UpdateCompareFlag(f())` pushes `eax` directly).
`mov byte ptr [esp+N], 0` before the test, then a jump over `mov byte ptr [esp+N], 1`, is `LatestCmpFlagResult = FALSE;
if (x) LatestCmpFlagResult = TRUE;`. A `setne`/`sete` into the slot (`test al, al; setne dl` after a `bool` call, or
`shr cl, 5; not cl; and cl, 1` for a flag bit) is an `if (x) ... = TRUE; else ... = FALSE;` (or the reverse), which `cl`
turns into the set instruction; `LatestCmpFlagResult = !(x & 0x20)` or `= f()` gives other code. A direct `push` of a
`sete` result is `UpdateCompareFlag(a == b)`. Getting every case's form right is what lined up the shared tails: in
2500To2599 `LatestCmpFlagResult = FALSE;` before the conditions of case 2587, and the flag set before clearing
`bHasBeenResprayed` in 2581, decided which cases' tails merged.
