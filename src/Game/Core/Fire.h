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
    UInt16 ScriptReferenceIndex;  // 0x02
    CVector m_vLocation;  // 0x04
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
};

extern CFireManager gFireManager;
