# 2026-12-05: the engine force's smoothing is PC's to the bit at 25 fps (GTA_FIXES, fpsAud, sa_modern#4956)

Part of sa_modern#4956: fpsAud's audit of the landed frame-rate fixes. Each one says that at PC's 25 fps (a time step of 2.0)
nothing changes. This one, sa_modern#5152's, was off by a rounding.

**How it was checked.** A measuring tree of main with the scene hook (scratch, not committed), a game timer that gives
every frame exactly 40 ms, and pad inputs forced. Every frame-rate fix's `#if defined(GTA_FIXES)` had a second switch
added, so one build has them all and the other has all of them off, with every other fix the same in both. The same
scenario ran in both builds at 25 fps, and the two logs were compared line by line. The drive: an Infernus on LS
airport's south runway, full throttle for 6 s, then coasting with full left lock for 2 s, coasting for 2 s and
braking. Logged every 0.12 s: position, speed, gear, revs, pitch, heading and yaw rate.

**What differed.** Until 2.76 s the two logs were the same. Then the speed differed by 0.0001 m/s, during the
acceleration. In the turn the difference grew: at 9.84 s one car was stopped and the other did 15 m/s, with headings
2 radians apart. A turn at speed amplifies a difference that small.

**Cause.** `TRANSMISSION_SMOOTHER_FRAC_PER_TIME_STEP` is written `0.9219544f`. That literal rounds to 0.921954393, one
float below the nearest float to sqrt(0.85), which is 0.921954453. So at a time step of 2.0, `Pow` gives 0.849999905
where PC keeps `TRANSMISSION_SMOOTHER_FRAC`, 0.850000024: 2 units in the last place, on every frame of throttle.
0.921954453 squares to 0.85f exactly.

**Fix.** The literal is `0.92195445f`, float's nearest to sqrt(0.85). With it, the drive's two logs are the same on
all 135 lines. The fix is only exact at 25 fps; nothing changes at any other rate beyond that rounding.

**The other roots.** Only 0.99 (sa_modern#4965's `TURN_SPEED_DAMP_PER_TIME_STEP`, exact already) and 0.85 have a float whose
square is exactly them. The roots of 0.97, 0.98, 0.92, 0.9 and 0.5 (the doors, the Skimmer's nose-over, the lock-on
marker, the handbrake's rear steer, a boat's brake pedal) are one unit in the last place off at 25 fps, whichever float
is written. Getting those exact would take `Pow(f, ts * 0.5f)` instead of sa_modern#5137's precomputed root, so they are
left as they are.

Gates: build.py `matches`; try-func --all 0 failed; `--nonmatching --fixes` and `--nonmatching --link-only` link;
check-relocation; count-windows --check; securom --check-tool.
