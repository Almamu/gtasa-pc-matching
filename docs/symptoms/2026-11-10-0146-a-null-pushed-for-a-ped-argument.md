# A `push 0` where the source passes the ped

Family: calls

**Symptom:** some calls to a helper taking `(int, CPed *)` push `0` (or a register known to be 0 on that path) where ours pushes `pPed`, and the stores around them are scheduled differently. Seen in `CTaskComplexWalkRoundBuildingAttempt::ControlSubTask` (`658020`, #257): the stand-still, follow-route and route-failed hit-wall calls to `CreateSubTask` push 0, and only the hit-wall after the stuck test pushes `pPed`.

**Try:** pass `NULL` in those calls. Matched at once; the helper ignores the ped for those task types.
