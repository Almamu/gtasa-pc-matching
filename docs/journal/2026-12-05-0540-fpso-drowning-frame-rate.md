# 2026-12-05: CJ drowns at every frame rate (GTA_FIXES, fpsO, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, item O4 of fpsO's second static audit of src/Game (shapes the first audit missed; this one is
an amount a frame cut to whole numbers, which vanishes at high frame rates). The reference for these fixes is 25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed) in the headless i386 Linux port (null
renderer, game data from a retail install). An Infernus is put in the sea off Los Santos (330, -2800) with CJ in it
(`SetPedInCarDirect`); it sinks with him, and `CAutomobile::ProcessControl` runs his breath
(`HandlePlayerBreath(true, 1.0f)`) once his head is under. His breath and health are logged for 60 s. Every frame is
exactly 1000/R ms of game time (a scratch line in `CTimer::Update`); uncapped is the port's own rate on the real clock
(about 2,600 fps). "PC" is main's code, which is PC's here.

| rate | out of breath at | PC: dead at | PC: from out of breath to dead | fix: dead at | fix: from out of breath to dead |
| --- | --- | --- | --- | --- | --- |
| 25 fps | 23.0 s | 43.1 s | 20.0 s | 43.1 s | 20.0 s |
| 30 fps | 23.0 | 43.0 | 20.0 | 43.1 | 20.0 |
| 60 fps | 23.0 | 48.0 | 25.0 | 43.1 | 20.0 |
| 140 fps | 23.0 | 44.4 | 21.4 | 43.0 | 20.0 |
| 300 fps | 23.0 | never (100 health at 60 s) | - | 43.0 | 20.0 |
| uncapped | 23.0 | never (100 health at 60 s) | - | 43.0 | 20.0 |

The breath itself runs out in the same time at every rate (it's taken off by the time step).

**Cause.** Out of breath, `CPlayerPed::HandlePlayerBreath` gives CJ a drowning damage event of `(int32)(ts * 3.0f)` a
frame, the time step (times the caller's rate) times 3 cut to a whole number: 6 a frame at 25 fps (2.0 a step), 5 at
30, 2 at 60 (2.5 cut), 1 at 140 (1.07), and 0 from 150 fps, where a step is under 1/3. So drowning is slower at 60 fps,
about right at 140, and never happens from 150 fps: CJ can stay under water as long as he likes. The same function runs
for CJ swimming under water (`CTaskSimpleSwim::ProcessPed`), with his mouth under water otherwise (`CPed`'s
buoyancy), in a sunk car or on a sunk bike.

**The change.** `PLAYER_DROWN_FRAME_MS` (40, PC's frame at its 25 fps): PC's 25 fps damage, `(int32)(2.0 * fRate * 3)`
(6 at the usual rate), is dealt once for each 40 ms of the game clock the frame passed (none on a frame that passes
none), so 150 a second at every rate, as at 25 fps. At 25 fps every frame passes one, so nothing changes.

cl 13 compiles it (`build.py --nonmatching --fixes`). The matching builds don't define `GTA_FIXES`.
