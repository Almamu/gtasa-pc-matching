# An integer comparison loads its left operand first

Family: order

**Symptom:** `if (atomicExt && atomicExt->world == world)`, as Android has it, compiles to `mov ecx, [ebp]` then
`mov eax, [esp + 0x10]`, where the game loads the argument into `ecx` first and the member into `eax`
(`WorldRemoveClumpAtomic`, `WorldRemoveClumpLight`, `WorldRemoveClumpCamera` in `baworobj.c`, #344).

**Try:** swap the operands, `world == atomicExt->world`: all three matched. In the same file, the inlined
`RpWorldRemoveCamera` only matched once written as `if (cameraExt->world) { ...; return world; } return NULL;` rather than
Android's early `return NULL`, and `RpWorldAddCamera`/`RpWorldAddAtomic` needed the extension's address declared before the
frame's (`lea` of the extension, then the frame's load).

The same holds for two registers in a loop test. `List_c::InsertAfterItem` and `InsertBeforeItem` (`4a8f10`, `4a8f70`, #80)
compare with `cmp edx, eax`, the argument `here` in `edx` and the walked pointer in `eax`, and only matched as
`while (itemPtr != NULL && here != itemPtr)`. Android's `while (itemPtr != here && itemPtr != NULL)` gives `cmp eax, edx`
and drops the `test eax, eax / je` ahead of the loop, because the `NULL` test has to come first for cl to rotate it out
of the loop.
