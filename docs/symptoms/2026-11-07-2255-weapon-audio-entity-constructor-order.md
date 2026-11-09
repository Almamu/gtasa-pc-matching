# CAEWeaponAudioEntity's constructor stores in an order of its own

Family: order

**Symptom:** an inlined `CAEWeaponAudioEntity` constructor (in `CPed::CPed`, `5e8030`, #23) stores its members
`84, 88, 8c, 9c, 7e, 90, 7c, 7d, 94, 98`, where Android's initialiser list and body give declaration order then the three
bytes. The out-of-line `CAEWeaponAudioEntity::CAEWeaponAudioEntity` (`507560`) and
`CAEPedWeaponAudioEntity::CAEPedWeaponAudioEntity` (`5de990`) have the same order.

**Try:** body assignments in that order (`m_nLastFlameThrowerFireTimeMs`, `m_nLastSprayCanFireTimeMs`,
`m_nLastFireExtFireTimeMs`, `m_pFlameThrowerIdleGasLoopSound`, `m_nLastWeaponPlaneFrequencyIndex`,
`m_nLastMiniGunFireTimeMs`, `m_bMiniGunSpinActive`, `m_bMiniGunFireActive`, `m_nLastChainsawEventTimeMs`,
`m_nLastGunFireTimeMs`), as `AEWeaponAudioEntity.h` now has them: `CPed::CPed` matched with it. An initialiser list can't
give it, as `cl` emits those in declaration order.
