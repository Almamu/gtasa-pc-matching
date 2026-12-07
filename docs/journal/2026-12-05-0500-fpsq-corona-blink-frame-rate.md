# 2026-12-05: blinking lights blink at the same rate at every frame rate (GTA_FIXES, fpsQ, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956: one of the two cosmetic follow-ups fpsM left unmeasured (its sa_modern#4956 table: "coronas'
`BLINK_FAST`/`BLINK_SLOW`", no blinking light found in its scenes). The reference for these fixes is 25 fps.

**Which lights blink.** `CEntity::ProcessLightsForEntity` dims a 2dfx light's corona to nothing on most frames when
its flags have `LIGHT_FLAG_BLINK_FAST` (0x200: lit when `(m_FrameCounter + seed) & 3` is 0) or `LIGHT_FLAG_BLINK_SLOW`
(0x1000: lit when `& 63` is 0, at half on 1). The flags are in the models' 2dfx lights, in the DFFs' 2dfx extension
(the IDE files' 2dfx sections have only the 97 ped attractors, type 5). A scan of gta3.img and gta_int.img finds 66
such lights:
- `BLINK_SLOW`: the aircraft's and helicopters' beacons (at400, androm, beagle, cropdust, hydra, leviathn, nevada,
  rustler, shamal, skimmer, stunt; maverick, polmav, vcnmav, sparrow, seaspar, hunter, cargobob, raindanc; the RC
  planes and helicopters), the boats' (squalo, jetmax, marquis, predator, reefer, coastg), the tug and the baggage
  tractor. Most are lit at night only (the Shamal's day and night), and the sprite brightness hides them by day.
- `BLINK_FAST`: three lights of `int_bars` (18018, gen_int5_stream1.ipl: 493.36 -14.90 999.67 in area 17, the
  Alhambra club), at night.
No map building outside interiors has either flag. The flash types (`m_flashiness`: once a second, twice, random) are
on the game clock already.

**Measured.** The headless i386 null-renderer port with the scene hook and a scratch test block (not committed). Each
corona the entity registers (identifier the entity + its 2dfx index) is read every frame: a "blink" is the corona going
from black to coloured, and "lit" how long it stays coloured. Slow: a Shamal at LS airport's south runway at 22:00
(its three beacons; the tail one shown). Fast: the Alhambra's interior (area 17) at 23:00, its first light. Frames of
exactly 1000/R ms of game time over 20 s; uncapped on the real clock.

| rate | PC: slow blinks/s, lit | PC: fast blinks/s, lit | fix: slow | fix: fast |
| --- | --- | --- | --- | --- |
| 25 fps | 0.40, 40+40 ms | 6.3, 40 ms | 0.40, 40+40 ms | 6.25, 40 ms |
| 30 fps | 0.45-0.50, 33+33 ms | 7.5, 33 ms | 0.35-0.40, 42+42 ms | 6.25, 40 ms |
| 60 fps | 0.95, 17+17 ms | 15, 17 ms | 0.40, 40+40 ms | 6.25, 40 ms |
| 140 fps | 2.2, 7+7 ms | 35, 7 ms | 0.40, 40+40 ms | 6.3, 40 ms |
| 300 fps | 4.7, 3+3 ms | 75, 3 ms | 0.35-0.40, 40+40 ms | 6.25, 40 ms |
| uncapped (~2,800-3,700 fps) | 45, 0.4+0.4 ms | ~900, 0.3 ms | 0.40, 40+40 ms | 6.25 |

(The slow beacon is lit a frame at full and a frame at half: "40+40 ms".) The share of the time lit (1.6% and 25%) is
the same at every rate; what changes is how often and for how long. At 300 fps the Alhambra's lights are a steady
quarter-bright glow and the beacons flash four or five times a second, each flash a fifth of a 60 Hz screen refresh.

**The change.** Under `#if defined(GTA_FIXES)`, PC's code in `#else`: both tests count
`CTimer::GetTimeInMilliseconds() / CORONA_BLINK_FRAME_MS` (40, PC's 25 fps frame) in place of `m_FrameCounter`. At
25 fps that count goes up one a frame as the frame counter does, so nothing changes there.

**Found and left.** A corona's `FadedIntensity` is a byte, raised by `FadeSpeed` (15) times the time step each frame
and truncated: a new corona's fade-in (the Alhambra's) takes 0.36 s at 25-140 fps, 0.43 s at 300 and 600 fps, and
never ends from about 750 fps (the step under 1), so above that no default corona appears at all (uncapped here).
Not this PR's: reported on sa_modern#4956.

**Gates.** build.py matches; try-func 0 failed; `--nonmatching --fixes` and `--nonmatching --link-only` built;
check-relocation as main; count windows intact; securom --check-tool byte for byte.
