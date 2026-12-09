# 2026-12-08: land vehicles on 25 fps physics steps, for the kerb flips (kerb1, #4956 row 56)

Part of #4956 (#4427). The user's report (2026-12-06): "a car is easy to flip on certain places just by touching a
sidewalk" at high frame rates. fps8 (#5420) measured it: on a 0.36 m kerb the tips grow with the frame rate, and no
per-frame constant causes them; the length of the frame's move decides which part of the car meets which face of the
kerb. The user's decision (2026-12-08): "Try a fixed collision step". The reference is 25 fps (time step 2.0).

## Done

**Where the frame's time step reaches the collision.** `CWorld::Process` runs every moving entity's `ProcessControl`
(for a car: the inputs, the suspension's col lines and springs in `CAutomobile::ProcessControl`, the forces), then the
collision passes (`ProcessCollision`, up to four more without torque, a stuck pass) and two `ProcessShift` passes.
`CPhysical::ProcessCollision` moves the body by the frame's speed (`ApplySpeed`, in `SpecialEntityCalcCollisionSteps`'s
sub-steps for fast entities) and tests the collision where the move ends; on a hit the car goes back to where the
frame began and `ProcessEntityCollision`'s impulses act. Everything inside is per time step (springs, dampers,
friction, gravity, the `DAMPING_LIMIT_IN_FRAME` clamp only bites at 25 fps), but where the end of a move lands against
a 0.36 m kerb's edge is not: at 25 fps (0.8-1.2 m a frame at 20-30 m/s) the front often lands on the kerb's top edge
and is bounced up; at 120 fps and above the col lines climb it and the rear corner meets its face. That's a sampling
effect of the move's length, so the only way to get 25 fps's kerbs at every rate is to move and collide on 25 fps's
steps.

**The change** (`src/Game/Core/World.cpp`, `BeginVehicleSteps`/`EndVehicleSteps`/`CVehicleStepScope`, ~300 lines):
above about 28 fps, cars, monster trucks, quads, bikes, BMXs and trailers run `ProcessControl`, `ProcessCollision` and
`ProcessShift` on fixed steps of 2.0 (40 ms) instead of every frame:

- the frames' time steps are added up; on the frame where the sum passes 0 a step runs and takes 2.0 off it, so the
  vehicles' physics is up to one step ahead of the game clock, never behind;
- after the collision passes every such vehicle's matrix is set to the blend of its poses before and after its last
  step at the game clock's point (positions and axes interpolated, re-orthogonalised), so the camera, the occupants
  (`ProcessAfterProcCol`), other entities and the renderer see a smooth path; the physics pose is put back before
  the next step; a vehicle that something else moved meanwhile (a script, a teleport) starts again from there;
- on the frames between steps those vehicles' `ProcessControl`/`ProcessCollision`/`ProcessShift` are skipped;
- during a step: the time step is 2.0; `CTimer::m_FrameCounter` is the steps' own counter (the vehicles' work spread
  over every 2nd/4th/16th frame, traffic lights, parking, the harvester, would otherwise only ever meet the same
  residues when a step comes every 12 frames); a step's `ProcessControl` sees the pads' `OldState` from the last step
  and the mouse moved since then (a horn, nitro or BMX jump pressed between steps still reads as just pressed);
- at 25 fps and below (frames of 1.95 or more) nothing runs: PC's path exactly. The steps start under 1.8 (28 fps) and
  stop from 1.95, so a 25 fps rate that wobbles stays on PC's path. Boats, helicopters, planes, trains, vehicles
  playing a recording or attached to something keep PC's path.

**How it was measured.** fps8's harness was gone with the scratchpad, so it was rebuilt from its journal and the
`fps8-hook` worktree's `fps8hook.inc`: the headless i386 null-renderer port of origin/main d598c9155 with
`port/linux/tools/scene-hook.patch`, that hook's test block (pad writer, `pcar`/`vel`/`hold`) and two additions
(`endmission`: the intro mission's scripts ended, which otherwise take CJ out of the car mid-run at some rates;
`GTASA_T_FPS_ALWAYS`: frames of exactly 1000/R ms from the first frame, so a fixed-rate run is repeatable). The
kerb: Idlewood, x 2221.25, road z 12.195, pavement 0.367 m higher (probed). 162 strikes a rate: Infernus, Voodoo,
Savanna, Blade, Admiral, Sabre; 20/25/30 m/s held until 1.5 m short; 20/30/40 degrees to the kerb; three points along
it; peak roll until the car's centre is 4 m past the kerb, a tip being over 45 degrees. The same binary ran PC's path
(a scratch switch) and the fix. Uncapped is the real clock (about 1,200 fps with 8 runs at once).

## Results

**Kerb strikes** (mean peak roll in degrees / tips of 162):

| rate | PC | fixed 2.0 steps | fixed 1.0 steps (50 Hz) |
| --- | --- | --- | --- |
| 25 fps | 11.7 / 0 | 11.8 / 0 (PC's path) | - |
| 30 | 11.2 / 1 | 11.4 / 0 | - |
| 60 | 11.9 / 1 | 12.1 / 2 | 11.6 / 1 |
| 120 | 12.8 / 6 | 11.3 / 1 | 11.9 / 1 |
| 300 | 14.9 / 7 | 11.1 / 0 | 11.4 / 0 |
| uncapped | 16.8 / 7 | 11.3 / 0 | 12.4 / 1 |

50 Hz steps (1.0, 20 ms) give about PC's 60 fps at every rate. PC's trend is fps8's (1 / 5 / 8 / 10 / 14 tips there,
0 / 1 / 6 / 7 / 7 here; the start and settle differ). With the steps every rate's mean is 25 fps's. Per car (25 / 30
/ 60 / 120 / 300 fps / uncapped), PC against the steps:

| car | PC | steps |
| --- | --- | --- |
| Sabre | 13.7 / 12.9 / 16.8 / 16.3 / 20.4 / 20.8 | 13.7 / 13.9 / 15.7 / 15.3 / 13.3 / 13.6 |
| Savanna | 15.1 / 13.3 / 15.6 / 15.5 / 18.2 / 20.2 | 16.0 / 14.0 / 17.5 / 13.2 / 13.5 / 14.0 |
| Blade | 12.7 / 10.7 / 10.0 / 13.5 / 16.7 / 16.4 | 11.9 / 12.0 / 11.3 / 11.9 / 11.0 / 11.4 |
| Admiral | 8.9 / 7.9 / 8.8 / 11.0 / 12.4 / 13.7 | 8.9 / 8.8 / 8.5 / 8.3 / 8.8 / 8.8 |
| Infernus | 10.1 / 11.7 / 8.9 / 9.9 / 11.3 / 17.1 | 10.1 / 9.6 / 9.4 / 9.2 / 10.8 / 10.8 |
| Voodoo | 9.9 / 10.6 / 11.4 / 10.5 / 10.6 / 12.7 | 10.1 / 9.9 / 10.2 / 9.8 / 9.2 / 9.4 |

Of the three tips left with the steps, two are the Sabre's 30 m/s strike at 40 degrees (60 and 120 fps) and one the
Savanna's at 30 m/s and 30 degrees (60 fps); at 25 fps both peak at 16 degrees. The 25 fps step grid falls at another
point of the strike than at 25 fps itself, where the first step comes on the frame the test starts.

**25 fps is PC's.** A counter of the frames with the steps on read 0 through a whole 25 fps run (from boot); 508 at
30 fps, 3,742 at 300. Under `GTASA_T_FPS_ALWAYS` a 25 fps run with the fix is byte for byte PC's (two strikes, two runs
each); across the ensemble 134 of 162 25 fps logs are identical and the rest differ by streaming's timing, as two
runs of PC's path do (5 of 27 differ).

**Handling** (no traffic, the LS airport runway):

Each line is 25 / 30 / 60 / 120 / 300 fps / uncapped.

| test | PC | steps |
| --- | --- | --- |
| Infernus, full throttle: metres in 10 s | 365.1 / 364.0 / 362.4 / 361.4 / 360.9 / 360.7 | 365.1 / 363.5 / 364.9 / 365.3 / 364.2 / 364.5 |
| Sabre, the same | 299.5 / 298.6 / 295.6 / 295.3 / 294.7 / 294.2 | 299.5 / 298.4 / 299.0 / 299.2 / 298.4 / 298.6 |
| Admiral, the same | 267.3 / 267.9 / 267.7 / 272.5 / 272.3 / 272.0 | 267.3 / 266.2 / 266.8 / 267.0 / 266.2 / 266.5 |
| Infernus, speed after 10 s (m/s) | 54.51 / 54.50 / 54.53 / 54.52 / 54.53 / 54.54 | 54.51 / 54.51 / 54.84 / 54.84 / 54.84 / 54.84 |
| Infernus, braking after 4 s of throttle: metres (from m/s) | 22.9 (34.8) / 23.1 (34.9) / 24.0 (35.3) / 24.3 (35.5) / 24.6 (35.6) / 24.7 (35.6) | 22.9 (34.8) / 23.8 (34.8) / 25.0 (36.0) / 24.8 (36.0) / 25.2 (36.0) / 25.3 (36.0) |
| Sabre, the same | 16.5 (28.2) / 16.6 (28.3) / 16.8 (28.7) / 17.1 (28.9) / 17.0 (29.0) / 17.1 (29.1) | 16.5 (28.2) / 17.2 (28.2) / 18.2 (29.6) / 18.0 (29.6) / 18.6 (29.6) / 18.4 (29.6) |
| Infernus, 3 s full left at throttle 160 from 20 m/s: degrees turned | 150.1 / 149.2 / 147.5 / 147.0 / 146.5 / 146.5 | 150.1 / 149.0 / 149.4 / 149.6 / 148.7 / 149.0 |
| Sabre, the same | 169.4 / 168.9 / 171.3 / 168.8 / 168.8 / hit a light | 169.8 / 167.9 / 168.5 / 168.9 / hit a light / hit a light |

Acceleration and the turn come back to 25 fps's (PC loses up to 1.6% of the distance at high rates, the Admiral
gains 2%). Braking is within 2-10% either way and isn't better with the steps: braking starts on the step after the
pedal, and the speed at 4 s is a step's sampling (36.0 against 34.8 m/s), so each run starts its stop at another
point. The Admiral's turns and two Sabre turns ran into the runway's lights at various rates, with or without the
steps.

**Smoothness.** The shown car never stood still for a frame at any rate with the steps (0 frames without movement in
every run), and a frame's position is at most 1.5 mm (300 fps), 5 mm (60 fps) off the line through its neighbours,
against PC's 1.0 and 2.5 mm: the kinks where one step's straight blend meets the next. A turn at 300 fps: 2.5 mm
against 1.1. Without the blend the car would stand still for 11 frames of 12 at 300 fps.

**CPU.** With traffic (density 1, CJ driving a Sabre through Idlewood for 30 s), `CWorld::Process` took 0.088-0.091 ms a
frame on PC's path at 300 fps and uncapped, and 0.043-0.060 ms with the steps (two runs each): the vehicles' physics
runs 25 times a second instead of every frame, and the blend costs little. The frame rate itself didn't change beyond
the noise (965-1,123 fps, the per-frame log included).

## Risks and what it doesn't do

- **Input lag:** a press waits for the next step (up to 40 ms), as at 25 fps; on foot and the camera are still per
  frame. At 300 fps PC's car answers within a frame (3 ms).
- **Effects at the physics pose:** collision sparks and the damage effects come from inside the step, at the physics
  pose, which is up to one step (1.2 m at 30 m/s) ahead of the shown car.
- **Suspension and wheels** are drawn from the step's wheel ratios: they change 25 times a second, not blended.
- **30 fps (PC's limiter) changes too:** it's above 28 fps. Starting the steps above 33 fps instead would leave 30
  fps as PC has it.
- Every land vehicle in the world is on the steps, AI traffic included; boats, planes and helicopters are not.

## Next

For the user to decide (#4956 row 56): take the change as it is, start it above 30 fps, use 50 Hz steps, or drop it.
The branch is `kerb1-fixed-step`; no pull request yet. Nothing for #5055 or sa_data_files.
