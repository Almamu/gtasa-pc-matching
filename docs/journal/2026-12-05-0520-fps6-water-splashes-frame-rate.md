# 2026-12-05: water splashes and wakes at the same rate at every frame rate (GTA_FIXES, fps6, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, after the user's question about a bike's exhaust at 120 fps.

**The causes.**
- **Boats' bow splashes go the other way.** `CVehicle::DoBoatSplashes` is passed the buoyancy's push this frame
  (`cBuoyancy::ProcessBuoyancyBoat` multiplies its volume by the time step), and splashes only above 0.15 of it, with
  their size and life from it too. At high frame rates the push a frame is small, so the splashes thin out and then
  stop. They're also two particles a frame when they come.
- **Swimming.** `CTaskSimpleSwim::ProcessEffects` adds a wake particle each frame, creates a `water_swim` effect on
  every frame a hand or foot of the crawl is near the surface, and draws the underwater bubbles' chance once a frame
  (Android holds the wake and bubbles back to one every 100 ms, `m_nLastParticleTime`; PC doesn't).
- **Wading and floating.** `cBuoyancy::AddSplashParticles` adds two splashes a metre of waterline (at least one) on
  every frame something moves through the water fast enough, and a wading ped's wake once a frame.
- **Peds.** `CPed::PreRenderAfterTest`: a ped standing in water splashes at the head and upper arms once a frame, and a
  wet player drips once a frame.
- **Rain on cars.** `CVehicle::AddWaterSplashParticles` adds `1 + Rain * 2` splashes a collision triangle a frame
  (the rain's own drops are sa_modern#4799's).

**Measured** (particles a second; in brackets, particles alive in the shared pool, and those it turned away):

| scene | build | 25 fps | 60 fps | 120 fps | 300 fps | uncapped |
| --- | --- | --- | --- | --- | --- | --- |
| Speeder at 32 m/s (bow splashes) | PC | 48 | 82 | 64 | 0 | 0 |
| | fix | 48 | 48 | 48 | 47 | 47 |
| CJ swimming (wake, splashes) | PC | 50 (75) | 120 (169) | 240 (335) | 600 (845) | 1,634 (999, 2,742 lost) |
| | fix | 50 (70) | 50 (71) | 50 (70) | 50 (73) | 50 (73) |
| CJ swimming the crawl | PC | 50 (325) | 120 (745) | 240 (968, 2,213 lost) | 600 (995, 11,863 lost) | 1,538 (999) |
| | fix | 50 (322) | 50 (325) | 50 (348) | 50 (323) | 50 (323) |

The crawl's alive count includes its `water_swim` stroke effects. The standing peds' splashes, the drips and the rain
on cars weren't run; they're the same once-a-frame pattern.

**The change.** Under `#if defined(GTA_FIXES)`, PC's code in the `#else`:
- `DoBoatSplashes`: `fForceMag` is scaled to a 25 fps frame's push (`FX_FRAME_TIME_STEP / time step`); the splash pair
  comes `FxParticlesThisFrame(BOAT_SPLASHES_PER_FRAME, this)` times; the AI cruise's frame test goes by
  `FX_FRAME_COUNTER`;
- `ProcessEffects`: the wake, the crawl's stroke effects and the bubbles' chance at most as often as at 25 fps
  (`SWIM_WAKES_PER_FRAME`);
- `AddSplashParticles`: its count through `FxParticlesThisFrame`, and the wading wake (`WADE_WAKES_PER_FRAME`);
- `PreRenderAfterTest`: the standing splashes and the drips (`PED_WATER_SPLASHES_PER_FRAME`);
- `AddWaterSplashParticles`: each triangle's count through `FxParticlesThisFrame`.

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

**Gates.** build.py matches; both exes 23343eaae1b8ec10; try-func 0 failed; `--nonmatching --link-only` and
`--nonmatching --fixes` built; check-relocation 0 bytes unexplained, 0 misaligned; count windows intact; gen-ide
--check, check-build-tools and securom --check-tool clean.
