# A float compare whose result is unused is two arms storing the same value

Family: flow

**Symptom:** the original compares a float (`fcomp [c]` or `fcom`) and stores the flags (`fnstsw ax`) but never tests
them, often with an unrelated store or load between the two; cl drops a compare whose bool is unused, so ours has
neither instruction. `CCamera::ResetDuckingSystem` (50cef0) and `HandleCameraMotionForDuckingDuringAim` (50d090) do
this where Android has an unused `bool bPedIsMoving = speedSqr > 0.001f * 0.001f;`.

**Try:** an `if`/`else` on the same test whose arms store the same value:
`if (speedSqr > 0.001f * 0.001f) m_duckZMod_Aim = -0.35f; else m_duckZMod_Aim = -0.35f;`. cl merges the arms but keeps the
compare, and both functions matched. Probably two tweak values that happened to be equal in the original.
