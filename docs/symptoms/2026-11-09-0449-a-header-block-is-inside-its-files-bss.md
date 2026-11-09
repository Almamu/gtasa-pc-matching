# A header block is inside its file's .bss, but not at a fixed end of it

Family: data

**Symptom:** a header-constant block's six globals sit between two files' data, and the initialiser after the block
builds a third file's global. Block `8519b0` is followed in `.text$yc` by BoneNode's `g_boneNodeMan` initialiser
(`851a70`), so it looked like BoneNode's, but in `.bss` pedplacement's `aTempPedColPts` (`c102a0`-`c1081f`) lies between
the block (`c10288`) and `g_boneNodeMan` (`c10820`). BoneNode has no block: it doesn't include Camera.h.

**Try:** each object's `.bss` is one piece, so the block belongs to one of the files whose data touches it, or to a file
with no other `.bss` between them. Which side doesn't tell you: `cl` doesn't lay a file's `.bss` out in definition order
(Ped.obj puts the six first and `aTempPedColPts` after them, VisibilityPlugins.obj puts `MIN_HORIZONTAL_ACCEL` at `0x18c`,
between its alpha lists), so data on one side alone proves nothing. Settle it by elimination (a neighbour that already has
its block can't have a second), by a vtable or other `.rdata` right after the block's constants (CivilianPed, CopPed,
DummyPed, EmergencyPed, CutsceneObject, Projectile, MonsterTruck, the task files), or by a source file that already
includes Camera.h and has no block yet (credits_overlay, PedComments, TaskThreatResponse, TaskTypes, zonecull). Only take
the next initialiser's file when its `.bss` agrees.
