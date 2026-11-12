# A flag tested negated first is threaded into each case

Family: flow

**Symptom:** after a `switch` whose cases set a local `bool` (false at its declaration, set true in two cases), the
original gives every case that leaves it false its own copy of the flag's `else` store (`mov [esi + 58h], 0`) and a jump
to the shared return, and the cases that set it jump into the true arm; ours joins all cases at one `test` of the flag.
36 bytes short. Seen in `CTaskComplexKillPedOnFootArmed::CreateNextSubTask` (62c190, #254), which ends in Android's
`if (bNeedToMoveInCloser) { if (m_iNeedToMoveInCloserTime == 0) m_iNeedToMoveInCloserTime = Now; } else
m_iNeedToMoveInCloserTime = 0;`.

**Try:** test the flag the other way round as one chain, `if (!bNeedToMoveInCloser) m_iNeedToMoveInCloserTime = 0; else
if (m_iNeedToMoveInCloserTime == 0) m_iNeedToMoveInCloserTime = Now;`: it matched. `bNeedToMoveInCloser == true`, an
`int` flag, dropping the unused `bLOSBlocked` and `if (flag && time == 0) ... else if (!flag) ...` didn't move it.
