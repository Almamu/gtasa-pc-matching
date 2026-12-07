# 2026-12-04: CJ picks crates up without being thrown about at high frame rates (GTA_FIXES, fpsE, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956 (row 24, "Home Invasion": CJ launched picking up crates; its noise meter is GUNS1's own and
is on sa_modern#5055). The reference for these fixes is 25 fps.

**Game code or script.** GUNS1 (main.scm) makes its crates with `CREATE_OBJECT` (DB_AMMO), then `SET_OBJECT_AS_STEALABLE`,
`SET_OBJECT_COLLISION` and `SET_OBJECT_DYNAMIC`, and only waits for `IS_CHAR_HOLDING_OBJECT`. The pick-up is the game's:
`CPlayerInfo::Process` finds a stealable object in front of CJ when the enter-vehicle button is pressed and gives him
`CTaskComplexGoPickUpEntity` (walk to the crate, turn to it, `CTaskSimplePickUpEntity`, then hold it).

**Measured.** A scratch test block on `scene-hook.patch` (not committed): the Colonel's house (area 8), a DB_AMMO made at
GUNS1's first crate (2809, -1168) as `CREATE_OBJECT` and GUNS1 make it, CJ 1.3 m south of it facing it, and the
enter-vehicle button pressed for one frame. CJ's speed (`m_vecMoveSpeed`) and height logged for 5 s. The rate is held
by `$GTASA_SCENE_FPS`; uncapped is the headless i386 port's own rate (about 6,000 fps in the interior).

| rate | PC: CJ's fastest | PC: thrown up | fix: CJ's fastest | fix: thrown up |
| --- | --- | --- | --- | --- |
| 25 fps | 1.7 m/s | no | 1.7 m/s | no |
| 30 fps | 1.8 | no | 1.8 | no |
| 60 fps | 1.8 | no | 1.8 | no |
| 140 fps | 9.9 | no | 1.8 | no |
| 300 fps | 48 | no | 1.6 | no |
| 600 fps | 189 | no | 1.6 | no |
| 1000 fps | 796 | no | 1.6 | no |
| uncapped | 6,065 | 1.45 m, landing 0.36 m up | 1.6 | no |

At 1000 fps CJ jumps 0.74 m back and forth across his target every frame (a 0.37 m gap); uncapped each frame's jump
is three times the last one's until a collision throws him up into the air. He picks the crate up at every rate.

**Cause.** `CTaskSimpleHoldEntity::ProcessPed`, while the pick-up animation hasn't reached its attach time, slides CJ
to his spot by the crate: it adds `gap / time step * DEFAULT_PICKUP_SLIDE_SPEED` (0.1) to `m_extractedVelocity`. That
is the distance the animation moves the ped this frame (`CPed::CalculateNewVelocity` divides it by the time step into
`m_vecCurrentVelocity`), not a speed, so each frame CJ moves the gap times 0.1 over the time step: 5% of it at 25
fps, 60% at 300, more than all of it above 500 fps (he overshoots) and more than twice it above 1000 fps, where every
frame's overshoot is bigger than the last.

**The change.** Under `#if defined(GTA_FIXES)`: the slide is 25 fps's distance a frame (the gap times 0.1 over
`PICKUP_SLIDE_TIME_STEP`, 2.0, PC's 25 fps frame in time steps) times this time step's share of a frame, the time step
over 2.0. So CJ closes 5% of the gap every 40 ms at any rate, and at 25 fps nothing changes.

Left as found: from 300 fps CJ has the crate in his hands about 0.6 s sooner (1.8 s against 2.4 at 25 fps), the same
with or without the change; that's the walk-up and turn before the slide, not followed here.
