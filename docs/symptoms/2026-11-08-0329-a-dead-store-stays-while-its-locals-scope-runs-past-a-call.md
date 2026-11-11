# A dead store stays while its local's scope runs past a call

Family: locals

**Symptom:** the original stores into a local that nothing reads afterwards (a `mov [esp + N], reg` and then only other
code), where yours has nothing. In `CPedStuckChecker::TestPedStuck` (602C00, #55) it's `pPed->m_pPlayerData` into the slot
of `pEntity`, the `CEntity *` whose address goes to `CWorld::ProcessVerticalLine`.

**Try:** `cl` drops such a store when the local's scope ends before the next call, and keeps it when the local is
address-taken and still in scope across later calls. Writing the store with `pEntity` in Android's inner block gave
nothing; declaring `pEntity` at the function's top (assigned NULL where Android initialises it) kept the store, and the
function matched (as a FAKEMATCH, #1067, since the statement itself is unknown). A non-address-taken local assigned the
same way is still dropped: a pointer local tried for `CCollisionEventScanner::ScanForCollisionEvents`'s unread store
(604500) disappeared, declared at the player block's scope.

**Seen also** with a float that isn't address-taken, in `CTaskUtilityLineUpPedWithCar::ProcessPed`'s draft (6513a0, #256):
its GETOUT branch stores `pPed->m_fCurrentHeading` into the blend block's `fCurrentHeading` slot between the pushes for
`matPed.SetRotateZOnly(...)`, and nothing reads it. Android's `float fCurrentHeading` declared inside the blend block, and
`SetRotateZOnly(pPed->m_fCurrentHeading)`, gave no store; `fCurrentHeading` declared at the function's top and assigned in
that branch (`fCurrentHeading = pPed->m_fCurrentHeading; matPed.SetRotateZOnly(fCurrentHeading);`) gave the original's
`mov eax, edx` and the store, with the call between it and the end of the local's scope.
