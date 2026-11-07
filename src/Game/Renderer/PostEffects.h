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
        RwReal screenZ;  // 0x0
        RwReal recipCameraZ;  // 0x4
        RwRaster *pRasterDrawBuffer;  // 0x8
        Int32 sizeDrawBufferX;  // 0xc
        Int32 sizeDrawBufferY;  // 0x10
        RwReal fFrontBufferU1;  // 0x14
        RwReal fFrontBufferV1;  // 0x18
        RwReal fFrontBufferU2;  // 0x1c
        RwReal fFrontBufferV2;  // 0x20
        RwIm2DVertex triangle[3];  // 0x24
        RwReal uMinTri;  // 0x78
        RwReal uMaxTri;  // 0x7c
        RwReal vMinTri;  // 0x80
        RwReal vMaxTri;  // 0x84
        RwIm2DVertex quad[6];  // 0x88
        RwBlendFunction blendSrc;  // 0x130
        RwBlendFunction blendDst;  // 0x134
        RwBool bFog;  // 0x138
        RwCullMode cullMode;  // 0x13c
        RwBool bZTest;  // 0x140
        RwBool bZWrite;  // 0x144
        RwShadeMode shadeMode;  // 0x148
        RwBool bVertexAlpha;  // 0x14c
        RwTextureAddressMode textureAddress;  // 0x150
        RwTextureFilterMode textureFilter;  // 0x154
    };
    static CPostEffects::imf ms_imf;
    static void FilterFX_StoreAndSetDayNightBalance();
    static void FilterFX_RestoreDayNightBalance();
    static void NightVisionSetLights();
    static void InfraredVisionSetLightsForDefaultObjects();
    static void DoScreenModeDependentInitializations();
};
