# A switch's default path reads an argument's stack slot

Family: flow

**Symptom:** the original's switch has a default path that loads a dead argument (`mov ebx, dword ptr [esp + 0x10]`, the
`pPed` slot) into the register the cases set, and its cases are in an order Android's source doesn't give. Seen in
`CTaskSimpleCarGetIn::StartAnim` (`64b2d0`, #255), where Android sets `animID` to `ANIM_VEH_GETIN_FRONT_LHS` first and
has no case for the left front door.

**Try:** leave the variable uninitialised, with no default, and write a case for every value in the order the case blocks
come in the original: `int animID; switch (door) { case LF: ...; case LR: ...; case RF: ...; case RR: ...; case
WINDSCREEN: ...; }` matched. cl gives the unset variable the dead argument's slot.
