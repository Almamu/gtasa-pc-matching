# 2026-12-05: the pad's lock-on marker spins at the same speed at every frame rate (GTA_FIXES, fps4, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956. The user, playing the 64-bit Linux port at a high frame rate: "when aiming at enemies with a
controller the indicator spins way too fast". The reference for these fixes is 25 fps.

**The marker.** Locking on with a pad (`CPlayerPed::FindWeaponLockOnTarget`, then `CPlayerPed::ProcessControl`'s
`CWeaponEffects::MarkTarget` every frame) draws three triangles round the target in `CWeaponEffects::Render`'s
`TARGET_STANDARD` branch, turned by `m_fRotate`. After drawing, Render adds 0.05 rad to `m_fRotate`; in the 400 ms a
released marker clears (`ClearCrossHair`), it adds 0.75 rad and multiplies `m_fScale` by 0.9 instead. All three are
once a frame, with no time step.

**Measured.** fps2's scene hook (not committed) with a scratch block: CJ at Grove Street with a pistol, a Ballas ped
with a pistol 6 m ahead, the control method set to the joypad (`m_bUseMouse3rdPerson` off), the game's own camera, and
the pad's target button (R1) held 1.0-1.5 s, then 2.0-8.0 s, written into `CPad::NewState` after `UpdatePads`. So the
lock-on goes through PC's own code from the button. `gCrossHair[0]` was logged every frame, on the headless i386 port
with `GTASA_FIXES`, the rate held by `$GTASA_SCENE_FPS`. "Locked" is the turn from 3.0 to 7.5 s, read as the drawn angle
changes. "Clears" is the first release's 400 ms. "Size" is `m_fScale` 100 and 200 ms into the clear, against its value
on release (its floor is 0.27, the draw's 0.3 clamp times one shrink):

| rate | PC: locked | PC: clears | PC: size +100 / +200 ms | fix: locked | fix: clears | fix: size +100 / +200 ms |
| --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 71 deg/s | 1,027 deg/s | x0.73 / x0.59 | 71 deg/s | 1,027 deg/s | x0.73 / x0.59 |
| 30 fps | 86 deg/s | 1,226 deg/s | x0.73 / x0.53 | 72 deg/s | 995 deg/s | x0.77 / x0.59 |
| 60 fps | 172 deg/s | 2,390 deg/s | x0.53 / x0.31 | 72 deg/s | 1,038 deg/s | x0.77 / x0.59 |
| 140 fps | 400 deg/s | 5,673 deg/s | x0.31 / x0.31 | 72 deg/s | 1,058 deg/s | x0.77 / x0.59 |
| 300 fps | 857 deg/s | 12,082 deg/s | x0.31 / x0.31 | 72 deg/s | 1,071 deg/s | x0.77 / x0.59 |
| uncapped (~1,800 fps) | 5,111 deg/s | 72,013 deg/s | x0.31 / x0.31 | 72 deg/s | 1,074 deg/s | x0.77 / x0.59 |

PC's turn is 0.05 rad times the frame rate (2.9 degrees a frame). At 140 fps it's 5.6 times 25 fps's, and the
triangles' 120-degree symmetry makes 300 fps and above look like a flicker. The clear's few percent between rates
come from the wrap past 2 pi, which drops what goes over (PC's own, kept). At 25 fps the fixed size at +100 ms is a
frame behind the others (x0.73 against x0.77): those are the 40 ms frames.

**The change.** Under `#if defined(GTA_FIXES)` in `CWeaponEffects::Render`, with PC's code in the `#else`: the turn is
`TARGET_ROTATE_PER_TIME_STEP` (0.025) times the time step, the clear's turn `TARGET_CLEAR_ROTATE_PER_TIME_STEP`
(0.375) times the time step, and the clear's shrink `Pow(TARGET_CLEAR_SCALE_PER_TIME_STEP, time step)` (0.9486833,
the square root of 0.9). These are PC's values a frame at 25 fps (2.0 of time step), so 25 fps is unchanged. No
SilentPatch fix touches this code.

**Checked and left alone.**
- `increment[]`, the triangles' push-out pulse, also goes up by 2.0 a frame. But the loop's top zeroes it whenever the
  clear timer isn't -1, and the `+=` branches only run then, so it's always 0 when drawn. Nothing to fix.
- The marker's colour and alpha come from `MarkTarget` each frame (the target's health), with no fade.
- The heat-seeker's lock-on (`TARGET_FLIGHT`), the passenger's crosshair and the co-op lock-on box turn by the game
  clock (`GetTimeInMilliseconds() % 1024`). They're the same at every rate. The heat-seeker's `m_fRadius -= rotate * 20`
  is once a frame, but nothing ever sets `m_fRadius` above 0, so it stays 0 and the marker is always locked.
- The lock-on camera (`CCam::Process_AimWeapon`) turns `AIMWEAPON_TARGET_SENS` (0.1 rad) a time step towards the
  target and snaps on a mode change (`ResetStatics`). The stick's damping is `Pow(rate, time step)`. In the runs it
  reached the target's angle within a frame or two of the lock at every rate. Nothing there is counted in frames.

**Gates.** build.py matches; both exes 23343eaae1b8ec10; try-func 0 failed; `--nonmatching --link-only` and
`--nonmatching --fixes` built; check-relocation 0 bytes unexplained, 0 misaligned; count windows intact; gen-ide
--check, check-build-tools and securom --check-tool clean.
