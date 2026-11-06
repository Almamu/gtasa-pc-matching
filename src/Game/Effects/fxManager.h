// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "fxMem.h"

class FxSystemBP_c;

class FxManager_c
{
    uint8 pad[0x28];
    int32 m_txdIndex;
    uint8 pad2[0x80];
public:
    FxMemoryPool_c m_fxMemPool;
    bool8 LoadFxProject(char *filename);
    class FxSystemBP_c *LoadFxSystemBP(char *filename, int32 fileId);
    FxSystemBP_c *FindFxSystemBP(char *pName);
};

extern FxManager_c g_fxMan;
