// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

#include "../Core/dma.h"

class CPostEffects
{
public:
    static RwRGBAReal m_fInfraredVisionHeatObjectCol;
    static float m_fWaterFXStartUnderWaterness;
    static void ImmediateModeRenderStatesStore();
    static void ImmediateModeRenderStatesSet();
    static void ImmediateModeRenderStatesReStore();
    static float GetWaterFXStartUnderWaterness() { return m_fWaterFXStartUnderWaterness; }
    static bool m_bNightVision;
    static bool m_bInfraredVision;
    static int m_HeatHazeFXHourOfDayStart;
    static int m_HeatHazeFXHourOfDayEnd;
    static float m_fHeatHazeFXFadeSpeed;
    static float m_fHeatHazeFXInsideBuildingFadeSpeed;
    static bool IsVisionFXActive();
    struct imf
    {
        RwReal screenZ;
        RwReal recipCameraZ;
        RwRaster *pRasterDrawBuffer;
        Int32 sizeDrawBufferX;
        Int32 sizeDrawBufferY;
        RwReal fFrontBufferU1;
        RwReal fFrontBufferV1;
        RwReal fFrontBufferU2;
        RwReal fFrontBufferV2;
        RwIm2DVertex triangle[3];
        RwReal uMinTri;
        RwReal uMaxTri;
        RwReal vMinTri;
        RwReal vMaxTri;
        RwIm2DVertex quad[6];
        RwBlendFunction blendSrc;  // 0x130
        RwBlendFunction blendDst;
        RwBool bFog;
        RwCullMode cullMode;
        RwBool bZTest;
        RwBool bZWrite;
        RwShadeMode shadeMode;
        RwBool bVertexAlpha;
        RwTextureAddressMode textureAddress;
        RwTextureFilterMode textureFilter;
    };
    static imf ms_imf;  // c40150
    static void FilterFX_StoreAndSetDayNightBalance();
    static void FilterFX_RestoreDayNightBalance();
    static void NightVisionSetLights();
    static void InfraredVisionSetLightsForDefaultObjects();
    static void DoScreenModeDependentInitializations();
};
