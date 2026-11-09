# The fragile collide-response function flips with declarations in any header it includes

Family: tools

**Symptom:** `build.py` ends in 4 bytes differing at file offsets `0xc1bd4`..`0xc1bda` (`4c27d4`,
`CEventHandler::ComputePotentialPedCollideResponse`: `mov ebp, [esp+14h]` and `mov edi, [esp+34h]` swapped), after
adding a plain member function declaration to `CVehicle` (`InflictDamage`) or one static to `CWeapon`
(`FindNearestTargetEntityWithScreenCoors`), not only task headers. Moving the declaration to the end of the class didn't
help, and neither did `Camera.h` or `PedIntelligence.h` changes, which weren't the cause.

**Try:** add every declaration the rest of your work needs, then rebuild: the same `InflictDamage` matched once
`origin/main` was merged, and four more `CWeapon` declarations (`FireSniper`, `FireM16_1stPerson`, `DoDoomAiming`,
`DoDriveByAutoAiming`) brought the full build back to `matches` with `FindNearestTargetEntityWithScreenCoors` still in
(#39, Weapon.cpp part 2). It behaves like a count or hash of what EventHandler.cpp sees, not like any one name.

Adding Android's one-line getter `cTransmission::GetGearMaxVel` to `Transmission.h` flipped it too, at the end of the
class or in Android's place, and so did a second getter alongside it. Making the private `m_GearRatio` public and reading
`m_GearRatio[Gear].fMaxVelocity` in the one caller (`CAEVehicleAudioEntity::ProcessPlayerVehicleEngine`, #137) adds no
declaration and kept it matching.
