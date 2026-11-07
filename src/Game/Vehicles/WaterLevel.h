// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CVector;

class CWaterLevel
{
public:
    static bool GetWaterLevelNoWaves(float x, float y, float z, float *pWaterZ, float *pBigWaves, float *pSmallWaves);
    static bool GetWaterLevel(float fX, float fY, float fZ, float *pfWaterLevel, bool bForceResult, CVector *pVecNormal);
    static bool m_bWaterFogScript;
    static void ScriptWaterFogToggle(bool n) { m_bWaterFogScript = n; }
};
