# A local's declaration order decides whether it gets a register or a stack slot

Family: locals

**Symptom:** the original keeps a bool on the stack (`mov al, [esi+1c]; and al, 1; mov [esp+13], al`) and gives ebx and
ebp to two other values (a parameter and a reference), where `cl` puts the bool in bl and spills one of the others; or
the original keeps a flag in bl across a call (`mov bl, 1` before it) where `cl` sets it in al after.

**Try:** declare the bool first, uninitialised, and assign it where the original reads it; set the flag before the call
it lives across. In `CPed::PositionPedOutOfCollision` (5e0820, #23), `bool bUsesCollision;` as the first local with
`bUsesCollision = GetUsesCollision();` at Android's place gave the original's ebx/ebp, and `bNearestCoors = true;`
before `vecTestPedPos = ...->GetCoors();` gave its bl. `bool8` keeps it on the stack too, but costs a `setne` when it's
passed to a `bool` setter.
