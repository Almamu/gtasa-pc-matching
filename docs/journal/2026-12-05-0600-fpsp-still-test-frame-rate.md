# 2026-12-05: cars and objects go to sleep as at 25 fps at every frame rate (GTA_FIXES, fpsP, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, from fpsAud's audit (a car that stays in the air): the still test that puts a vehicle with no
driver or a loose object to sleep counts frames.

**The cause.** `CAutomobile::ProcessControl` (and `CBike`'s and `CTrain`'s, the same code) skips the physics of a car
with no driver once it has been still for more than 10 frames (`m_nNoOfStaticFrames`); `CObject::ProcessControl`
makes an object static the same way. "Still" is:
- the move and turn speeds, averaged with the last frame's average (`(average + speed) / 2`), under a limit times the
  time step (0.003 for a car's move speed: 0.3 m/s at 25 fps, 0.054 m/s at 140);
- for vehicles, the frame's travel (`m_fTrueDistanceTravelled`) under a fixed distance (0.005: 0.125 m/s at 25 fps,
  0.7 m/s at 140).

So the test lasts 440 ms at 25 fps and 79 ms at 140, the speed limits tighten and the travel limit loosens as the frame
rate goes up, and the average spans fewer milliseconds.

**Measured.** fpsAud's measuring kit (`scene-hook.patch` plus a scratch test block, not committed; every frame exactly
1000/R ms of game time), the headless i386 null-renderer port at origin/main, LS airport's south runway. An Admiral with
no driver, and dynamic objects made over the runway. "fix" is the change below, switched at run time in the measuring
tree; PC is main's code.

| scene | build | 25 fps | 60 fps | 140 fps | 300 fps |
| --- | --- | --- | --- | --- | --- |
| Admiral woken still on the ground, lifted 2 m 200 ms later | PC | falls, asleep 1.32 s later | stays 2 m up | stays 2 m up | stays 2 m up |
| | fix | falls, asleep 1.32 s later | falls, 1.45 s | falls, 1.40 s | falls, 1.41 s |
| traffic cone dropped 1 m, tilted 30 degrees | PC | rests 2.20 s later leaning 21.4 degrees | 2.05 s, 18.0 | still rocking at 7 s | still rocking at 7 s |
| | fix | 2.20 s, 21.4 | 2.17 s, 18.0 | 2.19 s, 20.6 | 2.25 s, 21.4 |
| barrel dropped 1 m, tilted 60 degrees | PC | static 2.08 s later | 3.03 s | 3.42 s | 4.06 s |
| | fix | 2.08 s | 2.97 s | 3.39 s | 3.60 s |
| box dropped 1 m, tilted 40 degrees, spinning | PC | static 1.56 s later, on an edge (-63 degrees) | 5.70 s, flat | moving at 7 s | moving at 7 s |
| | fix | 1.56 s, on an edge | 5.85 s, flat | 6.24 s, flat | 6.92 s, flat |
| Admiral dropped 1 m (and 0.6 m rolled 45 or 80 degrees, 1 m nose down 30) | PC | asleep 1.12 s later (2.96, 3.32, 1.20) | 0.88 (2.77, 3.37, 0.98) | 1.02 (2.69, 3.74, 1.08) | 0.98 (3.30, 4.30, 1.09) |
| | fix | 1.12 (2.96, 3.32, 1.20) | 1.12 (2.62, 3.57, 1.22) | 1.29 (2.96, 3.61, 1.19) | 1.28 (2.96, 3.74, 1.37) |

The cars came to rest at the same places in both builds (heights within the 4 cm sa_modern#5162 leaves, rolls under 0.7
degrees): their speed is held at zero by `ProcessControl`'s rest stop before the still test ends, so only when they
fall asleep changes. A PCJ-600 and a BMX left standing didn't fall over at any rate in either build. What's left:
- the barrel's and the box's later rests come from how they roll and tip, which goes with the integration step (the box
  balanced on an edge at 25 fps only);
- a cone dropped onto its side kept rolling at 140 and 300 fps in both builds.

**The change.** Under `#if defined(GTA_FIXES)`, PC's code in the `#else`, in `CAutomobile::ProcessControl`,
`CBike::ProcessControl`, `CTrain::ProcessControl` and `CObject::ProcessControl`, the test is 25 fps's whatever the
frame (Physical.h's `STATIC_TEST_*`):
- the speed limits are their values at 2.0 of time step;
- the travel limit is a 25 fps frame's share of its distance (times the time step over 2.0);
- the average keeps `Pow(0.5f, ts / 2.0f)` of itself, half of it a 25 fps frame;
- the count moves only on a frame that starts a new 40 ms of the game clock.

At 25 fps each of these is PC's to the bit (`Pow(0.5f, 1.0f)` is 0.5, `a * 0.5 + b * 0.5` is `(a + b) / 2`, and
`limit * 2.0 / 2.0` is `limit`). cl 13 compiles it (`build.py --nonmatching --fixes`).
