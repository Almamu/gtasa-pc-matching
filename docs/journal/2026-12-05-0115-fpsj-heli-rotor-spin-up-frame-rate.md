# 2026-12-05: a heli's rotor takes as long to spin up at every frame rate (GTA_FIXES, fpsJ, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, from fpsJ's static audit of src/Game for frame-rate dependence nobody had reported (the
audit's list is on sa_modern#4956). The reference for these fixes is 25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed): a Maverick on LS airport's south runway
(1500, -2593.5), CJ put in as its driver with the rotor stopped, and the throttle held (the pad's accelerate forced to
255). The rotor's speed (`m_aWheelAngularVelocity[1]`) and the heli's height logged every frame for 12 s. The rate is
held by `$GTASA_SCENE_FPS`; uncapped is the headless i386 port's own rate (about 2,900 fps). Seconds from the start:

| rate | PC: rotor flying | PC: 1 m up | PC: 5 m up | fix: rotor flying | fix: 1 m up | fix: 5 m up |
| --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 6.01 | 6.37 | 7.01 | 6.05 | 6.41 | 7.05 |
| 30 fps | 5.01 | 5.37 | 6.04 | 6.04 | 6.41 | 7.08 |
| 60 fps | 2.51 | 2.89 | 3.57 | 6.03 | 6.41 | 7.09 |
| 140 fps | 1.07 | 1.48 | 2.18 | 6.01 | 6.42 | 7.12 |
| 300 fps | 0.50 | 0.91 | 1.62 | 6.01 | 6.42 | 7.12 |
| uncapped | 0.05 | 0.46 | 1.16 | 6.00 | 6.42 | 7.12 |

Once the rotor is up, the climb is the same at every rate (0.4 s to 1 m, 0.7 s more to 5 m), so the whole difference is
the wait. The runs aren't bit-for-bit repeatable (the port's clock), hence 25 fps's few hundredths either way.

**Cause.** `CHeli::ProcessFlyingCarStuff` spins the rotor up by `HELI_ROTOR_SPIN_UP` (0.001) every frame while someone
is at the controls, and a heli flies (`FlyingControl`) only once the rotor is past `HELI_ROTOR_FLYING_SPEED` (0.15):
150 frames, whatever their length. The spin-down a few lines on, with no one at the controls, is
`HELI_ROTOR_SPIN_DOWN` a time step, so only the spin-up goes with the frame rate. At PC's 25 fps a heli sits for 6 s
before it can lift off; at 140 fps for 1 s, uncapped not at all. The rotor's drawn speed, its dust and its sound follow
the same value.

**The change.** Under `#if defined(GTA_FIXES)`: the spin-up is `HELI_ROTOR_SPIN_UP_PER_TIME_STEP` (0.0005) times the
time step, PC's 0.001 a 25 fps frame of 2.0 of time step, so a heli waits 6 s at every rate and at 25 fps nothing
changes. The RC helis' spin-up (`HELI_RC_ROTOR_SPIN_UP`, the line above) has the same form; it's left as found here,
as RC vehicles are fpsH's part of sa_modern#4956.
