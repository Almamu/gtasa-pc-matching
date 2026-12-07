# 2026-12-05: explosions last as long at every frame rate (GTA_FIXES, fpsH, sa_modern#4956)

Part of sa_modern#4956 (sub-issue of sa_modern#4427), item 36 of fpsH's audit of systems nobody had reported: explosions end early at high
frame rates, and throw out fires and rockets by the frame.

**Measured.** A scratch test block on `scene-hook.patch` (not committed) in the headless i386 Linux port (null renderer,
game data from a retail install). For a fixed rate every frame is exactly 1000/fps ms of game time (a scratch line in
`CTimer::Update`), so the clock's jitter doesn't blur the rates apart; uncapped is the port's own rate on the real clock
(shown).

An explosion started at Grove Street (a car's, `EXP_TYPE_CAR`, 4250 ms; a molotov's, 3000 ms; a Maverick blown up with
`BlowUpCar`, whose `EXP_TYPE_HELI` lasts 3000 ms), 6 s logged; how long the explosion stayed active
(`m_cExplosionActive` non-zero, ms of game time):

| rate | PC: car | PC: molotov | PC: heli | fix: car | fix: molotov | fix: heli |
| --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 4240 | 2960 | 3000 | 4240 | 2960 | 3000 |
| 30 fps | 4233 | 2967 | 3000 | 4234 | 2966 | 3000 |
| 60 fps | 4233 | 2984 | 3000 | 4233 | 2984 | 3000 |
| 140 fps | 1815 | 1814 | 1822 | 4243 | 2993 | 3000 |
| 300 fps | 846 | 846 | 850 | 4247 | 2997 | 3000 |
| uncapped (~1,200-1,900 fps) | 197 | 181 | 237 | 4249 | 2999 | 3000 |

While it's active an explosion burns and sets alight what's in it (a molotov's is its whole effect), its wreck starts
fires beside it and a heli's throws out more explosions. The heli's secondary explosions in those 6 s were 5, 6, 9, 16,
12 and 11 on PC (25 fps to uncapped), cut short from 140 fps by the explosion ending; the chances behind them (below)
are per frame too. The push an explosion gives peds and cars is one impulse when it starts (`TriggerExplosion`): a
rocket 4 m off moved a car 0.53-0.57 m and a ped 3.8-4.0 m at every rate, so that's not changed.

**Cause.**

- `CExplosion::Update` counts an explosion's frames in `m_cExplosionActive`, a byte, while its time hasn't run out: on
  its 256th frame it wraps to 0, which is "not active", and the explosion ends. 256 frames are 10 s at 25 fps (more than
  any explosion's time), 1.8 s at 140, 0.85 s at 300.
- In the same loop a vehicle's wreck starts a fire beside it on `(rand & 31) == 0` and a heli's explosion throws out
  another on `GetRandomNumberInRange(0, 100) < 5`, drawn every frame.

**The change.**

- The count stops at 255 instead of wrapping, so an explosion lasts its time at any rate (nothing reads the count past
  "active" and its first frames).
- `EXPLOSION_FRAME_MS` (40, PC's frame at its 25 fps): the two chances are drawn only on a frame where the game clock
  crosses a 40 ms boundary (sa_modern#5151's form).

At 25 fps the count never reaches 255 and every frame crosses one boundary, so nothing changes.

cl 13 compiles it (`build.py --nonmatching --fixes`). The matching builds don't define `GTA_FIXES`.
