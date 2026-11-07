#pragma once

#include <rwcore.h>
#include <rpworld.h>

#include "../../Core/dma.h"

// the pipeline's ID (GetPipelineID) (name ours, not the original's (unconfirmed))
#define CUSTOM_BUILDING_DN_PIPE_ID 0x53F20098

class CCustomBuildingDNPipeline
{
    static float m_fDNBalanceParam;
public:
    static RwBool CreatePipe();
    static void DestroyPipe();
    static RpAtomic *CustomPipeAtomicSetup(RpAtomic *pAtomic);
    static RwBool ExtraVertColourPluginAttach();
    static uint8 *GetExtraVertColourPtr(RpGeometry *pGeom);
    static void SetDNBalanceParam(float b) { m_fDNBalanceParam = b; }
    static float GetDNBalanceParam() { return m_fDNBalanceParam; }
};

// 0x5D6830, in CustomBuildingDNPipeline.cpp's chunk: steps m_bCameraChange (& 0xF) and sets m_AtmDNWorkingIndex to its
// argument. Not in Android's source, so it keeps its placeholder; CCustomBuildingRenderer::Update calls it with 0.
void sub_5d6830(uint32 index);
