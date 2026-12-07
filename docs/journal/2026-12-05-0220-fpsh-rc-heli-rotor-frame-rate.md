# 2026-12-05: an RC heli's rotor spins up in the same time at every frame rate (GTA_FIXES, fpsH, sa_modern#4956)

Part of sa_modern#4956 (sub-issue of sa_modern#4427), item 38 of fpsH's audit of systems nobody had reported (RC vehicles), and the line
sa_modern#5157 left: an RC heli's rotor spins up by so much a frame.

**Measured.** A scratch test block on `scene-hook.patch` (not committed) in the headless i386 Linux port (null renderer,
game data from a retail install). For a fixed rate every frame is exactly 1000/fps ms of game time (a scratch line in
`CTimer::Update`), so the clock's jitter doesn't blur the rates apart; uncapped is the port's own rate on the real clock
(shown).

An RC Goblin handed to CJ (`CRemote::GivePlayerRemoteControlledCar`) on LS airport's south runway, its rotor stopped,
the throttle held (the pad's accelerate forced to 255); seconds until the rotor passes `HELI_ROTOR_FLYING_SPEED` (0.15)
and until the heli is 1 m up:

| rate | PC: rotor flying | PC: 1 m up | fix: rotor flying | fix: 1 m up |
| --- | --- | --- | --- | --- |
| 25 fps | 2.00 | 2.64 | 2.00 | 2.64 |
| 30 fps | 1.67 | 2.33 | 2.03 | 2.70 |
| 60 fps | 0.83 | 1.58 | 2.02 | 2.77 |
| 140 fps | 0.36 | 1.19 | 2.01 | 2.81 |
| 300 fps | 0.17 | 0.93 | 2.00 | 2.84 |
| uncapped (~3,000 fps) | 0.02 | 1.07 | 2.00 | 2.85 |

Once the rotor is up the climb takes about as long at every rate (0.6-0.85 s to 1 m; integration, not this line), so the
difference is the wait.

The other RC vehicles don't change with the rate: the RC Bandit's throttle gave 0-15 m/s in 2.93-2.98 s and 166-167 m in
5 s at every rate, and the RC Baron's speed hands-off was 11.8-12.1 m/s after 5 s at every rate (its slow nose-up drift
shrinks with a shorter step, integration error rather than a per-frame term). "Supply Lines"' fuel is main.scm's
`SUB_TIMED_VAL_FROM_FLOAT_LVAR` (390 s of throttle, by the time step), so nothing goes on sa_modern#5055.

**Cause.** `CHeli::ProcessFlyingCarStuff` spins an RC heli's (RC Raider's, RC Goblin's) rotor up by
`HELI_RC_ROTOR_SPIN_UP` (0.003) every frame while it's being flown, and a heli flies only once its rotor passes 0.15: 50
frames, 2 s at PC's 25 fps, 0.36 s at 140, at once uncapped. The full-size helis' line below it was the same, fixed by
sa_modern#5157.

**The change.** sa_modern#5157's form: the spin-up is `HELI_RC_ROTOR_SPIN_UP_PER_TIME_STEP` (0.0015) times the time step, PC's
0.003 a 25 fps frame of 2.0 of time step (sa_modern#5137's convention). At 25 fps nothing changes.

cl 13 compiles it (`build.py --nonmatching --fixes`). The matching builds don't define `GTA_FIXES`.
