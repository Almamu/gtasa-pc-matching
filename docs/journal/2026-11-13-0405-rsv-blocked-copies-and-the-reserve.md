# 2026-11-13: copies that were blocked on the symbol count, after #2109's reserve (rsv)

**Done.** `CEntity::SetTypeObject` (59f020) matches. Entity.h has it as Android does, in-class
(`{ m_info.nType = ENTITY_TYPE_OBJECT; }`), and `CObject::Init` calls it as Android does instead of
`SetType(ENTITY_TYPE_OBJECT)` (same bytes). Object.cpp emits the copy. The in-class inline costs 3 symbols in every unit
that includes Entity.h.

**Reserve used: 3 of #2109's 18 getters**, each swapped for the form Android writes at its call site (all three were
already known to match, and still do):
- `CAnimBlendAssociation::IsUnknown800` -> `IsFlagSet(0x800)` (TaskCarAccessories.cpp)
- `CAnimBlendAssociation::IsUnknown2000` -> `IsFlagSet(ASSOC_IGNORE_TRANSLATION)` (AnimBlendUpdate.cpp, four sites)
- `CPedIntelligence::GetEventGroup` -> `RemoveInvalidEvents(true)` / `ReorganiseEvents()` (TaskAnims.cpp)

Main moved twice while this was measured. First SetTypeObject alone (+3) took Camera.cpp from 10 up / 2 down to 7 / 5,
so no getter was needed. Then #2118 (Pad.h: two declarations became two inline bodies) and #2125 (PedIntelligence.h:
GetMaxNumVehiclesInRange) left main's Camera.cpp at **0 up** / 7 down (51a740 matches at N = 0 only, then from 52).
Dropping the three getters (9 symbols, against SetTypeObject's 3) puts it back at 6 / 6.

Headroom, `nsweep.py --others` at line 1 of each unit (up / down = symbols that can be added / removed ahead):

| function | main 41e6b2111 | this branch |
|---|---|---|
| 518500 CCam::ProcessArrestCamOne | 24 / 7 | 30 / 7 |
| 51b120 CCam::Process_DW_CamManCam | 15 / 27 | 21 / 21 |
| 51a740 CCam::Process_DW_HeliChaseCam | 0 / 12 | 6 / 6 |
| **Camera.cpp, all three** | **0 / 7** | **6 / 6** |
| 5f8180 PedGroup AllocateDefaultTasks | one bucket (pad 39) | one bucket (pad 45) |
| 55a780 CStats::ConstructStatLine (scattered) | 0 / 2 (pad D0-D18) | 1 / 2 (pad D0-D16) |
| 5bd830 cHandlingDataMgr::LoadHandlingData | 18 / 37 | 24 / 31 |
| 49b6a0 CShopping::LoadStats | 57 / 4 | 60 / 1 |
| 4c2610 CEventHandler::ComputePotentialPedCollideResponse | 7 / 47 | 13 / 41 |
| 6f8170 CTrain::AddNearbyPedAsRandomPassenger | 26 / 36 | 32 / 30 |

**Learned.** shopping.cpp doesn't include PedIntelligence.h, so dropping a getter there moves it less than Camera.cpp,
and it is now the tight one downwards: it fails only at N = 61-62, that is, when exactly 2 or 3 symbols are removed ahead
of it. The next PR that drops ONE AnimBlendAssociation.h or WeaponInfo.h getter has to check LoadStats (49b6a0); two
getters (6 symbols) are fine for it. Camera.cpp's three windows now line up best at 6 / 6, as each new declaration in
a header Camera.cpp includes takes one from "up".

**Left:**
- 608f20 `CWeaponInfo::GetAnimLoopEnd`: still only TaskAttack.cpp's gated `CTaskSimpleUseGun::ProcessPed` draft (62a380)
  calls it, and the slot sits in PlayerPed.cpp's run. Landing it means compiling that draft outside `NONMATCHING`
  (still recorded as a draft) together with Android's in-class getter in WeaponInfo.h (3 symbols; GetFirstPerson or
  GetHeavy, a few lines above it, is the natural getter to swap out). Not tried: TaskAttack.cpp had an active claim
  (62e540).
- 5feca0: no Android name, left.
- The other count-blocked leads in the brief (441420, 49d210, 4ce880/4ce8a0, 479d10, 609dd0, 61c250, 5f6420, 4b8600)
  are on main already, and the release comments on #36, #43, #73, #98 and #124 name no others.

**Next:** the reserve has 15 getters left (GetFirstPerson/GetHeavy/GetCanAim/GetOnlyFreeAim need TaskPlayer.cpp, which
had an active claim). Helpers: `build/rsv/sweepall.sh` (all nine count-fragile functions) and `build/rsv/quick.sh` (one
compile per unit) in this worktree.
