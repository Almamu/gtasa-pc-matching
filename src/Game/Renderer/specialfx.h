// Partial: declarations are added as decompiled units need them.
#pragma once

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

class C3dMarkers
{
public:
    static bool SaveUser3dMarkers();
    static bool LoadUser3dMarkers();
};
