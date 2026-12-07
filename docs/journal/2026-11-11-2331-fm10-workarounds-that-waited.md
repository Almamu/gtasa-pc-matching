# fm10: workarounds whose reason has gone (sa_modern#1169, sa_modern#1668, sa_modern#791)

## Done

- `CClouds::VolumetricClouds_Create` (715f40): the three position shifts call
  `CGeneral::GetRandomNumberInRange(-randomPositionShift, randomPositionShift)` as Android does. General.h's int32
  overload has had Android's body since #40, which is what the original's code here is, so the hand-written blocks
  (tagged sa_modern#798, described in sa_modern#1169) go. sa_modern#798's tag on the member-by-member copy of `pos` stays: Android's
  `pos = ms_vc.pos[i];` is still 771 bytes off.
- `CPlane::DoPlaneGenerationAndRemoval` (6cd2f0): its tag (sa_modern#1668) said it matched only with `FindPlaneCreationCoors`'s
  draft compiled ahead of it. That function (6cd090) matches now, so the tag goes.
- Heli.cpp's `SetVector` helper was Android's `CVector::Set`, kept out of Vector.h for sa_modern#693's registers. Vector.h has
  `Set` now, and `CHeli::InitHelis` (6c4560) and `AddHeliSearchLight` (6c45b0) match with Android's calls. InitHelis's
  two loops keep their sa_modern#791 tag: Android's one loop is 6 bytes off at +1.

## Learned

- docs/symptoms/2026-11-11-2331-a-workaround-that-waited-on-a-header-can-go-once-the-header-has-it.md.
