# hdrm: invented getters in Camera.cpp's headers traded for count headroom

**Done.** The invented inline getters in the headers Camera.cpp includes (names Android doesn't have) were found by
listing every inline whose name isn't in the same-named Android header or .cpp: twenty, in AnimBlendAssociation.h (12 in
CAnimBlendAssociation, 3 in CAnimBlendStaticAssociation), WeaponInfo.h (GetCanAim, GetOnlyFreeAim, GetFirstPerson,
GetHeavy, plus GetAimWithArm, which Camera.cpp itself reads and agents can't edit) and PedIntelligence.h (GetEventGroup).
Pad.h's LeftShockJustDown/CircleJustDown are named by accepted copy rows, so they stay.

All twenty call-site swaps to Android's form match (`IsFlagSet(ASSOC_...)`/`IsFlagSet(ABA_FLAG_...)` as Android writes
each site, `IsWeaponFlagSet(WEAPONINFO_...)`, `RemoveInvalidEvents`/`ReorganiseEvents`), but dropping all twenty (60
symbols) is +4 mod 64 and left Process_DW_CamManCam (51b120) less room than before (symptom 0108). Sweeping "keep N
getters" showed N = 8..13 keeps both Camera.cpp functions; N = 9 gives the best upward room with some downward room.
So 11 are gone (CAnimBlendAssociation's IsRunning, IsRepeating, IsPartial, IsDeleteFadedOut, IsFadeOutWhenDone,
IsMovement, IsUnknown40/80/400/2000, IsFacial) and 9 stay as a reserve, their call sites unchanged: each can be dropped
for three new symbols, with the Android form already known to match:

- CAnimBlendStaticAssociation::IsMovement/IsPartial/IsFacial -> `IsFlagSet(ABA_FLAG_ISSYNCRONISED/ISPARTIAL/FACIAL)`
  (CAnimManager::BlendAnimation's first three lines)
- CAnimBlendAssociation::IsUnknown800 -> `IsFlagSet(0x800)` (TaskCarAccessories.cpp)
- CWeaponInfo::GetCanAim/GetOnlyFreeAim/GetFirstPerson/GetHeavy -> `IsWeaponFlagSet(WEAPONINFO_...)` (TaskPlayer.cpp,
  PlayerPed.cpp; PlayerControlZeldaWeapon 687c20 still matches)
- CPedIntelligence::GetEventGroup -> `RemoveInvalidEvents(true)`/`ReorganiseEvents()` (TaskAnims.cpp)

Headroom (up / down, from `nsweep.py --others`, before -> after): 518500 45/5 -> 14/5, 51b120 6/36 -> 39/3 (Camera.cpp
together 6/5 -> 14/3), 6f8170 1/61 -> 34/28, 4c2610 11/43 -> 44/10, 49b6a0 55/6 -> 24/37, 55a780 2/1 -> 1/2 (no
re-tune: still the longest run), 5bd830 31/24 -> 28/27 (pad 5 -> 41), PedGroup 5f8180 still one bucket (pad 40 -> 9).

Other invented inlines outside Camera.cpp's headers (not touched): CFileMgr::GetDirName, CStreaming::RequestTxd.
Scripts: .wt/hdrm/build/hdrm/ (inv3.py lists invented inlines per header, sweepall.sh sweeps the eight functions).
