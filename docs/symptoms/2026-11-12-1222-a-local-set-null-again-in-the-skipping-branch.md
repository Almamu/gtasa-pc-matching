# A local set to NULL again in the branch that skips its search

Family: locals

**Symptom:** a pointer local starts NULL and is filled in by a search that an `if (!flag) { ... }` skips. Both compilers
keep the local in a register only where the search found something and reload its NULL from its stack home on the other
paths, which moves registers through the rest of the function: in `CTaskComplexSeekEntity<T>::ControlSubTask` cl 13 kept
the new subtask in ebp and 0 in ebx (12 bytes short in TaskGoTo.cpp's copy, 673540), and VC10 jumped from the flag test
to the reload where Steam's has `xor ebx, ebx` / `jmp` of its own (68eae0).

**Try:** test the flag the positive way and set the local to NULL again in that branch: `if (pTargetPed->...bIsInWater)
pBoatStandingOn = NULL; else { ... }`. Both copies (665760 in TaskGangs.cpp, 673540 in TaskGoTo.cpp) then match with
cl 13 and with VC10 against Steam's bytes. `== false` and an empty `if` with the search in the `else` didn't.
