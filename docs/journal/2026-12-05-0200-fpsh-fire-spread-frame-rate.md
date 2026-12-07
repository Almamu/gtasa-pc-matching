# 2026-12-05: fire spreads and sets cars alight as fast at every frame rate (GTA_FIXES, fpsH, sa_modern#4956)

Part of sa_modern#4956 (sub-issue of sa_modern#4427), item 34 of fpsH's audit of systems nobody had reported: fire spreads, and sets cars
alight, faster the higher the frame rate.

**Measured.** A scratch test block on `scene-hook.patch` (not committed) in the headless i386 Linux port (null renderer,
game data from a retail install). For a fixed rate every frame is exactly 1000/fps ms of game time (a scratch line in
`CTimer::Update`), so the clock's jitter doesn't blur the rates apart; uncapped is the port's own rate on the real clock
(shown).

**A car next to a fire.** A fire started 1.5 m from an Infernus at Grove Street; the time until the car caught (its
`m_BlowUpTimer` running), then the car put out, moved back and the fire restarted, 40 times (uncapped: 32 in 60 s). PC
draws a 1 in 32 chance a frame, so at 25 fps the expected wait is 32 frames, 1.28 s:

| rate | PC: mean wait (s) | fix: mean wait (s) |
| --- | --- | --- |
| 25 fps | 1.03 | 1.39 |
| 30 fps | 0.87 | 1.27 |
| 60 fps | 0.44 | 1.28 |
| 140 fps | 0.20 | 0.94 |
| 300 fps | 0.14 | 1.04 |
| uncapped (~1,900-2,100 fps) | 0.015 | 1.80 |

The fix's column scatters around the 1.28 s expected (40 draws of a 1 in 32 chance; the runs aren't bit-for-bit
repeatable, so 25 fps isn't PC's draw for draw). PC's falls with the frame rate.

**A fire spreading.** One fire with spreading on (`StartFire`'s generations) on three spots of Grove Street's grass and
tarmac, 30 s; seconds until 5 fires / until 25 (the pool's 60 aren't reached; "-" not in 30 s):

| rate | PC: spot 1 | PC: spot 2 | PC: spot 3 | fix: spot 1 | fix: spot 2 | fix: spot 3 |
| --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 6 / 16 | 17 / - | 13 / 24 | 6 / 18 | 15 / 24 | 11 / 24 |
| 30 fps | 14 / 21 | 5 / 12 | 18 / 26 | 12 / 18 | 11 / 17 | 13 / 18 |
| 60 fps | 8 / 13 | 6 / 10 | 8 / 12 | 7 / 15 | 16 / 21 | 9 / 19 |
| 140 fps | 2 / 9 | 2 / 9 | 2 / 9 | 12 / 21 | 24 / - | 5 / 17 |
| 300 fps | 2 / 9 | 2 / 10 | 2 / 8 | 14 / 25 | 11 / 22 | 17 / 22 |
| uncapped | 1 / 9 | 1 / 8 | 1 / 9 | 18 / 27 | 21 / - | - / - (went out at 16 s) |

From 140 fps on PC's fire has spread in 2 s, every time; fixed, it's the 25 fps spread (random, from 5 s to over 20) at
every rate. A fire's own burn time is in ms (`m_TimeToBurn`), the same at every rate.

**Cause.** `CFire::ProcessFire` runs once a frame for each fire and draws three chances each time: a car within 2 m
catches fire (`(rand & 31) == 0`), the fire spreads to a spot nearby (`(rand & 127) == 0`, while it has generations
left), and a weak fire takes in another (`(rand & 15) == 0`). A chance a frame is more chances a second at a higher
frame rate: 140 fps draws 5.6 times as often as 25.

`CCreepingFire::Update` (the cells a burnt patch of ground waits in before it can burn again, gas and molotov trails)
visits one cell of its 32 x 32 grid a frame by the frame counter's bits, so a burnt cell, which three visits make ready
again, waits 3,072 frames: 123 s at 25 fps, 10 s at 300 (by reading; not measured).

**The change.** `FIRE_FRAME_MS` (40, PC's frame at its 25 fps): ProcessFire draws its three chances only on a frame
where the game clock crosses a 40 ms boundary (sa_modern#5151's form, `GetTimeInMilliseconds() / 40 !=
GetPreviousTimeInMilliseconds() / 40`), once every 40 ms at any rate. CCreepingFire::Update visits as many cells as 40
ms steps the frame's clock passed (at most the grid), numbered from the clock instead of the frame counter. At 25 fps
every frame crosses one boundary, so nothing changes.

cl 13 compiles it (`build.py --nonmatching --fixes`). The matching builds don't define `GTA_FIXES`.
