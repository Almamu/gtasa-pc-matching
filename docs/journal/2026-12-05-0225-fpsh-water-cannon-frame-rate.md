# 2026-12-05: a fire truck's water cannon reaches as far at every frame rate (GTA_FIXES, fpsH, #4956)

Part of #4956 (sub-issue of #4427), from fpsJ's static audit (its J5 named the water cannon's fire-fighting as fpsH's):
the fire truck's and SWAT tank's water jet gets shorter the higher the frame rate, and stops reaching fires.

**Measured.** A scratch test block on `scene-hook.patch` (not committed) in the headless i386 Linux port (null renderer,
game data from a retail install). For a fixed rate every frame is exactly 1000/fps ms of game time (a scratch line in
`CTimer::Update`), so the clock's jitter doesn't blur the rates apart; uncapped is the port's own rate on the real clock
(shown).

A water jet fed the way `CAutomobile::FireTruckControl` feeds it (`CWaterCannons::UpdateOne` every frame, at the fire
truck's 0.5 a time step), from 1 m up, aimed at a fire 5 m or 15 m off on LS airport's runway; how far the jet reached
(the farthest drop) and when the fire was out (30 s at most):

| rate | PC: reach (m) | PC: 5 m fire out | PC: 15 m fire out | fix: reach (m) | fix: 5 m fire out | fix: 15 m fire out |
| --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 30.8 | 0.92 s | 1.92 s | 30.8 | 0.92 s | 1.92 s |
| 30 fps | 25.7 | 0.77 s | 1.93 s | 31.5 | 0.87 s | 2.23 s |
| 60 fps | 12.9 | 0.60 s | never | 31.1 | 0.95 s | 2.17 s |
| 140 fps | 5.5 | 0.48 s | never | 30.9 | 0.93 s | 2.10 s |
| 300 fps | 2.6 | never | never | 30.8 | 0.92 s | 2.06 s |
| uncapped (~2,200-3,700 fps) | 0.4 | never | never | 30.9 | 0.92 s | 1.97 s |

(The 5 m runs' reach is 18 m: the test stops when the fire is out.) The fire truck's AI (`TaskEmergencyServices`) and
the player aim the same jet, so from about 60 fps a fire truck can't reach a fire it can at 25.

**Cause.** `CWaterCannon::Update_OncePerFrame` starts a new drop (moves on a slot of its 32-drop ring) once
`GetTimeInMilliseconds() > LastTimeElementStored + 150`, and nothing but `Init` sets `LastTimeElementStored` (Android's
the same), so from 150 ms on it starts one every frame. A drop lives for the ring's 32 frames, so the jet is 32 frames
of flight long: 1.28 s at 25 fps (about 30 m at the fire truck's speed), 0.23 s at 140 (5 m), 0.1 s at 300. The drops
move and fall by the time step, and each puts out fires within 2 m by so much a time step (`ExtinguishPointWithWater`),
so where the jet reaches, the water a fire gets is about the same; it's the reach that goes.

**The change.** `WATERCANNON_DROP_FRAME_MS` (40, PC's frame at its 25 fps): a new drop starts only on a frame where the
game clock crosses a 40 ms boundary (#5151's form); in between, `Update_NewInput` keeps moving the newest drop back to
the nozzle, as PC does within a frame. The jet is 1.28 s of flight long at any rate. At 25 fps every frame crosses one
boundary, so nothing changes.

Left as found: `PushPeds`, called every 4 frames (`WATERCANNON_PUSH_FRAME_MASK`), is fpsJ's J5 candidate and isn't
measured.

cl 13 compiles it (`build.py --nonmatching --fixes`). The matching builds don't define `GTA_FIXES`.
