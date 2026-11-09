# A switch's exception states follow the order of its cases in the source

Family: classes

**Symptom:** a `CreateSubTask` with a `new` in each case matches except for the `mov dword ptr [esp + N], k` state numbers
before each constructor call: `cl` numbers the `new`s in the order the cases are written, while the code is laid out by
case value either way (`CTaskComplexFollowNodeRoute::CreateSubTask`, `669690`: Android's order gave 0, 1, 2, 3, 4 where
the original has 0, 3, 1, 2, 4).

**Try:** reorder the cases in the source to the original's state numbers (here GO_TO_POINT, GO_TO_POINT_FINE,
GO_TO_POINT_AND_STAND_STILL, LEAVE_CAR, STAND_STILL). It matched.
