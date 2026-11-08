# CTaskTimer::Stop's subtraction doesn't come out

Family: order

**Symptom:** an inlined `CTaskTimer::Stop` where the original loads the start time and the duration into two registers,
stores the stopped flag, then does `mov eax, [now]; sub eax, edx; sub ecx, eax` (duration minus elapsed), and cl does
`sub ecx, [now]; add eax, ecx` (duration plus start minus now). Seen in the timed enter-car tasks' `MakeAbortable` and
`StopTimer` (`63ae60`, `63aff0`, `63b120`, `63b2e0`, #31); the same sequence is still in asm in `CTaskComplexSunbathe` and
`CTaskComplexGoToPointAndStandStillTimed`.

**Try:** nothing found. `m_iDuration -= GetTimeElapsed()`, `m_iDuration = m_iDuration - GetTimeElapsed()`, an `int32` or
`uint32` local for the elapsed time, casts of either operand, `AddTime(-GetTimeElapsed())`, `m_iDuration = GetTimeLeft()`
and `start + duration - now` in either order all fold to the same `sub`/`add`. Those four are drafts.
