# An `=K` entry at a local's start tells `T r = K;` from a default arm's `r = K;`

Family: locals

**Symptom:** a result local takes a constant on one path and other values on the rest, and both an initialiser
(`T r = K; switch (...) { case ...: r = ...; } return r;`) and an assignment in the default arm give libGTASA's code
and rows under r15c.

**Try:** compare the local's location list. An initialiser gives a constant entry (`=K`) that starts at the function's
entry; the default-arm assignment doesn't. `CDamageManager::GetDoorStatus(int32)` (6c2250, DamageMgr.cpp; lds #3591):
libGTASA's `uint32 r` (234) has `=4 r0`, three entries, the first at entry. An r15c splice of

```cpp
uint32 r = DT_DOOR_MISSING;
switch (iDoorIndex)
{
case CAR_DOOR_RF:
    r = GetDoorStatus(FRONT_RIGHT_DOOR);
    break;
...
}
return r;
```

reproduces the code, r's list and the single inlined GetDoorStatus record, in either case order. `uint32 r;` with
`default: r = DT_DOOR_MISSING; break;` gives the same code but r's list loses the `=4` entry (two entries), so the
DWARF rules it out. Under cl the initialiser puts `mov eax, 4` ahead of the `ja` and is 40 bytes off from +1, and the
default arm gives cl's bytes, so ours (four returns) stays, listed as cl-needs-ours on #3403.

The same reading placed `float fHipYaw = 0.0f;` in `CPedIK::PointGunInDirection` (5fdc00; lds2 #3598): `=0` at entry
in libGTASA, reproduced by r15c, not by Android's form. cl keeps that store (0x1b5 bytes against 0x1b0, 153 differ),
so it is cl-needs-ours too.
