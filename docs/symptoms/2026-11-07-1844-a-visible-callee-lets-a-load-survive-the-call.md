# A draft callee's body lets a load survive the call

Family: calls

**Symptom:** the caller reloads a member after a call to a function in the same file that's still a draft, where the
original keeps the value it loaded before the call in a register (or the original reuses a dead argument's stack slot
for a local, where yours takes a slot of its own). In `CCollision::SphereVsEntity` (`41a5a0`) the inlined
`CalculateTrianglePlanes(&colModel)` reloads `colModel.m_pColData` and keeps `colModel` on the stack, where the original
tests and passes the `pColData` it already has in `ebx`. In `ProcessLineOfSight` (`417950`) the frame was 4 bytes bigger,
as `fRatio` got a slot of its own where the original keeps it in `colModel`'s argument slot, and both it and
`ProcessVerticalLine` (`417bf0`) stored `fRatio` before the sphere loop's first test, not after.

**Try:** take the callee's `#ifdef NONMATCHING` off, as `docs/symptoms/*a-draft-callee-can-stay-outside-nonmatching*`
does for registers. `cl` then sees that the callee doesn't write the member: `SphereVsEntity` matched with `TestSphereBox`'s
body visible (not `TestSphereTriangle`'s), and the two line functions with `ProcessLineTriangle`'s, all three with their
sources unchanged. The drafts aren't accepted, so their bytes aren't linked. `try-func.py --draft` on the caller shows it:
a caller that only matches in the non-matching build is waiting for a callee's body (#17).
