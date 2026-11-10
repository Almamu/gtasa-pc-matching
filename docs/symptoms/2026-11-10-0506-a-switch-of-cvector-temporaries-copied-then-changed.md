# A switch of CVector temporaries, copied and then changed

Family: locals

**Symptom:** after a `switch` whose cases each assign `CVector(...)` constants, the original writes the constants to one
frame slot, copies the three members to another (z first, through registers) and then adds to a member there in place:
`mov eax, [esp+28h]; mov ecx, [esp+20h]; mov edx, [esp+24h]; mov [esp+1ch], eax; fld [esp+1ch]; fadd fOne; mov [esp+14h],
ecx; mov [esp+18h], edx; fstp [esp+1ch]`. Seen in `CBoat::ProcessControl` (6f1770, #283) for the fire's position.

**Try:** one vector, assigned in the cases and changed after: `DamagePosition = CVector(0.4f, -2.4f, 0.8f); ...
DamagePosition.z += 1.0f;`. The copy is cl's, from the temporaries the cases share. A second vector copied from the first
(`vecFirePos = DamagePosition; vecFirePos.z += 1.0f;`) gives the slots the other way round and an extra store.
