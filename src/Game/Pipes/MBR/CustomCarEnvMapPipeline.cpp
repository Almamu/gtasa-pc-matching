#include "CustomCarEnvMapPipeline.h"

// Materials with the default settings share fakeEnvMapPipeMatData: one about to change gets its own copy from the pool
// first (and keeps the shared one if the pool is full)
CustomEnvMapPipeMaterialData *
CCustomCarEnvMapPipeline::DuplicateCustomEnvMapPipeMaterialData(CustomEnvMapPipeMaterialData **ppData)
{
    CustomEnvMapPipeMaterialData *pData = *ppData;

    if (pData == &fakeEnvMapPipeMatData)
    {
        pData = m_gEnvMapPipeMatDataPool->New();
        *ppData = pData;
        // PC returns early here, where Android's copies only if (pData)
        if (!pData)
            return NULL;
        *pData = fakeEnvMapPipeMatData;
    }

    return pData;
}
