# A store just before the end, with its own return, gets its own epilogue

Family: flow

**Symptom:** the last `if` only stores a field, and the original sets the return register before the test. The store's
branch then has its own epilogue, with the store scheduled among the pops, and the other path jumps to a second copy.
cl here sets the return register in one shared epilogue that both paths reach, so the function comes out shorter. Seen
in `CTaskSimpleFight::ChooseAttackPlayer` (624710, #254): `if (fBestHeading > -10.0f) pPed->m_fDesiredHeading = ...;`
at the end of `if (bLookForTarget)`, then `return nChosenMove;` (23 bytes off).

**Try:** give the store's branch a return, and the enclosing block a return right after the `if`:
`if (x) { store; return v; } return v; } return v;`. That matched, and so did an `else return v;` after the branch, and
`if (!(x)) return v; else { store; return v; }`. A return in the branch alone, with the enclosing block falling through
to the function's last return, didn't. Nor did the test inverted with an early return.
