# 2026-12-05: a monster truck's wheels push and damage a car under them the same at every frame rate (GTA_FIXES, fpsK, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956: item J4 of fpsJ's static audit (the list is on sa_modern#4956). The reference for these fixes is
25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed): on LS airport's south runway (1500, -2593.5)
an Admiral parked and left to settle for 3 s, then a Monster, CJ driving it with no input, dropped onto it from 3 m.
The Admiral's height, health and up vector logged every frame for 6 s. The rate is held by `$GTASA_SCENE_FPS`;
uncapped is the headless i386 port's own rate (about 1,700 fps). "Pressed" is the Admiral's lowest point under where
it stood:

| rate | PC: pressed | PC: Admiral at 6 s | fix: pressed | fix: Admiral at 6 s |
| --- | --- | --- | --- | --- |
| 25 fps | 0.32 m | upright, health 1000 | 0.31 m | upright, health 999 |
| 30 fps | 0.29 | upright, 1000 | 0.29 | upright, 1000 |
| 60 fps | 0.31 | upright, 1000 | 0.31 | upright, 1000 |
| 140 fps | 0.15 | upright, 1000 | 0.15 | upright, 1000 |
| 300 fps | thrown 1.8 m up | on its roof, burnt out (0) | 0.13 | upright, 1000 |
| uncapped | tipped onto its side | wrecked (978 to 4 in 1.5 s) | 0.12 | upright, 1000 |

At 300 fps the Monster's wheels threw the Admiral up and over onto its roof (its health 1000 to 929 from the wheels,
then the rest as an upturned car burns); uncapped they tipped it half onto its side and took its health down from 978
to 4 in 1.5 s. The runs aren't bit-for-bit repeatable (the port's clock), hence 25 fps's health of 999 in one run.
The 0.15 m pressed from 140 fps rather than 0.3 is in the landing, in both columns; not followed here.

fpsJ measured the Admiral pressed 0.88 m down from 140 fps, also with these changes. That was the test, not the game:
its Admiral, teleported into place every frame for half a second, was left asleep 0.56 m up in the air at 140 fps and
above (an abandoned car with no speed goes static in `CAutomobile::ProcessControl`), and fell when the Monster woke it.
Here the Admiral is pushed down once after the teleports and is standing on its wheels before the drop.

**Cause.** `CMonsterTruck::ProcessSuspension`, for each wheel standing on a vehicle, calls the vehicle's
`VehicleDamage` with `(1 - ratio) * m_fMass * MONSTER_TRUCK_WHEEL_DAMAGE_MULT` when the wheel is pressed past half
its travel, and pushes the vehicle with `MONSTER_TRUCK_WHEEL_FORCE_MULT` times its mass, both every frame with no time
step. Gravity and the suspension are per time step, so the faster the frame rate, the harder the car is pushed and the
more damage it takes.

**The change.** Under `#if defined(GTA_FIXES)`: the push is per time step, times the time step and
`MONSTER_TRUCK_WHEEL_FORCE_PER_TIME_STEP` (0.5, PC's push a 25 fps frame of 2.0 of time step). The damage isn't
scaled: `VehicleDamage` ignores a damage under its threshold (25), so a smaller one each frame
would never count at high rates. It keeps PC's size and is dealt only on a frame that starts a new 40 ms (25 fps's
frame), as sa_modern#5000's area weapons fire. At 25 fps nothing changes.
