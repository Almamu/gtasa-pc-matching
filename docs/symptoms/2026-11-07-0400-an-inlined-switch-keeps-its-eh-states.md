# A call folded to NULL still numbers its exception states

Family: classes

**Symptom:** the code matches but for the state numbers, in `CTaskComplexFollowLeaderInFormation::ControlSubTask`: the original writes
`mov dword ptr [esp + 4Ch], 8` and `mov byte ptr [esp + 48h], 0Fh` for a stack task where ours has 0 and 7, and its `xor ebp, ebp` for a
missing leader looks like a plain `pReturnTask = NULL`.

**Try:** `pReturnTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);`. The call inlines and folds to NULL, but the `new`s of the
`switch` it folded away keep their states, here 0 to 7, so everything after them moves up by 8.
