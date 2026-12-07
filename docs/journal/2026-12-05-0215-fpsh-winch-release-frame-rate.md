# 2026-12-05: a magnet or crane lets go of what it drops at every frame rate (GTA_FIXES, fpsH, sa_modern#4956)

Part of sa_modern#4956 (sub-issue of sa_modern#4427), item 37 of fpsH's audit of systems nobody had reported: at high frame rates a magnet
or crane picks up again what it has just dropped.

**Measured.** A scratch test block on `scene-hook.patch` (not committed) in the headless i386 Linux port (null renderer,
game data from a retail install). For a fixed rate every frame is exactly 1000/fps ms of game time (a scratch line in
`CTimer::Update`), so the clock's jitter doesn't blur the rates apart; uncapped is the port's own rate on the real clock
(shown).

A Leviathan with its magnet down, 34 m over Grove Street with an Infernus attached; at 5 s the car is released
(`ReleasePickedUpObject`, what letting go does) and the heli held still, 5 s more; whether the magnet takes the car
again, when, and how far it fell first:

| rate | PC: picked up again | PC: fell (m) | fix: picked up again | fix: fell (m) |
| --- | --- | --- | --- | --- |
| 25 fps | no | 21.2 (to the ground) | no | 21.2 |
| 30 fps | no | 21.1 | no | 21.1 |
| 60 fps | no | 21.3 | no | 21.3 |
| 140 fps | after 0.44 s | 1.8 | no | 21.3 |
| 300 fps | after 0.20 s | 0.9 | no | 21.3 |
| uncapped (~1,100-1,600 fps) | after 0.04 s | 0.9 | no | 21.3 |

At 140 fps and up a player can't drop a car from the Leviathan's magnet: it's caught again before it has fallen 2 m.

**Cause.** `CRope::ReleasePickedUpObject` sets `m_WinchDisabled` to 60, and `CRope::Update` counts it down by 1 a frame,
looking for something to pick up only once it's 0. 60 frames are 2.4 s at 25 fps (long enough for a dropped car to fall
out of reach), 0.43 s at 140 and 0.04 s uncapped. The winch's raising and lowering goes by the time step, and the
cranes' arms are moved by streamed scripts (crane1-3.scm) with timed ops (`ADD_TIMED`/`SUB_TIMED`), so neither changes
with the rate.

**The change.** `ROPE_WINCH_DISABLED_FRAME_MS` (40, PC's frame at its 25 fps): `m_WinchDisabled` is counted down only on
a frame where the game clock crosses a 40 ms boundary (sa_modern#5151's form), so the wait is 2.4 s at any rate. At 25 fps every
frame crosses one, so nothing changes.

cl 13 compiles it (`build.py --nonmatching --fixes`). The matching builds don't define `GTA_FIXES`.
