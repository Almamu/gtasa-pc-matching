# Identical if/else arms survive to colouring and merge after it

Family: flow

**Symptom:** you want a block boundary at colouring time (to change a range's priority sum) that leaves no code.
`if (x) {}`, a goto to the next line, `do {} while (0)` and the like are folded before colouring, and a real test
leaves its code.

**Try:** write the same statements in both arms of an if/else, on a condition the early folds can't decide. It
reaches `order regs` as two arm blocks and a join. Then the jump optimiser's `merge hoisted` (identical leading code
of both successors moved above the branch) and `merge sunk` (identical trailing code moved into the join) empty the
arms, and `retarget skip` deletes the branch and its test. In small cl 13 cases at the game's flags:
`if (t) Ext0(); else Ext0();`, with `t` an int parameter also used later (so it's in a register), leaves nothing.
With `t` read only by the test, its load (`mov eax, t`) stays, and so do a float test's `fld; fcomp; fnstsw`.
These conditions are folded early: a pointer that has been dereferenced before (`p->k = 3; if (p) ...`), `this`, and
a pointer already tested on that path. The arms only merge if their code is the same after colouring. Scratch
temporaries are picked after colouring, so `p->Set(n)` in both arms gets `lea eax` in one and `lea ecx` in the
other. Then only part merges and the test stays. In `CTaskUtilityLineUpPedWithCar::ProcessPed` (6513a0, hd53),
`if (*(int *)&vecOffset.z == 5) { *(CVector *)&matNew.tx = vecOffset; } else { the same }` before
`pPed->SetMatrix(matNew)` leaves no code: the arms' struct copy reuses the test's load of z. It moves the exception
state's 4 from 13 to 1. A compare with 0 there makes the 0 constant live across the earlier call, so it goes to a
callee-saved register. An inline call in the arms (`matNew.GetTranslate()`) changes x87 code elsewhere in the
function.
