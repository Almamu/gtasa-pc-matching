# 2026-12-03: The camera's flicker and the frame limiter's uneven frames are PC's Idle wait (#4932, cam1)

**Done.** The user saw the Linux port's camera flicker and lag behind CJ while walking (frame limiter off, Vulkan,
RX 5700 XT), and uneven frame times with the limiter on. Measured headless (Xvfb :200+, bwrap, null audio) with a
scratch hook (never committed): slot 0 a copy of the user's save, CJ moved to Grove Street, a scripted walk and run
through the pad's state, and per frame CJ's position, `TheCamera`'s, the active `CCam`'s source and front, the RW
camera's matrix, `CTimer`'s time step and the real time. The same hook in the cl 13 non-matching exe under wine gave
PC's. Under `GTA_FIXES`, `Idle` now waits until `MIN_FRAME_TIME` ms have gone since the timer's last update.

**Learned.** `Idle`'s wait compares `CTimer::GetCurrentTimeInMilleseconds()`, the time since the last `CTimer::Update`
(not a clock), with the previous frame's value of it, unsigned. After a long frame the difference wraps and nothing
waits; after a short one it waits that frame's length plus 14 ms. Frames alternate, and the follow camera (mode 4,
`Process_FollowPed_SA`) trails CJ by an amount that depends on the time step, so it jumps back and forth every frame:

| run (walk + run, ~35 s) | frame times | fps | change of the CJ-camera distance per frame while running (median / p90) |
| --- | --- | --- | --- |
| port, limiter off, before | 0-2 ms: 2922, 12-16 ms: 2921 | 130 | 56 / 61 mm |
| PC exe under wine, limiter off | 0-8 ms: 4169, 14-16 ms: 2072 | 145 | 56 / 74 mm |
| port, limiter off, `GTA_FIXES` | 13.8-14.2 ms (mean 14.00) | 71.4 | 2 / 43 mm (the camera settling back as CJ speeds up) |
| PC exe, `--fixes`, limiter off | mean 14.01 ms | 71.4 | 2 / 43 mm |
| port, limiter on, before | 33 ms: 353, 47 ms: 363 | 25.0 | |
| PC exe under wine, limiter on | 33 ms: 506, 47 ms: 515 | 24.9 | |
| port, limiter on, `GTA_FIXES` | 33-34 ms (mean 33.40) | 29.9 | |
| PC exe, `--fixes`, limiter on | mean 33.35 ms | 30.0 | |

Per frame before (port, running, limiter off): a 14 ms frame (time step 0.70) moves CJ 83 mm and the camera 25 mm, the
next 0.6 ms frame (0.04) moves CJ 5 mm and the camera 63 mm; the CJ-camera distance goes 5.639, 5.582, 5.639... After:
every frame 14 ms, time step 0.70, the distance changes smoothly. Nothing is port-only: the port's clock
(`CLOCK_MONOTONIC` in ns), the limiter's sleep and the update order (world, then camera, then render, as PC's) are
fine. The listener is the camera, so positional sound jumped with it too.

**Decided.** `GTA_FIXES`, not `GTA_PORT`: the bug is PC's own (the 2026-11-30 ruling kept PC's pacing in the ports;
the user asked for this fix on 2026-12-03, and `-DGTASA_FIXES=OFF` gives PC's pacing back). The wait keeps PC's
spin and its 14 ms: with the limiter off the frame rate is a steady ~71 fps instead of an average ~130 made of pairs
of nearly identical frames. The whole-millisecond clock (`CTimer::UpdateVariables`) is unchanged.

**Next.** The user's check in play at 2560x1440.
