# 2026-12-05: a police heli sends its SWAT men down as fast at every frame rate (GTA_FIXES, fpsO, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, item O8 of fpsO's second static audit of src/Game (shapes the first audit missed; this one is
sa_modern#5167's, a random chance drawn every frame). The reference for these fixes is 25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed) in the headless i386 Linux port (null
renderer, game data from a retail install). A Police Maverick is held still (teleported, speeds zeroed, every frame)
12 m above CJ at Grove Street on `MISSION_HELI_POLICE_BEHAVIOUR` with him as its target and its 4 SWAT men on board; the
times its men are sent down (`m_nSwatOnBoard` falling) are logged for 40 s, four runs at each rate (the runs aren't
bit-for-bit repeatable, so each is another draw). Every frame is exactly 1000/R ms of game time (a scratch line in
`CTimer::Update`); uncapped is the port's own rate on the real clock (about 1,700-1,900 fps), two runs. "PC" is main's
code, which is PC's here. Seconds until all four were down ("3 in 40 s": only three were):

| rate | PC: run 1 | run 2 | run 3 | run 4 | fix: run 1 | run 2 | run 3 | run 4 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 35.4 | 4.8 | 1 in 40 s | 35.8 | 7.4 | 29.2 | 20.0 | 15.2 |
| 30 fps | 17.3 | 3 in 40 s | 7.5 | 12.4 | 27.6 | 15.5 | 6.9 | 12.9 |
| 60 fps | 4.4 | 5.4 | 10.8 | 5.5 | 19.5 | 19.4 | 11.4 | 20.9 |
| 140 fps | 1.3 | 4.1 | 4.2 | 1.0 | 15.7 | 2 in 40 s | 8.1 | 12.2 |
| 300 fps | 1.2 | 2.1 | 1.9 | 1.1 | 23.9 | 19.9 | 20.4 | 20.9 |
| uncapped | 0.36 | 0.37 | | | 6.5 | 30.8 | | |

The expected time is 4 x 128 draws: 20.5 s at 25 fps. PC's falls with the frame rate to a third of a second uncapped;
the fix's scatters round 25 fps's at every rate. (Other conditions, the ground under each rope's place and the ropes'
own limits, keep some draws from sending a man at any rate.)

**Cause.** `CHeli::ProcessControl` calls `CHeli::SendDownSwat` every frame while a police heli on police behaviour
has men on board, and its first test is a 1 in 128 chance (`GetRandomNumber() & 127`) before the distance, speed and
ground tests. A chance a frame is more chances a second at a higher frame rate: a man every 5.1 s on average at 25 fps,
0.9 s at 140, 0.4 s at 300.

**The change.** `HELI_SWAT_FRAME_MS` (40, PC's frame at its 25 fps): the chance is drawn only on a frame where the game
clock crosses a 40 ms boundary (sa_modern#5151's and sa_modern#5167's form), once every 40 ms at any rate. At 25 fps every frame crosses
one, so nothing changes.

cl 13 compiles it (`build.py --nonmatching --fixes`). The matching builds don't define `GTA_FIXES`.
