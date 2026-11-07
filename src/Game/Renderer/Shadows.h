// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Maths/Vector.h"

class CEntity;

class CShadows
{
public:
    static void StoreShadowForPedObject(CEntity *pPed, float fDisplacementX, float fDisplacementY, float fFrontX,
                                        float fFrontY, float fSideX, float fSideY);
    static void CalcPedShadowValues(CVector UnitVecToLight, float *pShadowFrontX, float *pShadowFrontY,
                                    float *pShadowSideX, float *pShadowSideY, float *pShadowDisplacementX,
                                    float *pShadowDisplacementY);
};
