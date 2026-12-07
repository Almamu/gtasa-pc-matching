# 2026-12-05: melee peds block as often at every frame rate (GTA_FIXES, fpsO, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, item O3 of fpsO's second static audit of src/Game (shapes the first audit missed; this one is
sa_modern#5167's, a random chance drawn every frame, here an AI decision). The reference for these fixes is 25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed) in the headless i386 Linux port (null
renderer, game data from a retail install). At LS airport's south runway an unarmed ped (male01, a mission character so
the population doesn't take him) is made 2 m from CJ and told to kill him on foot (`CTaskComplexKillPedOnFoot` through
a script-command event, as roadblocks.cpp does); CJ stands still, his health kept up. Counted in
`CTaskSimpleFightingControl` (scratch counters) over 60 s from 2 s in: the ped's attacks, the blocks it started, and the
block time those asked for (0.5-2 s each) as a share of the time. Every frame is exactly 1000/R ms of game time (a
scratch line in `CTimer::Update`); uncapped is the port's own rate on the real clock (about 3,600 fps). "PC" is main's
code, which is PC's here.

| rate | PC: attacks a second | PC: blocks a second | PC: time blocking | fix: attacks a second | fix: blocks a second | fix: time blocking |
| --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 0.65 | 0.28 | 39% | 0.65 | 0.32 | 36% |
| 30 fps | 0.67 | 0.30 | 33% | 0.58 | 0.28 | 34% |
| 60 fps | 0.65 | 0.47 | 64% | 0.70 | 0.32 | 34% |
| 140 fps | 0.68 | 0.60 | 73% | 0.62 | 0.35 | 42% |
| 300 fps | 0.62 | 0.75 | 86% | 0.65 | 0.37 | 45% |
| uncapped | 0.60 | 0.78 | 98% | 0.63 | 0.37 | 40% |

(A 120 s run gave the same: PC 42% at 25 fps, 79% at 140, 86% at 300, 98% uncapped; fixed 30-37%.) The attacks are on
a millisecond timer and don't change; the blocks fill the gaps between them, so at high frame rates a melee ped (a gang
member in a fist fight, a cop with a nightstick) is guarding almost all the time it isn't swinging, and far more of
CJ's punches are blocked.

**Cause.** `CTaskSimpleFightingControl::ProcessPed` runs once a frame. Between attacks, with no block running, it draws
a chance of starting one: `GetRandomNumberInRange(0, 100) < shootRate * 2 / 40`, 2 in 100 at the default shoot rate (cops
and mission peds 30-80). The block's length is in milliseconds, but the chance of starting one is drawn every frame, so a
ped waits 2 s on average for a block at 25 fps and 0.17 s at 300. `CalcMoveCommand`'s footwork chances (a shuffle 1 in
16, a side step 1 in 64 each way) are drawn every frame too.

**The change.** `FIGHT_CONTROL_ROLL_FRAME_MS` (40, PC's frame at its 25 fps): the block chance, and the shuffle and side
step chances, are drawn only on a frame where the game clock crosses a 40 ms boundary (sa_modern#5151's and sa_modern#5167's form), once
every 40 ms at any rate. At 25 fps every frame crosses one, so nothing changes (the same numbers are drawn in the same
order).

cl 13 compiles it (`build.py --nonmatching --fixes`). The matching builds don't define `GTA_FIXES`.
