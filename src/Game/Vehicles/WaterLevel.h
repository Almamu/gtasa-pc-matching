// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CVector;

class CWaterLevel
{
public:
    static bool GetWaterLevel(float fX, float fY, float fZ, float *pfWaterLevel, bool bForceResult, CVector *pVecNormal);
};
