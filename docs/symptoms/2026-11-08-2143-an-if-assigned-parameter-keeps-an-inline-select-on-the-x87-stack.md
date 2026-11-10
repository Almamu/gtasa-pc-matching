# An inline that clamps its parameter in place picks the value on the x87 stack

Family: calls

**Symptom:** where an inline clamp is stored to a global, the original loads the value twice and picks it or the
constant on the x87 stack before one `fstp` (`fld [x]; fld [x]; fcomp [k]; test ah, 41h; jp L; fstp st(0); fld [k];
L: fstp [global]`), and its out-of-line copy tests `test ah, 41h; jp` and stores the constant first. Android's
`ms_fTimeStep = timeStep > 0.00001f ? timeStep : 0.00001f;`, `MAX` or `CMaths::Max` give two `mov` stores, one per arm,
with the constant's arm moved away (`CTimer::SetTimeStep` inlined at the end of `CPhysical::ApplySpeed`, 547b80, and in
`CPhysical::ProcessCollision`, 54dfb0; its out-of-line copy is `sub_541f40`).

**Try:** clamp the parameter and store it once: `if (timeStep <= 0.00001f) timeStep = 0.00001f; ms_fTimeStep = timeStep;`
(PC's `Timer.h` now). Both functions matched. ApplySpeed then also needed `-CTimer::GetTimeStep()` where Android reads its
local copy, `-fTimeStep`: with Android's header cl had folded the two.
