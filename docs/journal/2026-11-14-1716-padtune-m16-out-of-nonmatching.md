# 2026-11-14: Process_M16_1stPerson out of NONMATCHING, paid for with three reserve getters (padtune)

**Done**

- `CCam::Process_M16_1stPerson` (5105c0) is accepted. The matching build now has what it needs:
  - CCam's four bump statics in Android's place and order, after `m_nCamBumpedTime`. `CAM_BUMPED_SWING_PERIOD` moved
    there from after `Process_Cam_TwoPlayer_InCarAndShooting`.
  - Pad.h's `GetAmountWheelMoved`, in Android's order after `GetMsWheelBackward`.
  - Camera.cpp's M16 block, with its three includes where #2481 left them.
- Three of WeaponInfo.h's reserve getters (#2109) pay for the new declarations: `GetOnlyFreeAim`, `GetFirstPerson` and
  `GetHeavy`. Their call sites are Android's `IsWeaponFlagSet(WEAPONINFO_...)`: TaskPlayer.cpp x6 and PlayerPed.cpp x1.
- Pads re-tuned by sweeping: Camera.cpp's `CameraPadN` 30 -> 32 and PedGroup.cpp's pad 1 -> 4. Stats.cpp,
  Init_overlay.cpp and ControllerConfig.cpp have no pad, and they stay exactly where they were on main.

**Learned**

- Getter trades don't cancel the same way in every unit. Here is what each count did, measured at line 1 with
  `nsweep.py`:
  - Two getters for the 6-symbol addition: PedGroup, EventHandler, shopping and train were back where they had been, but
    Camera.cpp and Init_overlay.cpp were 3 up, and on #2491's main Stats.cpp (no pad) broke.
  - One getter: Stats was back, but `CControllerConfigManager::GetControllerSettingTextKeyBoard` (52fe10) broke. It is
    a newly found count-fragile function with no pad, in a 13-count window.
  - Three getters: Stats, Init and 52fe10 have the same headroom as on main. PedGroup and CameraPadN take the difference.
  Measure every pad-less fragile unit and choose the getter count that keeps them all, then re-tune the units that
  have pads.
- `CPlayerPed::MakeChangesForNewWeapon` (60b460) needs `IsWeaponFlagSet(WEAPONINFO_ONLYFREEAIM)`. Android writes
  `!(m_nFlags & WEAPONINFO_ONLYFREEAIM)` at that site, but that form swaps ecx and edx at +83.
- The M16 block's own symbols come after gHandShaker and gHCM, so they move only ProcessArrestCamOne's BUSTED string.
  518500's CameraPadN window went from 20-40 to 28-82, and 51a740's stayed at 24-36, so 32 is in the middle of what both
  take.
- 52fe10 belongs in the fragile-function scripts (quick.sh / sweepall.sh) from now on.

**Headroom** (up / down, `nsweep.py` at line 1 of each unit), main 3a54921cb vs this branch on it:

| function | main | branch |
|---|---|---|
| 518500 CCam::ProcessArrestCamOne | 6 / 43 | 6 / 4 |
| 51b120 CCam::Process_DW_CamManCam | 37 / 5 | 37 / 5 |
| 51a740 CCam::Process_DW_HeliChaseCam | 6 / 6 | 4 / 8 |
| CameraPadN window (518500 and 51a740 both) | 24-36, pad 30 | 28-36, pad 32 |
| 5f8180 PedGroup AllocateDefaultTasks | one bucket | one bucket |
| 55a780 CStats::ConstructStatLine (scattered) | 1 / 2 | 1 / 2 |
| 5bd830 cHandlingDataMgr::LoadHandlingData | 19 / 26 | 19 / 26 |
| 52fe10 CControllerConfigManager::GetControllerSettingTextKeyBoard | 3 / 9 | 3 / 9 |
| 49b6a0 CShopping::LoadStats | 30 / 31 | 33 / 28 |
| 4c2610 (4c27d4) ComputePotentialPedCollideResponse | 5 / 49 | 8 / 46 |
| 6f8170 CTrain::AddNearbyPedAsRandomPassenger | 3 / 59 | 6 / 56 |

On 90fbe0281 (#2500's PedIntelligence.h and PedGroup.h), PedGroup's pad moves from main's 1 to 4 (one bucket), and
everything else matches without any other change.

**Next**

- Four reserve getters are left: WeaponInfo.h's `GetCanAim`, and CAnimBlendAssociation's `IsPartial`, `IsMovement`
  and `IsFacial`, which have 37 uses between them. Camera.cpp's tightest limits are now 518500's 4 down and 51a740's
  4 up.
