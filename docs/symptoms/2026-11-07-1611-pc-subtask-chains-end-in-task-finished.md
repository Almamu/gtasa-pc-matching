# PC's two-step heading tasks end their chain with TASK_FINISHED

Family: game

**Symptom:** `CTaskComplexObserveTrafficLightsAndAchieveHeading::CreateSubTask` (`631990`) and
`CTaskComplexCrossRoadLookAndAchieveHeading::CreateSubTask` (`631b60`) compare against 0x516 (`TASK_FINISHED`) besides
their two task types, and return NULL for it; their `CreateNextSubTask`s (`631a70`, `631c40`) test the second subtask's
type too and pass `TASK_FINISHED` for it, where Android's only test the first (`ACHIEVE_HEADING`) and return NULL.

**Try:** a `case CTaskTypes::TASK_FINISHED: pSubTask = NULL; break;` in `CreateSubTask`, as in
`CTaskComplexSitDownThenIdleThenStandUp`'s, and `CreateNextSubTask` as a two-case `switch` on
`m_pSubTask->GetTaskType()` (first subtask, then second with `TASK_FINISHED`) into a `pNextSubTask` that starts NULL.
