# `if (a[i][j]) return true` keeps the index until after a later call

Family: order

**Symptom:** `lea eax, [eax + eax*4]` and `shl` before the second `__ftol2`, where the original keeps the first index in
`esi` and multiplies after the call, in `CTheZones::GetCurrentZoneLockedOrUnlocked`. Both end in `test al, al; setne al`.
`return ZonesVisited[i][9 - j] != false;` gave the early multiply with locals of any type, and casts in the index didn't help.

**Try:** `if (ZonesVisited[i][9 - j]) return true; return false;`, with `UInt8 i` and `UInt8 j` set first. The original's
`SetCurrentZoneAsUnlocked`, which does the same sum, has the early multiply and takes the indexes straight in the subscript.
