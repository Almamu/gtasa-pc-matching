// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

class CPostEffects
{
public:
    static RwRGBAReal m_fInfraredVisionHeatObjectCol;
    static bool IsVisionFXActive();
    static bool m_bNightVision;
    static bool m_bInfraredVision;
    static void FilterFX_StoreAndSetDayNightBalance();
    static void FilterFX_RestoreDayNightBalance();
    static void NightVisionSetLights();
    static void InfraredVisionSetLightsForDefaultObjects();
};
