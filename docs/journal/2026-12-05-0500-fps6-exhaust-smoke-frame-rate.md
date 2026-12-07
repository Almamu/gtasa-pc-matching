# 2026-12-05: vehicles' exhaust smoke at the same rate at every frame rate (GTA_FIXES, fps6, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956. The user, playing at about 120 fps on the Mac: "could it be that the smoke particles coming
from a bike also need to take into account frame?" Yes.

**The cause.** `CVehicle::AddExhaustParticles` runs once a frame for every vehicle within 16 m of the camera (one frame
in two from 8 m, by `CTimer::m_FrameCounter`). Each time it tries a puff: two `prt_smoke` particles a pipe by a chance
that grows with the throttle (`(gas + 1.1) * rand(1, 3) > 2.5`), two more below third gear with the throttle past half.
Nothing in it goes by time, so the smoke a second goes with the frame rate.

**Measured** (exhaust particles a second; in brackets, particles alive in the shared pool, and those it turned away in
6 s):

| scene | build | 25 fps | 60 fps | 120 fps | 300 fps | uncapped |
| --- | --- | --- | --- | --- | --- | --- |
| PCJ-600 idling | PC | 35 (34) | 88 (88) | 183 (184) | 487 (471) | 2,287 (998, 7,633 lost) |
| | fix | 39 | 39 | 39 | 37 | 38 |
| NRG-500 idling | PC | 33 | 83 | 185 | 451 | 2,179 (998, 6,971 lost) |
| | fix | 30 | 44 | 41 | 41 | 37 |
| PCJ-600, full throttle | PC | 106 | 250 | 498 | 1,311 (371 lost) | 8,077 (8,403 lost) |
| | fix | 105 | 101 | 106 | 103 | 103 |
| Admiral idling | PC | 16 | 50 | 93 | 225 | 1,382 (995, 2,158 lost) |
| | fix | 17 | 21 | 17 | 19 | 20 |
| Admiral, full throttle | PC | 54 | 134 | 275 | 669 (216 lost) | 4,541 (9,084 lost) |
| | fix | 54 | 56 | 58 | 58 | 59 |
| Infernus burnout | PC | 130 | 319 | 637 | 1,644 | 8,390 |
| | fix | 132 | 134 | 132 | 134 | 76 |

The spread between the fix's rates (30-44 for the NRG) is the puff's own chance over a 6 s window. At 120 fps PC's
idling bike keeps five times 25 fps's smoke alive; uncapped, one idling bike fills the whole pool, so gunshots, blood,
sparks and explosions near it get no particles. (The uncapped burnout's 76 is the car creeping out of the burnout, which
PC's physics does at that rate in both builds.)

**The change.** Under `#if defined(GTA_FIXES)` in `AddExhaustParticles`: the puff is tried
`FxParticlesThisFrame(EXHAUST_PUFFS_PER_FRAME, this)` times (once a 40 ms of the game clock), and the 8-16 m test goes
by `FX_FRAME_COUNTER`. PC's code is the `#else` (the counter's `#else` is PC's own expression). At 25 fps (40 ms frames)
the puff is tried once a frame, as in PC.

**Frame time (for mac6's lag).** The pool caps the work at 1,000 particles: updating them is 0.003-0.06 ms a frame
headless, even full. What a renderer pays is drawing them: PC at 120 fps draws about five times 25 fps's smoke sprites
(alpha-blended, so fill rate), which the null renderer can't measure. Nothing here is periodic.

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

The other emitters are sa_modern#4956's fps6 PRs for wheels, water, and smoke trails and explosions.

**Gates.** build.py matches; both exes 23343eaae1b8ec10; try-func 0 failed; `--nonmatching --link-only` and
`--nonmatching --fixes` built; check-relocation 0 bytes unexplained, 0 misaligned; count windows intact; gen-ide
--check, check-build-tools and securom --check-tool clean.
