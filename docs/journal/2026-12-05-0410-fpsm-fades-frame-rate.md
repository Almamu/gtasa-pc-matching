# 2026-12-05: peds, vehicles and objects fade in and out in the same time at every frame rate (GTA_FIXES, fpsM, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, from fpsJ's audit's "cosmetic" list (claimed by fpsM). The reference is 25 fps.

**Measured.** The headless i386 null-renderer port with the scene hook and a scratch test block (not committed), at
origin/main. Frames of exactly 1000/R ms of game time for 25/30/60/140/300 fps; uncapped on the real clock (about
1,700-3,400 fps here). The fix columns come from the measuring tree's runtime switch, with the same arithmetic as this
branch. A ped (`male01`) and the scene's Infernus on LS airport's south runway: at 1 s both set to alpha 0, the time to
255 (fading in, as a new ped or car does); at 3 s both told to fade out (`bFadeOut`), the time to 0. The car was made a
mission vehicle so the population doesn't remove it at 0.

| rate | PC: fade in | PC: fade out | fix: fade in | fix: fade out |
| --- | --- | --- | --- | --- |
| 25 fps | 0.64 s | 1.28 s | 0.64 s | 1.28 s |
| 30 fps | 0.53 s | 1.07 s | 0.63 s | 1.27 s |
| 60 fps | 0.27 s | 0.53 s | 0.62 s | 1.25 s |
| 140 fps | 0.11 s | 0.23 s | 0.62 s | 1.26 s |
| 300 fps | 0.05 s | 0.11 s | 0.63 s | 1.27 s |
| uncapped (~3,000 fps) | 0.005 s | 0.010 s | 0.61 s | 1.25 s |

The ped and the car give the same times at every rate (the same steps). Objects (`CObject::PreRender`,
`OBJECT_FADE_OUT_STEP` 16 a frame, which the script's object fade sets) use the same form and weren't measured
separately.

**Cause.** `CPed::ProcessControl` and `CVehicle::UpdateClumpAlpha` take 8 off a fading clump's alpha a frame and add 16
to a fading-in one's; `CObject::PreRender` takes `OBJECT_FADE_OUT_STEP` (16) a frame. So the fades are 16 and 32 frames
long at every rate.

**The change.** Each step is taken once for every 40 ms of the game clock the frame starts,
`CTimer::GetTimeInMilliseconds() / CLUMP_FADE_FRAME_MS - CTimer::GetPreviousTimeInMilliseconds() / CLUMP_FADE_FRAME_MS`
(40, PC's 25 fps frame, defined in VisibilityPlugins.h; sa_modern#5137's convention). At 25 fps every frame starts exactly one,
so nothing changes; a paused game (no time) doesn't fade, as no frame starts one.

**Gates.** build.py matches; try-func 0 failed; `--nonmatching --fixes` and `--nonmatching --link-only` built;
check-relocation 0 bytes unexplained; count windows intact; securom --check-tool byte for byte.
