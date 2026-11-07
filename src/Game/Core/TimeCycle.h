// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"

class CTimeCycle
{
public:
    static int32 m_CurrentStoredValue;
    static float m_fShadowFrontX[16];
    static float m_fShadowFrontY[16];
    static float m_fShadowSideX[16];
    static float m_fShadowSideY[16];
    static float m_fShadowDisplacementX[16];
    static float m_fShadowDisplacementY[16];
};
