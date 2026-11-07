// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"

class CBrightLights
{
public:
    static void RenderOutGeometryBuffer();
};

class CSpecialFX
{
public:
    static bool bSnapShotActive;
};

class CMotionBlurStreaks
{
public:
    static void RegisterStreak(int32 ID, UInt8 R, UInt8 G, UInt8 B, UInt8 A, CVector FirstPoint, CVector SecondPoint);
};

class C3dMarkers
{
public:
    static bool SaveUser3dMarkers();
    static bool LoadUser3dMarkers();
};
