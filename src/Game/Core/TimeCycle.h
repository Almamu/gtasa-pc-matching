// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Maths/Vector.h"
#include "dma.h"
#include "../Renderer/color.h"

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
    char pad48[0x8];
    float m_fFarClip;  // 0x50
    float m_fFogStart;  // 0x54
    float m_fLightsOnGroundBrightness;  // 0x58
    uint16 m_nLowCloudsRed;  // 0x5c
    uint16 m_nLowCloudsGreen;  // 0x5e
    uint16 m_nLowCloudsBlue;  // 0x60
    uint16 m_nFluffyCloudsBottomRed;  // 0x62
    uint16 m_nFluffyCloudsBottomGreen;  // 0x64
    uint16 m_nFluffyCloudsBottomBlue;  // 0x66
    char pad68[0x30];
    float m_fCloudAlpha;  // 0x98
    char pad9c[0x8];
    float m_fDirectionalLightMultiplier;  // 0xa4
};

class CTimeCycle
{
public:
    static CColourSet m_CurrentColours;
    static CVector m_vecDirnLightToSun;
    static CRGBA m_BelowHorizonGrey;
    static float m_BrightnessAddedToAmbientRed;
    static float m_BrightnessAddedToAmbientGreen;
    static float m_BrightnessAddedToAmbientBlue;
    static int32 m_CurrentStoredValue;
    static CVector m_VectorToSun[16];
    static float m_fShadowFrontX[16];
    static float m_fShadowFrontY[16];
    static float m_fShadowSideX[16];
    static float m_fShadowSideY[16];
    static float m_fShadowDisplacementX[16];
    static float m_fShadowDisplacementY[16];

    static uint16 GetSkyTopRed() { return m_CurrentColours.m_nSkyTopRed; }
    static uint16 GetSkyTopGreen() { return m_CurrentColours.m_nSkyTopGreen; }
    static uint16 GetSkyTopBlue() { return m_CurrentColours.m_nSkyTopBlue; }
    static uint16 GetSkyBottomRed() { return m_CurrentColours.m_nSkyBottomRed; }
    static uint16 GetSkyBottomGreen() { return m_CurrentColours.m_nSkyBottomGreen; }
    static uint16 GetSkyBottomBlue() { return m_CurrentColours.m_nSkyBottomBlue; }
    static uint16 GetFogRed() { return m_CurrentColours.m_nSkyBottomRed; }
    static uint16 GetFogGreen() { return m_CurrentColours.m_nSkyBottomGreen; }
    static uint16 GetFogBlue() { return m_CurrentColours.m_nSkyBottomBlue; }
    static uint16 GetLowCloudsRed() { return m_CurrentColours.m_nLowCloudsRed; }
    static uint16 GetLowCloudsGreen() { return m_CurrentColours.m_nLowCloudsGreen; }
    static uint16 GetLowCloudsBlue() { return m_CurrentColours.m_nLowCloudsBlue; }
    static uint16 GetFluffyCloudsBottomRed() { return m_CurrentColours.m_nFluffyCloudsBottomRed; }
    static uint16 GetFluffyCloudsBottomGreen() { return m_CurrentColours.m_nFluffyCloudsBottomGreen; }
    static uint16 GetFluffyCloudsBottomBlue() { return m_CurrentColours.m_nFluffyCloudsBottomBlue; }
    static float GetCloudAlpha() { return m_CurrentColours.m_fCloudAlpha; }
    static UInt8 GetBelowHorizonGreyRed() { return m_BelowHorizonGrey.red; }
    static UInt8 GetBelowHorizonGreyGreen() { return m_BelowHorizonGrey.green; }
    static UInt8 GetBelowHorizonGreyBlue() { return m_BelowHorizonGrey.blue; }
    static void Initialise(bool bLoadFromFile);
    static void InitForRestart();
    static void Shutdown();
    static void Update();

    static float GetAmbientRed();
    static float GetAmbientGreen();
    static float GetAmbientBlue();
    static float GetAmbientRed_Obj();
    static float GetAmbientGreen_Obj();
    static float GetAmbientBlue_Obj();
    static uint16 GetSunCoreRed() { return m_CurrentColours.m_nSunCoreRed; }
    static uint16 GetSunCoreGreen() { return m_CurrentColours.m_nSunCoreGreen; }
    static uint16 GetSunCoreBlue() { return m_CurrentColours.m_nSunCoreBlue; }
    static uint16 GetSunCoronaRed() { return m_CurrentColours.m_nSunCoronaRed; }
    static uint16 GetSunCoronaGreen() { return m_CurrentColours.m_nSunCoronaGreen; }
    static uint16 GetSunCoronaBlue() { return m_CurrentColours.m_nSunCoronaBlue; }
    // PC divides here, where Android returns m_fSunSize: the out-of-line copy before CCoronas' functions (6fa9f0)
    // multiplies by 0.1, and DoSunAndMoon's sizes are m_fSunSize times 2.7335 and 6
    static float GetSunSize() { return m_CurrentColours.m_fSunSize / 10.0f; }
    static float GetSpriteSize() { return m_CurrentColours.m_fSpriteSize / 10.0f; }
    static float GetSpriteBrightness() { return m_CurrentColours.m_fSpriteBrightness / 10.0f; }
};
