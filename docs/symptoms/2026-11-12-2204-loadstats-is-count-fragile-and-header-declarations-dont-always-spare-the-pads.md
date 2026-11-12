# CShopping::LoadStats is count-fragile; declaring instead of defining in a header doesn't always spare the pads

Family: tools

**Symptom:** three new inlines (CPhysical::GetTurnMass in Physical.h, CVehicleModelInfo::GetVehicleColour and
GetNumPossibleColours in VehicleModelInfo.h) made the full build differ in `CShopping::LoadStats` (49b6a0, 4 bytes), a
function no pad covered, besides ConstructStatLine (55a780) and AllocateDefaultTasks (5f8180). A 0-64 sweep of shopping.cpp
(helpers/cntfrag/nsweep.py) gives a bad window of only two counts (it matched at N = 2-63), and the three inlines landed in
it. ProcessArrestCamOne (518500) matched with all three but broke with a fourth declaration (gamelogic.h), and from the
branch's final state matches only at N = 0 and 9-12 of the next 12 counts: no declaration can be added to a header
Camera.cpp reads without breaking it. Moving the three bodies into the emitting .cpp files (declared in the header,
`inline` definitions where the copies come out, asm1's form in symptom 2026-11-12-2152) did NOT help here: as plain
declarations they broke 518500, 55a780, 5f8180 and 49b6a0 together.

**Try:** shopping.cpp now includes `../Audio/AERadioTrackManager.h` where Android's file does, which takes LoadStats out of
its bad window with no pad. Keep the bodies in the header when the declaration-only form flips more; then re-tune the
maintainer's pads (PedGroup to 42, Stats' D1/D2 dropped) and check 518500 with a full build after every header change.
