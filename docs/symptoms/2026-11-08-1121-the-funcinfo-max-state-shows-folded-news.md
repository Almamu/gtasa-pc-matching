# The FuncInfo's state count shows news that were folded away

Family: classes

**Symptom:** `try-func` reports the function's table differing, `data at 89c668 differs: 20059319020000... against
2005931907000000...`: the original's FuncInfo has 7 unwind states where ours has 2, and its unwind map's first five
entries have no action. The two stack events are states 5 and 6 in the original, 0 and 1 in ours, and as state 0 is a zero
`cl` keeps in a register, ours also had an extra `xor ebx, ebx` that moved registers around. Seen in
`CTaskComplexFleeAnyMeans::ControlSubTask` (65d780, #258), whose `CreateSubTask` has five `new`s.

**Try:** a constant `CreateSubTask` that folds away, as in [the CreateSubTask symptom](2026-11-07-1833-createsubtask-inlined-at-constant-call-sites.md):
Android's `if (MakeAbortable(...)) return NULL;` as `return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);`. The five
empty states come first. With that, `newTaskType` set at the top of its block and the two `== true`s dropped, the
function matched. Count the empty entries in the
original's unwind map and look for a `CreateSubTask` with that many `new`s.

The empty state can also come last, after every `new` the code still has: `CEventHandler::ComputePedCollisionWithPlayerResponse`
(4be7d0, #88) matched byte for byte with Android's code except for its FuncInfo, 0xe states against our 0xd, and the extra
one has the highest number, so the removed `new` stood after the function's last one. Android's source declares a
`pPersonalityResponse` that it never uses; a dead `if (pPersonalityResponse) { new CTaskComplexSequence ... }` at the end
gives the 14th state and no code. What the original had there is unknown, so it's marked `FAKEMATCH (#1233)`.
