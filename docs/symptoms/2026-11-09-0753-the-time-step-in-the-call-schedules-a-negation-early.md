# The time step in the call schedules a negated force's fchs early

Family: floats

**Symptom:** the same instructions as the original's, but in a vector call argument `-fForce * GetMatrix().GetUp()` the
`fchs` comes after a `mov edi, eax`, and the `fstp dword ptr [esp]` of the scalar after the `lea eax, [esp + N]` of the
result, where the original has `fchs; mov edi, eax; fstp; lea`. Seen in the second of two identical lean blocks in
`CQuadBike::ProcessAI` (`6ce460`, #280), written as Android has them: `fLeanForce *= CTimer::GetTimeStep();` then
`ApplyTurnForce(-fLeanForce * GetMatrix().GetUp(), ...)`. The first block came out right with the same source.

**Try:** take the time step in the call, `ApplyTurnForce(-fLeanForce * CTimer::GetTimeStep() * GetMatrix().GetUp(), ...)`,
as `CBike::ProcessAI` writes it: both blocks match (it still loads the time step first and multiplies by the force).
`CTimer::GetTimeStep() * -fLeanForce` matched too. Casts, a local for the negation, `-(ts * f)`, `*= -ts`, `0.0f - f` and
declaration order didn't.
