// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>
#include "../Core/dma.h"
#include "ColBox.h"
#include "ColSphere.h"
#include "../Maths/Vector.h"

class CBoundingBox
{
    CBox m_boxBound;
    CSphere m_sphereBound;

public:
    float GetBoundRadius() const { return m_sphereBound.m_fRadius; }
    const CVector &GetBoundBoxMin() const { return m_boxBound.m_vecMin; }
    const CVector &GetBoundBoxMax() const { return m_boxBound.m_vecMax; }
};

class CColModel : public CBoundingBox
{
    // what new CColModel asks for: 0x30 bytes, starting with the bounding box
    char m_pad[0x8];

public:
    CColModel();
    ~CColModel();
    static void *operator new(size_t nSize);
    static void operator delete(void *pVoid);
    void MakeMultipleAlloc();
    void RemoveCollisionVolumes();
};
