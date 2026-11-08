# A switch's default jumps to the shared return at the end

Family: flow

**Symptom:** a `switch` on a subtask's type with a `return pNextSubTask;` after it. The original ends its compare chain
with `cmp eax, 2C0h; jne end`, falls through into the matching case's own `xor eax, eax` epilogue, and sends the default
to the single `mov eax, esi` epilogue at the end of the function, which a case's `if` branch also reaches. cl ends the
chain with `je` to that case, puts a copy of the `mov eax, esi` epilogue straight after the chain for the default, and
sends the case to the identical `xor eax, eax` tail of the next case instead of giving it its own.
`CTaskComplexCarSlowBeDraggedOutAndStandUp::CreateNextSubTask` (`6488f0`, #255), which is otherwise the same.

**Try:** nothing found yet. The cases in any order, `return` in place of `break`, `return NULL` in place of an inlined
`CreateSubTask(TASK_FINISHED)`, `if (...) x = ...; else x = ...;` for the empty-`if` case, and a `default:` that returns
or breaks all gave the same layout. It stays a draft.
