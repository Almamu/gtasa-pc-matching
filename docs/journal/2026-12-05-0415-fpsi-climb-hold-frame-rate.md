# 2026-12-05: CJ no longer dies grabbing a wall at high frame rates (GTA_FIXES, fpsI, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956 (rows 4 and 5: CJ dies at random climbing a wall or fence, the "fence glitch"). The
reference for these fixes is 25 fps.

**Measured.** A scratch test block on fpsF's scene-hook kit (not committed), on the headless null-renderer Linux port:
the "Los Sepulcros" save, CJ moved to the main map (area 0), each rate held by a fixed game time a frame and a real-time
cap. The block scans for climbable edges with `CTaskSimpleClimb::TestForClimb` (buildings and objects, walls of 0.5 to
8 m, fences, objects), then puts CJ in front of each one and climbs it with the jump held or tapped, standing or after a
3 m run-up, logging the climb's states, every fall damage event and the landing speed that caused it.

Most climbs behave the same at every rate. The deaths come from one case: a wall about 2 m high (1.95 m, near Grove
Street at 2478, -1630) reached with a run-up, where CJ grabs the top in the air (`CLIMB_GRAB`) instead of pulling
straight up. Fifteen tries at run-up distances from 1.0 to 3.2 m:

| rate | PC: grabs | PC: deaths | PC: damage a frame while hanging | fix: grabs | fix: deaths |
| --- | --- | --- | --- | --- | --- |
| 25 fps | 4 | 0 | none | 4 | 0 |
| 30 fps | 5 | 0 | none | 5 | 0 |
| 60 fps | 7 | 0 | none | 7 | 0 |
| 140 fps | 7 | 7 | 114 | 7 | 0 |
| 300 fps | 9 | 9 | 500 (the deadly landing) | 9 | 0 |
| 1000 fps | 2 | 4 | 500 | 8 | 0 |
| uncapped (~1,700 fps) | 2 | 4 | 500 | 8 | 0 |

(At 1000 fps and uncapped, PC's other two deaths are the tries after a death, which start at the hospital.) An earlier
sweep found deaths from 100 fps (8 of 15). With the jump tapped instead of held, the same wall killed CJ at 140 and
300 fps and not at 30, 60, 1000 or 3000, depending on where the taps put him.

**Cause.** `CTaskSimpleClimb::ProcessPed` holds the ped at the hold position. Near it (within 0.32 m) it sets his speed
to the gap over the time step, so he moves the whole gap in one frame. For a grab at a wall about 2 m high the hold
position lies about 0.1 m in the ground, so he never gets there: the ground stops him every frame, and
`CPed::ProcessEntityCollision` takes that speed for a landing (`FALL_HURT_SPEED_V`, -0.25 a time step, 400 a unit
past it; 500 below -0.6). At 25 fps the speed is the gap over 2.0, about -0.05, too slow to hurt; at 140 fps it is
-0.54, 114 health a frame, and from 300 fps -1.15 or more, the deadly landing on every frame. The first frame of the grab
also lands hard sideways (0.68 a time step at 140 fps, 1.66 at 300).

**The change.** Under `#if defined(GTA_FIXES)`, the near speed is the gap over `CLIMB_HOLD_TIME_STEP` (2.0, PC's 25 fps
frame in time steps) when the time step is shorter than that: 25 fps's speed, so each frame closes the time step's share
of what a 25 fps frame closes. At 25 fps and below nothing changes. CJ now hangs on the wall at every rate as at 25 fps
and is never hurt.

**Not real.**
- Row 15 (aim drift): mouse movement injected each frame, 300 counts a second across and 40 up and down, and none.
  The pistol, the M4 (camera mode 53) and the sniper (mode 7) at 30, 60, 140, 300, 1000 and 3000 fps all show no drift
  standing, aiming while walking, or after the mouse stops. The same counts turn the camera the same angle at every rate
  (600 counts: 3.0019 rad with the pistol), and out and back returns to the start within one count. The camera adds the
  mouse delta times the sensitivity to its angles with no time step; the only per-frame term near it is the sniper
  camera's script bump (`DoCamBump`).
- Row 5 (Da Nang Thang's railing): the freighter (WUZI5's ship) scanned at 30 and 300 fps, 49 edges, jump held, tapped
  and with a run-up. The vaults over the rail cost 20 health at both rates and nobody died.
- Left as found: 1.5 m walls climb from 140 fps that CJ stops at at 30 and 60 (standing, jump held), and running off an
  8 m ledge costs 5 health at 30 and 60 fps, none at 300.
