# Two arms share their last call only when it's the last statement of both

Family: flow

**Symptom:** the original has one `call CMatrix::RotateZ` that two arms of an `if`/`else` reach (the short arm does its
`rand()` and jumps to the long arm's call); ours has one in each arm. Android's arms each end in
`OurMat.RotateZ(RandomRot); AlongLine += CarWidth * 0.5f;` (or `CarLength`). Seen in
`CRoadBlocks::CreateRoadBlockBetween2Points` (`4619c0`, #54).

**Try:** move the statement that differs above the call, so that both arms end in the same `OurMat.RotateZ(RandomRot);`:
cl then merges the tails. In the original the `AlongLine +=` sits at the very top of each arm (its `fld`/`fadd`/`fstp`
come before the matrix stores), so put it there.
