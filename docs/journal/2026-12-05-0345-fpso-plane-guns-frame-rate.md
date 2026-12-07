# 2026-12-05: aircraft guns fire as fast at every frame rate (GTA_FIXES, fpsO, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, from fpsO's second static audit of src/Game (shapes the first audit missed; this one is
sa_modern#5164's, a time between shots shorter than or close to a 25 fps frame). The reference for these fixes is 25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed) in the headless i386 Linux port (null
renderer, game data from a retail install). The aircraft parked on LS airport's south runway with CJ put in
(`SetPedInCarDirect`, physics status: `ProcessWeapons`' AI path) and `bFireGun` held with the guns selected for 8 s;
rounds counted by `TimeOfLastShotFired` set on the frame. Every frame is exactly 1000/R ms of game time (a scratch line
in `CTimer::Update`); uncapped is the port's own rate on the real clock (about 2,000-3,000 fps). "PC" is main's code,
which is PC's here. Rounds a second:

| rate | Hydra (17 ms): PC | fix | Sea Sparrow (40 ms): PC | fix | Hunter (60 ms): PC | fix | Rustler (80 ms): PC | fix |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 25.0 | 25.0 | 12.5 | 12.5 | 12.5 | 12.5 | 8.4 | 8.4 |
| 30 fps | 30.0 | 25.0 | 15.0 | 12.5 | 15.0 | 12.5 | 10.0 | 8.4 |
| 60 fps | 30.0 | 25.1 | 20.0 | 12.6 | 15.0 | 12.5 | 12.0 | 8.4 |
| 140 fps | 46.8 | 25.1 | 23.4 | 12.6 | 15.6 | 12.6 | 11.8 | 8.4 |
| 300 fps | 50.0 | 25.1 | 23.1 | 12.6 | 15.9 | 12.6 | 12.0 | 8.4 |
| uncapped | 55.6 | 25.1 | 24.5 | 12.6 | 16.5 | 12.6 | 12.4 | 8.4 |

(The fix's 0.1 over 25 fps is the count's first round: 201 rounds in 8 s against 200.) The Hydra and the Hunter fire
the minigun's rounds, the Sea Sparrow and the Rustler the M4's, so the damage a second goes the same way: a Hydra's guns
do 2.2 times 25 fps's damage uncapped. The AI's aircraft (`bFireGun`) fire through the same function, so an attacking
Hydra or Hunter hits the player that much harder too.

**Cause.** `CVehicle::FirePlaneGuns` fires a round when the game clock is past `TimeOfLastShotFired` plus the model's
time between rounds (`GetPlaneGunsRateOfFire`: 17 ms for the Hydra, 40 for the Sea Sparrow and the RC Baron, 45 for
the Tornado, 60 for the Hunter and the Mavericks, 80 for the Rustler, 100 for the Cargobob, over the script's firing
rate multiplier), and it's called once a frame, so the gap is rounded up to whole frames: two 40 ms frames (80 ms) for
the Sea Sparrow and the Hunter at 25 fps, and close to the bare time between rounds at high frame rates.

**The change.** Under `#if defined(GTA_FIXES)`: the gap is counted in 40 ms steps of the game clock
(`PLANE_GUNS_FRAME_MS`, PC's 25 fps frame): a round once the steps started since the last round outnumber the whole
steps in the time between rounds. At 25 fps every frame starts one step, so that's PC's test exactly; at any other rate
it's 25 fps's rounds a second. The difference is taken signed, as the Hydra's flares and `FireFixedMachineGuns`' reload
(`TimeOfLastShotFired` 1400 ms ahead) set the same time.

cl 13 compiles it (`build.py --nonmatching --fixes`). The matching builds don't define `GTA_FIXES`.
