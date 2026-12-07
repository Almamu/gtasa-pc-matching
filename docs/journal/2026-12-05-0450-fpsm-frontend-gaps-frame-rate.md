# 2026-12-05: pick-up and bullet-pass sounds keep 25 fps's gaps at every frame rate (GTA_FIXES, fpsM, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, from fpsJ's audit's "cosmetic" list (claimed by fpsM). The reference is 25 fps.

**Measured.** The headless i386 null-renderer port with the scene hook and a scratch test block (not committed), at
origin/main. Frames of exactly 1000/R ms of game time for 25/30/60/140/300 fps; uncapped on the real clock (about
1,700-3,400 fps here). The fix columns come from the measuring tree's runtime switch, with the same arithmetic as this
branch. From 1 s to 5 s, a money pick-up (`AUDIO_EVENT_FRONTEND_PICKUP_MONEY`) reported to the frontend every frame,
counting the sounds it starts (`m_LastPickupEventFrame` moving).

| rate | PC: pick-up sounds a second | fix |
| --- | --- | --- |
| 25 fps | 5.25 | 5.25 |
| 30 fps | 6.25 | 5.25 |
| 60 fps | 12.25 | 5.25 |
| 140 fps | 28.25 | 5.25 |
| 300 fps | 60.25 | 5.25 |
| uncapped (~3,200 fps) | 625 | 5.25 |

Bullet passes (`AUDIO_EVENT_FRONTEND_BULLET_PASS_*`, a minigun's or several shooters' bullets) use the same gap, but my
harness can't count them: after 10 passes the frontend swaps the bullet-pass bank only once no sound plays in its slot,
and on the null audio device that capped them at 2.75 a second at every rate. The code's form is the pick-up's.

**Cause.** `CAEFrontendAudioEntity::AddAudioEvent` starts a pick-up (weapon, money, health, armour, bombs, purchases),
bullet-pass or part-mission sound only if `CTimer::m_FrameCounter >= m_Last...Frame + 5`, and stores the frame.

**The change.** The gap is 200 ms of the game clock (5 of PC's 25 fps frames) and the field stores the time:
`FRONTEND_EVENT_DUE(last)` / `FRONTEND_EVENT_NOW`, with PC's frame test in the `#else`. The difference is unsigned, so a
save loaded with an earlier clock doesn't hold sounds back. At 25 fps nothing changes.

**Gates.** build.py matches; try-func 0 failed; `--nonmatching --fixes` and `--nonmatching --link-only` built;
check-relocation 0 bytes unexplained; count windows intact; securom --check-tool byte for byte.
