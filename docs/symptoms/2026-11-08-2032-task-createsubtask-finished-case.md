# A task's CreateSubTask compares TASK_FINISHED, which Android's source doesn't have

Family: flow

**Symptom:** a task's `CreateSubTask` or `CreateNextSubTask` compares one more value than Android's switch has (`cmp ecx, 516h`,
which is `TASK_FINISHED`), then `jne` past a `xor eax, eax` to the shared return, and a `CreateNextSubTask` starts with
`xor edi, edi` and ends in `mov eax, edi`. Android's `return CreateSubTask(...)` in each case and `default: return NULL` give
fewer compares and no `edi`. In the same functions, the exception state each `new` stores (`mov [esp + N], k`) comes from the
order the `new`s are written in.

**Try:** `CTask *pTask = NULL; switch (...) { case A: pTask = ...; break; ... case CTaskTypes::TASK_FINISHED: pTask = NULL;
break; } return pTask;`, and, in `CreateNextSubTask`, a `case` for the sub task that leads to `CreateSubTask(TASK_FINISHED)`
where Android has none (`CTaskComplexMoveBackAndJump`, `CTaskComplexWalkRoundCar`). If one `new`'s state is off, move its
case: `CTaskComplexEvasiveDiveAndGetUp::CreateSubTask` matched with `TASK_SIMPLE_GET_UP` written last, as its state is 3. All of
this in #257's `TaskCollisionResponse.cpp`.
