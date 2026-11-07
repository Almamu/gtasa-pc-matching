// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CEntity;
class CVector;

class CCoronas
{
public:
    static float LightsMult;
    static void RegisterCorona(UInt32 ID, CEntity *pAttachedToEntity, UInt8 R, UInt8 G, UInt8 B, UInt8 Intensity,
                               const CVector &Coors, float Size, float Range, UInt8 CoronaType, UInt8 FlareType,
                               UInt8 ReflType, UInt8 LOSCheck, UInt8 UsesTrails, float fNormalAngle, bool bNeonFade,
                               float ArgPullTowardsCam, bool bFullBrightAtStart, float FadeSpeed, bool bOnlyFromBelow,
                               bool bWhiteCore);
    static void UpdateCoronaCoors(UInt32 ID, const CVector &Coors, float Range, float fNormalAngle);
};
