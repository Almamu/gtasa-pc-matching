# Junk after a ret goes with loop padding that's too short

Family: game

**Symptom:** `CGameLogic::RestorePedsWeapons` matches but for the padding before its loop, `lea esp, [esp]` of 3 bytes where cl gives 7
to reach a 16-byte boundary, and everything after it sits 4 bytes earlier. Its asm ends with `ret`, then `or eax, 09000FFFCh`. In
`DoWeaponStuffAtStartOf2PlayerGame` the same padding is 2 bytes against 3, the loop starts at an odd offset, the junk after the `ret` is
`sub al, 90h`, and `[esi + eax + 5a0h]` is encoded the other way round from cl's `[eax + esi + 5a0h]`. So the function was shortened after
compiling, by as many bytes as the junk's padding lost.

**Try:** leave it as a draft, as nothing in the source reaches this. Padding that depends on earlier functions was ruled out: reordering the
file and adding a function before it didn't move the padding by a byte.
