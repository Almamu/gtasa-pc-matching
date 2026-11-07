// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CEntity;
class CVector;
struct RwTexture;

class CShadows
{
public:
    static void AddPermanentShadow(UInt8 Type, RwTexture *pTexture, CVector *pCoors, float ForwardX, float ForwardY,
                                   float SideX, float SideY, Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue,
                                   float ShadowDepth, UInt32 Duration, float TextureScale);
    static void StoreShadowForPedObject(CEntity *pPed, float fDisplacementX, float fDisplacementY, float fFrontX,
                                        float fFrontY, float fSideX, float fSideY);
};

extern RwTexture *gpBloodPoolTex;
