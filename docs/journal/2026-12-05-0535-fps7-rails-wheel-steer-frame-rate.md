# 2026-12-05: on-rails traffic's front wheels hardly turn in corners at high frame rates (GTA_FIXES, fps7, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956. Found while measuring the AI traffic's driving for the user's question "could npc cars speed
also be affected by fps?" (the measurements are in this session's other journal entry, the traffic speed one). The
reference for these fixes is 25 fps.

**Cause.** Most random traffic drives "on rails" (`STATUS_SIMPLE`): `CCarCtrl::UpdateCarOnRails` moves it along a curve
between path links by the game clock and `DragCarToPoint` sets its matrix. `DragCarToPoint` also gives the car its
drawn steering, which turns the front wheels (`CAutomobile`'s Ackermann wheel angles, a bike's fork): the heading's
change over the **frame** times -10, clamped to +-0.5. The shorter the frame, the smaller the change, so at high frame
rates on-rails cars go round corners with their wheels nearly straight.

**Measured.** Headless on the null-renderer i386 port at origin/main 31ad301 with `GTASA_FIXES`: the scene hook
(`port/linux/tools/scene-hook.patch`) plus a scratch test block (not committed). Each rate is a fixed frame time from the
scene's start (1000/R ms of game time a frame, as fps5's runs); uncapped is the port's own rate (about 2,000-4,000 fps
here). An Admiral is made on Las Venturas' Strip (2051, 1000) heading south with no driver, given
`CAR_GOTO_COORDINATES`' setup towards (1900, 834) at cruise speed 20 and put on rails once its nodes are loaded, so it
follows the same path at every rate: 170 m south, then the right turn west at (2048, 834). The fix and PC's line are a
runtime switch in the same binary. Logged every 20 ms: the steering, and the heading's rate from two samples; "turning"
is where the heading turns faster than 0.3 rad/s (the corner), "straight" slower than 0.02 rad/s.

| rate | PC: max steer | PC: mean steer turning | fix: max | fix: mean turning | fix: mean / max on the straight |
| --- | --- | --- | --- | --- | --- |
| 25 fps | 0.500 | 0.394 | 0.500 | 0.380 | 0.002 / 0.008 |
| 60 fps | 0.500 | 0.227 | 0.500 | 0.393 | 0.003 / 0.009 |
| 120 fps | 0.342 | 0.114 | 0.500 | 0.382 | 0.003 / 0.010 |
| 300 fps | 0.150 | 0.054 | 0.500 | 0.384 | 0.005 / 0.049 |
| uncapped | 0.038 | 0.014 | 0.500 | 0.373 | 0.006 / 0.037 |

(25 fps's PC and fix rows differ only by run-to-run noise: the switch onto rails waits for streaming, so the start
moves by a few centimetres between runs.)

**The change.** Under `#if defined(GTA_FIXES)`: the heading's change over the frame is scaled to one of PC's 25 fps
frames, `RAILS_STEER_FRAME_MS` (40) / the frame's milliseconds. It's the game clock's whole milliseconds, not the time
step, because that's what moves an on-rails car: `UpdateCarOnRails`' `Interp` is worked out from
`CTimer::GetTimeInMilliseconds()`. Uncapped, the clock often doesn't move between two frames, and then the car hasn't
moved either: that frame keeps the last steering instead of drawing a straight wheel. With a 40 ms frame the factor is
1, so 25 fps is unchanged. Physics cars aren't affected (their steering is the AI's own, `SteerAICarWithPhysics`).

Nothing here is main.scm's, so there's nothing for sa_modern#5055.
