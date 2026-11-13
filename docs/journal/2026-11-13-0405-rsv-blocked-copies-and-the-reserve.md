# 2026-11-13: copies that were blocked on the symbol count, after #2109's reserve (rsv)

**Done.** `CEntity::SetTypeObject` (59f020) matches: Entity.h has it as Android does, in-class
(`{ m_info.nType = ENTITY_TYPE_OBJECT; }`), and `CObject::Init` calls it as Android does instead of
`SetType(ENTITY_TYPE_OBJECT)` (same bytes). Object.cpp emits the copy. The in-class inline is 3 symbols in every unit
that includes Entity.h. **None of #2109's 18 reserve getters had to go.** Sweeping every count-fragile function
(`nsweep.py --others`, line 1 of each unit) before and after:

| function | main 2403f7772 (up / down) | this branch |
|---|---|---|
| 518500 CCam::ProcessArrestCamOne | 34 / 7 | 31 / 7 |
| 51b120 CCam::Process_DW_CamManCam | 25 / 17 | 22 / 20 |
| 51a740 CCam::Process_DW_HeliChaseCam | 10 / 2 | 7 / 5 |
| **Camera.cpp, all three** | **10 / 2** | **7 / 5** |
| 5f8180 PedGroup AllocateDefaultTasks | one bucket (pad 42) | one bucket (pad 39) |
| 55a780 CStats::ConstructStatLine (scattered) | 0 / 3 | 1 / 1 |
| 5bd830 cHandlingDataMgr::LoadHandlingData | 25 / 30 | 22 / 33 |
| 49b6a0 CShopping::LoadStats | 57 / 4 | 54 / 7 |
| 4c2610 CEventHandler::ComputePotentialPedCollideResponse | 13 / 41 | 10 / 44 |
| 6f8170 CTrain::AddNearbyPedAsRandomPassenger | 29 / 33 | 26 / 36 |

Camera.cpp was the tight one (2 symbols down), so 3 more symbols in Entity.h centre it better than dropping a getter
would: dropping one in the same PR would have put it back at about 10 / 2. Only PedGroup's single-bucket pad needed
re-tuning (42 -> 39, the same 3 symbols). Stats' pad stays as it is.

**Left:**
- 608f20 `CWeaponInfo::GetAnimLoopEnd`: still only TaskAttack.cpp's gated `CTaskSimpleUseGun::ProcessPed` draft (62a380)
  calls it, and the slot sits in PlayerPed.cpp's run. Landing it means compiling that draft outside `NONMATCHING`
  (still recorded as a draft) together with Android's in-class getter in WeaponInfo.h (3 symbols; GetFirstPerson or
  GetHeavy, a few lines above it, is the natural getter to swap out). Not tried here: TaskAttack.cpp has an active
  claim (62e540) and PlayerPed.cpp is in an open PR (#2097).
- 5feca0: no Android name, left.
- The other count-blocked leads in the brief (441420, 49d210, 4ce880/4ce8a0, 479d10, 609dd0, 61c250, 5f6420, 4b8600)
  are on main already.

**Next:** with Camera.cpp at 7 / 5, the reserve still has its 18 getters, so a later PR can add up to 7 symbols ahead of
Camera.cpp's critical ones, or 3 per getter it drops.
