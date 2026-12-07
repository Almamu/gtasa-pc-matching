# 2026-12-05: a long fall's landing costs the same at every frame rate (GTA_FIXES, fpsN, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956: the two differences fpsI left as found after rows 4 and 5 (sa_modern#5177). The reference for these
fixes is 25 fps.

**Measured.** A scratch test block on fpsF's and fpsI's scene-hook kit (not committed), on the headless null-renderer
Linux port: the "Los Sepulcros" save, CJ on the main map, each rate held by a fixed game time a frame and a real-time
cap. CJ is let go at a height above the flat road on Grove Street with a walking speed of 0.1 a time step forward, as if
he'd walked off a ledge, and the block logs his health, his fastest fall and every landing check in
`CPed::ProcessEntityCollision`. The rows are CJ's health lost for drops from 3 to 10.5 m:

| drop | 3-3.5 m | 4-4.5 m | 5 m | 5.5-7 m | 7.5-8.5 m | 9 m | 9.5 m | 10 m | 10.5 m |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| PC 25 fps | 0 | 5 | 5 | 5 | 5 | 5 | 18 | 18 | 19 |
| PC 30 fps | 0 | 5 | 5 | 5 | 5 | 5 | 18 | 18 | 19 |
| PC 60 fps | 0 | 5 | 0 | 5 | 5 | 5 | 17 | 18 | 19 |
| PC 140 fps | 0 | 0 | 0 | 0 | 5 | 5 | 17 | 18 | 19 |
| PC 300 fps | 0 | 0 | 0 | 0 | 0 | 5 | 17 | 18 | 19 |
| PC uncapped | 0 | 0 | 0 | 0 | 0 | 0 | 17 | 18 | 19 |
| fix, every rate | 0 | 5 | 5 | 5 | 5 | 5 | 17-18 | 18 | 19 |

(Uncapped is about 1,000 fps here.) fpsI's 8 m case, walking off the roof at 2543, -1626 (8.4 m), cost 5 at 30 fps
and nothing at 300; with the fix, 5 at both.

**Cause.** `CPed::ProcessEntityCollision` has two landing checks. From about 9.5 m the landing speed passes
the hurt threshold (`FALL_HURT_SPEED_V`, 1.5 times that for a ped in `PED_IDLE`, as CJ is) and the hurt goes by the
speed, the same at every rate. Below that, a ped who lands while
`ANIM_STD_FALL` is on him takes 15 (5 health for CJ). `CTaskSimpleInAir` puts that anim on once he falls faster than
0.1 with no ground within 4 m below, and ends when he's 0.3 m above the ground. `CTaskComplexInAirAndLand` then starts
`CTaskSimpleLand` with `ANIM_STD_FALL_COLLAPSE`, blended in at 100 a second, which blends the fall anim out at
-100: it's gone in half a time step (10 ms). At 25 or 30 fps a frame's fall (about 0.5 m) covers the last 0.3 m, so he
touches down in the frame the landing starts, before the anims are updated, with the fall anim still on him. At 300 fps
a frame's fall is 0.06 m: he touches down four frames later, and by then the fall anim has blended out. From 140 fps it
depends on where the frames fall, and uncapped he's never hurt.

**The change.** Under `#if defined(GTA_FIXES)`, when the fall anim is gone the collapse anim that replaced it counts
for it. At 25 fps nothing changes: the fall anim is always there when he touches down. Every drop above now costs
what it costs at 25 fps, at every rate. A regression run of fpsI's 41 Grove Street and Idlewood edges (jump held, and a
3 m run-up with the jump tapped) gives the same climbs and damage at 30 fps with and without the fix; at 300 fps the
only changes are four falls (from 2.7 to 8.2 m below the start) that now cost 5, as at 30 fps.

**Not real: the standing climb.** fpsI saw a 1.49 m wall at Grove Street (2486-2496, -1724.25) climbed from 140 fps but
not at 30 or 60 with the jump held from standing. It isn't the height: fpsI's other walls (35 edges, 0.9 to 3.7 m) came
out the same at every rate from 30 to 1000 fps, and the highest wall CJ climbed from standing was 3.05 m at every rate.
On that wall `CTaskSimpleClimb::TestForClimb`, as the launch calls it, fails only from 0.29 to 0.33 m in front of the
start line (y -1724.71 to -1724.67), where it picks a farther edge it can't stand up on; everywhere else from 0 to
0.79 m it finds the wall. CJ walks into the wall during the launch anim, and where he stops depends on the frame:
`CPhysical::ProcessCollision` undoes a frame's whole move when it hits something, so he stops up to a frame's move
short (up to 0.19 m at 25 fps, 0.08 at 60, 0.03 at 140). From 21 start distances 3 cm apart (0.6 m in all), he stopped
in that band and didn't climb in 6 at 25 fps, 8 at 30 and 5 at 60, and never from 140 fps. Three other walls (0.91,
1.94 and 2.20 m) climb from 20 or 21 of 21 at every rate. The band belongs to this wall's shape, and the stop is the
collision's whole-frame step, not a per-frame value, so nothing is changed.
