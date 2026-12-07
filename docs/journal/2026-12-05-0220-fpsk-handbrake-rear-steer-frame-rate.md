# 2026-12-05: the handbrake rear steer turns in and straightens the same at every frame rate (GTA_FIXES, fpsK, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956: item J7 of fpsJ's static audit (the list is on sa_modern#4956). The reference for these fixes is
25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed): a Monster on LS airport's south runway
(1500, -2593.5), CJ put in as its driver, full throttle from t 1 s to 4 s (about 20 m/s), then from t 4 s the
handbrake and full left lock held for 1.5 s, then the handbrake let go (the lock still held) for 1 s. The rear wheels'
angle (`m_f2ndSteerAngle`) and the heading logged every frame. The rate is held by `$GTASA_SCENE_FPS`; uncapped is the
headless i386 port's own rate (about 2,300 fps). "In" is the time from the handbrake to 90% of the rear wheels' angle
at its end, "out" the time from letting go to 10% of it; "turned" the heading turned over the 1.5 s hold and over the
whole 2.5 s:

| rate | PC: in | PC: out | PC: turned (hold / all) | fix: in | fix: out | fix: turned (hold / all) |
| --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 0.92 s | 0.90 s | 132 / 191 deg | 0.92 s | 0.90 s | 132 / 191 deg |
| 30 fps | 0.83 | 0.73 | 131 / 187 | 0.93 | 0.90 | 129 / 189 |
| 60 fps | 0.55 | 0.37 | 137 / 182 | 0.95 | 0.88 | 127 / 187 |
| 140 fps | 0.38 | 0.16 | 139 / 178 | 0.95 | 0.88 | 127 / 186 |
| 300 fps | 0.33 | 0.07 | 139 / 178 | 0.95 | 0.88 | 125 / 185 |
| uncapped | 0.30 | 0.006 | 139 / 177 | 0.95 | 0.87 | 126 / 185 |

PC's "in" doesn't fall below 0.3 s because the front wheels' own steering, which the rear wheels follow, comes in by so
much a time step. The difference to the drive is a few degrees of heading; the rear wheels' timing is what changes.
With the fix the turn over the hold still falls by some 5% from 25 fps to 300 (132 to 125 degrees): something else in
the drive, not followed here.

**Cause.** `CAutomobile::ProcessControlInputs`, for a vehicle with `HF_HANDBRAKE_REARWHEELSTEER` (handling.cfg gives it
to the Rhino, the three monster trucks, the RC Tiger and the Vortex), turns its rear wheels against the steering
while the handbrake is held, keeping `HB_REARSTEER_TURN_FRAC` (0.9) of their angle a frame, and straightens them after
it, keeping `HB_REARSTEER_RETURN_FRAC` (0.9) a frame. Both are a frame's, not a time step's.

**The change.** Under `#if defined(GTA_FIXES)`: the rear wheels keep `HB_REARSTEER_FRAC_PER_TIME_STEP` (0.9486833,
the square root of 0.9) of their angle a time step, raised to the time step, as sa_modern#4965's turn damping and sa_modern#5152's
smoother do, so at 25 fps nothing changes.
