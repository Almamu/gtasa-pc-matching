# 2026-11-10: the leader car events' inline copies

**Done:** `CEventLeaderEnteredCarAsDriver`'s nine functions (48e1c0 to 48e340) and `CEventLeaderExitedCarAsDriver`'s eight (4b8300
to 4b84d0), compiled from `TaskCar.cpp`, which emits them, and the constructors of `CEventHealthReallyLow`,
`CEventLowAngerAtPlayer`, `CEventHighAngerAtPlayer` and `CEventOnFire` (5ff500, 5ff5c0, 5ff680, 5ff740), from
`PedIntelligence.cpp`. `CEventLeaderExitedCarAsDriver` needed an empty user-declared destructor, as PC's stores the vtable
again (as in [an-empty-user-declared-destructor-stores-the-vtable-again](../symptoms/2026-11-08-0130-an-empty-user-declared-destructor-stores-the-vtable-again.md)).

**Learned:** the `__getId`-style labels need no renaming if the vtable's entries are accepted before the functions that
refer to the vtable ([accept-a-vtables-targets-first](../symptoms/2026-11-10-2016-accept-a-vtables-targets-first.md)).

**Next:** `CEventSeenCop`, `CEventAcquaintancePedHateBadlyLit`, `CEventAcquaintancePedLike` and the two collision events
(5fed40 to 5ff8c0) are only emitted by drafts (`CPedAcquaintanceScanner::AddAcquaintanceEvent` and
`CCollisionEventScanner::ScanForCollisionEvents`), so they wait for those.
