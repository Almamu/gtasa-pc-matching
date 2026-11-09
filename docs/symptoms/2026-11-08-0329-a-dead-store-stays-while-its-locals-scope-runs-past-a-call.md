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
