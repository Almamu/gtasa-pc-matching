#pragma once

#include <rwcore.h>
#include <rpworld.h>

// the pipeline's ID (GetPipelineID) (name ours, not the original's (unconfirmed))
#define CUSTOM_BUILDING_PIPE_ID 0x53F2009C

class CCustomBuildingPipeline
{
public:
    static RwBool CreatePipe();
    static void DestroyPipe();
    static RpAtomic *CustomPipeAtomicSetup(RpAtomic *pAtomic);
};
