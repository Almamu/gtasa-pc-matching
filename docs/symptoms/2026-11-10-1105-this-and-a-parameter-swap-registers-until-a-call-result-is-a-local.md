# this and a parameter swap registers until a call's result is a local

Family: locals

**Symptom:** the original keeps `this` in `edi` and a reference parameter in `esi` (loaded after the first tests). Ours has them the other way round, and nothing else differs. Seen in `CEventGunAimedAt::TakesPriorityOver` (`4b0810`, #36), from `if (otherEvent.GetSourceEntity() == m_pAggressorPed) return CEvent::TakesPriorityOver(otherEvent);`. Swapping the compare's operands, an `if`-chain instead of the switch, and a type local didn't fix it.

**Try:** put the call's result in a local first: `CEntity *pSource = otherEvent.GetSourceEntity(); if (pSource == m_pAggressorPed) ...`. That matched.
