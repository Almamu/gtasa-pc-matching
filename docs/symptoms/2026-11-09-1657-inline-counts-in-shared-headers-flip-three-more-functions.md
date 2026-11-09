# Adding inlines to Vehicle.h, Ped.h or Camera.h flips CTrain, CEventHandler and CStats functions

Family: tools

**Symptom:** after adding an inline member or a declaration to a shared header, the full build reports a few bytes in
units you didn't touch: two stack slots swapped in `CTrain::AddNearbyPedAsRandomPassenger` (6f8170), or 4 bytes at
`4c27d4` in `CEventHandler::ComputePotentialPedCollideResponse` together with 3 in `CStats::ConstructStatLine` (55a780).
Each header change alone was fine; it was their combination (#63/#65): `CPed::IsWearingGoggles` plus
`CVehicle::SetCarDoorLocks` broke the first, `SetCarDoorLocks` plus two `CCam::Process_Follow*_SA` declarations broke the
other two once main had moved on.

**Try:** test the affected function against the original (copy `deps/compact/gta_sa_compact.exe` over `build/gta_sa.exe`,
then `try-func` it) while backing out one header change at a time, and keep the inline out of the header: write the
member access in your function with a comment instead (`pVehicle->m_eDoorLockState = ...` for `SetCarDoorLocks`). Add
`CStats::ConstructStatLine` to the functions to re-check after header changes.
