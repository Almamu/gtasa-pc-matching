# 2026-12-04: boats slam into the water the same at every frame rate (GTA_FIXES, fpsE, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, a follow-up to sa_modern#5150 (fpsB), which left "a boat at rest floats higher at high frame rates (a
Speeder sits 0.31 m higher uncapped)". The reference for these fixes is 25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed): a Speeder on the sea off Santa Maria Beach
(330, -2800), CJ put in as its driver and the boat kept at player status, no input unless said. The rate is held by
`$GTASA_SCENE_FPS`; uncapped is the headless i386 port's own rate (2,300-2,600 fps). Heights are the boat's position
over the water's surface under it.

At rest, averaged over 30 s, there's no 0.31 m: the Speeder sits 0.459 m under the surface at 25 fps, 0.464 at 30,
0.473 at 60, 0.486 at 140, 0.487 at 300 and 0.486 uncapped (on calm water, waves off: 0.463 to 0.489). So it's 2.7 cm
*lower* at high rates. That's an order effect, as sa_modern#5139 found for cars: `CPhysical::ProcessControl` adds the frame's
gravity to the speed before `cBuoyancy::ProcessBuoyancyBoat` reads each point's speed for its damping
(`1 - fSuspensionDamping * speed`), so at 25 fps the damping sees 2 time steps of gravity as sinking and adds about 5%
to the buoyancy. Small, and not changed here. fpsB's 0.31 m was one frame, 4 s after the boat was dropped in, while it
was still bobbing; the bobbing is what differs:

| rate | PC: first dip | PC: rebound | PC: second dip | PC: slam frames | fix: first dip | fix: rebound | fix: second dip |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 25 fps | -1.05 m | -0.02 m | -0.71 m | 12 | -1.05 m | -0.02 m | -0.72 m |
| 30 fps | -1.06 | -0.03 | -0.72 | 15 | -1.07 | -0.02 | -0.72 |
| 60 fps | -1.07 | -0.05 | -0.74 | 12 | -1.11 | -0.02 | -0.73 |
| 140 fps | -1.11 | -0.03 | -0.76 | 16 | -1.12 | -0.03 | -0.74 |
| 300 fps | -1.31 | +0.10 | -0.83 | 5 | -1.12 | -0.03 | -0.74 |
| uncapped | -1.42 | +0.17 | -0.86 | 0 | -1.12 | -0.04 | -0.74 |

(Dropped level from 3 m onto calm water.) Driving at full throttle into the waves for 30 s, the Speeder slammed 1.6
times a second at 25 and 30 fps, 0.7 at 60, 0.4 at 140 and never at 300 fps or uncapped. Its average speed over the
last 20 s was 37.4 m/s at 25 fps, 36.7 at 30, 35.6 at 60, 33.9 at 140, 32.9 at 300 and 33.8 uncapped; with the fix
38.0, 38.0, 36.7, 35.5, 35.7 and 36.1 (runs in waves differ by about 0.5 m/s from one to the next).

**Cause.** `CVehicle::ProcessBoatControl` (boats, and the Skimmer) counts a wave hit when the volume under water has
risen by more than 0.02 since the last frame (`nWaveHit = (volume - fPrevVolume) * 10000 > 200`). Each such frame
pushes the hull up (`nWaveHit * 0.001 * speed²`, up to a vertical speed of `fBrakeDeceleration`) and brakes it
(`nWaveHit * -0.01 * fBrakeBias` of its forward speed), and plays the wave-hit sound. Over a short frame the volume
rises less, so from about 140 fps a hull hardly ever counts a hit: it hits the water from a jump without the slam's
push, goes deeper and bobs higher, and runs through waves with no slams (and no slam sound). Wave hits are once a frame
too, so where they do count at high rates they'd push and brake too often.

**The change.** Under `#if defined(GTA_FIXES)`: `fPrevVolume` follows the volume by `WAVE_HIT_TIME_STEP` (2.0, PC's 25
fps frame in time steps)'s share of the way a time step, the time step over 2.0, rather than being set to it, so the
rise since it is about a 25 fps frame's at any rate (on a steady rise exactly that). The push and the braking are this
time step's share of a frame's. At 25 fps the share is 1 and nothing changes. The sound already has a minimum time
between two splashes (`AE_SPLASH_REPEAT_TIME`), so more frames over the threshold don't play more sounds.

What's left: the first dip is 7 cm deeper above 60 fps (the slam's vertical cap is a speed reached in fewer, bigger
frames at 25 fps), and the 2.7 cm at rest above.
