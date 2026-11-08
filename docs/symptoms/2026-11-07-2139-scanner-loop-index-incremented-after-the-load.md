# A scanner loop's index incremented right after the load

Family: loops

**Symptom:** a loop over a ped's 16 nearby peds or vehicles loads the entry and increments the index straight after it
(`mov esi, [ecx + ebx*4 + 0xe0]; inc ebx; test esi, esi`), with the `cmp ebx, 0x10; jl` at the bottom, where Android's
`for (i = 0; i < N; i++)` gives the `inc` at the bottom, other registers for the index and the entity, and in
`CTaskComplexWanderStandard::LookForGangMembers` (`670100`) a slightly longer body.

**Try:** `int i = 0; while (i < N) { CEntity *pEntity = ppEntitiesInRange[i]; i++; ... }`, the form Android itself has in
`LookForChatPartners` and `CTaskComplexWanderCriminal::LookForCarsToSteal`. It matched in
`CTaskComplexWanderStandard::LookForSexyCars` (`66afd0`), `LookForGangMembers` and `CTaskComplexWanderCop::LookForCriminals`
(`66b300`), where Android has `for` loops.
