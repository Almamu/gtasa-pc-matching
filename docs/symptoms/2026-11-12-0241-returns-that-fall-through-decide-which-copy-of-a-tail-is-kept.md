# Returns that could fall through decide which copy of a shared tail is kept

Family: flow

**Symptom:** several arms end in the same statements (a call, a store, `return false`), cl cross-jumps them into one
copy, and the original keeps another arm's copy than this does: here two arms jump into the last arm's copy, where the
original keeps the first arm's and the others jump back into it (and this has one more epilogue at the end).

**Try:** drop the `return` from the arms whose return the end of the function would reach anyway, so they fall through
to the final `return`. `CTaskInteriorLieInBed::ProcessPed` (6772e0, 911 bytes off) matched with the `return false`
of the two `m_animOffset + 1` arms gone (only one of them gone was no better, as the draft's comment had found); the
`m_animOffset + 2` arm, which must return, keeps the tail as in the original.
