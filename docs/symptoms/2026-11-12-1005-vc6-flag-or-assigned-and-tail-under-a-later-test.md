# VC6: a flag or-assigned from FALSE, and a shared tail under a later test

Family: flow

**Symptom:** RenderWare drafts where every instruction is the original's but (a) a boolean worked out from a `&&` lands
straight in a callee-saved register pushed on entry, where the original works it out in eax and only pushes ebp to
copy it there (and pops ebp right after its last test); or (b) the code a whole if/else-if chain shares is repeated in
each arm, where the original keeps one copy in the first arm, has the other arms jump into it, and sends the arm that
skips it straight to the return.

**Try:** (a) start the flag at FALSE where it's declared and or the first test into it (`RwBool triggered = FALSE;`
... `triggered |= (a > b) && (c <= b);`), as the loop arm already does with `triggered |=`: matched
`RtAnimInterpolatorSubAnimTime` and takes `RtAnimInterpolatorAddAnimTime` from 6 to 2 instructions (rw6a, not kept:
another agent's draft). (b) let the arms only set the value they choose and write the shared code once after the chain,
under a test of that value (`if (D3D9UseVersion) { ...max constants... }`): VC6 threads the jumps through the test from
the stores it can see, which reproduces the original's layout; matched `_rpD3D9VertexShaderCacheOpen` (64 bytes off
with the code in each arm). Related layout fix: turning a two-way test round so the arm whose last statement equals
another branch's (`spSect = pspPlane->rightSubTree`) is the one VC6 tail-merges took `WorldCameraSync` from 47 to 34
instructions.
