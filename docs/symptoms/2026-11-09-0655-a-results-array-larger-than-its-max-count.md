# A FindObjectsInRange results array is larger than the count passed

Family: locals

**Symptom:** everything matches but the frame, which is 4 or 8 bytes bigger in the original (`sub esp, 50h` against `48h`,
or `94h` against `90h`), with the results array the last thing in it.

**Try:** size the array from the frame, not from the `MaxNum` argument: `CPlayerPed::KeepAreaAroundPlayerClear` (`60c1e0`)
passes 6 to `CWorld::FindObjectsInRange` but has Android's `CEntity *ppResults[8]`, and `FindWeaponLockOnTarget` (`60dc50`)
passes 15 with a `ppResults[16]`.
