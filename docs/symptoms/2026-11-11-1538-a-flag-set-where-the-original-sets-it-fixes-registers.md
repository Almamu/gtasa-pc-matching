# A flag set where the original sets it fixes a whole function's registers

Family: locals

**Symptom:** a big function whose code is right but for registers held the other way round all through it (pNode in
ebp and a pointer parameter in ebx where the original has pNode in ebx and reloads the parameter), plus a `mov bl, 1`
for a bool flag that sits in another block on our side.

**Try:** put the flag's assignment where the original's store is. `CVehicle::BladeColSectorList` (6daf00) sets
`bPlayCollisionSound = true` right after the loop's `continue` test, where Android sets it at the end of the loop body;
moving it there matched the function outright, 54 differing blocks to none. Likewise `CVehicle::ProcessWheel` (6d6c00)
had this and pWheelState in ebp/ebx swapped through its 0x7b0 bytes: Android's `bDriving = !bBraking && x != 0.0f;`
written as `if (bBraking) bDriving = false; else bDriving = x != 0.0f;` (as ProcessBikeWheel has it) took it from
1566 differing bytes to 11.
