// Partial: declarations are added as decompiled units need them.
#pragma once

#include "MBR/CustomBuildingDNPipeline.h"

class CCustomBuildingRenderer
{
public:
    static float GetDayNightBalanceParam() { return CCustomBuildingDNPipeline::GetDNBalanceParam(); }
};

inline float cbrGetDayNightBalanceParam()
{
    return CCustomBuildingRenderer::GetDayNightBalanceParam();
}
