// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"
#include "../Maths/Vector.h"

class CEntity;

class CFire
{
public:
    UInt8 m_bActive : 1;
    UInt8 m_bCreatedByScript : 1;
    UInt8 m_bMakesNoise : 1;
    UInt8 m_bBeingExtinguished : 1;
    UInt8 m_bFirstGeneration : 1;
    UInt16 ScriptReferenceIndex;
    CVector m_vLocation;
    void Extinguish();
};

class CFireManager
{
public:
    void Init();
    void Shutdown();
    void Update();
    CFire *StartFire(CEntity *pBurningEntity, CEntity *pStartedFireEntity, float fFireSize, bool8 bExtinguishEnabled,
                     UInt32 ArgBurnTime, Int8 NumGenerationsAllowed);
    bool ExtinguishPointWithWater(CVector Coors, float Radius, float fStrength);
    CFire *FindNearestFire(const CVector &vPos, bool bCheckIfNotExtinguished, bool bCheckForEntity);
};

extern CFireManager gFireManager;
