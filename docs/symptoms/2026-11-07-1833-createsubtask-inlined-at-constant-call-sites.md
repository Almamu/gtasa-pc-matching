# A CreateSubTask defined above its caller is inlined where the argument is constant

Family: calls

**Symptom:** a `ControlSubTask` that `return`s `CreateSubTask(<constant>, pPed)` in some places shows that subtask's `new`
inline (`push 20h; call ??2CTask...; push 41000000h; push 0; push 0; push 0; call CTaskSimpleStandStill`) instead of a
call, while its other calls to `CreateSubTask` stay out of line, and its unwind states run far higher than the `new`s
it seems to have (`mov [esp+28h], 17h` for a `CTaskSimpleNone`). It isn't Android's code written out by hand: `cl` inlined
the whole switch at those two sites and dropped every other case, so each copy keeps its own block of unwind states.
Seen in `CTaskComplexKillPedOnFoot::ControlSubTask` (`626260`, #254): `CreateSubTask(TASK_SIMPLE_STAND_STILL)` and
`CreateSubTask(TASK_NONE)` inline, `CreateSubTask(TASK_COMPLEX_SIGNAL_AT_PED)` and `CreateSubTask(newTaskType)` called.

**Try:** Android's code, with `CreateSubTask` defined above `ControlSubTask` in the file, as Android has it: it matched
with no change to the calls. The state numbers of the inlined copies also give the order of `CreateSubTask`'s cases.
