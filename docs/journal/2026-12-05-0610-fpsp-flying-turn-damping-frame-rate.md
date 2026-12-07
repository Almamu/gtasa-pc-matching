# 2026-12-05: planes and helis damp their turning as at 25 fps at every frame rate (GTA_FIXES, fpsP, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, from fpsAud's audit: the Skimmer climbs less after take-off at 140 fps (19 m against 24 at
25 fps, with sa_modern#5150/#5156).

**The cause.** `CVehicle::FlyingControl` damps an aircraft's turn speed in its own axes. With a speed resistance on an
axis (`vecSpeedRes`, which every plane's and heli's handling.cfg line has on most axes), the turn speed is multiplied
by `Pow(vecResistance / (1 + speedRes * w * w), ts)`, but `vecResistance` is already `Pow(vecTurnRes, ts)`. So the turn
resistance is raised to the time step's square a frame. At 25 fps (time step 2.0) a turn resistance of 0.998 is 0.992 a
frame, 0.82 a second; at 140 fps 0.965 a second. The faster the frame rate, the less an aircraft's pitch, roll and yaw
are damped.

**Measured.** fpsAud's measuring kit (`scene-hook.patch` plus a scratch test block, not committed; every frame exactly
1000/R ms of game time), the headless i386 null-renderer port at origin/main. An aircraft put level in the air over LS
airport with CJ in it, full throttle, no stick, pitch (nose up) in degrees; "fix" is the change below, switched at run
time in the measuring tree:

| scene | build | 25 fps | 60 fps | 140 fps | 300 fps |
| --- | --- | --- | --- | --- | --- |
| Dodo from 60 m at 40 m/s: pitch 4 s / 9 s later | PC | 5.5 / 10.4 | 6.7 / 12.7 | 7.2 / 14.0 | 7.4 / 14.7 |
| | fix | 5.5 / 10.4 | 5.8 / 10.7 | 5.9 / 10.9 | 6.0 / 10.9 |
| Skimmer from 60 m at 30 m/s: pitch 13 s later | PC | 10.2 | 12.1 | 13.3 | 13.8 |
| | fix | 10.2 | 10.4 | 10.5 | 10.6 |
| Skimmer from 150 m, stick forward 1 s (a dive): pitch 3 s / 7 s after the stick | PC | -23.8 / -2.3 | -22.4 / 3.5 | -21.6 / 6.6 | -21.3 / 8.0 |
| | fix | -23.8 / -2.3 | -23.9 / -2.0 | -24.0 / -1.9 | -24.0 / 5.0 (near the ground) |

At 25 fps the logs are identical line for line. A Maverick's lift-off from the runway is unchanged (flies at 6.1 s at
25, 140 and 300 fps in both builds).

**What's left of the Skimmer's climb.** The take-off from the sea differs from run to run at the same rate (the
highest point by 16 s: 16-25 m in seven runs at 25 fps and 8 m in an eighth, 13-15 m at 140, 10-13 m at 300), and this change doesn't close it: with
the nose as at 25 fps the aircraft climbs a little less at high rates (the Dodo above: 103 m 9 s in at 140 fps, against
108 m at 25 fps and PC's 108 m at 140). That part is the lift's response to the climb. Within a second of the start, at
25 fps the aircraft settles about 0.5 m/s faster upwards than at 140 fps. The angle of attack is taken from the speed
after this frame's gravity, which is a whole 25 fps frame of it (0.8 m/s), so a 25 fps wing sees the aircraft sinking
faster than it is. Taking 25 fps's frame of gravity off the wing's speed at high rates (a scratch test) overshot, so
the cause isn't settled. It isn't fixed here.

**The change.** Under `#if defined(GTA_FIXES)`, PC's code in the `#else`: the turn resistance in the bracket is raised
to `FLYING_SPEED_RES_TIME_STEP` (2.0, 25 fps's time step), so the bracket raised to the time step damps per time step
as PC does at 25 fps; at 25 fps it's PC's to the bit. The axes with no speed resistance (`Pow(vecResistance, scale)`)
were already per time step. cl 13 compiles it (`build.py --nonmatching --fixes`).
