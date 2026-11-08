# PC's die tasks differ from Android's

Family: game

**Symptom:** `CTaskSimpleDieInCar::ProcessPed` (`6398f0`) is a bare `jmp` to `CTaskSimpleDie::ProcessPed`, and
`CTaskSimpleDrown::ProcessPed` (`639900`) ends with the call's result in `al`, where Android calls the base and returns
`false`. `CTaskComplexDieInCar::CreateNextSubTask` (`637850`) has two calls with `TASK_FINISHED`, and
`CreateFirstSubTask` (`6375f0`) tests `VEHICLE_TYPE_PLANE` before `VEHICLE_TYPE_HELI`.

**Try:** `return CTaskSimpleDie::ProcessPed(pPed);` in both (the base always returns false, so it's the same behaviour);
an `else` with its own `CreateSubTask(TASK_FINISHED, pPed)` where Android falls through to the next case; and the plane
test first. `CTaskComplexLeaveCarAndDie`'s constructor is out of line (`62f1a0`), though Android's is inline, so it's
declared without a body in `TaskCar.h`.
