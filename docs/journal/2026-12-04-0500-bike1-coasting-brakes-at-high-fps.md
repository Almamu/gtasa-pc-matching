# 2026-12-04: off the throttle, a bike brakes at high frame rates (#4952, bike1)

The user, on the Linux port with the frame limiter uncapped: "letting off the gas on an NRG-500 sometimes acts like a
brake".

**Cause: a rolling friction taken once a frame.** With no gas and no brake, `CVehicle::ProcessBikeWheel` (and
`ProcessWheel` for cars) caps each wheel's forward stop speed at a rolling friction, `m_fWheelFriction * 0.6 /
(fMass + 200)` for a bike (0.0009 a wheel for the NRG-500), with no time step in it. The brakes' friction
(`fBrakeDeceleration * GetTimeStep()`) and the tyres' grip (`fAdhesiveLimit *= GetTimeStep()`) both have one. So the
coasting deceleration from that term grows with the frame rate: 2.7 m/s² at 30 fps, 5.4 at 60, 27 at 300. When a
frame is short enough (some 1.2 ms on tarmac) the friction is more than that step's grip, the wheel is set
`WS_LOCKED` and slows the bike by all its grip. Uncapped, frames vary in length, which is the "sometimes": the real
uncapped run below had a wheel locked on 24% of the frames after the release. This is PC's own code. The transmission,
gear changes, drag (`ApplyAirResistance`'s `Pow(..., time step)`) and the brakes all scale correctly. The
transmission's `TRANSMISSION_SMOOTHER_FRAC` is applied once a frame, but bikes pass no revs pointer, so it does
nothing for them.

**Fix** under `GTA_FIXES` (docs/decompiling.md): that friction is multiplied by `GetTimeStep() * 30 / 50`, so at 30 fps
(PC's limiter, `RsGlobal.maxFPS`) nothing changes. The same line in `ProcessWheel` gets the same fix.

**How it was measured.** A scratch hook on top of `port/linux/tools/scene-hook.patch` (never committed) put CJ on
an NRG-500 (522) on Los Santos airport's south runway, heading east (1500, -2593.5). It forced a fixed time step of
50/fps from the scene's applied frame, so the "frame rate" is exact and doesn't depend on the host. It drove
`CPad::GetAccelerate` at 0 for 2 s, 255 for 6 s, then 0 for 10 s, and logged speed along the bike's forward axis,
gear, gas, brake and wheel states each frame. Speeds are in m/s. dec0-2 is the mean deceleration over the 2 s after
release. dist is the distance coasted down to 5 m/s.

| build | fps | at release | +1 s | +2 s | +4 s | +6 s | dec0-2 m/s² | to 10 m/s | dist m | locked frames |
|---|---|---|---|---|---|---|---|---|---|---|
| port, PC's code | 30 | 41.83 | 36.06 | 31.10 | 22.80 | 15.79 | 5.36 | 7.97 s | 202.5 | 0% |
| port, PC's code | 60 | 41.54 | 33.27 | 26.11 | 13.71 | 2.62 | 7.71 | 4.67 s | 120.8 | 0% |
| port, PC's code | 140 | 41.67 | 26.62 | 13.26 | 0 | 0 | 14.21 | 2.26 s | 59.8 | 0% |
| port, PC's code | 300 | 41.15 | 17.32 | 10.16 | 0 | 0 | 15.50 | 2.02 s | 50.1 | 0% |
| port, PC's code | 1000 | 41.14 | 12.85 | 0 | 0 | 0 | 20.76 | 1.19 s | 35.6 | 100% |
| port, PC's code | uncapped (real clock, ~140) | 41.51 | 31.26 | 22.43 | 6.61 | 0 | 9.54 | 3.56 s | 93.1 | 24% |
| port, fix | 30 | 41.83 | 36.06 | 31.10 | 22.80 | 15.79 | 5.36 | 7.97 s | 202.5 | 0% |
| port, fix | 60 | 41.54 | 35.82 | 30.89 | 22.63 | 15.75 | 5.32 | 7.90 s | 200.8 | 0% |
| port, fix | 140 | 41.67 | 35.94 | 31.00 | 22.72 | 15.83 | 5.34 | 7.92 s | 201.9 | 0% |
| port, fix | 300 | 41.15 | 35.50 | 30.61 | 22.41 | 15.56 | 5.27 | 7.84 s | 198.5 | 0% |
| port, fix | 1000 | 41.14 | 35.48 | 30.60 | 22.40 | 15.56 | 5.27 | 7.84 s | 198.5 | 0% |
| port, fix | uncapped (real clock, ~3000) | 41.47 | 35.77 | 30.85 | 22.60 | 15.73 | 5.31 | 7.89 s | 200.8 | 0% |

**PC's exe does the same.** I built the Windows exe with the same hooks (`build.py --nonmatching`, then again with
`--fixes`) and ran it under wine with the same forced time steps:

| build | fps | at release | +1 s | +2 s | +4 s | +6 s | dec0-2 m/s² | to 10 m/s | dist m |
|---|---|---|---|---|---|---|---|---|---|
| PC exe | 30 | 41.83 | 36.06 | 31.10 | 22.80 | 15.89 | 5.36 | 7.97 s | 202.6 |
| PC exe | 60 | 41.51 | 33.12 | 25.98 | 13.59 | 2.52 | 7.77 | 4.67 s | 120.8 |
| PC exe | 140 | 41.67 | 26.62 | 13.26 | 0 | 0 | 14.21 | 2.26 s | 59.8 |
| PC exe | 300 | 41.15 | 17.28 | 10.13 | 0 | 0 | 15.51 | 2.02 s | 50.0 |
| PC exe, `--fixes` | 30 | 41.83 | 36.06 | 31.10 | 22.80 | 15.89 | 5.36 | 7.97 s | 202.6 |
| PC exe, `--fixes` | 300 | 41.15 | 35.47 | 30.59 | 22.39 | 15.55 | 5.28 | 7.84 s | 198.5 |

These agree with the port's rows to within float rounding. Both 1000 fps wine runs stalled on the loading screen
before the scene was set up, which happens to the original's runs too (CdStreamSync), so they aren't in the table.

**Reference rate.** I used 30 fps (`RsGlobal.maxFPS`) as the rate where nothing changes, as the task asked. The
earlier frame-rate fixes (#4799, #4850, #4923) used 25 fps, the rate PC's limiter really gave before #4933. Measured
against PC at 25 fps, this fix's coasting is 0.45 m/s² stronger: PC's rolling friction there is 2.25 m/s² against
2.7. A 25 fps reference would make the constant `25.0f / 50.0f` in place of `30.0f / 50.0f`.

A car (Infernus, 411) coasts the same way: with PC's code it goes from 47.6 m/s to 0 in 2 s at 300 fps, against
5.0 m/s² at 30 fps. With the fix it slows at 5.2 m/s² at 300 fps. Its speed at release differs between rates (44.4
at 30 fps, 47.6 at 300), which comes from the car's acceleration and has nothing to do with this fix.
