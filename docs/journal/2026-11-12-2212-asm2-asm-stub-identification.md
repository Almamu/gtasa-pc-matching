# asm2: identifying asm-only stubs (Gangs.cpp to osw.cpp list)

**Done.** Went through `nearmiss/asmleft2.txt` (112 stubs) by emitter: the source of the matched functions around each
slot, not the unit functions.csv files it under. 28 now match, in four ways:

- Byte-identical copies our objects already emitted, missed by earlier sweeps because their units were busy then; named
  by aligning the object's order with the original's (CEventLeaderEnteredCarAsDriver::GetVehicle, CEventPlayerCommandTo-
  Group::GetCommandType, CPedGroupIntelligence::SetPedGroup, CTask::GetParent, CTaskSimpleGoTo::GetMoveState,
  CPedIntelligence::GetMaxNumPedsInRange, CWeapon::SetFirstPersonWeaponMode, CWeaponInfo::GetReloadAnim).
- Android's inline used where Android uses it: CPostEffects::EffectsOff (gamelogic), CTaskTimer::AddTime (TaskGoTo's
  wander scans), cbrSetDayNightBalanceParam (PostEffects' FilterFX pair), CPedIntelligence::IsPedStuckInAir /
  ClearPedStuckInAir / GetNumEventsInQueue, CPed::IsWearingGoggles (script13), CEntity::SetTypePed (CPed's constructor),
  CPedIntelligence::GetCollisionScanner and CCollisionEventScanner::SetHitByCar (via the KillPedWithCar draft, now compiled
  outside NONMATCHING), CAnimNameDescriptor::IsEmpty.
- A body changed to the original's: CPedIK::IsFlagSet and CPad::GetPedWalk as `? true : false`, the three Achieved*
  getters negated (symptom 2212), IsEmpty as `0 == strcmp` (symptom 2212).
- Real functions: CPostEffects::SpeedFXManualSpeedForThisFrame (700be0, PC clamps to [0, 1]; it sits at the end of
  PointLights.cpp's range, so it's defined there), CPedIntelligence::GetPedDecisionMakerTypeInGroup (5feca0, Android's
  declaration).

New header members are declarations with `inline` definitions in the .cpp that has the copy (asm1's symptom 2152). The
count-fragile functions still moved: one more Android declaration (GetMaxNumVehiclesInRange) keeps 518500, the Stats pad
gained three (D3-D5) and the PedGroup pad is 40. #2075 also re-tunes PedGroup's pad, so the two PRs need one sweep after
both land.

**Learned.** Friend declarations count in the symbol buckets (symptom 2212). Leaving
CPlayerPed::MovementDisabledBecauseOfTargeting (609dd0, the only bool stub between PedCanBeTargettedVehicleWise and
FindTargetPriority where Android's file has it) out, as its PlayerPed.h declaration flipped CShopping::LoadStats (49b6a0)
and CTrain::AddNearbyPedAsRandomPassenger (6f8170), which have no pads.

**Next.** Leads left in the release comments: 608f20 is CWeaponInfo::GetAnimLoopEnd (only the gated ProcessPed draft uses
it), 61c250 is likely CTaskSimpleUseGun::IsLineOfSightBlocked (needs m_bBlockedLOS as bool, which breaks GunControl's
ProcessPed), 5f6420 (asm1's list) is CPedGroupMembership::SetPedGroup by the same object order as 5f6570.
