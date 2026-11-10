# The order of a switch's cases rotates their scratch registers

Family: locals

**Symptom:** two cases of a `switch` load the same argument into each other's register (`mov edx, [esp+6Ch]; push edx` where
cl has `mov eax, ...; push eax`, and the reverse in the other case), with the code and layout otherwise the same. Seen in the
aborting `switch` of `CTaskComplexEnterCar::CreateNextSubTask` (`63e990`, #31): Android has the `SET_PED_OUT` case before the
long `TASK_FINISHED` group.

**Try:** swap the cases in the source. The block layout didn't change, as the cases are laid out by value there, but the
registers swapped back and the first difference moved from +5e to +261. The rest of that function still has rotated registers
that moving any one case of its main `switch` to the front didn't fix.
