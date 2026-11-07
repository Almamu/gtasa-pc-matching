// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Maths/Vector.h"

class CColourSet
{
public:
    char pad0[0xa4];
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

    static float GetAmbientRed();
    static float GetAmbientGreen();
    static float GetAmbientBlue();
    static float GetAmbientRed_Obj();
    static float GetAmbientGreen_Obj();
    static float GetAmbientBlue_Obj();
};
