# A constant ternary for a subtask type is two calls

Family: flow

**Symptom:** `CreateSubTask(pPed->m_nPedFlags.bInVehicle ? A : B, pPed)`, as Android writes it, compiles to `and / neg /
sbb / and / add` choosing the constant, where the original tests the flag and has a `push` and a `call` on each side
(`CTaskComplexGoToPointAndStandStill::CreateFirstSubTask` `66dc40`, `CreateNextSubTask` `66dba0`, and the copy inlined
in `CTaskComplexGoToPointAndStandStillTimed::CreateFirstSubTask` `66dc90`).

**Try:** an `if` with a call in each branch. All three matched.
