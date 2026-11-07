// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Pipes/MBR/CustomBuildingDNPipeline.h"

class CColTriangle
{
public:
    static float CalculateLighting(uint8 light, float Scale);
};

// the day and night nibbles, scaled and blended by the day/night balance
inline float CColTriangle::CalculateLighting(uint8 light, float Scale)
{
    int32 day = light & 0xf;
    int32 night = light >> 4;
    float fDay = day * Scale / 15.0f;
    float fNight = night * Scale / 15.0f;
    float dnBalance = CCustomBuildingDNPipeline::GetDNBalanceParam();
    return fDay * (1.0f - dnBalance) + fNight * dnBalance;
}
