// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Placeable.h"
#include "../Maths/Vector.h"
#include "dma.h"

class CCamera : public CPlaceable
{
public:
    uint8 _pad18[0xd8];  // 0x18: not declared yet
    float LODDistMultiplier;  // 0xf0
    Bool8 Get_Just_Switched_Status();
    bool IsSphereVisible(const CVector &Centre, float Radius);
};

extern CCamera TheCamera;
