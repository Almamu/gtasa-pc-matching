// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include "../Core/dma.h"

class CPhysical;
class CShadowCamera;

class CRealTimeShadow
{
public:
    CPhysical *m_pPhysical;  // 0x00
    bool8 m_usedThisFrame;  // 0x04
    int8 m_fadeVal;  // 0x05
    RwTexture *GetShadowRwTexture();
    RwFrame *SetLightProperties(float Azimuth, float Elevation, bool bUpdateCamera);
    void DrawBorderAroundTexture(const RwRGBA &borderColor);
    CShadowCamera *GetShadowCamera();
};

class CRealTimeShadowManager
{
public:
    void DoShadowThisFrame(CPhysical *pPhysical);
};

extern CRealTimeShadowManager g_realTimeShadowMan;
