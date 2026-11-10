# Which inlined copy pairs with which operand follows the count of temporaries ahead of it

Family: locals

**Symptom:** in `CCarAI::UpdateCarAI` (41da30, #24) each mission computes `Sqrt((A.x - P.x) * (A.x - P.x) + (A.y -
P.y) * (A.y - P.y))` with `P` four inlined `pVehicle->GetPosition()` copies. Identical source in two cases
(`MISSION_GOTOCOORDINATES` and `MISSION_GOTOCOORDINATES_ACCURATE`) gives the original's pairing of position pointer and
`fsub` in one and the swapped pairing in the other, and the four pointers' spill slots (`[esp+10/14/1c]`) rotate the same
way. 64 `struct Dn;` lines ahead of the file, or up to 40 unused `int` locals at the top of the function, change nothing.

**Seen:** a dead `pVehicle->GetPosition();` statement at the top of the function does change it: the differing bytes
go 139, 134, 90, 102, 126, 122, 95, 93, 75, ... for 0, 1, 2, ... copies, repeating with a period of 8 copies, and no count
gives 0, as each case flips at its own point. So the choice depends on cl's numbering of the function's own temporaries,
which every inlined expression ahead of it adds to, and a function this long can't be matched by padding it. Left as a
draft; what in the original makes the count differ is still unknown.
