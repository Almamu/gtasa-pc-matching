# A reused local's slot says which variable a later value went in

Family: locals

**Symptom:** the code and frame size are the original's, but three slots rotate: a value set in a later pass of the
function sits in the slot of a different variable than the one the source assigns it to. Seen in
`CStreaming::DeleteRwObjectsBehindCamera` (40d7c0): each branch has two passes with the same `nStart`, `nEnd` and
`direction`, and Android sets the second pass's far bound (`posnSectorX + 10`) as `nStart` and its near bound as `nEnd`,
walking `for (i = nStart; i != nEnd; i -= direction)`. The original keeps the second pass's start in the first pass's
`nEnd` slot, and its end in the slot `nStart` shares with `dirX` (dead by then). Declaration orders, scopes and valued
locals didn't move it.

**Try:** when a slot holds what reads as another variable's value, swap which variable each assignment goes to, keeping
what's computed. Here the second pass as `nStart = near; nEnd = far; for (i = nEnd; i != nStart; i -= direction)`
matched. It's a renaming, not code bent for cl: the slots show the variable identities, and the bounds then mean
the same thing in both passes, with the second walked backwards. So it isn't a FAKEMATCH, as with
[2026-11-11-2007](2026-11-11-2007-a-pointer-or-null-return-branches-when-the-argument-is-cleared.md).
