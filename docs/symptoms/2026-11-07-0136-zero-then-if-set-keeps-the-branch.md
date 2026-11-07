# Setting zero and then a constant under an if keeps the branch

Family: flow

**Symptom:** the original sets a register to 0 and jumps over setting it to a constant (`xor eax, eax; cmp ecx, 800h; ja;
mov eax, 20000000h`), where cl makes it branchless (`mov edx, 800h; cmp edx, ecx; sbb eax, eax; and eax, 0e0000000h; add
eax, 20000000h`), with `800h` held in a register that a later `push 800h` then uses. Seen in `CdStreamInit` (`406b70`, #8).

**Try:** `flags = 0; if (bytes <= 2048) flags = FILE_FLAG_NO_BUFFERING;` gives the branch. An `if`/`else` with both
assignments, the `>` test with the arms swapped, and a `?:` are all branchless.
