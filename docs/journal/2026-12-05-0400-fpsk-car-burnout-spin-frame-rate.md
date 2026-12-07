# 2026-12-05: a car spins on the spot in a burnout the same at every frame rate (GTA_FIXES, fpsK, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956: item J2 of fpsJ's static audit (the list is on sa_modern#4956), which fpsJ measured and left open: its
fix, the burnout's turn times the time step, didn't hold. The reference for these fixes is 25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed), fpsJ's: a car on LS airport's south runway
(1500, -2593.5), CJ put in as its driver, still for 1 s, then gas and brake held with full left lock for 4 s (a
burnout: both pedals past 150 at a standstill). The heading turned (unwrapped), the yaw rate, the drift from the start
and, every frame, whether the car was still in the burnout (`nBrakesOn`) and each tyre's turn on the car's yaw logged.
The rate is held by `$GTASA_SCENE_FPS`; uncapped is the headless i386 port's own rate (about 2,200-2,400 fps). Degrees
turned in the 4 s, and the top yaw rate:

| rate | Infernus, PC | Infernus, fix | Banshee, PC | Banshee, fix | Infernus top rate, PC / fix |
| --- | --- | --- | --- | --- | --- |
| 25 fps | 176 deg | 176 deg | 185 deg | 185 deg | 52 / 52 deg/s |
| 30 fps | 201 | 175 | 192 | 184 | 65 / 52 |
| 60 fps | 133 | 173 | 130 | 181 | 64 / 51 |
| 140 fps | 265 | 171 | 280 | 179 | 240 / 51 |
| 300 fps | 512 | 171 | 409 | 179 | 391 / 51 |
| uncapped | 1,445 | 170 | 4,360 | 180 | 1,119 / 51 |

In PC's runs the car fell out of the burnout on more and more frames as the rate rose (none at 25-30 fps, 28% of
frames at 60, 58% at 140, 80% at 300, 90% uncapped): it crept forward past `ProcessControlInputs`' 0.01 standstill
and spun on with no brakes. With the fix it stays in the burnout at every rate and drifts the same 3.4 m.

**Cause.** Two parts, found by logging each wheel pair's change to the yaw a frame:
- `CAutomobile::ProcessCarWheelPair`, for the drive wheels of a car in a burnout, gives the rear tyres no grip and
  turns the car with `BURNOUT_STEER_MULT` times the steering a frame, with no time step. Its `ApplyTurnForce` has the
  force and the point swapped (as in the original), so the turn is the cross product of the steering's vector and the
  wheel's offset, less the centre of mass's: a part the steering doesn't scale, which tips the car as it spins.
  fpsJ's attempt scaled `fBurnoutRotForce`, the steering's part, by the time step; that left the other part a frame's
  (uncapped it tipped the car 14 degrees in its first 0.3 s) and gave 176, 154, 104, 98 and 115 degrees at 25-300 fps.
- `CVehicle::ProcessWheel`: under its grip, each tyre stops `1 / nNoOfContactWheels` of its contact point's speed a
  frame. With four tyres gripping the shares add up to the whole speed each frame, which holds at any rate. In a
  burnout only the front tyres grip, and against a turn a time step a share a frame holds the car harder the higher
  the frame rate: with the whole turn per time step and the grip as PC's, the Infernus turned 176 degrees at 25 fps,
  154 at 30, 91 at 60 and 39 at 140.

**The change.** Under `#if defined(GTA_FIXES)`:
- the burnout's turn is per time step, all of it: the wheel's offset (the "force") is times the time step and
  `BURNOUT_PUSH_PER_TIME_STEP` (0.5, PC's turn a 25 fps frame of 2.0 of time step);
- in a burnout (`nBrakesOn`, set only by the player's burnout in `ProcessControlInputs`), the share of the contact
  speed a tyre stops is per time step: times the time step and `BURNOUT_GRIP_SHARE_PER_TIME_STEP` (0.5). The tyre's
  grip limit (`fAdhesiveLimit`, per time step already) is unchanged, and outside a burnout nothing is.

At 25 fps nothing changes.
