// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>

class CCarFXRenderer
{
public:
    static RpAtomic *CustomCarPipeAtomicSetup(RpAtomic *pAtomic);
    static RwBool IsCCPCPipelineAttached(RpAtomic *pAtomic);
    static RpAtomic *SetCustomFXAtomicRenderPipelinesVMICB(RpAtomic *pAtomic, void *pData);
};
