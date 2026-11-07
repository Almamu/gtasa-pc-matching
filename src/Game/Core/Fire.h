// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"
#include "../Maths/Vector.h"

class CEntity;
class CFire;

class CFireManager
{
public:
    void Init();
    void Shutdown();
    void Update();
    CFire *StartFire(CVector vecLocation, float fFireSize, bool8 bExtinguishEnabled, CEntity *pStartedFireEntity,
                     UInt32 ArgBurnTime, Int8 NumGenerationsAllowed, Bool8 bReportFire);
    CFire *StartFire(CEntity *pBurningEntity, CEntity *pStartedFireEntity, float fFireSize, bool8 bExtinguishEnabled,
                     UInt32 ArgBurnTime, Int8 NumGenerationsAllowed);
    bool ExtinguishPointWithWater(CVector Coors, float Radius, float fStrength);
};

extern CFireManager gFireManager;
