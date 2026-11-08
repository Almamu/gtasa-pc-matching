# The inline copies at the start of a file's range match once the file uses them

Family: calls

**Symptom:** a run of small unreferenced placeholders before a file's first function (`sub_420FE0` to
`CTask_858EB0__constructor` before `CCarCtrl::Init`, #27): setters, getters, `CEventAcquaintancePedHate`'s virtuals and
destructors, constructors referenced only from other files' `vector constructor` calls.

**Try:** `try-func.py` lists the inlines a file emits; each copy compares under its decorated name once some function of the
file uses it (`?GetSpeedX@CVehicleStateEachFrame@@QAEMXZ` only appeared after `SteerAICarWithPhysicsFollowPreRecordedPath`
was written). A constructor passed to another file's `vector constructor iterator` is told apart from look-alikes by the
element size there (`push 2Ch` for `CColPoint`, 4 for `CNodeAddress`, 2 for `CLinkAddress`). A copy that only a draft calls
(`CPedIntelligence::GetTaskManager`, 421040) disappears from the matching build when the draft goes under `NONMATCHING`
("cl drops a static function nothing here calls"), so that draft stays compiled outside the `#ifdef`.
