# `CTaskTimer::Stop` keeps `dur - (now - start)` once `GetTimeElapsed` tests the flag

Family: order

**Symptom:** an inlined `CTaskTimer::Stop` loads the start into a register, stores `m_bIsStopped`, loads the time into
`eax` and computes `sub eax, edx` / `sub ecx, eax` (`dur - (now - start)`), where ours computes `sub ecx, [now]` /
`add eax, ecx` (`dur + (start - now)`). Seen in every timed task's `StopTimer` and `MakeAbortable` (63ae60, 63aff0,
63b120, 63b2e0, 668640, 6686a0, 6694e0) and in `CTaskComplexSunbathe::ControlSubTask` (6381a0). `cl` reassociates
`a - (b - c)` into `(a - b) + c` however it's written: `-=`, `x = x - e`, a local for the elapsed time, a `__forceinline`
or static getter, `int`/`uint32` for each of the start, duration and result in all eight combinations, casts, a pointer,
an early return, a setter, `-(e - x)` and `x + start - now` all gave the same bytes.

**Try:** give `GetTimeElapsed` the same `m_bIsActive` test as `GetTimeLeft`:
`if (m_bIsActive) return CTimer::GetTimeInMilliseconds() - m_iStartTime; return 0;`. The original's out-of-line copies
sit together at 62eb80 (`GetTimeLeft`), 62eba0 (`GetTimeElapsed`, which has the test and `xor eax, eax`) and 62ebc0
(`Stop`), and all three, the seven functions above and Sunbathe's `ControlSubTask` match with it. The test is redundant
inside `Stop`'s own, so it leaves no code, but the conditional return keeps the subtraction from being folded.
