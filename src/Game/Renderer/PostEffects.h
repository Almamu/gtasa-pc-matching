// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

class CPostEffects
{
public:
    static RwRGBAReal m_fInfraredVisionHeatObjectCol;
    static int m_HeatHazeFXHourOfDayStart;
    static int m_HeatHazeFXHourOfDayEnd;
    static float m_fHeatHazeFXFadeSpeed;
    static float m_fHeatHazeFXInsideBuildingFadeSpeed;
    static bool IsVisionFXActive();
};
