// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include "MBR/CustomBuildingDNPipeline.h"

class CCustomBuildingRenderer
{
public:
    static RwBool IsCBPCPipelineAttached(RpAtomic *pAtomic);
    static void AtomicSetup(RpAtomic *pAtomic);
    static float GetDayNightBalanceParam() { return CCustomBuildingDNPipeline::GetDNBalanceParam(); }
};

inline float cbrGetDayNightBalanceParam()
{
    return CCustomBuildingRenderer::GetDayNightBalanceParam();
}
