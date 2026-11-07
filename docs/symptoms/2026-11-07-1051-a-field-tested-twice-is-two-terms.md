# A field compared twice in a row of tests is repeated in two `||` terms

Family: flow

**Symptom:** the original loads a field into a register once (`mov edx, [esi+590h]; cmp edx, 5; jne`) and compares it
again (`cmp edx, 5; jne`) on the path taken when the next tests fail, where yours compares it once from memory.
`CPlayerInfo::FindClosestCarSectorList` (`56f4e0`, #50) does it with the vehicle type before `m_pEntityStandingOn`.

**Try:** repeat the test in each term instead of factoring it out: `(type == BOAT && z < top && z > bottom) ||
(type == BOAT && standingOn == pEntity)`, where Android has `type == BOAT && ((z < top && z > bottom) || standingOn ==
pEntity)`. That matched with nothing else changed.
