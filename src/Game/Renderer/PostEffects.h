// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

class CPostEffects
{
public:
    static RwRGBAReal m_fInfraredVisionHeatObjectCol;
    static float m_fWaterFXStartUnderWaterness;
    static void ImmediateModeRenderStatesStore();
    static void ImmediateModeRenderStatesSet();
    static void ImmediateModeRenderStatesReStore();
    static float GetWaterFXStartUnderWaterness() { return m_fWaterFXStartUnderWaterness; }
    static bool m_bHeatHazeFX;
    static bool m_bNightVision;
    static bool m_bInfraredVision;
    static int m_HeatHazeFXHourOfDayStart;
    static int m_HeatHazeFXHourOfDayEnd;
    static float m_fHeatHazeFXFadeSpeed;
    static float m_fHeatHazeFXInsideBuildingFadeSpeed;
    static bool IsVisionFXActive();
    static void FilterFX_StoreAndSetDayNightBalance();
    static void FilterFX_RestoreDayNightBalance();
    static void NightVisionSetLights();
    static void InfraredVisionSetLightsForDefaultObjects();
    static void DoScreenModeDependentInitializations();
};
