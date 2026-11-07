// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "ColData.h"

// 0x2c bytes
class CColPoint
{
    CVector m_vecPosition;
    float pad;
    CVector m_vecNormal;
    float pad2;
    ColData m_dataA;
    ColData m_dataB;
    float m_fDepth;
public:
    void SetPosition(float x, float y, float z) { m_vecPosition = CVector(x, y, z); }
    CVector &GetPosition() { return m_vecPosition; }
    CVector &GetNormal() { return m_vecNormal; }
    uint8 GetPieceTypeB() { return m_dataB.m_nPieceType; }
    uint8 GetSurfaceTypeA() { return m_dataA.m_nSurfaceType; }
    uint8 GetSurfaceTypeB() { return m_dataB.m_nSurfaceType; }
    uint8 GetLightingB() { return m_dataB.m_lighting; }
    uint8 GetPieceTypeA() { return m_dataA.m_nPieceType; }
    CColPoint &operator=(const CColPoint &p);
};
