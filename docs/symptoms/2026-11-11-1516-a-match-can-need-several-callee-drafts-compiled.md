# A match can need several drafts compiled, and only together

Family: calls

**Symptom:** a function matches with `try-func --flags /DNONMATCHING` but not in the matching build, and compiling any
one of the file's drafts outside its `#ifdef` doesn't fix it. `CCarCtrl::SteerAICarWithPhysics` (437c20, #27) was
`0x764` bytes against `0x750` without NONMATCHING and matched with it; no single draft and no header's NONMATCHING block
changed that, and neither half of carctrl.cpp's 17 drafts did.

**Try:** leave one draft out at a time with all the others compiled (each block's `#ifdef NONMATCHING` turned into
`#if 1`), which names the ones that matter: here `SteerAICarBlockingPlayerForwardAndBack`,
`SteerAICarWithPhysicsFollowPath` and `..._Racing` (all three reached through `SteerAICarWithPhysics_OnlyMission`),
and only all three together. They stay drafts, compiled outside their `#ifdef` with a comment saying why.
`SlowCarDownForOtherCar` (42d0e0) needed one, `TestCollisionBetween2MovingRects`.
