# Unwind states give the order of a switch's cases

Family: classes

**Symptom:** a `CreateSubTask` switch with a `new` in each case differs from the third instruction on, and the funclets'
`$L` labels land in another order. The original's `mov dword ptr [esp + N], k` before each constructor numbers the `new`s
0, 1, 2... in an order that isn't Android's case order. `CTaskComplexRoadRage::CreateSubTask` (629080) has 0 for
`TASK_COMPLEX_KILL_PED_ON_FOOT`, then `LEAVE_CAR`, `TURN_TO_FACE_ENTITY`, `SHAKE_FIST`, `SEEK_ENTITY` (4 and 5),
`DESTROY_CAR` (6 and 7) and `ENTER_CAR_AS_DRIVER` (8), where Android has shake fist and enter car second and third.

**Try:** cl numbers the states in source order, so write the cases in the order of their states, each with a
`return new ...`. A `case` that only returns NULL (`TASK_FINISHED` here, a `cmp` with no code of its own) is still in the
switch. That function went from 606 differing bytes to a match.
