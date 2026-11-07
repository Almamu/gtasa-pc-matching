# CAutomobile is 0x988 bytes, CPlane 0xa04 and CHeli 0xa18

Family: classes

**Symptom:** a `new` of a vehicle pushes a size other than `sizeof` of the partial class, or the vehicle pool's divide
(`06572EC3h`, `sar edx, 6`) doesn't come out for `sizeof(CHeli)`.

**Try:** `CRemote::GivePlayerRemoteControlledCar` (45ab10) passes `CVehicle::operator new` 0xa18 for a `CHeli`, 0xa04 for
a `CPlane` and 0x988 for a `CAutomobile`, so `Automobile.h` pads to 0x988 and `Heli.h` and `Planes.h` add 0x90 and 0x7c
on top. In the same code: `CVehicle::m_nVehicleFlags` has Android's 60 bits (0x428 to 0x42f, `bEngineBroken` is bit 1 of
0x42d), `VehicleCreatedBy` is at 0x4a4, `AutoPilot` (0x98 bytes) at 0x390 with `Mission` at +0x2a and `CruiseSpeed` at
+0x40, and `CPlayerInfo::pRemoteVehicle` is at 0xb0 with `TimeOfRemoteVehicleExplosion` at 0xe0, as Android's order gives.
