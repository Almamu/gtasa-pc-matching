# Switch case order picks which identical stores merge

Family: flow

**Symptom:** several switch cases end with the same store (`fstp [Cams + 0x210]`), and the original shares a different
one of them than ours does: an arm jumps into another case's store, but not the one ours jumps into.
`CCamera::StartTransition` (515200): MODE_FOLLOWPED's two arms and MODE_CAM_ON_A_STRING's two arms.

**Try:** order the cases as the original lays them out (here BEHINDCAR and BEHINDBOAT, which come between in the asm,
before CAM_ON_A_STRING): with the layout right, the merges came out right and the function matched.
