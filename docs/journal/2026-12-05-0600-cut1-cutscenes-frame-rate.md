# 2026-12-05: cutscenes stay in sync and cut on time at high frame rates (GTA_FIXES, cut1, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, after two of the user's reports from the uncapped Linux port (2026-12-05). In "Sweet's Girl"
the cutscene goes out of sync and gets stuck, and the camera doesn't change to Sweet. In "Robbing Uncle Sam" the
warehouse door rolls up at once.

**How it was measured.** The 64-bit headless Linux port (null renderer), with `scene-hook.patch` and a scratch test
block that wasn't committed. The test block loads the user's save (a copy), then does one of two things:
- plays a cutscene as `LOAD_CUTSCENE`/`START_CUTSCENE` do;
- launches a mission as `LOAD_AND_LAUNCH_MISSION_INTERNAL` does.

It holds the real frame rate with a busy wait, and logs each frame:
- the cutscene's clock, the flyby camera's clock, position and look-at point;
- the actors' animation times and the cutscene track's play position;
- for missions, the mission's locals and the mission audio slots.

Each fix had a run-time switch in the measuring tree.

**What wasn't wrong.** Up to about 2,000 fps the cutscene clock, the camera path, every actor's animation and the
audio stay together within a millisecond (SWEET4A, SWEET5A, RYDER2A and INTRO1A at 25, 60, 140 and 300 fps). The flyby's
spline walk handles cuts at any frame length too: a simulation of PC's marker logic over the 148 camera paths in
cuts.img, at frame lengths from 40 ms down to 0.1 ms, finds no missed cut (it does find the early ones of 2 below).

## 1. Above about 5,000 fps the game runs ahead of real time (Timer.cpp)

`CTimer::UpdateVariables` gives a frame shorter than its least time step (0.01, which is 0.2 ms) that whole step. So
when frames are shorter than that, everything on the time step runs ahead of the clock and of the audio: the cutscene
clock, the camera path, the animations, the fades. fpsD/fpsF saw this as item 22's residual and left it. Interiors and
cutscenes get past 5,000 fps here, and Sweet's Girl's own first cutscene (SWEET5A, in Sweet's house) ran at 5,300.

Under `GTA_FIXES`, `CTimer::Update` makes such a frame wait for the rest of the step (`LEAST_TIME_STEP_MILLISECONDS`,
0.2 ms), as a frame limit of about 5,000 fps would. It doesn't wait in a pause or the camera's snapshot, which have no
least step.

| cutscene, uncapped | frames a second | PC: ends at (real) | PC: cutscene ahead of audio at the end | fixed: ends at |
| --- | --- | --- | --- | --- |
| SWEET5A (21.2 s) | ~5,300 | 18.9 s | 1.9 s | 21.2 s |
| INTRO1A (100.7 s) | ~5,600 | 89.2 s | 10.7 s | 100.5 s |
| RYDER2A (74.4 s) | ~2,500 | 74.2 s | 0.3 s | 74.4 s |

SWEET5A's camera cuts, real ms after the start (the cutscene's times are 3,333, 5,633, 9,950, 13,666 and 17,916):

| build | 25 fps | 140 fps | 300 fps | uncapped |
| --- | --- | --- | --- | --- |
| PC | 3,400 / 5,680 / 10,000 / 13,720 / 17,960 | 3,343 / 5,643 / 9,950+9,957 / 13,679 / 17,921+17,929 | 3,337 / 5,637 / 9,940+9,953 / 13,670 / 17,910+17,920 | 2,935 / 5,024 / 8,897+8,912 / 12,159 / 15,938+15,952 |
| fixed | same as PC | 3,343 / 5,643 / 9,957 / 13,679 / 17,929 | 3,340 / 5,640 / 9,953 / 13,670 / 17,920 | 3,334 / 5,633 / 9,946 / 13,661 / 17,915 |

(25 fps lags its own 40 ms frame in both builds. "a+b" is a cut split in two: the look-at point first, the camera a few
ms later.)

## 2. A cut's step stayed for the next frame: look-at cuts up to 16 ms early (cutscenecamera.cpp)

`Process_FlyBy`'s while loops keep each path's static marker at the first point after the timer.
`FindSplinePathPositionVector`/`Float` then step the marker past a segment of `MAX_CUTJUMP_TIME` (32 ms) or less, the
cut, so the far side shows at once. That step went into the static, so it stayed for the next frame. SWEET5A's look-at
path has a 16 ms segment just ahead of a 1 ms cut (9.933-9.949-9.950 s, and again at 17.900-17.916-17.936 s). There, a
second frame inside the 16 ms stepped past the cut too: the look-at point jumped to the next shot while the camera was
still in the old one. That's one to five frames of a wrong framing at 140 fps and above (the split cuts in the table
above). At 25 fps two frames never fall in 16 ms.

Under `GTA_FIXES` the step is taken on a copy (`CutMarker`), for that frame only. The camera and look-at now cut in the
same frame at every rate. The simulation of PC's marker logic over all 148 cutscene camera paths (position and look-at), two frame phases each,
against each frame's correct point:

| rate | PC: frames' time showing the wrong point, all paths | worst miss | cutscenes with any | fixed |
| --- | --- | --- | --- | --- |
| 25 fps | 0 ms | - | 0 | 0 |
| 60 fps | 192 ms | 9.5 m | 9 | 0 |
| 140 fps | 511 ms | 9.5 m | 15 | 0 |
| 300 fps | 700 ms | 9.5 m | 17 | 0 |

## 3. SLIDE_OBJECT steps by its increments once a frame (script4.cpp)

The "Robbing Uncle Sam" door is the mission script's, not the cutscene's. RYDER2 (mission 26) raises the warehouse
door object `241@` with `SLIDE_OBJECT ... 0 0 0.1` (@10143) and `0 0 0.2` (@10345), and its second door pair at @20959
and @20990. `SLIDE_OBJECT`'s handler moves the object by the increments once a call. All 75 calls in main.scm and
script.img (15 scripts: missions, the airport gates, `gates_script`) run once a frame from `WAIT 0` loops. So every
scripted door, gate and lift slid faster the higher the frame rate: the 0.1 m door rose at 2.5 m/s at 25 fps, 6 at 60,
14 at 140, 30 at 300, and at once uncapped.

Under `GTA_FIXES` the increments are multiplied by `CTimer::GetTimeStep() * SCRIPT_SLIDE_PER_TIME_STEP` (0.5, script.h),
which is 25 fps's step a frame, as sa_modern#5147 did for `ADD_TO_CAR_ROTATION_VELOCITY`. Arrival is unchanged: the last step
still snaps to the destination and returns true. 25 fps is unchanged. These numbers come from the handler's arithmetic
(a fixed step a call, one call a frame), not from a run of the mission.

## Not fixed here: Sweet's Girl's phone-call scene locks up from about 55 fps (main.scm, sa_modern#5055)

The "camera doesn't change to Sweet" lock-up is in SWEET5's scripted scene after the cutscene. Phase 3 moves the camera
to Sweet only when its 2 s timer passes while the dialogue's line index `352@` is exactly 3. The dialogue spends a few
frames of bookkeeping a line, so from about 55 fps `352@` is already 4 when the timer passes, and the scene waits
forever. The margin is +320 ms at 25 fps, +40 at 50, -17 at 60 and -213 uncapped. Measured with the real mission and
written up on sa_modern#5055 (a script fix: `>= 3`). It's main.scm's own bug, so nothing in the game changes for it.

**Checked:** `build.py` ends in `matches`, both exes start 23343eaae1b8ec10, `try-func --all` 0 failed, `--nonmatching
--link-only` and `--nonmatching --fixes --link-only` build, relocation, count windows, gen-ide, build tools and the
SecuROM tool check pass. The i386 and x86-64 ports build with the fixes.
