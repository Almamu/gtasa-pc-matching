# Peds and Task inline copies, from drafts compiled in the matching build

## Done

- 59 functions matched, all inline copies in the runs ahead of their files' code:
  - PedIntelligence.cpp: `CEventPedCollisionWithPlayer`, `CEventPlayerCollisionWithPed` and `CEventAcquaintancePedLike`
    (ctor, dtor, `GetEventType`, `Clone`/`CloneEditable`, scalar dtor, and the last one's `GetEventPriority`), with
    `ScanForCollisionEvents` (604500) and `AddAcquaintanceEvent` (606ba0) left compiled as drafts; then
    `CEventAcquaintancePedHateBadlyLit`'s `GetEventType` and `CloneEditable`, `CEventSeenCop`'s two getters,
    `CTickCounter`'s constructor, `SetPeriod`, `SetCount`, `CVector2D`'s unary minus and three other getters.
  - 22 getters and setters in Ped.cpp, PopCycle.cpp, TaskBasic.cpp, TaskEmergencyServices.cpp, TaskGoTo.cpp,
    TaskPolice.cpp, TaskSecondary.cpp and cover.cpp that the matching build already emitted.
  - 10 more that one draft each emits, so those drafts are compiled now too (comment on each): Ped.cpp
    (ProcessEntityCollision), PedAttractor.cpp (RestoreStuffFromMem), PedGeometryAnalyser.cpp, PedGroup.cpp,
    TaskAttack.cpp (three), TaskBasic.cpp, TaskCar.cpp and TaskPolice.cpp.
- Every draft of the area was also tried with the file's other drafts compiled (alone, all above, all): none changed.

## Learned

- `docs/symptoms/2026-11-11-1551`: drafts compiled in the matching build emit copies only they use, and how the
  getters were tied to their files.

## Left

- The drafts themselves: none closer. Term orders for IsApproachable's dot product (all 48), the radius access forms in
  IsPathToDoorBlockedByVehicleCollisionModel, Android's StealthKill and DestroyCarArmed shapes, and CalcTargetPos's
  switch and FromSubtract were tried and didn't help.
