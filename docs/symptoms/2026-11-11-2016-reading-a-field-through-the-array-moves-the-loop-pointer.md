# Reading a field through the array moves the loop pointer

Family: loops

**Symptom:** cl strength-reduces a loop over an array of structs to a pointer at another field than the original's
(`mov esi, base + 0x16` against `base + 0x10`), so every field's displacement inside the loop differs.

**Try:** mix the accesses: read some fields through `Array[i].field` and others through a `T *p = &Array[i]` local.
In `CGangWars::PickZoneToAttack` (443b00) reading `ZoneInfoIndex` through the array (its test and its copy) and the
coordinates through the pointer gave the original's pointer to x1 (111 bytes off to 86).
