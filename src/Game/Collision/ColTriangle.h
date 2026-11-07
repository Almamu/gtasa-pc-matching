// Partial: declarations are added as decompiled units need them.
#pragma once

#include "CompressedFloat.h"
#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "../Pipes/MBR/CustomBuildingDNPipeline.h"

// 8 bytes here (CCollisionData::Copy's stride): Android's has int32 indices, and this build's is its CSerializedColTriangle
class CColTriangle
{
public:
    uint16 m_nIndex1;
    uint16 m_nIndex2;
    uint16 m_nIndex3;
    uint8 m_nSurfaceType;
    uint8 m_nLighting;
    void Set(int32 index1, int32 index2, int32 index3, uint8 nSurfaceType, uint8 nLighting)
    {
        m_nIndex1 = index1;
        m_nIndex2 = index2;
        m_nIndex3 = index3;
        m_nSurfaceType = nSurfaceType;
        m_nLighting = nLighting;
    }
    static float CalculateLighting(uint8 light, float Scale);
};

// the day and night nibbles, scaled and blended by the day/night balance
inline float CColTriangle::CalculateLighting(uint8 light, float Scale)
{
    int32 day = light & 0xf;
    int32 night = light >> 4;
    float fDay = day * Scale / 15.0f;
    float fNight = night * Scale / 15.0f;
    float dnBalance = CCustomBuildingDNPipeline::GetDNBalanceParam();
    return fDay * (1.0f - dnBalance) + fNight * dnBalance;
}

// 10 bytes here (CCollisionData::CalculateTrianglePlanes's stride)
class CColTrianglePlane
{
public:
    CollisionVector m_compressedNormal;
    CompressedFloat m_compressedNormalOffset;
    uint8 m_nPrincipalAxis;  // ePrincipalAxis
    void Set(const CollisionVector *aVectors, CColTriangle &tri);
    void GetNormal(CVector &normal) const
    {
        normal.x = DecompressNormalFloat(m_compressedNormal.x);
        normal.y = DecompressNormalFloat(m_compressedNormal.y);
        normal.z = DecompressNormalFloat(m_compressedNormal.z);
    }
};
