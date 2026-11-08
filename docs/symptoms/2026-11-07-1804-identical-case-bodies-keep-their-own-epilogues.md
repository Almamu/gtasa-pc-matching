# Identical case bodies written apart keep their own epilogues

Family: flow

**Symptom:** a big `switch` whose every case ends in a copy of the epilogue (`pop ebp; pop ebx; mov edi, eax; pop edi; pop esi;
... ret`, with the dead `mov edi, eax` of `pNextSubTask = ...; break;`), and `ebx`/`ebp` pushed only after the early-out paths,
where cl gives every case a jump to one shared epilogue, pushes all four registers in the prologue and comes out 0x2c0 bytes
short. The original also reaches its shared `CreateSubTask(TASK_FINISHED)` call through several one-line stubs that load the
argument into different registers (`mov edx, [esp+74h]; push edx; jmp`, `mov ecx, ...`). Seen in
`CTaskComplexEnterCar::CreateNextSubTask` (`63e990`, #31), where Android lists eight task types as one group of labels
ending in `pNextSubTask = CreateSubTask(TASK_FINISHED, pPed); break;`.

**Try:** write each of those labels as a case of its own with the same body. The function then got the original's size
(0xfbd against 0xfe0, then equal) and its per-case epilogues; regrouping them in any combination brought the shared epilogue
back. The stubs with different registers are the giveaway: one group of labels can only make one.
