# A zero loaded again into the result's register is an explicit NULL

Family: flow

**Symptom:** one path of a `switch` case returns with `xor edi, edi; mov eax, edi` before its epilogue, though the result
variable in `edi` was zeroed in the prologue and nothing on that path wrote it, where cl sends the path to the shared
`return` with no `xor`. Seen in the `TASK_SIMPLE_CAR_WAIT_FOR_DOOR_NOT_TO_BE_IN_USE` case of
`CTaskComplexEnterCar::CreateNextSubTask` (`63e990`, #31), when the door isn't ready.

**Try:** `else pNextSubTask = NULL;` on that path. It took the function from 147 to 75 differing bytes. In the same function,
the vehicle check returned directly (`return CreateSubTask(...)`, no dead `mov edi, eax` before its `pop edi`), and the
`FALL_AND_GET_UP` path assigned (`pNextSubTask = CreateFirstSubTask(pPed);`, with the dead `mov`) where Android returns.
