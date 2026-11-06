// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "fxMem.h"

class FxSystemBP_c;

class FxManager_c
{
    uint8 pad[0xac];
public:
    FxMemoryPool_c m_fxMemPool;

    FxSystemBP_c *FindFxSystemBP(char *pName);
};

extern FxManager_c g_fxMan;
