# 2026-12-05: smoke trails and explosions' fuel jets at the same rate at every frame rate (GTA_FIXES, fps6, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, after the user's question about a bike's exhaust at 120 fps: the other emitters fed once a
frame.

**The causes.**
- `CAutomobile::ProcessCarOnFireAndExplode`: a burning heli's or plane's smoke, one `prt_smokeII_3_expand` particle
  every other frame (`EVERY_N_FRAMES(2)`). A burning car's fire and an engine's smoke are FX systems that emit by time:
  their rate was the same at every frame rate (33.5 and 40.5 particles a second for an Admiral at 300 and 240 health).
- `CPlane`: a burning plane's trail (two particles a frame), a damaged part's smoke (one a frame, or one frame in eight
  slow), and the crop duster's spray and the stunt plane's smoke (one a frame).
- `CProjectileInfo::Update`: a rocket's trail, a particle a metre of this frame's flight, at least one a frame.
- `CExplosion::Update`: a vehicle explosion's fuel jets start a burst (an `explosion_fuel_car` effect, five
  particles) along each jet on every frame of their 200 ms.
- `CObject::DoBurnEffect` (from `PreRender`): a burning object's smoke, so many particles a frame.
- `FxEmitterBP_c::Render`: a particle with a smoke trail leaves one smoke particle each frame it's drawn.

**Measured** (particles a second, or bursts; in brackets, particles alive in the shared pool, and those it turned away):

| scene | build | 25 fps | 60 fps | 120 fps | 300 fps | uncapped |
| --- | --- | --- | --- | --- | --- | --- |
| Stunt plane's smoke (on the runway, smoke on) | PC | 25 (74) | 60 (174) | 120 (347) | 300 (796, 287 lost) | 1,417 (1,000, 5,051 lost) |
| | fix | 25 (72) | 25 (72) | 25 (71) | 25 (74) | 25 (76) |
| Burning Maverick (health 200, on the ground) | PC | 12 (36) | 30 (77) | 60 (148) | 150 (361) | 739 (921, 2,134 lost) |
| | fix | 12 | 13 | 13 | 12 | 13 |
| A rocket's trail (fired up, about 1 s) | PC | 3 | 6 | 11 | 28 | 244 |
| | fix | 3 | 3 | 2 | 2 | 2 |
| Car explosion: bursts a fuel jet | PC | 5 | - | 24 | 60 | - |
| | fix | 5 | - | 5 | 5 | - |

The explosion picks 0-3 jets at random, so the bursts are per jet (PC: 10 bursts from 2 jets at 25 fps, 24 from 1 at
120, 180 from 3 at 300, five particles each: 900 particles at 300 fps for 50 at 25). The plane's fire trail and damage
smoke, the crop duster, burning objects and the drawn smoke trails weren't run (no smoke-trail particle came up in the
explosions measured); they're the same once-a-frame pattern.

**The change.** Under `#if defined(GTA_FIXES)`, PC's code in the `#else`:
- the burning heli's or plane's smoke: `FxParticlesThisFrame(BURNING_SMOKE_PUFFS_PER_FRAME, this)` and every other 25 fps
  frame (`FX_FRAME_COUNTER % 2`);
- the planes' four smokes: `FxParticlesThisFrame(PLANE_SMOKE_PUFFS_PER_FRAME, this)`;
- the rocket's trail: `FxParticlesThisFrameAlong(ROCKET_TRAIL_PARTICLES_PER_METRE, ...)`;
- the fuel jets' bursts: `FxParticlesThisFrame(EXPLOSION_FUEL_BURSTS_PER_FRAME, pExplosion)`;
- the burning object's count: `FxParticlesThisFrame(numParticles, this)`;
- the smoke trail's particle: `FxParticlesThisFrame(FX_TRAIL_SMOKE_PER_FRAME, prtPtr)`.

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

Left alone: `dmgDrawCarCollidingParticles` (once a collision; a car scraping a wall collides each frame, but a single
crash must keep its smoke), the respray's smoke (once, when the colour changes), `CFireManager`'s steam (fpsH's fires),
`CWaterCannon` (fpsL's J5) and the script's `ADD_SMOKE_PARTICLE` (main.scm's rate).

**Gates.** build.py matches; both exes 23343eaae1b8ec10; try-func 0 failed; `--nonmatching --link-only` and
`--nonmatching --fixes` built; check-relocation 0 bytes unexplained, 0 misaligned; count windows intact; gen-ide
--check, check-build-tools and securom --check-tool clean.
