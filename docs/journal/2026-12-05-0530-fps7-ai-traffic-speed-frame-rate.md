# 2026-12-05: the AI traffic's driving at high frame rates; on-rails cars get ahead of their speed (GTA_FIXES, fps7, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956. The user asked (2026-12-05): "could npc cars speed also be affected by fps?". The reference
for these checks is 25 fps.

**Setup.** Headless on the null-renderer i386 port at origin/main 31ad301: the scene hook
(`port/linux/tools/scene-hook.patch`) plus a scratch test block (not committed). Each rate is a fixed frame time from
the scene's start (1000/R ms of game time a frame, as fps5's runs); uncapped is the port's own rate (about 2,000-4,000
fps here). To make the runs comparable:
- the AI cars are made by the block, as the script commands make them (`CREATE_CAR` + `CAR_GOTO_COORDINATES` or
  `CAR_WANDER_RANDOMLY`, `SET_CAR_CRUISE_SPEED`, `SET_CAR_DRIVING_STYLE`), with no driver: a ped driver's own reactions
  (a driver who flees takes `FLEE_CAR_CRUISE_SPEED`) stay out;
- the random numbers are reseeded by the game clock each frame, so lanes and turns are mostly the same at every rate;
- no peds but the player, no wanted level (a new game's locked Las Venturas gives 4 stars), and the world is loaded
  round the followed car with the player kept 40 m behind it (collision streams round the player);
- "PC" runs are a `GTASA_FIXES=OFF` build of the same tree.

Las Venturas' Strip (x 2051) is 650 m straight from y 1480 to 834, then turns west.

**Physics AI cars on main are the same at every rate.** An Admiral driving to (2051, 900) at cruise speed 30
(`CAR_GOTO_COORDINATES`, ignoring lights):

| | 25 fps | 60 | 120 | 300 | uncapped |
| --- | --- | --- | --- | --- | --- |
| 0-20 m/s, main | 2.92 s | 2.90 | 2.90 | 2.90 | 2.90 |
| mean speed 10-18 s, main | 23.2 m/s | 23.5 | 23.3 | 23.4 | 23.4 |
| arrived (within 3 m), main | 28.7 s | 28.2 | 28.8 | 28.1 | 28.1 |
| 0-20 m/s, PC (`GTASA_FIXES=OFF`) | 2.92 s | 2.40 | 2.20 | 2.00 | 2.40 |
| arrived, PC | 27.9 s | 26.8 | 26.4 | 25.0 | 26.6 |
| 0-20 m/s, main without sa_modern#5152 | 2.92 s | 2.50 | 2.30 | 2.20 | 2.30 |

So under PC's code AI cars sped up 25-30% faster at high frame rates, and that was the engine inertia fpsA fixed in
sa_modern#5152 (it's `CTransmission::CalculateDriveAcceleration`, the same for AI and player cars). The arrival times' spread on
main (0.7 s) is a junction's slowdown and lane changes, not the rate. The same on main:
- a PCJ-600 and a Yankee: 0-20 m/s 1.90-2.00 s and 13.1-13.5 s (one 60 fps Yankee run 16.0, a junction slowdown);
- **braking** behind a stopped Admiral (`STOPFORCARS`): from cruise 12 it stops 6.54-6.55 m (centres) behind at every
  rate, from cruise 18 6.53-6.55 m (uncapped took the other lane);
- **lights** (`STOPFORCARS` with lights): the same stops and starts at every rate, to 0.1 s (a 120 fps run stopped at
  an amber the others had just passed);
- **cornering**, the Strip's turn west at cruise 20: the slowest speed in the turn 6.7-6.9 m/s and the same path (the
  car's y 831.1-831.2 at x 2030); at cruise 30 9.9 m/s at 25 fps against 11.1-11.7 m/s from 60 fps up, the AI's steering
  and gas being worked out once a 40 ms step at 25 fps (the integration step, not a per-frame amount);
- **police chasing the player** (LS, x 1312, a cop car made 230 m away as `GenerateOneEmergencyServicesCar`'s): CJ on
  foot at 2 stars, the cop within 30 m at 11.5 s and 12 m at 12.4-12.5 s at every rate; CJ driving away at 12 m/s, within
  30 m at 9.4-9.7 s (one 60 fps 3-star run 10.7 s, a weave round the lane). Under PC's code the cop closed in up to 1.7 s
  sooner at 300 fps (the same engine inertia);
- **real random traffic** (density 1 on the Strip, 90 s, up to 16 cars logged): on-rails cars at 0.59-0.66 of their
  cruise speed when moving, physics cars 0.61-0.77, with no trend with the rate.

No per-frame amount was found in `CCarCtrl::SteerAICarWithPhysics*`, `CCarAI::UpdateCarAI` or the AI branches of
`CAutomobile`/`CBike::ProcessControl`: the gas and brake are worked out from the speed each frame, the speed changes
are per time step (`CARAI_SPEED_MULT_CHANGE_RATE`, `TEMPACT_HEADON_COLLISION`'s steering, `GetOutOfCarTimer`), the
timers are game-clock milliseconds, and the frame-counter masks (`CARAI_REJOIN_ROAD_FRAME_MASK`, on-rails cars' traffic
scan every 4 frames) only spread work over frames.

**On-rails cars get ahead of their speed while speeding up or slowing down.** Most random traffic is on rails
(`STATUS_SIMPLE`): `UpdateCarOnRails` puts the car on its curve at `Interp`, the share of `TimeToGetToNextLink` gone
since `TimeToLeaveLink`. `SlowCarOnRailsDownForTrafficAndLights` changes `ActualSpeed` per time step, through
`CAutoPilot::ModifySpeed`, which keeps `Interp` by working `TimeToLeaveLink` out again. That's whole milliseconds and
the exact time is truncated, which puts the car up to a millisecond of its link further on; it happens every frame
while the speed changes, so the higher the rate the more of it.

Measured with an Admiral put on rails on the Strip at (2051, 1000) with `CAR_GOTO_COORDINATES`' path to (1900, 834) at
cruise 20, so its path is the same at every rate: the ground it covered from 1.5 to 8.5 s, while it sped up from 2 to
20, against what its `ActualSpeed` gives (the ratio's 1.16 at 25 fps is the curve's own length against the speed's;
three runs each for 25, 300 and uncapped, all three the same to 0.02):

| rate | PC: covered / ActualSpeed's | PC: ratio | fix: covered / ActualSpeed's | fix: ratio |
| --- | --- | --- | --- | --- |
| 25 fps | 82.3 / 71.0 m | 1.160 | 82.3 / 71.0 m | 1.160 |
| 60 fps | 85.6 / 72.3 m | 1.184 | 84.2 / 72.3 m | 1.164 |
| 120 fps | 87.3 / 72.5 m | 1.205 | 84.3 / 72.5 m | 1.164 |
| 300 fps | 88.1 / 72.5 m | 1.216 | 84.1 / 72.5 m | 1.160 |
| uncapped | 90.4-91.7 / 72.5 m | 1.247-1.265 | 82.9-83.1 / 72.5 m | 1.144-1.145 |

(25 fps's `ActualSpeed` covers 1.5 m less only because the car went onto rails 36 ms later than at 300 fps: the block
switches it on the first frame its nodes are loaded.) At a steady speed `ModifySpeed` isn't called and there's no
difference. Braking behind a stopped car the on-rails car stops 9.66-9.71 m (centres) behind at every rate with either
code: its deceleration is nearly instant.

**The change.** Under `#if defined(GTA_FIXES)`, in `CAutoPilot::ModifySpeed`: `TimeToLeaveLink` is rounded to the nearest
millisecond, and truncated as PC's only on a frame that starts a new `RAILS_LEAVE_TRUNCATE_MS` (40 ms, PC's 25 fps frame)
of the game clock. At 25 fps that's every frame, so 25 fps is unchanged; other rates keep 25 fps's share of the
truncation. What's left uncapped (-1.3%) is that each truncation there comes after a smaller speed change than at 25
fps, so it truncates a little less; not worth more machinery.

**Not changed:** on-rails cars' traffic and lights scan every 4 frames (`SlowCarOnRailsDownForTrafficAndLights`) moves
where one stops in a light's stopping window by a metre or so, with no trend (it's work spread over frames); the
cornering difference above (the integration step). The drawn steering of on-rails cars is a separate fix (this
session's other journal entry).

Nothing here is main.scm's, so there's nothing for sa_modern#5055.
