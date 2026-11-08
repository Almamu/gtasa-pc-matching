# One case returning on its own keeps the other cases' result in a register

Family: flow

**Symptom:** a `CreateNextSubTask` switch where Android assigns `pNextSubTask = new ...; break;` in every case and returns
it at the end: ours returns straight from every case with its own epilogue, while the original keeps the result in `edi`
and jumps to one shared epilogue (`mov edi, eax; jmp`), returning straight only from one case. Ours is shorter, and the
diff starts at the first case.

**Try:** write that one case as `return new ...;` and keep the assignments in the others: `cl` then stops giving each
case its own return. In `CTaskComplexUseMobilePhone::CreateNextSubTask` (`634a60`) the PHONE_OUT case's
`return new CTaskSimplePause(1000)` took it from 339 differing bytes to 23. The rest was an `xor edi, edi` the original
has after the flag clears that two branches share, which only a redundant `pNextSubTask = NULL;` gave (FAKEMATCH #1029).
The reverse (the original returning from one case while ours keeps `edi`) is open in `CTaskComplexWaitForBus` and
`CTaskComplexDie`'s drafts.
