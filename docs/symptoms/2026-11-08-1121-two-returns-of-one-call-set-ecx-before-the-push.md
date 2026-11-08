# Two returns of the same call set ecx before the push

Family: order

**Symptom:** the shared tail of a function is `mov ecx, edi; push 38Eh; call CreateSubTask`, where ours is `push 38Eh;
mov ecx, edi; call`: two bytes moved, nothing else. `CTaskComplexSmartFleeEntity::CreateFirstSubTask` (65c6f0, #258), with
a single `return CreateSubTask(TASK_COMPLEX_SMART_FLEE_POINT);` after the `if` that makes the ped look at its attacker.

**Try:** write the `return CreateSubTask(...)` twice, once at the end of the `if` and once after it. `cl` merges the two
calls into one block, and the merged block sets `ecx` first. Every form with two calls matched (the `if` turned round with
an early return, or the return inside one arm of the inner `if`); every form with one didn't.
