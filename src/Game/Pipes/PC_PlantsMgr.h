// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>

#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "../Renderer/color.h"

class CEntity;
class CPlantLocTri;

class CPlantColEntEntry
{
public:
    CEntity *m_pEntity;
    CPlantLocTri **m_LocTriArray;
    uint16 m_nNumTris;
private:
    CPlantColEntEntry *m_pNextEntry;
    CPlantColEntEntry *m_pPrevEntry;
public:
    CPlantColEntEntry() {}
    ~CPlantColEntEntry() {}

    friend class CPlantMgr;
};

class CPlantLocTri
{
public:
    CVector m_V1;
    CVector m_V2;
    CVector m_V3;
    CVector m_Center;
    float m_SphereRadius;
    float m_Seed[3];
    uint16 m_nMaxNumPlants[3];
    uint8 m_nSurfaceType;
    uint8 m_nLighting;
    bool8 m_createsPlants : 1;
    bool8 m_createsObjects : 1;
    bool8 m_createdObjects : 1;
    uint8 m_pad : 5;
private:
    CPlantLocTri *m_pNextTri;
    CPlantLocTri *m_pPrevTri;
public:
    CPlantLocTri() {}
    ~CPlantLocTri() {}

    friend class CPlantMgr;
};

class CPlantMgr
{
    static CPlantColEntEntry *m_UnusedColEntListHead;
    static CPlantColEntEntry *m_CloseColEntListHead;
    static CPlantColEntEntry m_ColEntCacheTab[40];
    static CPlantLocTri *m_UnusedLocTriListHead;
    static CPlantLocTri *m_CloseLocTriListHead[4];
    static CPlantLocTri m_LocTrisTab[256];
public:
    static bool8 Initialise();
    static bool8 ReloadConfig();
};
