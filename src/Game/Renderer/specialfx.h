// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"

class C3dMarker;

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

// C3dMarker::m_nType's values (and C3dMarkers::m_pRpClumpArray's slots): the DWARF's anonymous enum (specialfx.h:183).
// A free marker has type 257
enum
{
    MARKER3D_ARROW,
    MARKER3D_CYLINDER2,
    MARKER3D_TUBE,
    MARKER3D_ARROW2,
    MARKER3D_TORUS,
    MARKER3D_CONE,
    MARKER3D_CONE_NO_COLLISION,
    MARKER3D_NUM,
};

class C3dMarkers
{
public:
    static C3dMarker *PlaceMarkerSet(UInt32 nIdentifier, uint16 nType, CVector &vecPosition, float fSize, uint8 r,
                                     uint8 g, uint8 b, uint8 a, uint16 nPeriod, float fPulseFrac, int16 nRotRate);
    static bool SaveUser3dMarkers();
    static bool LoadUser3dMarkers();
};

class CCheckpoint
{
public:
    uint16 m_nType;
    bool m_bIsUsed;
    bool m_rotFlag;
    uint32 m_nIdentifier;
    RwRGBA rwColour;
    uint16 m_nPulsePeriod;
    int16 m_nRotateRate;
    CVector m_pos;
    CVector m_pointDir;
    float m_fPulseFraction;
    float m_fSize;
    float m_fCameraRange;
    float m_multiSize;
};

class CCheckpoints
{
public:
    static CCheckpoint *PlaceMarker(uint32 nIdentifier, uint16 nType, CVector &vecPosition, CVector &pointDir,
                                    float fSize, uint8 r, uint8 g, uint8 b, uint8 a, uint16 nPeriod, float fPulseFrac,
                                    int16 nRotRate);
    static void DeleteCP(uint32 nIdentifier, uint16 nType);
};
