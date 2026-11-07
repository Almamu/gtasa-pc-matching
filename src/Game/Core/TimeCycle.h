// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Maths/Vector.h"
#include "dma.h"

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
    char pad30[0x20];
    float m_fFarClip;  // 0x50
    float m_fFogStart;  // 0x54
    char pad58[0x48];
    uint16 m_nWaterFogAlpha;  // 0xa0
    char pada2[0x2];
    float m_fDirectionalLightMultiplier;  // 0xa4
};

class CTimeCycle
{
public:
    static CColourSet m_CurrentColours;
    static CVector m_vecDirnLightToSun;
    static float m_BrightnessAddedToAmbientRed;
    static float m_BrightnessAddedToAmbientGreen;
    static float m_BrightnessAddedToAmbientBlue;
    static int32 m_CurrentStoredValue;
    static CVector m_VectorToSun[16];
    static int32 m_FogReduction;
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

    static uint16 GetWaterFogIntensityPercent() { return m_CurrentColours.m_nWaterFogAlpha; }
    static float GetAmbientRed();
    static float GetAmbientGreen();
    static float GetAmbientBlue();
    static float GetAmbientRed_Obj();
    static float GetAmbientGreen_Obj();
    static float GetAmbientBlue_Obj();
};
