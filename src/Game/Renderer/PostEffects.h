// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

class CPostEffects
{
public:
    static RwRGBAReal m_fInfraredVisionHeatObjectCol;
    static bool IsVisionFXActive();
    static void DoScreenModeDependentInitializations();
};
