# 2026-12-05: a stopped bike sways at high frame rates (GTA_FIXES, fps5, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956. The user, on the Mac (Metal, 120 Hz): "the bike sways when cj is stopped", and later "the
bike doesn't look like it stops if i pedal for a few seconds and then stop pressing buttons" (a BMX or another pedal
bike). The reference for these fixes is 25 fps.

**Measured.** A scratch test block on `port/linux/tools/scene-hook.patch` (fps2's harness, not committed) makes a bike
on LS airport's south runway (1500, -2593.5), heading east, and warps CJ onto it as `WARP_CHAR_INTO_CAR` does (so it's
`STATUS_PLAYER`). Every frame is exactly 1000/R ms of game time from the scene's applied frame (a scratch override in
`CTimer::Update`); uncapped is the headless i386 port's own rate (about 2,000-3,400 fps). Logged every frame: the bike's
position, its roll (`asin(right.z)`), its turn speed in its own axes, its speed, and the rider's drawn lean
(`RideAnimData.m_fLeanAngle`, which `CalculateLeanMatrix` draws the bike with). Two scenes, no input in either but
the throttle in the second:

- **still**: the bike made standing, 12 s; the roll's and drawn lean's swing (max - min) over 8-12 s;
- **pedal**: the throttle (Cross) held 1000-2500 ms, then nothing for 30 s: when the bike comes to rest after the
  release (speed exactly 0), how far it rolled, and the swing over 28-32 s.

"PC" is main's code, which is PC's here; "fix" is this change.

| bike | rate | still, PC: roll / lean swing | still, fix | pedal, PC: rest after, distance | pedal, PC: swing at the end | pedal, fix: rest after, distance | pedal, fix: swing |
| --- | --- | --- | --- | --- | --- | --- | --- |
| BMX (481) | 25 fps | 0.000° / 0.0° | 0.000 / 0.0 | 19.86 s, 115.7 m | 0.000 / 0.0 | 19.86 s, 115.7 m | 0.000 / 0.0 |
| BMX | 30 fps | 0.000 / 0.0 | 0.000 / 0.0 | 19.37 s, 112.2 m | 0.000 / 0.0 | 19.40 s, 112.2 m | 0.000 / 0.0 |
| BMX | 60 fps | 0.000 / 0.0 | 0.000 / 0.0 | 19.63 s, 114.1 m | 0.000 / 0.0 | 19.65 s, 114.1 m | 0.000 / 0.0 |
| BMX | 120 fps | 0.000 / 0.0 | 0.000 / 0.0 | 20.00 s, 116.8 m | 0.000 / 0.0 | 20.00 s, 116.8 m | 0.000 / 0.0 |
| BMX | 140 fps | 0.000 / 0.0 | 0.000 / 0.0 | 19.91 s, 116.2 m | 0.001 / 0.0 | 19.91 s, 116.1 m | 0.000 / 0.0 |
| BMX | 300 fps | **2.386 / 35.6** | 0.000 / 0.0 | 20.01 s, 116.9 m | **3.524 / 41.7** | 20.02 s, 116.9 m | 0.000 / 0.0 |
| BMX | uncapped | **4.607 / 50.8** | 0.000 / 0.0 | 20.00 s, 116.9 m | **4.032 / 48.8** | 20.03 s, 116.9 m | 0.000 / 0.0 |
| Mountain bike (510) | 25 fps | 0.000 / 0.0 | 0.000 / 0.0 | still rolling at 6.3 m/s | - | still rolling at 6.3 m/s | - |
| Mountain bike | 300 fps | **2.373 / 39.1** | 0.000 / 0.0 | still rolling | - | still rolling | - |
| Mountain bike | uncapped | **3.554 / 48.9** | 0.000 / 0.0 | still rolling | - | still rolling | - |
| NRG-500 (522) | 25 fps | 0.000 / 0.0 | 0.000 / 0.0 | 8.98 s, 98.3 m | 0.000 / 0.0 | 8.98 s, 98.3 m | 0.000 / 0.0 |
| NRG-500 | 30 / 60 / 120 / 140 fps | 0.000 / 0.0 | 0.000 / 0.0 | 8.91-8.93 s, 97.5-97.8 m | 0.000 / 0.0 | 8.93-8.95 s, 97.5-97.8 m | 0.000 / 0.0 |
| NRG-500 | 300 fps | 0.000 / 0.0 | 0.000 / 0.0 | **8.22 s, 82.4 m** | **2.132 / 27.7** | 8.92 s, 97.7 m | 0.000 / 0.0 |
| NRG-500 | uncapped | 0.000 / 0.0 | 0.000 / 0.0 | **8.22 s, 82.5 m** | **3.168 / 35.5** | 8.91 s, 97.7 m | 0.000 / 0.0 |

The mountain bike's rows at 30-140 fps are all zeros like the BMX's. It coasts from 11.4 m/s to 6.3 m/s in 30 s at
every rate, with either build, so its long coast is PC's own and not the frame rate's: sa_modern#4963's rolling friction holds.

The swing isn't damped: over 2 s windows the BMX standing at 300 fps goes 0.53°, 1.22°, 1.93°, 2.30°, 2.37°, 2.39° and
stays there, a rock from side to side about every 0.55 s. At 120, 140 and 200 fps (40 s runs) a roll dies down, more
slowly the higher the rate (about 4 s at 120 fps, 10 s at 200), where at 25 fps it's gone at once. With a real clock
held at 120, 144 and 165 fps (the scene hook's `GTASA_SCENE_FPS`, whole-ms frames) the BMX acts as at a fixed 120: it
dies down. So on this machine the sway doesn't build up at 120 fps. What the Mac runs may be faster or less even than
120 Hz.

**arm64 isn't the cause.** The same hook built for aarch64 (`--arg arm64 true`, the port's `-ffp-contract=off` already
in its flags since sa_modern#4660) and run under qemu-user gives the BMX's still numbers to every printed digit: 25 fps 0.000°,
120 fps the same decay, 300 fps 0.532/1.220/1.931/2.303/2.372/2.386°.

**Cause.** `CBike::ProcessControl`: a bike with no gas whose move speed is under `fStoppedSpeed` (0.005, a speed a
time step) on all three axes has its move speed and its yaw speed zeroed, once a frame. Its roll and pitch speeds are
left, so between two stops the springs, the rider's stabiliser (`fRiderStabiliseForce`) and the tyres turn it while it
can't move, and each stop takes away the move speed that turn makes. At 25 fps the roll dies at once; the more stops a
second, the less it's damped, and past 200 fps it grows to a steady rock. Turning the stop off, or doing it once in
each 40 ms, takes the sway away at 300 fps (0.000°). Scaling `fStoppedSpeed` by the time step instead, as sa_modern#5162 did
for cars, only lowers it (0.54° at 300 fps), since the stops still come once a frame. The NRG-500 standing still
doesn't sway (a heavier bike); once it has stopped after a ride it does at 300 fps and above, and at those rates the
stop test also caught it while still rolling, so it stopped 0.7 s and 15 m sooner.

**The change.** Under `#if defined(GTA_FIXES)`: the stop is tested only on a frame that starts a new 40 ms of the game
clock (`BIKE_STOP_INTERVAL_MS`, PC's 25 fps frame, as `ReduceHornCounter`'s fix counts the horn), so the forces between
two stops are those of one 25 fps frame and `fStoppedSpeed` keeps its meaning. At 25 fps that's every frame, so 25 fps
is unchanged (the table's 25 fps rows are the same to every digit). `CBmx` goes through `CBike::ProcessControl`, so
every two-wheeler gets it; the Quad is a `CAutomobile` (cars' own stop test, sa_modern#5162).

Nothing here is main.scm's, so there's nothing for sa_modern#5055.
