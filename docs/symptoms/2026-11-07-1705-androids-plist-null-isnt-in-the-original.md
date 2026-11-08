# Android's `pList = NULL` isn't in the original

Family: locals

**Symptom:** a sector-list loop from Android (`CPtrList *pList = NULL;` then a `switch` on `count` that sets it) caches
0 in `ebx` from the start, keeps `count` in `ebp` and stores the zeros with `mov [esp + n], ebx`, where the original
stores immediates, keeps `count` on the stack and gives `ebp` to the repeat sector. Hundreds of bytes differ from the
second instruction on (`CPhysical::ProcessShiftSectorList`, 546670).

**Try:** leave `pList` uninitialised: the original stores nothing to it before the switch. That matched
`ProcessShiftSectorList` and `ProcessCollisionSectorList_SimpleCar` (54cff0) at once (#6, part 2).
