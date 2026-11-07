// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

class CPostEffects
{
public:
    static RwRGBAReal m_fInfraredVisionHeatObjectCol;
    static bool m_bNightVision;
    static bool m_bInfraredVision;
    static bool IsVisionFXActive();
};
