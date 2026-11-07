// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include "../Core/dma.h"

class CEntity;
class CPhysical;
class CVector;

class CShadows
{
public:
    static bool StoreRealTimeShadow(CPhysical *pPhysical, float ShadowDisplacementX, float ShadowDisplacementY,
                                    float ShadowFrontX, float ShadowFrontY, float ShadowSideX, float ShadowSideY);
    static void StoreShadowForPedObject(CEntity *pPed, float fDisplacementX, float fDisplacementY, float fFrontX,
                                        float fFrontY, float fSideX, float fSideY);
    static bool StoreStaticShadow(UInt32 ID, UInt8 Type, RwTexture *pTexture, CVector *pCoors, float ForwardX,
                                  float ForwardY, float SideX, float SideY, Int16 Brightness, UInt8 Red, UInt8 Green,
                                  UInt8 Blue, float ShadowDepth, float TextureScale, float MaxDist, bool bFromTree,
                                  float Margin);
};
