# 2026-11-12: the replay matrices through the plain getter, the free-fall bomb as Android's (fm13)

**Done**
- sa_modern#1066: `CPacketVehicleUpdate::Extract` (45ba90) and `CReplay::ProcessPedUpdate` (45ca70) copy the old matrix as
  `CMatrix OldMatrix(pVehicle->GetMatrix())` / `(pPed->GetMatrix())`, without the const casts. Both match on current main.
- sa_modern#1161: `CVehicle::PossiblyDropFreeFallBombForPlayer` (6e07e0) is Android's text, matching.

**Learned**
- docs/symptoms/2026-11-11-2331, updated: a tag's natural form can come right on a later main with no named cause.
  Retried on current main and still off: sa_modern#1153 (4 bytes), sa_modern#1163's loop forms (commented), sa_modern#1227 (16), sa_modern#1590 (2),
  sa_modern#1640 (4), sa_modern#1678 (12), sa_modern#1689 (Android's rand test), sa_modern#1712 (15), sa_modern#1814 (41), sa_modern#1212's first overload (3), and the
  bare DotProduct calls of sa_modern#1092, sa_modern#1719, sa_modern#1763, sa_modern#1776, sa_modern#1782, sa_modern#1829 and sa_modern#1188's sum, all as their issues say.

**Left**
- `FireHeatSeakingMissile` (6e05c0), which sa_modern#1161 names as the same family, is a Vehicle.cpp draft (zsrv's area): not tried.
