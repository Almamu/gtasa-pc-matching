# 2026-12-05: a boat's brake pedal goes down as fast at every frame rate (GTA_FIXES, fpsK, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956: item J6 of fpsJ's static audit (the list is on sa_modern#4956). The reference for these fixes is
25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed): a Speeder in the sea off Santa Maria Beach
(330, -2800), CJ put in as its driver, full throttle for 1 s (about 18 m/s), then the throttle let go and the brake
held for 3 s (a boat's brake is also its reverse: past 0.05 the throttle is -0.3 times the pedal). The brake pedal
and the forward speed logged every frame. The rate is held by `$GTASA_SCENE_FPS`; uncapped is the headless i386 port's
own rate (about 2,000 fps). "Pedal" is the time from pressing the brake to 90% pedal, "stop" the time to under
0.5 m/s, "3 s" the forward speed 3 s after pressing it (negative: reversing):

| rate | PC: pedal | PC: stop | PC: 3 s | fix: pedal | fix: stop | fix: 3 s |
| --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 0.88 s | 2.16 s | -4.3 m/s | 0.88 s | 2.16 s | -4.3 m/s |
| 30 fps | 0.73 | 2.10 | -4.5 | 0.90 | 2.07 | -4.7 |
| 60 fps | 0.37 | 2.00 | -5.1 | 0.88 | 2.10 | -4.5 |
| 140 fps | 0.16 | 1.96 | -5.2 | 0.88 | 2.10 | -4.5 |
| 300 fps | 0.07 | 1.93 | -5.4 | 0.88 | 2.09 | -4.5 |
| uncapped | 0.012 | 1.82 | -5.9 | 0.87 | 1.99 | -5.1 |

Some runs started the boat on a wave and reached only 9 m/s before the brake; those are left out. The pedal's timing is
the same at every rate with the fix; what's left of the stop and the reverse speed uncapped is the rest of the boat's
handling, not followed here.

**Cause.** `CBoat::ProcessControlInputs` moves `m_fBrakePedal` 0.1 of its way to the pad's brake every frame, with no
time step (the steering just below follows the pad by so much a time step). PC also lets go of a pedal under 0.05.

**The change.** Under `#if defined(GTA_FIXES)`: the pedal keeps `BOAT_BRAKE_PEDAL_KEEP_PER_TIME_STEP` (0.9486833, the
square root of 0.9) of its way a time step, raised to the time step, as sa_modern#4965's turn damping and sa_modern#5152's smoother do.
The let-go under 0.05 would now catch the pedal on its way up at high frame rates (its first steps are under 0.05),
and the boat would never brake; at 25 fps the first step from rest, 0.1 of the pad, is past 0.05 whenever the pad is
pressed more than half way. So the pedal is let go under 0.05 only when the pad is pressed less than that, as at
25 fps. At 25 fps nothing changes.
