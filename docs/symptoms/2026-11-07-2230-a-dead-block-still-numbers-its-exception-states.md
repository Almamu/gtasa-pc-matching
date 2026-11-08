# A block that compiles to nothing still numbers its exception states

Family: classes

**Symptom:** a function's `new` gets exception state 1 (`mov dword ptr [esp + N], 1` before the constructor) where ours
gets 0, and every later state is one off, though the code is otherwise the same. `CTaskComplexGangLeader::ControlSubTask`
(662370, #259) calls `m_pSubTask->GetTaskType()` once and drops the result where Android has a whole block (a
`new CTaskComplexWanderGang` if no path node is near a ped standing still), and its first `new` is state 1.

**Try:** put the block back with the code that makes it dead: the front end numbers the `new` in it before the optimiser
throws the block away. `if (GetTaskType() == TASK_SIMPLE_STAND_STILL && (CTimer::m_FrameCounter & 0xf) == 0 && false)`
around Android's body matched (FAKEMATCH #1036, as what made it dead is unknown). An empty block keeps the call but not the
state. The XYOffset seek's `ControlSubTask` (665760) shows the same with an inlined `CreateSubTask(TASK_FINISHED)`: it
compiles to `NULL` but its ten `new`s still take ten states.
