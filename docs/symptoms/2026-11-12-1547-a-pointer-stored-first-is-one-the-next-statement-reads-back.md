# A global pointer stored first is one the next statement reads back

Family: order

**Symptom:** a run of stores to globals comes out in another order than the source's, with one store
(`pZoneToFightOver = ...`) first in the original and last in ours, and the scheduling round it differs (81 bytes in
`CGangWars::PickZoneToAttack`, 443b00). Every order of the statements and every mix of array and pointer accesses
leaves it.

**Try:** read the values the next statement needs back through the pointer just stored, instead of through the array or
a local: `PointOfAttack = CVector((pZoneToFightOver->x1 + pZoneToFightOver->x2) * 0.5f, ...)`. The reads depend on the
store, so cl puts it first. 443b00 then matched in Android's statement order with Android's array accesses (no local).
