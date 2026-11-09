# A getter on a call's result makes cl make the call first

Family: order

**Symptom:** `m_vecMoveSpeed.Magnitude() <= FindPlayerVehicle(-1, false)->m_vecMoveSpeed.Magnitude()`: the original
calls FindPlayerVehicle first, keeps the result in ebp, then takes this car's speed and then the player's. cl takes
this car's speed first and calls FindPlayerVehicle in between (`mov ecx, eax; add esp, 8; add ecx, 44h`). Swapping the
compare calls it first but then takes its speed first too.

**Try:** read the member through the inline getter on the call's result: `FindPlayerVehicle(-1,
false)->GetMoveSpeed().Magnitude()`. That gave the original's order (and its `lea ecx, [eax+44h]` in the next test) in
`CAutomobile::VehicleDamage` (6a7650, #273).
