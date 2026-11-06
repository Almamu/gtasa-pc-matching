# An integer comparison loads its left operand first

Family: order

**Symptom:** `if (atomicExt && atomicExt->world == world)`, as Android has it, compiles to `mov ecx, [ebp]` then
`mov eax, [esp + 0x10]`, where the game loads the argument into `ecx` first and the member into `eax`
(`WorldRemoveClumpAtomic`, `WorldRemoveClumpLight`, `WorldRemoveClumpCamera` in `baworobj.c`, #344).

**Try:** swap the operands, `world == atomicExt->world`: all three matched. In the same file, the inlined
`RpWorldRemoveCamera` only matched once written as `if (cameraExt->world) { ...; return world; } return NULL;` rather than
Android's early `return NULL`, and `RpWorldAddCamera`/`RpWorldAddAtomic` needed the extension's address declared before the
frame's (`lea` of the extension, then the frame's load).
