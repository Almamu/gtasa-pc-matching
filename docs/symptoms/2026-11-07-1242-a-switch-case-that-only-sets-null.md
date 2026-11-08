# A switch case that only sets NULL

Family: flow

**Symptom:** the original's switch compares in a tree, `cmp ecx, 2C5h; jg; je`, then `cmp ecx, 0D6h; je` and
`cmp ecx, 2C1h; jne default`, with `cmp ecx, 516h` behind the `jg` jumping to an `xor eax, eax`, where ours subtracts its
way down the cases (`sub ecx, 0D6h; je`, `sub ecx, 1EBh; je`, `sub ecx, 4; jne`). Seen in
`CTaskComplexDieInCar::CreateSubTask` (`62fd50`), whose Android source has three cases.

**Try:** count the values the original compares against: here a fourth, `TASK_FINISHED`, with nothing but
`pSubTask = NULL; break;`. With four cases cl builds the tree; with three it chains the subtractions.
