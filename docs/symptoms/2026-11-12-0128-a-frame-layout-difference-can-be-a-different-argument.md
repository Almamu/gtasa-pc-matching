# A frame-layout difference can be a different argument

Family: locals

**Symptom:** a draft "differs only in its frame": the original's is 4 bytes bigger and two address-taken locals sit in each
other's places (one in a dead argument slot), and swapping or moving their declarations changes nothing. Seen in
`CWorld::FindNearestObjectOfType` (`5693f0`, #174): the original kept `NearestDist` in `Coors`'s argument slot.

**Try:** read what each call is actually passed. There, the first of five `FindNearestObjectOfTypeSectorList` calls pushes
the value of `NearestDist` (`mov edx, [esp + slot]` of the local) as its range, and the other four push `Range`; passing
`NearestDist` in the buildings' call alone matched. Passing it in all five made it worse, so the asm decides each call.
