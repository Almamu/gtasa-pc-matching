# An early return lets a callee-saved register be pushed later

Family: locals

**Symptom:** the original pushes `esi`, tests the argument, and pushes `ebx` only after the first block (`cmp eax, 4 /
push ebx`), with the early exit popping only `esi`; Android's body wrapped in `if (iSubTaskType == TASK_SIMPLE_GO_TO_POINT)
{ ... } return iSubTaskType;` pushes both up front (`CTaskComplexFollowNodeRoute::CalcGoToTaskType`, `66ebe0`).

**Try:** `if (iSubTaskType != CTaskTypes::TASK_SIMPLE_GO_TO_POINT) return iSubTaskType;` and the body unindented. The
prologue and epilogues then matched (one byte of a `lea`'s operand order is left).

The other way round: when the original pushes all its registers before the first test and its quick path returns through
the shared epilogue, an early `return` for the quick path shrinks the prologue to one push. `CPlantMgr::_ColEntityCache_Update`
(5dc510) got the original's four pushes with `if (bQuickUpdate) { ... } else { ... } return true;` (506 bytes off to 88).
