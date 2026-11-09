# A CreateSubTask switch with no initial NULL

Family: flow

**Symptom:** a task's `CreateSubTask` has a leftover `sub eax, 516h` with no jump after it, falling into `xor eax, eax`
(`CTaskComplexGoToPointAiming::CreateSubTask`, `6688d0`), or its default case is a block of its own, `xor edx, edx /
mov eax, edx` and a copy of the epilogue, where Android's `CTask *pSubTask = NULL;` gives a `xor` at the top and one
shared exit (`CTaskComplexGoToPointAndStandStill::CreateSubTask`, `6682d0`). `default: return NULL;` and an empty
`default: break;` didn't give it.

**Try:** leave the pointer uninitialised and give `TASK_FINISHED` a case of its own besides the default, both setting it
to NULL: `CTask *pSubTask; switch (iSubTaskType) { ... case CTaskTypes::TASK_FINISHED: pSubTask = NULL; break; default:
pSubTask = NULL; break; }`. Both functions matched. Where the original does start with `xor eax, eax` and compares with
516h before its last case (`CTaskComplexGoToPointAndStandStillAndAchieveHeading::CreateSubTask`, `668d50`), keep the
`= NULL` and add only the `TASK_FINISHED` case.
