# 2026-12-05: burning and blowing-up vehicles keep their times at every frame rate (GTA_FIXES, fpsH, sa_modern#4956)

Part of sa_modern#4956 (sub-issue of sa_modern#4427), item 35 of fpsH's audit of systems nobody had reported: three timers in burning and
blowing-up vehicles that count frames.

**Measured.** A scratch test block on `scene-hook.patch` (not committed) in the headless i386 Linux port (null renderer,
game data from a retail install). For a fixed rate every frame is exactly 1000/fps ms of game time (a scratch line in
`CTimer::Update`), so the clock's jitter doesn't blur the rates apart; uncapped is the port's own rate on the real clock
(shown).

**A car on its roof.** CJ in an Infernus at Grove Street, turned over onto its roof; seconds until it's on fire (health
under 250) and until it's wrecked:

| rate | PC: on fire | PC: wrecked | fix: on fire | fix: wrecked |
| --- | --- | --- | --- | --- |
| 25 fps | 5.08 | 10.12 | 4.28 | 9.32 |
| 30 fps | 4.37 | 9.40 | 4.30 | 9.33 |
| 60 fps | 2.00 | 7.02 | 4.30 | 9.32 |
| 140 fps | 1.10 | 6.11 | 4.31 | 9.32 |
| 300 fps | 0.72 | 5.72 | 4.33 | 9.33 |
| 1000 fps | 0.51 | 5.51 | 4.33 | 9.33 |
| uncapped (~1,500-1,700 fps) | 0.09 | 5.09 | 4.36 | 9.36 |

The four checks take 3.84-5.12 s at 25 fps, depending on where the first falls; PC's first falls on the frame counter,
the fix's on the clock, so this run's 25 fps differs by that phase (5.08 against 4.28), not by the rate. The burn after
(5 s, `m_BlowUpTimer` in ms) is the same at every rate.

**A timed car bomb and a car wrecked by a blast.** `DelayedExplosion` set to 7000 (a timed bomb), and a car killed by an
explosion (the game sets 2000 to 3000 then); seconds until it blows up:

| rate | PC: bomb (7000) | PC: blast wreck (2000) | fix: bomb | fix: blast wreck |
| --- | --- | --- | --- | --- |
| 25 fps | 8.52 | 2.44 | 8.52 | 2.44 |
| 30 fps | 8.67 | 2.50 | 8.50 | 2.43 |
| 60 fps | 8.98 | 2.57 | 8.50 | 2.43 |
| 140 fps | 10.00 | 2.86 | 8.49 | 2.43 |
| 300 fps | 11.67 | 3.33 | 8.49 | 2.43 |
| 500 fps | 14.00 | 4.00 | 8.48 | - |
| 1000 fps | never (30 s) | 5.00 (its burn) | 8.49 | 2.43 |
| uncapped (~1,700-2,200 fps) | never (30 s) | 5.00 (its burn) | 8.48 | 2.42 |

**A burning AI helicopter.** A Maverick with no one at the controls set on fire and held 30 m over Grove Street (made
undamageable so it lasts), 40 s; explosions it threw out:

| rate | PC | fix |
| --- | --- | --- |
| 25 fps | 11 | 10 |
| 30 fps | 19 | 7 |
| 60 fps | 31 | 18 |
| 140 fps | 92 | 9 |
| 300 fps | 167 | 10 |
| uncapped (~1,300-1,600 fps) | 672 | 13 |

(A 3 in 250 chance a 40 ms step is 12 expected in 40 s; the fix's column scatters around it.)

**Cause.**

- `CPlayerInfo::Process` checks whether the player's vehicle is upside down `EVERY_N_FRAMES(32)`: a car on its roof adds
  2 to `TimesUpsideDownInARow` a check (1 when on its side), and past `PLAYER_MAX_UPSIDE_DOWN_CHECKS` (6) it's set on
  fire, so four checks on its roof, 32 frames apart: 1.28 s each at 25 fps, 0.23 s at 140.
- `CVehicle::ProcessDelayedExplosion` takes `(UInt32)(time step * 1000 / 60)` off `DelayedExplosion` a frame: 33 at 25
  fps (33.3 cut), 7 at 140 (7.9 cut), 3 at 300 (3.7), 1 at 500 and from about 830 fps 0. The cut fraction is a bigger
  share of a smaller frame, so the count runs slow and then stops; a car wrecked by a blast then waits for its fire's
  burn timer instead.
- `CAutomobile::ProcessCarOnFireAndExplode`: a burning plane or helicopter that isn't the player's throws out an
  explosion when `GetRandomNumberInRange(0, 250) < 3`, drawn every frame.

**The change.**

- `PLAYER_UPSIDE_DOWN_CHECK_MS` (1280, 32 of PC's 25 fps frames): the check is made when the game clock crosses a 1280
  ms boundary.
- `DELAYED_EXPLOSION_FRAME_MS` / `DELAYED_EXPLOSION_FRAME_COUNT` (40 / 33, PC's count a 25 fps frame): the count taken
  off is the difference of the clock's counts at this frame and the last, worked out whole (`ms / 40 * 33 + ms % 40 * 33
  / 40`) so no fraction is lost between frames; a clock set back takes off nothing.
- `BURNING_AIRCRAFT_EXPLOSION_FRAME_MS` (40): the chance is drawn when the clock crosses a 40 ms boundary (sa_modern#5151's
  form).

At 25 fps every frame crosses one 40 ms boundary and takes off 33, so nothing changes.

cl 13 compiles it (`build.py --nonmatching --fixes`). The matching builds don't define `GTA_FIXES`.
