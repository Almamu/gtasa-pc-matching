# 2026-12-05: wheels in the air and boat propellers spin down in the same time at every frame rate (GTA_FIXES, fpsM,
sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, from fpsJ's audit's "cosmetic" list (claimed by fpsM). The reference is 25 fps.

**Measured.** The headless i386 null-renderer port with the scene hook and a scratch test block (not committed), at
origin/main. Frames of exactly 1000/R ms of game time for 25/30/60/140/300 fps; uncapped on the real clock (about
1,700-3,400 fps here). The fix columns come from the measuring tree's runtime switch, with the same arithmetic as this
branch. Car: the scene's Infernus (CJ driving) lifted 40 m, still, its wheels spinning at -2 a time step with no
throttle: the time the spin takes to 10% and the angle turned by then; then lifted again with full throttle for 1 s: the
spin reached. Bike: an NRG-500 lifted 40 m, both wheels at -2: the front wheel's time to 10%. Boat: a Speeder, engine
off, propeller speed 1.0: the time to 0.1.

| rate | PC: car wheel to 10% (angle) | PC: throttle 1 s | PC: bike front | PC: propeller | fix: car wheel (angle) | fix: throttle 1 s | fix: bike front | fix: propeller |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 1.80 s (68 rad) | -2.5 | 1.80 s | 1.80 s | 1.80 s (68 rad) | -2.5 | 1.80 s | 1.80 s |
| 30 fps | 1.50 s (57 rad) | -3.0 | - | 1.50 s | 1.80 s (69 rad) | -2.5 | - | 1.80 s |
| 60 fps | 0.75 s (29 rad) | -6.0 | - | 0.75 s | 1.80 s (69 rad) | -2.5 | - | 1.80 s |
| 140 fps | 0.32 s (12 rad) | -14 | 0.32 s | 0.32 s | 1.80 s (70 rad) | -2.5 | 1.80 s | 1.80 s |
| 300 fps | 0.15 s (6 rad) | -30 | 0.15 s | 0.15 s | 1.80 s (70 rad) | -2.5 | 1.80 s | 1.80 s |
| uncapped (~2,700-3,300 fps) | 0.015 s (0.6 rad) | -323 | 0.017 s | 0.013 s | 1.80 s (70 rad) | -2.5 | 1.80 s | 1.80 s |

(The bike at 30 and 60 fps stayed asleep in my harness after the lift; its code is the car's.) The bike's front wheel
turned the same angle (34 rad) at every rate on PC, as that line adds its spin a frame with no time step: it just got
there 100 times faster uncapped; fixed, 34-35 rad in 1.8 s.

**Cause.** `CAutomobile::ProcessCarWheelPair` spins a driven wheel off the ground by -0.1 (0.05 back) a frame with the
throttle and slows any wheel off the ground by 0.95 a frame without; `CBike::ProcessControl` does the same, and its
front wheel's in-the-air line also turns the wheel by its spin a frame with no time step; `CBoat::ProcessControl` slows
the propeller (`m_fEngineSpeed`) by 0.95 a frame with the engine off; `CPlane::PreRender` levels the Andromada's wheels
by 0.95 a frame in the air.

**The change.** So much a time step: `WHEEL_AIR_SPIN_UP_PER_TIME_STEP` (0.05) and `WHEEL_AIR_SPIN_BACK_PER_TIME_STEP`
(0.025) times the time step, and `Pow(WHEEL_AIR_SPIN_SLOW_PER_TIME_STEP, time step)` (0.9746794, the square root of
0.95) for the slowing, PC's values a frame at its 25 fps (a frame of 2.0 of time step; Vehicle.h). The bike's front
wheel turns by its spin times half the time step. At 25 fps nothing changes.

**Checked and left alone.** The drawn suspension heights' `+= (h - x) * 0.75` a frame (Automobile.cpp, Bike.cpp,
Bmx.cpp, Heli.cpp, Planes.cpp): a wheel dropped 9 cm reaches 90% in 80 ms at 25 fps and 7 ms at 300; that's two 25 fps
frames at most, not something you can see.

**Gates.** build.py matches; try-func 0 failed; `--nonmatching --fixes` and `--nonmatching --link-only` built;
check-relocation 0 bytes unexplained; count windows intact; securom --check-tool byte for byte.
