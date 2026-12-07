# 2026-12-04: the minigun fires as fast at every frame rate (GTA_FIXES, fpsG, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, from fpsG's audit of the minigun's fire rate (a system with no player report). The reference
for these fixes is 25 fps.

**Measured.** fpsC's scratch test block on `scene-hook.patch` (not committed): CJ at Grove Street with a minigun, a
Ballas ped 8 m in front of him held in place, target held from 1 s and fire from 2 s; rounds counted by the ammo, over
10 s. Every frame is exactly 1000/R ms of game time (fpsC's scratch timer); uncapped is the headless i386 port's own
rate (about 1,400-1,800 fps). "PC" is main's code, which is PC's here.

| rate | PC: rounds a second | PC: time between rounds | fix: rounds a second | fix: time between rounds |
| --- | --- | --- | --- | --- |
| 25 fps | 25.0 | 40.0 ms | 25.0 | 40.0 ms |
| 30 fps | 30.0 | 33.3 | 25.0 | 40.0 |
| 60 fps | 57.4 | 16.7 | 25.0 | 40.0 |
| 140 fps | 67.2 | 14.3 | 25.0 | 40.0 |
| 300 fps | 57.6 | 16.7 | 25.0 | 40.0 |
| 1000 fps | 64.1 | 15.0 | 25.1 | 40.0 |
| uncapped | 67.0 | 14.4 | 25.0 | 39.9 |

Each round does 140 damage, so the damage a second goes the same way; a picked-up minigun's 500 rounds last 20 s at
25 fps and 7.5 s at 140.

**Cause.** `CTaskSimpleUseGun::ProcessPed` fires a gun when its anim passes the fire time, which happens once a pass of
the fire loop (restarted at the loop's start once it passes the end). The minigun's loop is weapon.dat's frames 11-12,
shorter than a 25 fps frame (about 14 ms as it plays), so at 25 and 30 fps it fires on every frame, and above that once a
loop, about 70 a second, quantised to whole frames. The other guns' loops (3 frames and more) are longer than a frame,
so this doesn't happen to them (fpsC measured their 5-20% residual for items 19-21).

**The change.** Under `#if defined(GTA_FIXES)`: the minigun fires at most once in each 40 ms
(`MINIGUN_SHOT_INTERVAL_MS`, PC's 25 fps frame) of the game clock: not in the 40 ms its last shot was in.
`CWeapon::Fire` sets a ped's minigun no timer, so `m_nTimer` holds that shot's time. That's 25 a second at every
rate, as at 25 fps. Comparing with the previous frame's 40 ms instead (sa_modern#5000's form) fired far too seldom here: the
loop's passes fall on frames that don't start a new 40 ms (8 rounds a second at 140 fps, 0 at 1000). Other weapons are
untouched.
