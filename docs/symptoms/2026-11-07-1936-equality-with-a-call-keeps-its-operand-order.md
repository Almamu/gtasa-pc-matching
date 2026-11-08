# An equality with a call's result keeps its operands' order

Family: order

**Symptom:** one byte off in a compare of a pointer with a call's result: `cmp esi, eax` in the original where ours has
`cmp eax, esi` (`3bf0` against `3bc6`), with everything around it the same. `CTaskComplexCarSlowBeDraggedOutAndStandUp::
CreateFirstSubTask` (`648a10`, #255) did this with Android's `if (FindPlayerPed(0) == pPed)`, `pPed` in `esi` and the
call's result in `eax`.

**Try:** swap the operands of the `==`. `if (pPed == FindPlayerPed(0))` matched: cl puts the left operand first in the
`cmp` even when the right one is a call it has to make first.
