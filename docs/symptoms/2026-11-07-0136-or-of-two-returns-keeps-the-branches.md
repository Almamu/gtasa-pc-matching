# Two tests that return the same value are branchless unless they're one condition

Family: flow

**Symptom:** the original tests a call and then another with jumps to a shared `return 1` (`test eax, eax; jne`, `call
GetLastError; cmp eax, 3e5h; je`, then the `return 0` epilogue), where cl computes the result without branches (`sub eax,
3e5h; neg eax; sbb eax, eax; inc eax`). Seen in `CdStreamRead`'s overlapped branch (`406a20`, #8).

**Try:** `if (ReadFile(...) || GetLastError() == ERROR_IO_PENDING) return 1; return 0;` gives the original's branches, and
so do `if (!a && b) return 0; return 1;` and `if (!a) { if (b) return 0; } return 1;`. Two `if`s in a row, each with its
own `return 1`, then `return 0`, give the branchless form.
