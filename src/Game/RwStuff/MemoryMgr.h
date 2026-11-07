// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>
#include "../Core/dma.h"

class CMemoryMgr
{
public:
    static void Init();
    // This build's Malloc and Realloc take one more argument than Android's, which callers mostly pass as 0 and
    // neither function reads. Its name and type are unknown.
    static void *Malloc(size_t size, uint32);
    static void *Realloc(void *pMem, size_t size, uint32);
    static void Free(void *pMem);
    // this argument too, as Malloc's
    static void *MallocAlign(size_t size, size_t align, uint32);
    static void FreeAlign(void *pMem);
    static void *MoveMemory(void *pMem);
    static void LockScratchPad();
    static void ReleaseScratchPad();
};
