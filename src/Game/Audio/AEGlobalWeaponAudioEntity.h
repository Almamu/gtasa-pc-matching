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
    virtual void UpdateParameters(CAESound *pSound, Int16 PlayTime);
    void ServiceAmbientGunFire();

private:
    void ProjectileFire(eWeaponType WeaponType, CPhysical *pParentPhysical, tAudioEvent AudioEvent);
    void PickAmbientGunFire(Int32 &GunShots, eWeaponType &Weapon, Int32 &Delay);
};
