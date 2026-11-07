// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

class CEntity;

class CShadows
{
public:
    static void StoreShadowForPedObject(CEntity *pPed, float fDisplacementX, float fDisplacementY, float fFrontX,
                                        float fFrontY, float fSideX, float fSideY);
};

extern RwTexture *gpShadowExplosionTex;
