# 2026-12-05: the gym's training at high frame rates: the limits are time-based, the weights and the menu aren't (gym1, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956 (item 41). The user asked whether the gym's training limits are affected by the frame rate.
The reference for these checks is 25 fps.

**The machines.** They're streamed scripts in script.img (`gymtread`, `gymbike`, `gymbench`, `gymdumb`), object brains
run while main.scm's gym mission (GYMLS/GYMSF/GYMLV, 114-116) is on. The treadmill and bike add stamina (and take fat)
on a 250 ms `TIMERB` tick, by the energy bar and level. The bar rises per button press and drains with `SUB_TIMED_*`.
The bench and dumbbells give muscle per rep. The daily limit is the script's `$21396`, the points given since the
last reset. Over 200, the machine stops and `GET_CURRENT_DATE` stores the day and month, and the machines refuse until
the game's date is past them.

**Measured.** Headless on the null-renderer i386 port: the scene hook (`port/linux/tools/scene-hook.patch`) plus a
scratch test block, not committed. It ends the new game's missions so GYMLS starts in Ganton's gym (area 5), puts CJ
at a machine's prompt (the brain's own locals), presses RETURN, picks the level, and mashes SPACE (or SPACE/LMB
alternately) at 12.5 presses per second of game time. Each rate is held by a fixed frame time (as fps5's runs); the
uncapped runs are the port's own rate (4,300-5,400 fps here). Both `GTASA_FIXES=ON` and `OFF` were built.

| machine | 25 fps | 60 | 120 | 300 | uncapped |
| --- | --- | --- | --- | --- | --- |
| treadmill L5: stamina/min, limit after | 53.7, 228.0 s | 53.6, 228.2 s | 53.5, 228.8 s | 53.6, 228.5 s | 57.8, 211.8 s |
| bike L5 | 36.6, 334.5 s | 36.5, 335.2 s | 36.5, 335.5 s | 36.5, 335.2 s | 41.0, 298.5 s |
| bench, weight 1: muscle/min, limit after | 212, 57.2 s | 234, 51.9 s | 241, 50.4 s | 245, 49.4 s | 253, 48.0 s |
| dumbbells, weight 1 | 226, 54.4 s | 250, 49.2 s | 257, 47.8 s | 263, 46.8 s | 265, 46.4 s |

With an unpinned bar (slower mashing), the treadmill's and bike's energy follow the same curve at every rate (the
drain is per time step).

**Causes.**
- The treadmill and bike are frame-rate independent with `GTA_FIXES`. Under PC's code the integer-ms clock (sa_modern#4942)
  slows the 250 ms ticks: 51.4 points a real minute at 60 fps and 48.2 at 300 on the treadmill. The uncapped excess is
  the time step's 0.01 floor (item 22, fpsF's): a fixed 8,000 fps run gave a gain every 2.88 s against 4.56. That floor
  is PC's own and is left as it is.
- The weights are script: the drawn lift moves halfway to the power bar every frame, and a rep waits for it to arrive
  (state 2: 120 ms at 25 fps, 7 ms at 300). The day's total stays 200.
- Also script: the level menu's RETURN debounce is 20 frames, so a held RETURN gets CJ off again. CJ got on with a
  hold of up to 400 ms at 25 fps, 200 at 60, 120 at 120 and 50 at 300. Uncapped, a 10 ms hold already failed.

**No game-side fix.** Both are arithmetic and counters in the scripts' own variables, with no command to scale. They're
written up on sa_modern#5055 with offsets, and on the wiki's Known issues. No PR changes code.

SilentPatch wasn't consulted: there was nothing in the game's code to fix.
