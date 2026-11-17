# 2026-11-17: 492c80 is CWeaponInfo::IsThrowWeapon and matches, but its declaration shifts PedGroup's count

**Done (nothing committed in code):** 492c80, the unreferenced `mov eax, [ecx+18h]; shr eax, 8; and al, 1; ret` among
script9.cpp's copies (asm28's "member getters of an unknown class" row), is `CWeaponInfo::IsThrowWeapon`, as solo24 read it:
Android's WeaponInfo.h declares `bool IsThrowWeapon();` (226) with no body, and WEAPONINFO_THROW is bit 8. A copy in
script9.cpp's object with no caller fits cl emitting every header inline a file uses, so PC's script9.cpp most likely called it,
and its only WEAPONINFO_THROW test is ProcessCommands1600To1699's `->IsWeaponFlagSet(WEAPONINFO_THROW)` (script9.cpp:1566).

Measured:
- `bool IsThrowWeapon() { return IsWeaponFlagSet(WEAPONINFO_THROW); }` in CWeaponInfo, and the 1566 test as
  `->IsThrowWeapon()`: 492c80 matches (try-func, symbol `?IsThrowWeapon@CWeaponInfo@@QAE_NXZ`), and
  ProcessCommands1600To1699 (493fe0) still matches. But the build no longer does: 19 bytes in four other functions,
  CCam::Process_DW_HeliChaseCam (51a740, 4), CControllerConfigManager::GetControllerSettingTextKeyBoard (52fe10, 3),
  CStats::ConstructStatLine (55a780, 3) and CPedGroupDefaultTaskAllocatorChat::AllocateDefaultTasks (5f8180, 9).
- Android's bare declaration in the header, with the body as an `inline` definition in script9.cpp: both functions still
  match and only 5f8180 changes (9 bytes), PedGroup.cpp's count-fragile function (its file comment: CTaskComplexSequence's
  constructor needs symbol number 7 mod 64).
- All nine of Android's CWeaponInfo declarations ours lacks (GetSkillLevel, GetAnim2LoopStart, GetAnim2LoopEnd,
  GetAnimBreakoutTime, GetAnimation, GetCrouchFireAnim, IsThrowWeapon, IsWeaponAGift, GetNumMeleeCombos), as declarations
  only: 25 bytes in four functions (CCam::ProcessArrestCamOne 518500 joins the three above but Stats).

**Decided:** not committed, since the build has to match. The declaration is Android's, so it belongs once the headers ahead of
CTaskComplexSequence's constructor carry the original's count; 5f8180 is the function to watch.

**Next:** whoever next adds declarations to those headers can take this with them: one more (or 65 more) ahead of the
constructor keeps 5f8180. 588800 (hud.cpp's `n >= 10 && n < 16`, now a free function, FAKEMATCH #2917) is Android's
`static bool IsWeaponAGift(eWeaponType)` in the same class (solo24), so it's blocked the same way.
