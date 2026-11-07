// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>
#include "../Core/dma.h"
#include "../Maths/Vector.h"

class CColModel
{
    // what new CColModel asks for: 0x30 bytes, starting with the bounding box
    CVector m_vecMin;
    CVector m_vecMax;
    char m_pad[0x18];

public:
    CColModel();
    ~CColModel();
    static void *operator new(size_t nSize);
    static void operator delete(void *pVoid);
    void MakeMultipleAlloc();
    void RemoveCollisionVolumes();
    const CVector &GetBoundBoxMin() const { return m_vecMin; }
    const CVector &GetBoundBoxMax() const { return m_vecMax; }
};
