# A flag set before a loop stays on the stack

Family: locals

**Symptom:** a `bool` that the original writes to a stack slot and reads back after a loop, `mov byte ptr [esp + 13h], 1`, then the
loop, then `mov dl, byte ptr [esp + 13h]`, where this has `mov dl, 1` after the loop, as in `CPlaneTrail::RegisterPoint`.

**Try:** set the flag before the loop rather than after it, as the loop needs the register then. Android has `bShifted = true`
after its loop, and moving it up matched.
