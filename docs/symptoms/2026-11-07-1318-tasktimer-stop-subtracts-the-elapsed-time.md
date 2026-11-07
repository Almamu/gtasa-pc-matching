# CTaskTimer::Stop subtracts the elapsed time

Family: order

**Symptom:** every PC copy of `CTaskTimer::Stop` seen (`6686a0`, `668640`, `63aff0`, `6694e0`) loads the start time and
the duration, sets the stopped flag, then does `mov eax, [now] / sub eax, edx / sub ecx, eax`: the duration minus
(now - start). `TaskTimer.h`'s `m_iDuration = m_iDuration - GetTimeElapsed()` compiles to `start - now` added to the
duration, and so do `m_iDuration -= GetTimeElapsed()`, a local for the elapsed time, `(int32)` casts around the
subtraction, `m_iDuration + m_iStartTime - now`, and `uint32` for either member: `cl` reassociates them all.

**Try:** not found yet. `CTaskComplexGoToPointAndStandStillTimed::MakeAbortable` and `StopTimer` are drafts for it (#52).
The header's comment about `CTaskComplexEnterCarAsDriverTimed::StopTimer` is Android's, about the ARM build.
