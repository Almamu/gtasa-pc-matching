# 2026-12-05: a burnt-out boat floats as long at every frame rate (GTA_FIXES, fpsK, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956: item J12 of fpsJ's static audit (the list is on sa_modern#4956), the boats' twin of cars' sa_modern#4998. The
reference for these fixes is 25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed): a Speeder in the sea off Santa Maria Beach
(330, -2800), empty (CJ in the water 30 m away), blown up at t 1 s with `BlowUpCar`, then left alone for 170 s. Its
buoyancy constant against its weight and its height over the water logged every frame. The rate is held by
`$GTASA_SCENE_FPS`; uncapped is the headless i386 port's own rate (about 1,800 fps). "Floor" is the time the buoyancy
reaches its floor (80% of the boat's weight), "1 m" and "3 m" when the wreck's centre is that far under:

| rate | PC: floor | PC: 1 m under | PC: 3 m under | fix: floor | fix: 1 m under | fix: 3 m under |
| --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 150 s | 98.5 s | 145 s | 150 s | 98.4 s | 145 s |
| 30 fps | 125 | 83.0 | 124 | 150 | 98.2 | 145 |
| 60 fps | 62 | 42.7 | 64 | 150 | 98.0 | 145 |
| 140 fps | 27 | 17.8 | 29 | 150 | 93.7 | 145 |
| 300 fps | 12.5 | 8.1 | 14.2 | 150 | 93.6 | 145 |
| uncapped | 2.1 | 0.95 | 4.2 | 150 | 93.5 | 145 |

A Speeder's buoyancy is some 4.5 times its weight, so at 25 fps the wreck floats for a minute and a half before it goes
down; from 140 fps it's gone in seconds, and uncapped at once. With the fix the buoyancy reaches its floor at 150 s at every
rate; the 5 s sooner the wreck goes 1 m under from 140 fps is in its bobbing on the waves, not followed here.

**Cause.** `CBoat::ProcessControl`, for a boat drawn scorched (blown up), takes `m_fMass * 0.001 * PHYSICAL_GRAVITY`
off `m_fBuoyancyConstant` every frame until it's 0.8 of the boat's weight, with no time step: the same loss sa_modern#4998
fixed in `CAutomobile::ProcessBuoyancy` for cars.

**The change.** Under `#if defined(GTA_FIXES)`: the loss is per time step, `m_fMass * 0.0005 * PHYSICAL_GRAVITY` times
the time step (PC's a 25 fps frame of 2.0 of time step), written as sa_modern#4998's is now, so at 25 fps nothing changes.
