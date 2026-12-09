# 2026-12-09: a swept collision test for land vehicles, tried against the kerb flips (kerb2, #4956 row 56)

Part of #4956 (#4427). The user asked, comparing with kerb1's fixed step (branch `kerb1-fixed-step`, journal
2026-12-08-2348): "is it possible to add swept collision without a big rewrite of the system?". This is a time-boxed
prototype on branch `kerb2-swept`, measured with kerb1's harness. **Result: swept collision fits in about 40 lines,
but it doesn't help: it makes kerb strikes slightly worse at every rate, and applied at 25 fps it turns 25 fps's kerbs
into the high frame rates' ones.** No pull request.

## Done

**The change** (`CPhysical::ProcessCollision`, `src/Game/Core/Physical.cpp`; `IsVehicleSwept` in `Physical.h`). PC
already sweeps fast moves. `CVehicle::SpecialEntityCalcCollisionSteps` splits a move of 0.4 m or more into checks of
0.2 m for the player (0.15 m for bikes, 0.3-0.4 m for others), and `ProcessCollision` tests each one with
`CheckCollision`. On the first hit PC puts the vehicle back where the frame began and lets that contact's impulses act.
The prototype does two things for cars, monster trucks, quads, bikes, BMXs and trailers when a frame's time step is
under 1.95:
- it checks every move in steps of at most 5 cm (at most 60);
- on a hit it leaves the vehicle at the last pose that was clear, the time of impact to within 5 cm, instead of where
  the frame began.

The existing response handles the contact there. 25 fps and below are untouched. Unlike the user's outline, it reacts
to every hit, not only to static geometry: `CheckCollision` doesn't say what it hit, and splitting it would be the
rewrite this was meant to avoid.

**Why it can't give 25 fps's kerbs.** At high frame rates the move is already short: 25 m/s is 42 cm a frame at
60 fps, 21 cm at 120 and 8 cm at 300. So the contact is already found within a few centimetres of where it begins, and
sweeping finer changes little. 25 fps is the one with the coarse sampling. Its 1 m moves land the front on the kerb's
top edge, which bounces the car over (fps8, #5420). That is the effect the user prefers, and it comes from *not*
finding the first contact. A swept test finds it, so it moves every rate towards the high-rate behaviour.

## Results

Same harness, binaries and settings as kerb1 (headless i386 port, frames of exactly 1000/R ms, the 0.36 m Idlewood
kerb, 162 strikes a rate, mean peak roll / tips over 45 degrees):

| rate | PC | swept (above 25 fps) | kerb1's fixed 25 fps step |
| --- | --- | --- | --- |
| 25 | 11.7 / 0 | 11.7 / 0 (PC's path) | 11.8 / 0 (PC's path) |
| 30 | 11.2 / 1 | 15.1 / 3 | 11.4 / 0 |
| 60 | 11.9 / 1 | 14.6 / 4 | 12.1 / 2 |
| 120 | 12.8 / 6 | 14.2 / 5 | 11.3 / 1 |
| 300 | 14.9 / 7 | 15.5 / 5 | 11.1 / 0 |
| uncapped | 16.8 / 7 | 16.4 / 9 | 11.3 / 0 |
| 25, swept there too | - | 15.1 / 6 | - |

**The Sabre** (25 / 30 / 60 / 120 / 300 / uncapped):
- PC: 13.7 / 12.9 / 16.8 / 16.3 / 20.4 / 20.8;
- swept: 13.7 / 32.1 / 21.0 / 22.4 / 21.1 / 23.2;
- fixed step: 13.7 / 13.9 / 15.7 / 15.3 / 13.3 / 13.6;
- swept at 25 fps as well: 30.0, with 4 tips.

**25 fps exactness:** `IsVehicleSwept` is false for every frame of 1.95 or more, and nothing else changes. 139 of 162
25 fps logs are byte for byte PC's; the rest differ by streaming's timing, as two runs of PC's path do.

**Handling and input:** acceleration, braking and the turn are the same as PC's to the centimetre at every rate.
There's no collision on the runway, and the inputs act on the frame they're read. So there's no added delay, but no
handling gain either; the fixed step brings acceleration and turns back to 25 fps's.

**CPU:** `CWorld::Process` with traffic took 0.083-0.094 ms a frame on PC and 0.086-0.097 ms swept, at 300 fps and
uncapped (one swept uncapped run read 0.148, a timing outlier). At high rates a move is one or two 5 cm checks.

**Edge cases** (Infernus, Savanna, Sabre, two places each; mean peak roll / tips at 25 / 60 / 300 / uncapped):

| case | PC | swept | fixed step |
| --- | --- | --- | --- |
| scraping along the kerb at 5 degrees, 20 m/s | 18.9 / 16.2 / 13.1 / 14.2 | 18.9 / 15.8 / 13.8 / 16.2 | 18.9 / 18.1 / 15.8 / 15.6 |
| the same at 30 m/s | 27.4 (1 tip) / 17.5 / 16.0 / 19.7 | 27.5 (1) / 17.8 / 15.3 / 15.8 | 27.4 (1) / 23.3 (1) / 24.9 (1) / 23.9 (1) |
| sliding sideways at 8 m/s (plus 10 forward) into the building line | 2.3 / 2.3 / 6.3 / 17.1 (1) | 2.3 / 3.2 / 5.8 / 17.5 (1) | 2.2 / 2.2 / 2.2 / 2.1 |
| landing on the kerb from 2.5 m up at 20 m/s | 9.6 / 8.0 / 9.1 / 9.3 | 9.6 / 10.4 / 8.7 / 9.2 | 9.6 / 9.6 / 8.6 / 9.8 |
| clipping a building's corner at 20 m/s | 0.6 / 0.4 / 0.3 / 0.3 | 0.6 / 0.3 / 0.3 / 0.3 | 0.6 / 0.6 / 0.6 / 0.6 |

The swept test changes none of them beyond the spread. The fixed step gives 25 fps's result at every rate, and that
cuts both ways: it removes the uncapped slide's tip, but it also brings 25 fps's own 30 m/s kerb-scrape roll (a tip
in six) to every rate. The corner clip barely rolls the car anywhere, so it says little about walls.

## Decided

Nothing; for the user (#4956 row 56). A swept test is cheap and safe (same cost, no delay, 25 fps untouched), but it
works against the report: the flips come from the high rates finding the first contact, which a swept test does at
every rate. The fixed step stays the only one of the two that gives 25 fps's kerbs.

## Next

The user chooses between kerb1's fixed step (or a variant: above 30 fps, 50 Hz steps) and dropping it. The branch
`kerb2-swept` stays as the record of this test.
