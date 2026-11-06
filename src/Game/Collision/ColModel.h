// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>
#include "../Core/dma.h"

class CColModel
{
    // what new CColModel asks for: 0x30 bytes
    char m_pad[0x30];

public:
    CColModel();
    ~CColModel();
    static void *operator new(size_t nSize);
    static void operator delete(void *pVoid);
    void MakeMultipleAlloc();
};
