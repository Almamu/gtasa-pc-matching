// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "../Pipes/MBR/CustomBuildingDNPipeline.h"
#include "CompressedFloat.h"

// 8 bytes: CGlass::CarWindscreenShatters reads the vertex indices as uint16 and the surface at 6
class CColTriangle
{
public:
    uint16 m_nIndex1;
    uint16 m_nIndex2;
    uint16 m_nIndex3;
    uint8 m_nSurfaceType;
    uint8 m_nLighting;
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

// 10 bytes: CGlass::BreakGlassPhysically steps through them 10 at a time
class CColTrianglePlane
{
public:
    CollisionVector m_compressedNormal;
    CollisionFloat m_compressedNormalOffset;
    uint8 m_nPrincipalAxis;
    void GetNormal(CVector &normal) const
    {
        normal.x = DecompressNormalFloat(m_compressedNormal.x);
        normal.y = DecompressNormalFloat(m_compressedNormal.y);
        normal.z = DecompressNormalFloat(m_compressedNormal.z);
    }
};
