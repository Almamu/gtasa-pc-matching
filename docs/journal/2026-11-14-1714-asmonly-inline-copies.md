# 2026-11-14: the still-asm game copies, one pass (asmonly)

**Done:** went through the 177 game functions with no matched row (`nearmiss/asm-only-game.txt`), minus the static
initialisers and eh handlers, with five helpers by address range. 42 are accepted (41 matching, 492cb0 dual): Android's
body-less accessors given bodies and used where Android's text uses them, empty constructors and destructors Android
defines at the top of a file, implicit constructors that come out once a file defines its arrays as Android does, the
stores' `GetSize` statics from the DWARF, and two copies objects already emitted (`std::_Destroy<const CTask *>`,
`CAnimBlendClumpData::GetList`).

**Learned:** the header symbols these accessors add flip the count-fragile functions: Camera.cpp's three (one pad
since #2492, now 7), PedGroup.cpp's AllocateDefaultTasks (pad 3, the only count that works), and two that main had just
freed of pads, EventHandler.cpp's 4c2610 (pad 29 of 2-56) and Init_overlay.cpp's LoadHandlingData (pad 26 of 4-49).
Six more copies were identified but left out because they flip functions without a pad (ControllerConfig.cpp's
52fe10) or too many at once: 61c170 `CWeaponInfo::GetAnim2FireTime`, 61c1e0 `CTaskSimpleFight` base attack range,
6672f0 `CVector2D::operator=(const CVector &)`, 685720 `CWeaponInfo::GetStealthAnimGroup`, 6d0a80
`CVehicle::GetBodyDirtLevelUInt8` and 6d56a0 `CVehicle::DoReverseLightEffect`.

**Decided:** a copy is placed only when something says which function it is: an Android name with that body, an
object that already emits it, or the order of Android's text. Bare `ret`/`mov eax, ecx` stubs with no such evidence
stay in asm (Camera.cpp's sixteen `ret N` nullsubs, 509a10/509a20, and about forty others), as do bodies with no
Android name (5098e0, 4d7880, the PC-only Pad.cpp, osw.cpp and MemoryMgr.cpp ones).

**Next:** 5eccb0 is two functions PedAttractor.obj already emits (`vector<CPedAttractor *>::_Xlen`, 123 bytes, and
`vector<CPed *>::_Buy` at 5ecd30): its functions.csv row needs splitting. 6e52d0 (`CRenPar::InterpolateAll`, emitted by
WaterLevel.obj) is 11 bytes off, one `movsx` scheduled differently. The six flip-only copies above can come in with a
ControllerConfig.cpp pad if the maintainer wants them.
