// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"

// 0x2c bytes
class CColPoint
{
    CVector m_vecPosition;
    float pad;
    CVector m_vecNormal;
    float pad2;
    uint32 m_dataA;
    uint32 m_dataB;
    float m_fDepth;
public:
    CVector &GetPosition() { return m_vecPosition; }
    CVector &GetNormal() { return m_vecNormal; }
};
