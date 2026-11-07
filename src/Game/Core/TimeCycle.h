// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Collision/ColBox.h"
#include "../Maths/Vector.h"
#include "../Renderer/color.h"
#include "dma.h"

class CTimeCycleBox
{
public:
    CBox m_bBox;  // 0x0
    Int16 m_farClip;  // 0x18
    UInt8 m_lodMult;  // 0x1a
    Int32 m_index;  // 0x1c
    float m_percentage;  // 0x20
    float m_range;  // 0x24
};

class CColourSet
{
public:
    float m_fAmbientRed;  // 0x0
    float m_fAmbientGreen;  // 0x4
    float m_fAmbientBlue;  // 0x8
    float m_fAmbientRed_Obj;  // 0xc
    float m_fAmbientGreen_Obj;  // 0x10
    float m_fAmbientBlue_Obj;  // 0x14
    float m_fAmbientRed_BeforeBrightness;  // 0x18
    float m_fAmbientGreen_BeforeBrightness;  // 0x1c
    float m_fAmbientBlue_BeforeBrightness;  // 0x20
    uint16 m_nSkyTopRed;  // 0x24
    uint16 m_nSkyTopGreen;  // 0x26
    uint16 m_nSkyTopBlue;  // 0x28
    uint16 m_nSkyBottomRed;  // 0x2a
    uint16 m_nSkyBottomGreen;  // 0x2c
    uint16 m_nSkyBottomBlue;  // 0x2e
    uint16 m_nSunCoreRed;  // 0x30
    uint16 m_nSunCoreGreen;  // 0x32
    uint16 m_nSunCoreBlue;  // 0x34
    uint16 m_nSunCoronaRed;  // 0x36
    uint16 m_nSunCoronaGreen;  // 0x38
    uint16 m_nSunCoronaBlue;  // 0x3a
    float m_fSunSize;  // 0x3c
    float m_fSpriteSize;  // 0x40
    float m_fSpriteBrightness;  // 0x44
    Int16 m_nShadowStrength;  // 0x48
    Int16 m_nLightShadowStrength;  // 0x4a
    Int16 m_nPoleShadowStrength;  // 0x4c
    float m_fFarClip;  // 0x50
    float m_fFogStart;  // 0x54
    float m_fLightsOnGroundBrightness;  // 0x58
    uint16 m_nLowCloudsRed;  // 0x5c
    uint16 m_nLowCloudsGreen;  // 0x5e
    uint16 m_nLowCloudsBlue;  // 0x60
    uint16 m_nFluffyCloudsBottomRed;  // 0x62
    uint16 m_nFluffyCloudsBottomGreen;  // 0x64
    uint16 m_nFluffyCloudsBottomBlue;  // 0x66
    float m_fWaterRed;  // 0x68
    float m_fWaterGreen;  // 0x6c
    float m_fWaterBlue;  // 0x70
    float m_fWaterAlpha;  // 0x74
    float m_fPostFx1Red;  // 0x78
    float m_fPostFx1Green;  // 0x7c
    float m_fPostFx1Blue;  // 0x80
    float m_fPostFx1Alpha;  // 0x84
    float m_fPostFx2Red;  // 0x88
    float m_fPostFx2Green;  // 0x8c
    float m_fPostFx2Blue;  // 0x90
    float m_fPostFx2Alpha;  // 0x94
    float m_fCloudAlpha;  // 0x98
    int32 m_nHighLightMinIntensity;  // 0x9c
    uint16 m_nWaterFogAlpha;  // 0xa0
    float m_fDirectionalLightMultiplier;  // 0xa4
    float m_fLODMultiplier;  // 0xa8
    CColourSet();
    CColourSet(Int32 Time, Int32 Weather);
    void Interpolate(CColourSet *pSet1, CColourSet *pSet2, float Mult1, float Mult2, bool bSkipSky);
};

class CTimeCycle
{
public:
    static uint8 m_nAmbientRed[8][23];
    static uint8 m_nAmbientGreen[8][23];
    static uint8 m_nAmbientBlue[8][23];
    static uint8 m_nAmbientRed_Obj[8][23];
    static uint8 m_nAmbientGreen_Obj[8][23];
    static uint8 m_nAmbientBlue_Obj[8][23];
    static uint8 m_nSkyTopRed[8][23];
    static uint8 m_nSkyTopGreen[8][23];
    static uint8 m_nSkyTopBlue[8][23];
    static uint8 m_nSkyBottomRed[8][23];
    static uint8 m_nSkyBottomGreen[8][23];
    static uint8 m_nSkyBottomBlue[8][23];
    static uint8 m_nSunCoreRed[8][23];
    static uint8 m_nSunCoreGreen[8][23];
    static uint8 m_nSunCoreBlue[8][23];
    static uint8 m_nSunCoronaRed[8][23];
    static uint8 m_nSunCoronaGreen[8][23];
    static uint8 m_nSunCoronaBlue[8][23];
    static Int8 m_fSunSize[8][23];
    static Int8 m_fSpriteSize[8][23];
    static Int8 m_fSpriteBrightness[8][23];
    static UInt8 m_nShadowStrength[8][23];
    static UInt8 m_nLightShadowStrength[8][23];
    static UInt8 m_nPoleShadowStrength[8][23];
    static Int16 m_fFarClip[8][23];
    static Int16 m_fFogStart[8][23];
    static UInt8 m_fLightsOnGroundBrightness[8][23];
    static uint8 m_nLowCloudsRed[8][23];
    static uint8 m_nLowCloudsGreen[8][23];
    static uint8 m_nLowCloudsBlue[8][23];
    static uint8 m_nFluffyCloudsBottomRed[8][23];
    static uint8 m_nFluffyCloudsBottomGreen[8][23];
    static uint8 m_nFluffyCloudsBottomBlue[8][23];
    static UInt8 m_fWaterRed[8][23];
    static UInt8 m_fWaterGreen[8][23];
    static UInt8 m_fWaterBlue[8][23];
    static UInt8 m_fWaterAlpha[8][23];
    static UInt8 m_fPostFx1Red[8][23];
    static UInt8 m_fPostFx1Green[8][23];
    static UInt8 m_fPostFx1Blue[8][23];
    static UInt8 m_fPostFx1Alpha[8][23];
    static UInt8 m_fPostFx2Red[8][23];
    static UInt8 m_fPostFx2Green[8][23];
    static UInt8 m_fPostFx2Blue[8][23];
    static UInt8 m_fPostFx2Alpha[8][23];
    static UInt8 m_fCloudAlpha[8][23];
    static UInt8 m_nHighLightMinIntensity[8][23];
    static UInt8 m_nWaterFogAlpha[8][23];
    static UInt8 m_nDirectionalMult[8][23];
    static CColourSet m_CurrentColours;
    static CTimeCycleBox m_aBoxes[32];
    static Int32 m_NumBoxes;
    static CVector m_VectorToSun[16];
    static Int32 m_FogReduction;
    static Int32 m_ExtraColour;
    static Int32 m_ExtraColourWeatherType;
    static bool32 m_bExtraColourOn;
    static float m_ExtraColourInter;
    static CRGBA m_BelowHorizonGrey;
    static CVector m_vecDirnLightToSun;
    static float m_BrightnessAddedToAmbientRed;
    static float m_BrightnessAddedToAmbientGreen;
    static float m_BrightnessAddedToAmbientBlue;
    static int32 m_CurrentStoredValue;
    static float m_fShadowFrontX[16];
    static float m_fShadowFrontY[16];
    static float m_fShadowSideX[16];
    static float m_fShadowSideY[16];
    static float m_fShadowDisplacementX[16];
    static float m_fShadowDisplacementY[16];

    static void Initialise(bool bLoadFromFile);
    static void InitForRestart();
    static void Shutdown();
    static void Update();
    static void CalcColoursForPoint(CVector Coors, CColourSet *pResult);
    static float FindFarClipForCoors(CVector Coors);
    static void StartExtraColour(Int32 ExtraColour, bool bFade);
    static void StopExtraColour(bool bFade);
    static void AddOne(CBox &bBox, Int16 farClip, Int32 index, float percentage, float range, float LODMult);
    static void FindTimeCycleBox(CVector vec, CTimeCycleBox **ppCurrentTCB, float *pBoxStrength, bool bLOD,
                                 bool bFarClip, CTimeCycleBox *pAlreadyFoundBox);
    static void SetConstantParametersForPostFX();
    static uint16 GetFogRed() { return m_CurrentColours.m_nSkyBottomRed; }
    static uint16 GetFogGreen() { return m_CurrentColours.m_nSkyBottomGreen; }
    static uint16 GetFogBlue() { return m_CurrentColours.m_nSkyBottomBlue; }

    static float GetAmbientRed();
    static float GetAmbientGreen();
    static float GetAmbientBlue();
    static float GetAmbientRed_Obj();
    static float GetAmbientGreen_Obj();
    static float GetAmbientBlue_Obj();
    static float GetAmbientRed_BeforeBrightness();
    static float GetAmbientGreen_BeforeBrightness();
    static float GetAmbientBlue_BeforeBrightness();
};
