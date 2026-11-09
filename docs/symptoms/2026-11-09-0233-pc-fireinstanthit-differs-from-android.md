# PC's FireInstantHit differs from Android's

Family: game

**Symptom:** writing `CWeapon::FireInstantHit` (`73fb10`, #39) from Android's source, the control flow and calls don't
line up in a few places.

**Try:** what PC's version has, all matched: the IK test is nested, `else if (pThisPed && (pTargetEnt || pTargetPosn)) {
if (reached || bCrossHairGun) { ... } }`, so a ped with a target that hasn't reached it skips every other branch; a target
that isn't a ped aims at `GetPosition()` with no tapped-gas-tank test; every `ProcessLineOfSight` is `CWeapon`'s, inlined
with its `CBirds::HandleGunShot` and `CShadows::GunShotSetsOilOnFire` calls (define `FireInstantHit` after it); the drive-by
`bDoVehicles` tests the plane before the heli; the pellet count is `n = SHOTGUN_NUM_PELLETS; if (SPAS) n = SPAS_NUM_PELLETS;`,
not a ternary; each gun-shell case sets the offset before the size; and both clamps put the constant first,
`MAX(0.01f, Magnitude())` and `MIN(0.33f, Magnitude())`. The `fGunShellSize > 0.0f` test is threaded away by `cl` itself
(see the 2026-11-07 switch-threading file). Android's `0.3f * MIN(...) / 0.33f` folds into one multiply by `0.3/0.33`, and
`fAccuracy *= fPlayerAimScale * counter` comes out as `fmul [counter]; fmul [fPlayerAimScale]`, both as in the original.
