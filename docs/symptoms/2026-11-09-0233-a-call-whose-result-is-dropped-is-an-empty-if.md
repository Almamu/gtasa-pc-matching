# A call whose result is dropped is an empty if

Family: calls

**Symptom:** the original tests a pointer and calls an out-of-line predicate on it, then ignores the answer: in
`CWeapon::FireInstantHit` (`73fb10`, #39), right after `g_InterestingEvents.Add`, `test ebp, ebp; je; mov ecx, ebp;
call CPed::IsPlayer` and nothing reads `al`. Android has nothing there.

**Try:** `if (pThisPed && pThisPed->IsPlayer()) { }` gives exactly those bytes: `cl` 13 drops the empty body and the jump
past it, but keeps the null test and the call, since `IsPlayer` isn't inline. Whatever the body was, it was compiled out
of the PC build.
