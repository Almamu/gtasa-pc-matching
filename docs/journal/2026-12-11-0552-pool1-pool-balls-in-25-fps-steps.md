# 2026-12-11: pool balls move in 25 fps steps (pool1, #5647)

**Done.** The user, after #5650: "the uncapped version looks different and i don't know if it's because of chance or
something's not right". A run that removes chance: the scene's frames of exactly 1000/R ms of game time (a scratch
timer, not committed), and one fixed shot set by a scratch `pool.sc` (1.6 m/s straight at the rack, no spin), with
every ball's place 9 s after the strike and the sum of the balls' paths shown on screen and logged; the 1.0 exe under
wine with the 1.0 scripts and the same shot as reference (two runs, 5 mm apart on average).

**Not chance.** With PC's code the break comes out as 1.0's only at 25 fps (9 balls of the rack move, paths 3.7 m,
within 17 mm of 1.0's places): at 30 fps 3 balls move (2.4 m) and uncapped 3 (2.7 m), at five shot powers from 1.52 to
1.68 m/s alike (25 fps 3.0-3.9 m, 30 fps 2.3-2.5 m but one 3.9, uncapped 2.6-2.9 m). Ruled out: ball-to-ball
friction (scaled or off), the touch normal's depth (recomputed at the moment of touch), single-ball and three-ball
hits (no systematic difference).

**Cause.** The rack is a packed cluster whose collisions are found once a frame after each ball's move, so what a ball
is found touching depends on its move's length. `CObject::SpecialEntityCalcCollisionSteps` checks a pool ball at half
its move when the move is longer than its bounding radius (3.82 cm): the break's first hit ball moves 4.3 cm in a
25 fps frame and gets that check, 3.6 cm at 30 fps and doesn't. Taking that one check away at 25 fps gives 30 fps's
result (2.41 m).

**Fix (game code).** `CWorld::Process` moves the pool balls in steps of 40 ms of game time: frames shorter than that
skip them, and the frame completing 40 ms processes them with a 25 fps time step; frames of 40 ms or longer as on PC.
#5650's touch test is taken out (the steps free the rack as at 25 fps). Fixed frames: 25 fps unchanged; 30 fps and
uncapped (800 fps) leave every ball within 3 mm of 25 fps's place (paths 3.69, 3.72 m against 3.73). Real time, the
same: 3.74 m at ~900 fps, 3.72 m at the 30 fps limiter. The balls are drawn in 25 Hz steps, as on PC at 25 fps.

**Also** (separate PR, sa_scm_sources#22): the CPU's back-swing, 200 ms at 25 and 30 fps, 161 ms uncapped (before 167
and 7 ms).
