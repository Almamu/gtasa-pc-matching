# FAKEMATCH triage with the exact models (fmtri)

Every open `cleanup` issue (125) put into one class, table in `~/.cache/gtasa-pc/nearmiss/fakematch-triage.txt`:
A (the tagged form is the original's) 13, B (fixed here) 7, C (impossible within the function's text) 11, D 82, and 12
skipped for activity in the last six hours. Four read-only helper agents read the issue threads, the tagged code,
libGTASA's line table and DWARF and the brief's models; every B candidate was compiled here.

Fixed (tags removed): #459 CameraUpdateZShiftScale (switch with both loads per arm, libGTASA's bracketed divisors),
#1937 VectorMultPoint/Vector/Vectors (libGTASA's row forms), #1877 _rpAtomicResyncInterpolatedSphere (libGTASA's
bracketed scale and radius), #2287 RwMatrixRotateOneMinusCosineSine (header RwV3dScale, libGTASA's row brackets),
#837 D3D9RenderPreLit (NotLit's statements written out; a call weighs 77 > 74 at f = 1 by #2452), #2145
CTaskSimpleUseGun::ProcessPed (flag false, set, then cleared, as the DWARF's location list). Narrowed: #2325 (only the pos
sums' extra brackets left), #1157 (EventHandler.cpp's pad isn't needed on current main: 4c2610 matches with 0 to 38
declarations added).

Measured and dropped:
- Android's include list replaced #802's AudioEngine pin on d96888161, but after #2465/#2473 it's 70 bytes off in
  4e6c30 again: an include list moves count-fragile functions like any pad, so it's luck, not a fix.
- Android's include lists for PedGroup.cpp (pad 0 is 9 bytes off; only pad 5 matches) and Stats.cpp (pad 0 is 1 byte off;
  31/64 pads match) don't supply the counts either (#1602, #1259, #2086 posted as C).
- Moving CHandShaker into Camera.h flips 518500, 5f8180, 5bd830 and 52fe10; moving CTaskSimpleHitFromBehind/HitWall into
  TaskAnims.h flips 518500 and 5f8180 on current main.
- CPlaceable::GetPosition as the original's out-of-class if/return (libGTASA rows 129/139 at column 5) breaks 28 matched
  functions, CHeli::ProcessControl by 1478 bytes and PickNextNodeToFollowPath by 1203: the unused-locals tags that lead
  points at (#831, #1270, #1328, #1790, #2099) need that package re-matched as a whole.
- #1525: the list walks as `while` lift sub_710ba0's weighted cost from 39 to 67 (limit 74), not enough.
- #973: the commute log shows why the tagged header order is the original's (symptom file of the same time).
