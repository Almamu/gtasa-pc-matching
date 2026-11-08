# PC's plane code differs from Android's in places

Family: game

**Symptom:** Android's `Planes.cpp` gives the wrong instructions in these places; the asm shows how PC does them (#279):
- `CPlane::ProcessControlInputs` (`6cadd0`) has no touch or keyboard code: roll and pitch follow the mouse when
  `CCamera::m_bUseMouse3rdPerson && CVehicle::m_bEnableMouseFlying` (with `CVehicle::m_nLastControlInput` as the cars'
  code uses it, constants 0.0015, 0.15 and 0.99 in `.rdata` after `PLANE_RETRACT_GEAR_RATE`), yaw follows
  `GetLookLeft`/`GetLookRight` except on the Skimmer (539), the landing gear toggles on `ShockButtonRJustDown()` (no ground
  test), and the Harrier's nozzles follow `GetCarGunUpDown()` past 10, `HARRIER_NOZZLE_ROTATERATE / 128`.
- `ProcessFlyingCarStuff` (`6cb7c0`): the wave counter's range is `(1.0f - VAR, 1.0 + VAR)`, a double constant; the
  three damage-bounce multipliers are `+10.0f` and each of the three cases ends in `if (nComp == 19) += else -=`;
  statuses are tested PLAYER, PLAYER_REMOTE, PHYSICS in that order; the ceiling cut is `m_fThrottleControl -
  HeightAboveCeiling(...) / 25.0f`; the engine step is `* GetTimeStep() * PLANE_ROC_PROP_SPEED`; the hover test is `> 0.0`
  (double) and `nNoOfContactWheels >= 4`.
- `PreRender` (`6c94a0`): the Stuntplane/Andromada gear (519/577) uses `HARRIER_UNDERCARRIGE_ANGLE_F2` (`871938`), the
  status test is `<= STATUS_PHYSICS`, the gear-axis test is `> -1` and the second gear's `> 0.0` (double), the skirt's
  height term is `1.0f - (z - wheelZ) / (m_wheelScale * 0.5f)`, and the flaps' shift is `(1 - mult) * maxY * dist`.
- `DoPlaneGenerationAndRemoval` (`6cd2f0`) tests `CGame::currArea` first, `< 5`, `> 3`, `< 2 && > 4`, `< 1`, and picks the
  big plane with a `switch (rand & 1)`.

**Try:** write them as listed. The label `modelID` at `c1cad8` is `CPlane::GenPlane_ModelIndex`.
