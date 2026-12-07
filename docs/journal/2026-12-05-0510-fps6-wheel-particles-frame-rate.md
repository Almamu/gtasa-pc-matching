# 2026-12-05: tyre smoke, dust, sand, grass and spray from wheels at the same rate at every frame rate (GTA_FIXES, fps6, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, after the user's question about a bike's exhaust at 120 fps (the exhaust is its own PR).

**The cause.** `CVehicle::AddSingleWheelParticles` runs once a frame for each wheel on the ground:
- a spinning wheel adds one smoke particle a frame;
- a skidding or locked wheel adds 2 (3 on bikes) a metre of this frame's travel, at least one a frame, so up to
  12.5-25 m/s at 25 fps it's one a frame;
- `AddWheelDirtAndWater` calls `Fx_c::AddWheelSpray`, `AddWheelSand` and `AddWheelDust` (so many a metre of this frame's
  travel, at least one), and `AddWheelGrass`, `AddWheelGravel` and `AddWheelMud` (3 a frame).

Their "one frame in two / four" thinning (by distance, and the sand's and dust's by the effects quality) goes by
`CTimer::m_FrameCounter`. So all of them are particles a frame.

**Measured** (the wheels' particles a second; in brackets, particles alive in the shared pool, and those it turned away):

| scene | build | 25 fps | 60 fps | 120 fps | 300 fps | uncapped |
| --- | --- | --- | --- | --- | --- | --- |
| Infernus burnout (tyre smoke) | PC | 50 (237) | 120 (575) | 240 (988, 1,101 lost) | 600 (998, 10,626 lost) | 2,558 (1,000) |
| | fix | 50 (238) | 50 (244) | 50 (239) | 50 (244) | 7 |
| Infernus handbrake skid from 30 m/s | PC | 50 | 104 | 202 | 501 | 3,013 (999, 11,254 lost) |
| | fix | 49 | 49 | 48 | 47 | 47 |
| Admiral pulling away (wheelspin) | PC | 6 | 15 | 27 | 67 | 469 |
| | fix | 6 | 6 | 6 | 6 | 6 |
| Sanchez on Santa Maria Beach (sand) | PC | 18 | 40 | 91 | 252 | 1,137 |
| | fix | 18 | 20 | 24 | 26 | 24 |
| BF Injection on the beach (sand) | PC | 32 | 74 | 169 | 485 | 1,253 |
| | fix | 32 | 30 | 35 | 39 | 41 |
| BF Injection burnout on sand | PC | 25 | 60 | 120 | 300 | 1,072 |
| | fix | 25 | 25 | 25 | 25 | 21 |
| Sanchez in the desert (mud, sand) | PC | 16 | 46 | 95 | 259 | 1,063 |
| | fix | 16 | 23 | 20 | 21 | 21 |
| Sanchez on farmland (dust) | PC | 15 | 34 | 54 | 152 | 489 |
| | fix | 10 | 11 | 10 | 12 | 11 |

In brackets for the burnout: everything alive, its exhaust included. At 120 fps PC's burnout already fills the pool.
The uncapped burnout's 7 is the car creeping out of the burnout at that rate, PC's physics, in both builds. The dust
run's 25 fps differs between builds because the thinning tests' frames are counted from another start, so the bike
crosses the bumps on other frames; the rate is the same.

**The change.** Under `#if defined(GTA_FIXES)`:
- `AddSingleWheelParticles`: the spinning wheel's smoke comes `FxParticlesThisFrame(TYRE_SMOKE_PUFFS_PER_FRAME, this)`
  times; the skid's and the locked wheel's counts are `FxParticlesThisFrameAlong(particlesPerMeter, m_vecMoveSpeed,
  this)`;
- `AddWheelSpray`, `AddWheelSand`, `AddWheelDust`: `FxParticlesThisFrameAlong`;
- `AddWheelGrass`, `AddWheelGravel`, `AddWheelMud`: `FxParticlesThisFrame(WHEEL_DIRT_PARTICLES_PER_FRAME, pVeh)` (3);
- every thinning test goes by `FX_FRAME_COUNTER`.

PC's code is in the `#else`. At 25 fps every count is PC's.

**How it was measured.** The headless i386 Linux port (null renderer, `GTASA_FIXES` on) with
`port/linux/tools/scene-hook.patch` and a scratch test block (not committed): every frame is exactly 1000/R ms of game
time ("uncapped" is the port's own rate, 1,400-3,400 fps), a vehicle made with the vehicle cheat on the airport's
runway (or the beach, the desert, farmland, the sea), CJ warped in as its driver, the pad written each frame after
`CPad::UpdatePads`, the camera held 6 m behind and 2.5 m above the vehicle. Every `FxSystem_c::AddParticle` call was
counted by its return address (so by emitter), with the particles alive in the 1,000-particle pool every effect shares
(`FX_NUM_EMITTER_PARTICLES`) and the particles the full pool turned away ("lost"). A run switch in the measuring tree
sent the new helpers back to PC's behaviour, so both columns come from one binary. Rates are particles a second over
the run's window (2-6 s).

**The helper (shared by the four PRs, the same text in each).** `fx.h`/`fx.cpp` under `GTA_FIXES`:
- `FxParticlesThisFrame(countPerFrame, pOwner)`: PC's count a 25 fps frame as this frame's share, one particle each
  time the game clock passes a step of `FX_FRAME_MS` (40) / countPerFrame. A 40 ms frame gets the whole count, as PC
  at 25 fps; a 4 ms frame gets one on about every tenth frame. Deterministic, no random number. The steps are offset by
  the owner's address, so emitters don't all fire on the same frame.
- `FxParticlesThisFrameAlong(particlesPerMeter, moveSpeed, pOwner)`: PC's "so many a metre of this frame's travel, at
  least one a frame", worked out for a 25 fps frame's travel (`FX_FRAME_TIME_STEP` 2.0 of the speed) and shared out
  the same way.
- `FX_FRAME_COUNTER`: the frame counter the emitters' "one frame in two / four / eight" tests go by. PC's
  `CTimer::m_FrameCounter` without the fixes (the same expression, the same bytes); with them, `FxFrameCounter()`, the
  25 fps frames of the game clock. Left on PC's counter, those tests let through more frames a second at high rates,
  and at a steady rate they alias against the 40 ms steps (on the beach at 300 fps a car's sand stopped altogether).

A first try drew a random number against `0.5 * time step` each frame; uncapped (1% chances) an idling bike got 112
puffs for 150 due, and it drew random numbers PC doesn't, so the clock steps replaced it. It's the "once every 40 ms" form of
Timer.h's frame-rate rule, as fpsH's burning-aircraft fix (sa_modern#5168) and fps5's bike stop (sa_modern#5176) have it.

Not changed: `CAutomobile`'s hover-wheel spray (the Vortex and the "cars fly" cheat, one a wheel a frame), left for a
later look.

**Gates.** build.py matches; both exes 23343eaae1b8ec10; try-func 0 failed; `--nonmatching --link-only` and
`--nonmatching --fixes` built; check-relocation 0 bytes unexplained, 0 misaligned; count windows intact; gen-ide
--check, check-build-tools and securom --check-tool clean.
