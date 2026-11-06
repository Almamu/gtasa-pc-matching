# Code ahead of a branch may come from inside both sides

Family: flow

**Symptom:** the compare comes first and its `jne` only after a calculation, with two values staying on the x87 stack that yours spills, as in `CGeneral::GetRadianAngleBetweenPoints`: `fcomp x; fnstsw ax; fcom y; test ah, 41h; fdiv; fld1; fpatan; fnstsw ax; jne`.

**Try:** move the calculation into every branch. The compiler hoists an expression all the branches share up to just before the jump, which a local computed ahead of the `if` can't do. Android's `fReturnAngle = CMaths::ATan(fXdiff / fYdiff)` ahead of the `if`s spilled `fXdiff` and came to 0x9e bytes, and `ATan(fXdiff / fYdiff)` in each of the four `return`s matches.
