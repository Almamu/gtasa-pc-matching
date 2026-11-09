// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

#include "../Core/dma.h"

class CPed;
class CRGBA;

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
    // stream.ini's pe_* settings (CStreaming::ReadIniFile)
    static float SCREEN_EXTRA_MULT_CHANGE_RATE;
    static float SCREEN_EXTRA_MULT_BASE_CAP;
    static float SCREEN_EXTRA_MULT_BASE_MULT;
    static int32 m_colourLeftUOffset;
    static int32 m_colourRightUOffset;
    static int32 m_colourTopVOffset;
    static int32 m_colourBottomVOffset;
    static bool m_bRadiosity;
    static bool m_waterEnable;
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

    static void Initialise();
    static void Close();
    static void SetupBackBufferVertex();
    static void EffectsOff() { ScriptResetForEffects(); }
    static void ScriptResetForEffects();
    static void ScriptNightVisionSwitch(bool n);
    static void ScriptInfraredVisionSwitch(bool n);
    static void ScriptHeatHazeFXSwitch(bool n);
    static void ScriptDarknessFilterSwitch(bool n, Int32 alpha);
    static void ScriptCCTVSwitch(bool n);
    static void Render();
    static void ColourFilter(RwRGBA col1, RwRGBA col2);
    static void NightVision(RwRGBA colour);
    static void InfraredVision(RwRGBA colour, RwRGBA colourMain);
    static void InfraredVisionSetLightsForHeatObjects();
    static void InfraredVisionStoreAndSetLightsForHeatObjects(CPed *pPed);
    static void InfraredVisionRestoreLightsForHeatObjects();
    static void HeatHazeFXInit();
    static void HeatHazeFX(float fIntensity, bool bAlphaMaskMode);
    static void Radiosity(Int32 intensityLimit, Int32 filterPasses, Int32 renderPasses, Int32 intensity);
    static void DarknessFilter(Int32 alpha);
    static void CCTV();
    static void Fog();
    static void SpeedFX(float speed);
    static void SetFilterMainColour(RwRaster *pRaster, RwRGBA colour);
    static void Grain(int32 strengthMask, bool update);
    static void UnderWaterRipple(RwRGBA col, float xoffset, float yoffset, int32 strength, float speed, float freq);
    static void UnderWaterRippleFadeToFX();
    static void Update();
    static void ImmediateModeFilterStuffInitialize();
    static void DrawQuad(RwReal xPos, RwReal yPos, RwReal xSize, RwReal ySize, RwUInt8 r, RwUInt8 g, RwUInt8 b,
                         RwUInt8 a, RwRaster *pRaster);
    static void DrawQuadSetUVs(RwReal u1, RwReal v1, RwReal u2, RwReal v2, RwReal u3, RwReal v3, RwReal u4, RwReal v4);
    static void DrawQuadSetPixelUVs(RwReal u1, RwReal v1, RwReal u2, RwReal v2, RwReal u3, RwReal v3, RwReal u4,
                                    RwReal v4);
    static void DrawQuadSetDefaultUVs();
    static RwRaster *RasterCreatePostEffects(RwRect rect);

    static bool m_bInCutscene;
    static bool m_bDarknessFilter;
    static Int32 m_DarknessFilterAlpha;
    static Int32 m_DarknessFilterAlphaDefault;
    static bool m_bCCTV;
    static float m_fNightVisionSwitchOnFXTime;
    static float m_fNightVisionSwitchOnFXCount;
    static float m_VisionFXDayNightBalance;
    static RwRaster *pRasterFrontBuffer;
    // PC only: the grain texture Initialise makes and Close destroys
    static RwRaster *m_pGrainRaster;
    static bool m_bRainEnable;
    static Int32 m_HeatHazeFXType;
    static Int32 m_HeatHazeFXTypeLast;
    static Int32 m_HeatHazeFXIntensity;
    static Int32 m_HeatHazeFXRandomShift;
    static Int32 m_HeatHazeFXSpeedMin;
    static Int32 m_HeatHazeFXSpeedMax;
    static Int32 m_HeatHazeFXScanSizeX;
    static Int32 m_HeatHazeFXScanSizeY;
    static Int32 m_HeatHazeFXRenderSizeX;
    static Int32 m_HeatHazeFXRenderSizeY;
    static CRGBA m_CCTVcol;
    static float m_fInfraredVisionFilterRadius;
    static Int32 m_SpeedFXAlpha;
    static bool m_bHeatHazeMaskModeTest;
    static bool m_bRadiosityLinearFilter;
    static bool m_bRadiosityStripCopyMode;
    static Int32 m_RadiosityPixelsX;
    static Int32 m_RadiosityPixelsY;
    static Int32 m_RadiosityFilterUCorrection;
    static Int32 m_RadiosityFilterVCorrection;
    static bool m_bRadiosityDebug;
    static bool m_bSavePhotoFromScript;
};
