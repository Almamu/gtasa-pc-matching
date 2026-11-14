// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "ColData.h"

// 0x2c bytes
// up to the last one used
enum
{
    COLPOINT_PIECETYPE_DEFAULT,
    COLPOINT_PIECETYPE_BONNET,
    COLPOINT_PIECETYPE_TRUNK,
    COLPOINT_PIECETYPE_FRONTBUMPER,
    COLPOINT_PIECETYPE_REARBUMPER,
    COLPOINT_PIECETYPE_FRONTLEFTDOOR,
    COLPOINT_PIECETYPE_FRONTRIGHTDOOR,
    COLPOINT_PIECETYPE_REARLEFTDOOR,
    COLPOINT_PIECETYPE_REARRIGHTDOOR,
    COLPOINT_PIECETYPE_FRONTLEFTWING,
    COLPOINT_PIECETYPE_FRONTRIGHTWING,
    COLPOINT_PIECETYPE_REARLEFTWING,
    COLPOINT_PIECETYPE_REARRIGHTWING,
    COLPOINT_PIECETYPE_FRONTLEFTWHEEL,
    COLPOINT_PIECETYPE_FRONTRIGHTWHEEL,
    COLPOINT_PIECETYPE_REARLEFTWHEEL,
    COLPOINT_PIECETYPE_REARRIGHTWHEEL,
    COLPOINT_PIECETYPE_FRONTBIKEWHEEL,
    COLPOINT_PIECETYPE_REARBIKEWHEEL,
    COLPOINT_PIECETYPE_WINDSCREEN,
};

class CColPoint
{
    // CCarCtrl::GenerateOneRandomCar reads m_vecPosition directly (no inlined accessor in libGTASA's DWARF for it)
    friend class CCarCtrl;
    CVector m_vecPosition;
    float pad;
    CVector m_vecNormal;
    float pad2;
    ColData m_dataA;
    ColData m_dataB;
    float m_fDepth;
public:
    // empty: CBike::ProcessEntityCollision builds its static array with it through the vector constructor iterator
    // (its out-of-line copy is dummy_4217B0)
    CColPoint() {}
    void SetPosition(float x, float y, float z) { m_vecPosition = CVector(x, y, z); }
    void SetPosition(const CVector &vec) { m_vecPosition = vec; }
    void SetNormal(float x, float y, float z) { m_vecNormal = CVector(x, y, z); }
    void SetSurfaceTypeB(uint8 nSurfaceType) { m_dataB.m_nSurfaceType = nSurfaceType; }
    void SetNormal(const CVector &vec) { m_vecNormal = vec; }
    void SetDataA(const ColData &data) { m_dataA = data; }
    void SetDataB(const ColData &data) { m_dataB = data; }
    void SetSurfaceTypeA(uint8 nSurfaceType) { m_dataA.m_nSurfaceType = nSurfaceType; }
    void SetPieceTypeA(uint8 nPieceType) { m_dataA.m_nPieceType = nPieceType; }
    void SetPieceTypeB(uint8 nPieceType) { m_dataB.m_nPieceType = nPieceType; }
    void SetLightingB(uint8 light) { m_dataB.m_lighting = light; }
    void SetDepth(float fDepth) { m_fDepth = fDepth; }
    float GetDepth() { return m_fDepth; }
    CVector &GetPosition() { return m_vecPosition; }
    CVector &GetNormal() { return m_vecNormal; }
    uint8 GetPieceTypeB() { return m_dataB.m_nPieceType; }
    uint8 GetSurfaceTypeA() { return m_dataA.m_nSurfaceType; }
    uint8 GetSurfaceTypeB() { return m_dataB.m_nSurfaceType; }
    uint8 GetLightingB() { return m_dataB.m_lighting; }
    uint8 GetPieceTypeA() { return m_dataA.m_nPieceType; }
    CColPoint &operator=(const CColPoint &p);
    ColData GetDataA() { return m_dataA; }
    ColData GetDataB() { return m_dataB; }
};
