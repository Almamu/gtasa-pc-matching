// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEWeaponAudioEntity.h"

class CPhysical;

class CAEGlobalWeaponAudioEntity : public CAEWeaponAudioEntity
{
    CPhysical *m_pGunFirePhysical;
    int8 m_nLastMissileFrequencyIndex;

public:
    CAEGlobalWeaponAudioEntity();
    ~CAEGlobalWeaponAudioEntity();
    void AddAudioEvent(tAudioEvent AudioEvent, eWeaponType WeaponType, CPhysical *pParentPhysical);
    void ServiceAmbientGunFire();
};
