# 2026-12-04: the Skimmer noses over in the water the same at every frame rate (GTA_FIXES, fpsE, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, a follow-up to sa_modern#5150 (fpsB), which asked whether the Skimmer's nose-over impulses in
`CVehicle::ProcessBoatControl` depend on the time step. They do. The reference for these fixes is 25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed): the Skimmer off Santa Maria Beach (330,
-2800) on calm water, CJ in it at player status, no input; then put 10 m over the water, nose down 50 degrees, moving
along its nose at 25 m/s. It hits the water about 0.2 s later at 20 m/s downward, which starts the nose-over. Its pitch
logged every frame. The rate is held by `$GTASA_SCENE_FPS`; uncapped is the headless i386 port's own rate (~2,200 fps).

| rate | PC: pitch 0.3 s in | PC: steepest | fix: pitch 0.3 s in | fix: steepest |
| --- | --- | --- | --- | --- |
| 25 fps | -86 degrees | -86 | -86 | -86 |
| 30 fps | -84 | -84 | -79 | -90 |
| 60 fps | -52 | -52 | -79 | -89 |
| 140 fps | -49 | -50 | -88 | -88 |
| 300 fps | -50 | -50 | -86 | -86 |
| uncapped | -50 | -50 | -86 | -86 |

At 25 and 30 fps the Skimmer goes over onto its nose; from 60 fps it stops dead in the water at the angle it came in
at, and sinks back level.

**Cause.** While the Skimmer dives into the water (nose down more than 30 degrees, sinking faster than 7.5 m/s, some
but not much buoyancy) and for `SEAPLANE_ENDO_TIME` (300 ms of the game clock) after, `ProcessBoatControl` turns it
over its nose by the buoyancy's impulse (already so much a time step) times `SEAPLANE_H_TURN_MULT` times the time step
again, and takes half its forward speed off every frame (`SEAPLANE_H_FWD_MULT`). So the faster the frame rate, the
smaller the turn a second and the sooner the speed is gone: at 140 fps it's gone in two frames, 14 ms.

**The change.** Under `#if defined(GTA_FIXES)`: the turn takes 25 fps's time step (`SEAPLANE_ENDO_TIME_STEP`, 2.0) in
place of the frame's, as sa_modern#5150's aquaplane lift, and the forward speed keeps `SEAPLANE_H_FWD_KEEP_PER_TIME_STEP`
(0.7071068, the root of 25 fps's 0.5) a time step, raised to the time step. At 25 fps nothing changes.

The nose-over only runs with the nose down more than 30 degrees or during its 300 ms, so it isn't what makes the
Skimmer climb a little slower after take-off at high rates (sa_modern#5150's 135 m against 154 m in 40 s); that wasn't followed.
