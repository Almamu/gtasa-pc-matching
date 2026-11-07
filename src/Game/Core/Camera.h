// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Placeable.h"
#include "dma.h"

class CCamera : public CPlaceable
{
public:
    uint8 _pad18[0xcc];  // 0x18: the members before DistanceToWater, not declared yet
    float DistanceToWater;  // 0xe4
    float HeightOfNearestWater;  // 0xe8
    uint8 _padec[0x4];  // 0xec: not declared yet
    float LODDistMultiplier;  // 0xf0
    Bool8 Get_Just_Switched_Status();
};

extern CCamera TheCamera;
