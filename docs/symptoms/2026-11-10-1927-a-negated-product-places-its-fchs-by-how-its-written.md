# Where a negated product puts its `fchs` depends on how the negation is written

Family: floats

**Symptom:** the same instructions as the original's, `fld [time step]; fmul [local]; fchs` before a call to
`operator*(float, const CVector &)`, but the `fchs` scheduled one instruction away from the original's: ours had
`push ecx; fchs; mov edi, eax; fstp [esp]; lea eax, [esp + 2Ch]`, the original `push ecx; mov edi, eax; fchs; lea eax,
[esp + 2Ch]; fstp [esp]`. Seen in `CBmx::ProcessAI` (6c1470, #275), the lean force's `ApplyTurnForce`, when it was the
last 10 bytes of the function.

**Try:** Android's `-fLeanForce * CTimer::GetTimeStep()` rather than `-(CTimer::GetTimeStep() * fLeanForce)`. Both
load the time step first and negate after the multiply, so the instructions are the same, but only Android's spelling
gave the original's order, and the function matched. `-(fLeanForce * CTimer::GetTimeStep())` gave the same bytes as
the bracketed form.
