// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Placeable.h"
#include "dma.h"

class CCamera : public CPlaceable
{
public:
    uint8 _pad18[0xd8];  // 0x18: not declared yet
    float LODDistMultiplier;  // 0xf0
    float GenerationDistMultiplier;  // 0xf4
    bool IsSphereVisible(const CVector &Center, float Radius);
    Bool8 Get_Just_Switched_Status();
};

extern CCamera TheCamera;
