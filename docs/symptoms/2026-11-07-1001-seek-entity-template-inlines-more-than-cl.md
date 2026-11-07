# CTaskComplexSeekEntity's CreateSubTask inlines more than cl's limits allow

Family: calls

**Symptom:** `CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::CreateSubTask` (496270) is 0x64 bytes
short and uses no `ebx`: the original inlines `CTaskSimpleCarDriveTimed`'s constructor and `ComputeSeekPos`, and `cl`
calls both. The logging compiler scores them `weighted=80` and `393` against `inlT=74`. In `CreateNextSubTask` (496080)
it's the other way round as well as the same: the original inlines `ComputeSeekPos` (`weighted=102`) but calls
`CreateSubTask` at every case, where `cl` inlines the calls whose constant type folds the switch (`early` -76 to 9).

**Try:** `--flags /d2inlS100` makes `CreateSubTask` match, so it's an inlining limit, not the source; `CreateNextSubTask`
doesn't match with it (it inlines `CreateSubTask` even more). Both are drafts (#70). **Unconfirmed:** whether the original
compiled these instances with other limits, or what made `CreateSubTask` not inline at constant calls.
