// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEBasicDefinitions.h"
#include "../Core/dma.h"
#include "../Weapons/WeaponInfo.h"

class CPhysical;
class CVector;

class CAudioEngine
{
public:
    void ReportFrontendAudioEvent(tAudioEvent AudioEvent, float fVolumeOffsetdB, float fFrequencyScaling);
    void ReportWaterSplash(CPhysical *pPhysical, float fForcedVolumeOffsetdB, Bool8 bForceSplash);
    void ReportWaterSplash(CVector vPosition, float fForcedVolumeOffsetdB);
    void ReportWeaponEvent(tAudioEvent AudioEvent, eWeaponType WeaponType, CPhysical *pParentPhysical);
};

extern "C" CAudioEngine AudioEngine;
