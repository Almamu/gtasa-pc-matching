# 2026-12-05: the drunk camera's sway and the camera shake on the game clock (GTA_FIXES, fpsM, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956. The maintainer's repro (sa_modern#4956, 2026-12-05): uncapped, in "Cleaning the Hood" (SWEET1B), the
scripted scene with the dope pusher has a camera shake that is far too fast. The reference for these fixes is 25 fps.

**Which shake.** SWEET1B's script (main.scm's mission 14, disassembled) has no `SHAKE_CAM` and no
`CAMERA_SET_SHAKE_SIMULATION_SIMPLE`, and its two .cut cutscenes (SWEET1B, SWEET1C) run on the cutscene camera, which
has no shake of its own. The scripted scene (0x16ef-0x1d99) puts the camera on `SET_FIXED_CAMERA_POSITION 2285 -1645
14.09` and sets `SET_PLAYER_DRUNKENNESS $PLAYER 100`; at its end it sets the drunkenness back to 0. So the "shake" is
the drunk camera: the end of `CCamera::Process`, where it builds `m_cameraMatrix`, moves the camera's source, up and
front round a circle by `CMBlur::Drunkness` (the drunkenness / 255) at the angle `DrunkRotation`, and adds 5 degrees
to it every frame.

**Measured.** The headless i386 null-renderer port with the scene hook and a scratch test block (not committed): the
scene's fixed camera at Grove Street, CJ standing, the drunkenness set to 100 at 1 s as the script does. Frames of
exactly 1000/R ms of game time; uncapped on the real clock. The sway is counted as the camera's height crossing its
rest height (two crossings a turn) over 2-6 s; "fade" is a fading drunkenness (`m_bFadeDrunkenness`, as a mission's
cleanup sets it) from 100 to 0. The shake is `CamShake(1.0)` at the camera (the game's own follow camera): how many
times a second the camera jumps more than 2 cm, its RMS offset over the first 0.5 s and when it stops.

| rate | PC: sway turns/s | PC: fade | PC: shake jumps/s | fix: sway turns/s | fix: fade | fix: shake jumps/s |
| --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 0.38 | 4.00 s | 24 | 0.38 | 4.00 s | 24 |
| 30 fps | 0.50 | 3.33 s | 28 | 0.38 | 4.00 s | 22 |
| 60 fps | 0.88 | 1.67 s | 58 | 0.38 | 4.00 s | 26 |
| 140 fps | 2.00 | 0.72 s | 138 | 0.38 | 3.98 s | 26 |
| 300 fps | 4.12 | 0.33 s | 298 | 0.38 | 3.98 s | 26 |
| uncapped (~1,900-3,400 fps) | 26.5 | 0.05 s | 3,426 | 0.38 | 3.96 s | 26 |

(25 fps's 5 degrees a frame is a turn in 2.9 s.) The sway's size (0.0078 m of height at drunkenness 100) and the
shake's size (0.21-0.26 m RMS) and length (1.15-1.21 s) are the same at every rate, on PC and fixed: the shake's
strength is already on the game clock (`m_uiCamShakeStart`, 0.00028 a ms).

**The change.** Under `#if defined(GTA_FIXES)`, PC's code in `#else`:
- `CCamera::Process`: `DrunkRotation += DRUNK_ROTATION_PER_TIME_STEP (2.5) * time step`, PC's 5 degrees
  a frame at 25 fps (2.0 of time step).
- the same function's shake: the random offset is drawn again only on a frame that starts a new 40 ms of the game
  clock (`CAM_SHAKE_FRAME_MS`), and kept until then.
- `CPlayerPed::ProcessControl`: a fading drunkenness loses 1 for every 40 ms of the game clock the frame starts
  (`DRUNK_FADE_FRAME_MS`), not 1 a frame.
At 25 fps every frame is 2.0 of time step and starts one new 40 ms, so nothing changes there.

**Checked and left alone.**
- `CHandShaker::Process`, the hand-held shake of the idle camera (`CIdleCam::FinaliseIdleCamera`) and the DW cinema
  cameras (`Finalise_DW_CineyCams`), adds its random kick to the velocity once a frame with no time step, and its
  twitch chance (`twitchFreq` times the frame's share of 33 ms) is per frame too, so it should also shake faster at
  high rates. It isn't this scene's: `CAMERA_SET_SHAKE_SIMULATION_SIMPLE`'s `ProcessShake` computes the shaken front
  and never stores it, so a script's hand shake shows nothing on PC, and SWEET1B doesn't use it. Left for a follow-up.
- `CPad::SetDrunkInputDelay` (the drunk driving pad delay) is a buffer of frames; SWEET1B doesn't set it.

**Gates.** build.py matches; try-func 0 failed; `--nonmatching --fixes` and `--nonmatching --link-only` built;
check-relocation 0 bytes unexplained (2 .rsrc values, as on main); count windows intact; securom --check-tool byte for
byte (204 of 204).
