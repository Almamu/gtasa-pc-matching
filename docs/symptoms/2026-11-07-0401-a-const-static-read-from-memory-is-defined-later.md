# A class's const float read from memory is defined after its users

Family: data

**Symptom:** `new CTaskComplexFollowLeaderInFormation(..., ms_fMaxDistanceToLeader)` pushes an immediate here (`68 000080BF`), where the
original loads `dword ptr [unk_870c1c]`. Android's source defines the constant at the top of the file, and `cl` folds a `const float`
whose value it has seen.

**Try:** define it after the functions that use it, at the end of the file, or leave it declared only if it belongs to another
file. A `const int` the original has as an immediate stays where it was (`ms_iPeriod` in the header).
