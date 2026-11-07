// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>

#include "../../Core/dma.h"

// the pipeline's ID (GetPipelineID) (name ours, not the original's (unconfirmed))
#define CUSTOM_CAR_ENVMAP_PIPE_ID 0x53F2009A

class CCustomCarEnvMapPipeline
{
public:
    static float m_EnvMapLightingMult;
    static RwBool CreatePipe();
    static void DestroyPipe();
    static RwBool RegisterPlugin();
    static float GetEnvMapLightingMult() { return m_EnvMapLightingMult; }
    static void SetEnvMapLightingMult(float m) { m_EnvMapLightingMult = m; }
    static RpAtomic *CustomPipeAtomicSetup(RpAtomic *pAtomic);
};
