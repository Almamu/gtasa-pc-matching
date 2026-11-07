// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>

class CCustomBuildingRenderer
{
public:
    static RwBool IsCBPCPipelineAttached(RpAtomic *pAtomic);
    static void AtomicSetup(RpAtomic *pAtomic);
};
