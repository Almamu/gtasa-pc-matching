# A weapon flag tested as shr / test dl, 1

Family: flow

**Symptom:** `mov edx, [eax + 18h]; shr edx, 8; test dl, 1` where `GetWeaponInfo(...)->m_nFlags & WEAPONINFO_THROW` (or
a bit-field, or `(m_nFlags >> 8) & 1`) gives `test ch, 1`. Seen in `ProcessCommands1600To1699`'s TASK_SHOOT_AT_COORD
(493fe0, #70).

**Try:** `->IsWeaponFlagSet(WEAPONINFO_THROW)`. The inline's `(m_nFlags & flag) != 0` compiles to the shift and test, and
the function came out at the original's size at once.

The same holds where Android's text has `m_nFlags & WEAPONINFO_AIMWITHARM` (Camera.cpp's 8763/8961/9086,
`CPlayerPed::DoesPlayerWantNewWeapon`, `CanIKReachThisTarget` and the jet pack's `ProcessControlInput`) and where our
own `GetAimWithArm()` read the bit-field: only `IsWeaponFlagSet` gives the original's bytes at every one of those sites
(cntblk, 2026-11-15).

libGTASA's rows show those sites aren't an inlined `IsWeaponFlagSet`: each test is on the .cpp line, with no
`WeaponInfo.h` row, where an inlined call leaves one (`MakeChangesForNewWeapon`'s `WeaponInfo.h:313`). So they're
FAKEMATCH (#2625). In `CanIKReachThisTarget`, `!(... & F)`, `== 0`, `!(... != 0)` and the bit-field are all 81 bytes off,
and `!(bool)(... & F)` is 4 bytes off: what the original needs is the bool (wflags, 2026-11-15).
