# A callee's body lets the caller's temporaries share a slot

Family: locals

**Symptom:** the frame is one `CVector` (12 bytes) bigger than the original's, every slot above it is shifted, and cl's
listing shows a group of temporaries (here the `matB * ...` and `Multiply3x3(...)` results of the line and final loops)
with a slot of their own, where the original puts them in a block-scoped local's slot (`sphereBoundB`'s, and a
function-scoped one's). In `CCollision::ProcessColModels` (`4185c0`) this happened with `TestSphereTriangle` (a draft in
`#ifdef NONMATCHING`) declared only. Moving `sphereBoundA` into a block to free its slot made `sphereBoundA` and
`sphereBoundB` share one instead, and declaring `sphereBoundB` at function scope made it worse (0x108 against 0xf0).

**Try:** compile with the callee's body: with `TestSphereTriangle`'s visible (taken out of `#ifdef NONMATCHING`, or with
`try-func --draft`) the frame was the original's 0xf0 and every slot in place, with the source as Android has it. As in
`docs/symptoms/*a-visible-callee-lets-a-load-survive-the-call*`, a caller that only matches in the non-matching build is
waiting for a callee's body.
