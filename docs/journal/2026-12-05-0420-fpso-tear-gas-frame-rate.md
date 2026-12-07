# 2026-12-05: tear gas hurts as fast at every frame rate (GTA_FIXES, fpsO, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, item O2 of fpsO's second static audit of src/Game (shapes the first audit missed; this one is
sa_modern#5167's, a random chance drawn every frame). The reference for these fixes is 25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed) in the headless i386 Linux port (null
renderer, game data from a retail install). At LS airport's south runway a tear gas canister is dropped 3 m from CJ
(`CProjectileInfo::AddProjectile`, CJ its owner) and a random ped (male01) made 1.5 m from it; the ped's health is
logged for 20 s, the canister's gas starting 2.5 s in. Every frame is exactly 1000/R ms of game time (a scratch line in
`CTimer::Update`); uncapped is the port's own rate on the real clock (about 3,500 fps). "PC" is main's code, which is
PC's here.

| rate | PC: health lost | PC: damage events | PC: dead after | fix: health lost | fix: damage events |
| --- | --- | --- | --- | --- | --- |
| 25 fps | 25.3 (37.4 in another run) | 23 (34) | - | 27.5 | 25 |
| 30 fps | 35.2 | 32 | - | 27.5 | 25 |
| 60 fps | 77.0 | 70 | - | 26.4 | 24 |
| 140 fps | 100 | 91 | 8.3 s | 30.8 | 28 |
| 300 fps | 100 | 91 | 5.7 s | 27.5 | 25 |
| uncapped | 100 | 91 | 2.8 s | 36.3 | 33 |

The ped staggers out of the gas after a while, so the totals scatter from run to run; PC's grow with the frame rate
until the ped dies, from 140 fps. CJ, and mission peds, aren't choked by it (`CWorld::SetPedsChoking` skips mission
characters).

**Cause.** `CProjectileInfo::Update` runs once a frame, and for a tear gas canister whose gas has started it draws a 1
in 10 chance (`GetRandomNumberInRange(0, 100) < 10`) of `CWorld::SetPedsChoking`, which gives each ped within 6 m a
damage event of 1 (choking, and 1.1 health at this ped's stats). A chance a frame is more chances a second at a higher
frame rate: 2.5 events a second at 25 fps, 14 at 140, 30 at 300.

**The change.** `PROJECTILE_TEARGAS_FRAME_MS` (40, PC's frame at its 25 fps): the chance is drawn only on a frame where
the game clock crosses a 40 ms boundary (sa_modern#5151's and sa_modern#5167's form), once every 40 ms at any rate. At 25 fps every frame
crosses one, so nothing changes.

cl 13 compiles it (`build.py --nonmatching --fixes`). The matching builds don't define `GTA_FIXES`.
