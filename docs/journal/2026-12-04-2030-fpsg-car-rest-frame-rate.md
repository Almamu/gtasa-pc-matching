# 2026-12-04: cars come to rest at the same height at every frame rate (GTA_FIXES, fpsG, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, found in fpsG's audit of the hydraulics (a system with no player report): the jump and the
tilt grew with the frame rate because the car they start from sits at another height. The reference for these fixes
is 25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed): a car made on LS airport's south runway
(1500, -2593.5) 0.7 m up, CJ put in it at player status, no input; its height averaged over 1.5-2 s, long after it
stopped. Every frame is exactly 1000/R ms of game time (fpsC's scratch timer); uncapped is the headless i386 port's own
rate (about 1,700-2,700 fps). "PC" is main's code, which is PC's here.

| rate | Savanna, PC | Savanna, fix | Infernus, PC | Infernus, fix |
| --- | --- | --- | --- | --- |
| 25 fps | 13.399 m | 13.399 | 13.260 | 13.260 |
| 30 fps | 13.393 | 13.388 | 13.272 | 13.272 |
| 60 fps | 13.493 | 13.386 | 13.297 | 13.300 |
| 140 fps | 13.499 | 13.412 | 13.309 | 13.265 |
| 300 fps | 13.221 | 13.411 | 13.114 | 13.264 |
| 1000 fps | 13.219 | 13.418 | 13.114 | 13.263 |
| uncapped | 13.220 | 13.416 | 13.115 | 13.263 |

A Savanna with hydraulics, the same place: its height at rest, how high it goes when the jump (R3) is pressed, and the
front's tilt when the right stick is pulled back for 0.5 s:

| rate | rest, PC | rest, fix | jump, PC | jump, fix | tilt, PC | tilt, fix |
| --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 13.317 m | 13.317 | +0.81 m | +0.81 | -9.3 degrees | -9.3 |
| 30 fps | 13.314 | 13.354 | +0.84 | +0.75 | -9.8 | -9.8 |
| 60 fps | 13.301 | 13.370 | +0.95 | +0.77 | -11.1 | -9.9 |
| 140 fps | 13.289 | 13.353 | +1.03 | +0.84 | -12.0 | -10.7 |
| 300 fps | 13.290 | 13.354 | +1.04 | +0.86 | -16.3 | -11.2 |
| 1000 fps | 13.149 | 13.345 | +1.54 | +0.89 | -18.7 | -11.2 |
| uncapped | 13.149 | 13.345 | +1.54 | +0.89 | -18.7 | -11.1 |

What's left of the jump (0.75-0.89 m) settles from 140 fps instead of growing with the rate: it's the integration step
of a stiff spring, as fpsA found for the handbrake turn (sa_modern#4956's item 10).

**Cause.** In `CAutomobile::ProcessControl`, a car with no throttle has its move speed zeroed (and its yaw speed) on any
frame its speed is under 0.005 (0.25 m/s) on all three axes, with a wheel on the ground. What the springs and gravity
add to the speed in a frame goes with the time step, so at 25 fps a frame can lift the speed past the limit and the car
settles where its springs hold it, while at high rates the speed can't grow past the limit between two stops: the car
freezes wherever its bounce first slows down. That's up or down depending on the rate, and the hydraulics, which
change the suspension's length at once, start their jump and tilt from there.

**The change.** Under `#if defined(GTA_FIXES)`: the limit is `RESTING_SPEED_LIMIT_PER_TIME_STEP` (0.0025, 25 fps's
0.005 a frame over its 2.0 of time step) times the time step, so a car is stopped where one 25 fps frame's forces
couldn't move it. A car on a slope is held up to the same angle as at 25 fps, since gravity's share of a frame scales
the same way. At 25 fps nothing changes. Bikes (`CBike`'s own still-speed tests) weren't looked at.
