# A case that returns NULL like the default moves a switch's split without a compare

Family: flow

**Symptom:** a `switch` whose binary search splits on another value (`cmp eax, 0x32a` first, where ours has `0x329`), or ours has
an extra `cmp eax, 0x516 / je` to a second `xor eax, eax` return, and an `xor eax, eax` at the top for the result variable that
the original doesn't have. Seen in `CTaskComplexLeaveCar::CreateSubTask` (`641530`, #31), which Android writes as
`pSubTask = NULL; switch { ... case TASK_FINISHED: pSubTask = NULL; break; ... } return pSubTask;`.

**Try:** return from each case, with `case TASK_FINISHED: return NULL;` and `return NULL;` after the `switch`. The case then
counts for the split but leaves no code, as its return merges with the default's. Without the case the split moved; with
Android's assignments it got its own compare and return.
