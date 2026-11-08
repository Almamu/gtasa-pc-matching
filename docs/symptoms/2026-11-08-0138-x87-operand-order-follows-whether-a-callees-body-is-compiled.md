# x87 operand order follows whether a callee's body is compiled

Family: floats

**Symptom:** an `fld a / fadd b` where the original has `fld b / fadd a` (or `fld c / fmul m` for `fld m / fmul c`), both
operands memory, and neither operand order in the source changes it. In `CCollision::ProcessColModels` (`4185c0`) the
inlined `TestSphereBox` loads the centre before the radius at five sites. Which sites differ depends on what else the file
compiles: with `ProcessSphereTriangle`'s body (a draft in `#ifdef NONMATCHING`) the first sphere loop's x flips and the
first disk loop's y and z flip back, with its body unchanged and `ProcessColModels` untouched. Adding a statement to
`ProcessSphereTriangle` changed nothing, so it's whether the body is there, not what's in it. In a test file, how
`TestSphereBox`'s own three tests come out (centre or radius first) changed when one test compared `box.m_vecMin.y >
...` instead of `... < box.m_vecMin.y` or read the radius through an inline accessor, and with the real headers no mix of
five natural forms gave the original's x, radius, z order for the out-of-line copy (`4120c0`).

**Try:** check a near miss of this kind with `try-func --draft` (or `--flags /DNONMATCHING`) as well as without, and
note in the draft which callees' bodies change it: the original was compiled with every body there. It wasn't solved for
`ProcessColModels` or `TestSphereBox`.
