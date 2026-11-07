# EH state numbers count an inlined function's `new`s

Family: classes

**Symptom:** a `new` in the original sets `[esp + N]` to a state far above yours (0xa where you have 2), and the states jump
in steps: `CTaskComplexKillCriminal::CreateFirstSubTask` has 0xa, 0xb-0xd, 0x1a, 0x20, 0x29.

**Try:** the gaps are whole copies of an inlined function with one state per `new`, whether or not the copy's other cases
survived. `CreateSubTask` has nine `new`s, so each inlined call takes nine states: 2-0xa, 0xb-0x13, 0x14-0x1c and so on, and
the offset within a copy says which case it is. What looked like a hand-written `if (m_pSubTask && type == LEAVE_CAR) ...
else new CTaskComplexLeaveCar(...)` was `CreateSubTask(TASK_COMPLEX_LEAVE_CAR, pPed, false)`. The function has to be defined
above its callers in the file for `cl` to inline it there.
