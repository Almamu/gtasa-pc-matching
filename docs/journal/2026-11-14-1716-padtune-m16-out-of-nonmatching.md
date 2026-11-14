# 2026-11-14: Process_M16_1stPerson out of NONMATCHING, paid for with two reserve getters (padtune)

**Done**

- `CCam::Process_M16_1stPerson` (5105c0) accepted. The matching build now has what it needs: CCam's four bump statics
  in Android's place (after `m_nCamBumpedTime`, Android's order; `CAM_BUMPED_SWING_PERIOD` moved there from after
  `Process_Cam_TwoPlayer_InCarAndShooting`), Pad.h's `GetAmountWheelMoved` in Android's order (after
  `GetMsWheelBackward`), and Camera.cpp's M16 block with its three includes where #2481 left them.
- Those add 6 symbols to the headers (3 statics, an inline getter at 3). Two reserve getters (#2109) paid for them:
  WeaponInfo.h's `GetOnlyFreeAim` and `GetFirstPerson`. Their call sites are Android's
  `IsWeaponFlagSet(WEAPONINFO_ONLYFREEAIM / WEAPONINFO_FIRSTPERSON)` (TaskPlayer.cpp x3, PlayerPed.cpp x1).
- Pads re-tuned by sweeping: Stats.cpp 17 -> 12 (run 11-14), Init_overlay.cpp 31 -> 4 (centred in 41-63 and 0-32).
  PedGroup's, train's, shopping's and EventHandler's (no pad since #2487) didn't need anything.

**Learned**

- The same +6/-6 isn't net 0 in every unit. Sweeps at line 1 (`nsweep.py`) show PedGroup, EventHandler, shopping and
  train exactly where they were on main, but Camera.cpp and Init_overlay.cpp moved by +3: all three Camera.cpp windows
  and LoadHandlingData's shifted by exactly 3. Measure each unit; don't assume a getter trade cancels everywhere.
- PlayerPed.cpp's `MakeChangesForNewWeapon` (60b460) needs `IsWeaponFlagSet(WEAPONINFO_ONLYFREEAIM)`. Android writes
  `!(m_nFlags & WEAPONINFO_ONLYFREEAIM)` at that site, but that form swaps two registers higher up (ecx/edx at +83).
- The M16 block's own symbols (statics, literals, the two includes) are after gHandShaker and gHCM. They move only
  ProcessArrestCamOne's BUSTED string, and it still matches. Its downward room went from 43 to 12.

**Headroom** (`nsweep.py --others` at line 1 of each unit, up / down), main f8b7d7a71 vs this branch:

| function | main | branch |
|---|---|---|
| 518500 CCam::ProcessArrestCamOne | 3 / 43 | 3 / 12 |
| 51b120 CCam::Process_DW_CamManCam | 17 / 25 | 14 / 28 |
| 51a740 CCam::Process_DW_HeliChaseCam | 7 / 5 | 4 / 8 |
| 5f8180 PedGroup AllocateDefaultTasks | one bucket (pad 1) | one bucket (pad 1) |
| 55a780 CStats::ConstructStatLine (scattered) | 0 / 1 (pad 17) | 2 / 1 (pad 12) |
| 5bd830 cHandlingDataMgr::LoadHandlingData | 4 / 51 (pad 31) | 28 / 27 (pad 4) |
| 49b6a0 CShopping::LoadStats | 30 / 31 | 30 / 31 |
| 4c2610 ComputePotentialPedCollideResponse (4c27d4) | 14 / 40 | 14 / 40 |
| 6f8170 CTrain::AddNearbyPedAsRandomPassenger | 12 / 50 | 12 / 50 |

**Next**

- Reserve getters left: 5 (WeaponInfo.h `GetCanAim`, `GetHeavy`; CAnimBlendAssociation `IsPartial`, `IsMovement`,
  `IsFacial`). Camera.cpp's tightest window is now 518500's 3 up and 51a740's 4 up.
