# Task header additions move ComputePotentialPedCollideResponse's registers

Family: locals

**Symptom:** after adding a declaration to a task header, `build.py` ends in 4 bytes differing at `4c27d4`:
`CEventHandler::ComputePotentialPedCollideResponse` loads `[esp + 34h]` and `[esp + 14h]` into `ebp` and `edi` the other
way round. `try-func.py` still says it matches, as it compares against the last (failed) build.

**Try:** leave the headers EventHandler.cpp includes alone and declare what you need elsewhere. Either one of
`TASK_SIMPLE_PLAYER_IN_CAR` added to `TaskTypes.h` (an enumerator with the value it already had implicitly) or
`CTaskComplexStealCar`'s `m_pTargetVehicle` and inline `GetTargetVehicle` in `TaskCar.h` was enough to break it, and
reverting both made it match again (#50 part 4, `CPlayerInfo::Process` uses a literal 1 and `CTaskComplexEnterCar`'s
getter instead). A `void DropJetPack(CPed *)` added to `CTaskSimpleJetPack` in `TaskJumpFall.h` didn't move it.

`WeaponInfo.h` does it too (#254 part 6): any new member of `CWeaponInfo`, an inline
`GetAnimLoopEnd(bool)` anywhere in the class or a plain declaration of it, flips the same two loads, and taking it out
made it match again. `CTaskSimpleUseGun::ProcessPed`'s draft reads the two loop-end fields directly instead. A `friend`
added to `CTaskSimpleFight` in `TaskAttack.h` and `TASK_SIMPLE_GET_UP = 205` in `TaskTypes.h` didn't move it. To test a
header without a full build, copy `deps/compact/gta_sa_compact.exe` over `build/gta_sa.exe` and `try-func.py` the
function at `4c2610`.
