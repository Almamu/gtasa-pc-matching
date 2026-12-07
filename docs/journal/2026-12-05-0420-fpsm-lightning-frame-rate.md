# 2026-12-05: lightning and the riots' dimming keep their times at every frame rate (GTA_FIXES, fpsM, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, from fpsJ's audit's "cosmetic" list (claimed by fpsM). The reference is 25 fps.

**Measured.** The headless i386 null-renderer port with the scene hook and a scratch test block (not committed), at
origin/main. Frames of exactly 1000/R ms of game time for 25/30/60/140/300 fps; uncapped on the real clock (about
1,700-3,400 fps here). The fix columns come from the measuring tree's runtime switch, with the same arithmetic as this
branch. Lightning: the scene's weather forced to 8 (rainy countryside) at LS airport, 900 s of game time (uncapped 120
s): bursts a minute, a burst's mean length, thunders a minute. Riots: Grove Street at noon, `gbLARiots` set at 1 s: the
time `gfLaRiotsLightMult` takes from 1.0 to 0.6 (the dimming's floor).

| rate | PC: bursts/min | PC: mean burst | PC: thunders/min | fix: bursts/min | fix: mean burst | fix: thunders/min | PC: riot dimming | fix: riot dimming |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 9.3 | 0.48 s | 8.1 | 8.7 | 0.46 s | 7.3 | 1.60 s | 1.60 s |
| 30 fps | 13.0 | 0.28 s | 7.0 | 10.3 | 0.32 s | 7.0 | 1.33 s | 1.60 s |
| 60 fps | 21.5 | 0.22 s | 14.8 | 9.1 | 0.34 s | 8.1 | 0.67 s | 1.60 s |
| 140 fps | 42.3 | 0.07 s | 17.8 | 8.8 | 0.31 s | 5.8 | 0.29 s | 1.60 s |
| 300 fps | 110.4 | 0.04 s | 30.2 | 9.1 | 0.29 s | 3.6 | 0.13 s | 1.60 s |
| uncapped (~1,700 fps) | 613 | 0.004 s | 14.0 | 6.0 | 0.31 s | 5.0 | 0.02 s | 1.60 s |

(30 and 140 fps's lightning rows are 240 s runs; the others 900 s.) The runs aren't deterministic (the streaming
thread's timing changes the rand sequence), so 25 fps's two columns differ by a few percent; the code at 25 fps is the
same by construction. With the fix the burst rate is 25 fps's at every rate. The thunders at 300 fps are fewer (3.6 a
minute) because in this harness the bursts there came in runs about a second apart, and a burst that ends replaces the
thunder still pending from the one before (PC's own rule): with frames of exactly 1000/300 ms a 40 ms step comes every
12 frames, so the game's rand is drawn at a fixed stride. Uncapped, on the real clock, 6 bursts and 5 thunders a minute
in 120 s.

**Cause.** `CWeather::Update` draws a burst's start (200 in 65536) and, during one, its end (24 in 256) and the flash's
flicker once a frame, and `LightningDuration` (which sets the thunder's delay and the pad's shake) is the burst's length
in frames, capped at 20. `CPopCycle::Update` moves `gfLaRiotsLightMult` (which dims the ambient light and the colour
filter during the riots in the day) by 0.01 a frame between 0.6 and 1.

**The change.** Lightning: the draws run only on a frame that starts a new 40 ms of the game clock
(`LIGHTNING_FRAME_MS`, PC's 25 fps frame, in weather.h), and `LightningStart` and the length are counted in those 40 ms
steps. Riots: `LA_RIOTS_LIGHT_PER_TIME_STEP` (0.005) times the time step, PC's 0.01 a frame at 25 fps (2.0 of time
step). At 25 fps nothing changes.

**Gates.** build.py matches; try-func 0 failed; `--nonmatching --fixes` and `--nonmatching --link-only` built;
check-relocation 0 bytes unexplained; count windows intact; securom --check-tool byte for byte.
