# A unit's copies of one header's inlines come out in the header's declaration order

Family: calls

**Symptom:** in a run of an object's inline copies, one class's accessors appear in an order that matches neither the
source order of their uses nor ours. PlayerPed.cpp's run in the original has CWeaponInfo's GetWeaponAmmo, GetAccuracy,
GetAnimLoopStart, GetAnimLoopEnd and GetMeleeCombo (608ee0-608f40) in that order. TaskAttack.cpp's run has GetAnimGroup,
GetWeaponFireOffset, GetMoveSpeed, GetAnim2FireTime and GetReloadAnim in that order (61c110-61c180). Our objects had
these copies in the order of our WeaponInfo.h (GetAccuracy before GetWeaponAmmo, GetMoveSpeed before GetAnimGroup). cl 13
writes out the copies of one header's inlines in the order the class declares them, whatever order the unit uses them
in. Both of the original's runs follow libGTASA's DWARF declaration order
(`../gtasa-android/build/dwarf-headers/Code/Weapons/WeaponInfo.h`).

**Try:** read a class's declaration order from its copies in the original, and check it against the DWARF's
(dwarf-headers/). Ordering CWeaponInfo's member functions as the DWARF has them keeps every byte, the count and every
object's order, and both runs come out as the original's. A copy that fits between two others in that order
(PlayerPed.cpp's GetAnimLoopStart and GetAnimLoopEnd) also shows that the unit used that inline.
