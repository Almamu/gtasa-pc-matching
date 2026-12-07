# 2026-12-04: the hydraulics stay up as long at every frame rate (GTA_FIXES, fpsG, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, from fpsG's audit of the hydraulics (a system with no player report). The reference for these
fixes is 25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed): a Savanna with hydraulics on LS airport's
south runway, CJ in it at player status. The right stick pulled back for 0.5 s and let go; later 2 s of throttle and
the brake held until it stops. How long the car stays up once it's still, until the counter reaches 0 and it sinks to
its parked height. Every frame is exactly 1000/R ms of game time (fpsC's scratch timer); uncapped is the headless i386
port's own rate (about 2,600 fps). "PC" is main's code, which is PC's here.

| rate | after the stick, PC | after the stick, fix | after stopping, PC | after stopping, fix |
| --- | --- | --- | --- | --- |
| 25 fps | 2.42 s | 2.42 | 0.76 s | 0.76 |
| 30 fps | 2.00 | 2.40 | 0.63 | 0.77 |
| 60 fps | 1.02 | 2.38 | 0.32 | 0.78 |
| 140 fps | 0.49 | 2.38 | 0.14 | 0.79 |
| 300 fps | 0.35 | 2.40 | 0.06 | 0.78 |
| 1000 fps | 0.24 | 2.40 | 0.02 | 0.78 |
| uncapped | 0.21 | 2.36 | 0.01 | 0.79 |

**Cause.** `CAutomobile::HydraulicControl` keeps the hydraulics up with `m_nSuspensionHydraulics`, a count of frames:
using the stick sets it to `ACTIVE_COUNTER` (60) and driving to `CRAWL_COUNTER` (20); once the car is slower than
`MAX_LOWER_SPEED` it drops by one a frame, and at 0 the car sinks to its parked height (`fStoppedUpper`/`fStoppedLower`).
Driving off again counts it back up to 20 a frame at a time, and the jacked mode (the horn) counts 4 frames up from
`JACKED_COUNTER`. So the faster the frame rate, the sooner the car sinks.

**The change.** Under `#if defined(GTA_FIXES)`: the counter moves only on a frame that starts a new 40 ms
(`HYDRAULIC_COUNTER_INTERVAL_MS`, PC's 25 fps frame) of the game clock, so it counts 40 ms at every rate, as sa_modern#5000
does for the area weapons. Setting it (to 20, 60, 500) is unchanged. At 25 fps nothing changes.

The jump's and the tilt's height depend on where the car was resting, which is a separate per-frame stop
(`CAutomobile::ProcessControl`'s resting speed), fixed in its own PR.
