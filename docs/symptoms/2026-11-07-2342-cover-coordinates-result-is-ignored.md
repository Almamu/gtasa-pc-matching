# The original ignores FindCoordinatesCoverPoint's result

Family: game

**Symptom:** after `CCover::FindCoordinatesCoverPoint` the original goes straight on to `CoverCoors.z += 1.0f` and the line of
sight test, with no `test al, al` on what it returned, where Android tests `isCover == true` first. Seen in
`CTaskComplexKillPedOnFootArmed::CreateFirstSubTask` (`62bf00`) and in its `CreateNextSubTask` (`62c190`)'s
competence branch, #254.

**Try:** call it as a statement and drop `isCover`; `CreateFirstSubTask` matched once the `return` of the go-to-cover task
was also moved after the block (`if (pFirstSubTask) return pFirstSubTask;`).
