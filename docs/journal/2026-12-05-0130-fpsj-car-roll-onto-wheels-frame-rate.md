# 2026-12-05: a car on its side rolls back onto its wheels the same at every frame rate (GTA_FIXES, fpsJ, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, from fpsJ's static audit of src/Game for frame-rate dependence nobody had reported (the
audit's list is on sa_modern#4956). The reference for these fixes is 25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed): an Infernus on LS airport's south runway
(1500, -2593.5), CJ put in as its driver, then at t 1 s the car laid on its side (rolled 90 degrees, lifted 0.6 m,
stopped) with no input. Its up vector's z (1 upright, 0 on its side, -1 on its roof) and its turn speed logged every
frame for 8 s. The rate is held by `$GTASA_SCENE_FPS`; uncapped is the headless i386 port's own rate (about 2,900
fps). "Back up" is the time to an up z over 0.9, "over" the first time under -0.5 (on its roof), the top rate the
fastest turn after the first 0.5 s:

| rate | PC: back up | PC: over | PC: top rate | PC: at 8 s | fix: back up | fix: over | fix: top rate | fix: at 8 s |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 1.53 s | no | 178 deg/s | upright | 1.49 s | no | 175 deg/s | upright |
| 30 fps | 1.38 | no | 185 | upright | 1.44 | no | 179 | upright |
| 60 fps | 1.28 | no | 200 | upright | 1.46 | no | 179 | upright |
| 140 fps | 1.19 | no | 241 | upright | 1.51 | no | 177 | upright |
| 300 fps | 1.08 | at 2.0 s | 362 | tilted (0.73) | 1.51 | no | 178 | upright |
| uncapped | 0.93 | at 1.3 s | 1124 | rolled 4 times | 1.44 | no | 179 | upright |

At 300 fps the car came up, went on over onto its other side and its roof (upside down for half a second), and
crawled back to a tilt over 2 s. Uncapped it was flung over and over, rolling about 1,000 degrees a second. The runs
aren't bit-for-bit repeatable (the port's clock), hence 25 fps's few hundredths either way. An empty car laid on its
side wasn't followed: its physics stayed asleep at every rate, so it lies as it was put.

**Cause.** `CAutomobile::ProcessSuspension` rolls a car stuck on its side (one side's wheels in the air, nearly
stopped) back onto its wheels with a turn force and a push of `ROLL_ONTO_WHEELS_FORCE` (0.0025, twice that for a car
no player drives) times its turn mass and mass, every frame, with no time step. Gravity and the ground's collision
are per time step, so the faster the frame rate, the more the roll wins: at 300 fps the car is thrown past upright.

**The change.** Under `#if defined(GTA_FIXES)`: the roll force is times the time step and
`ROLL_ONTO_WHEELS_PER_TIME_STEP` (0.5), PC's push a 25 fps frame of 2.0 of time step, so the car rolls back up in
about 1.5 s at every rate and at 25 fps nothing changes.
