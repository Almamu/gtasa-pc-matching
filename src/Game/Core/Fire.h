// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"
#include "../Maths/Vector.h"

class CEntity;
class FxSystem_c;
struct RwMatrixTag;
struct RwV3d;

class CFire
{
public:
    UInt8 m_bActive : 1;
    UInt8 m_bCreatedByScript : 1;
    UInt8 m_bMakesNoise : 1;
    UInt8 m_bBeingExtinguished : 1;
    UInt8 m_bFirstGeneration : 1;
    UInt16 ScriptReferenceIndex;  // 0x02
    CVector m_vLocation;  // 0x04
    CEntity *m_pEntityOnFire;
    CEntity *m_pEntityStartedFire;
    uint32 m_nTimeToBurn;
    float m_Strength;
    Int8 m_nNumGenerationsAllowed;
    uint8 m_RemovalDist;
    FxSystem_c *m_fxSysPtr;
    CFire();
    ~CFire();
    void Initialise();
    void ProcessFire();
    void Extinguish();
    void CreateFxSysForStrength(RwV3d *vecPosition, RwMatrixTag *parentMat);
};

class CFireManager
{
public:
    CFire m_Fires[60];
    Int32 m_nMaxGenerationsAllowed;
    CFireManager();
    ~CFireManager();
    void Init();
    void Shutdown();
    CFire *GetNextFreeFire(Bool8 bCanOverwriteAnExistingFire);
    UInt16 GetNumOfNonScriptFires();
    CFire *FindNearestFire(const CVector &vSearchPosition, const bool bRequireUnattendedFire,
                           const bool bRequireNonScriptFire);
    CFire *StartFire(CVector vecLocation, float fFireSize, bool8 bExtinguishEnabled, CEntity *pStartedFireEntity,
                     UInt32 ArgBurnTime, Int8 NumGenerationsAllowed, Bool8 bReportFire);
    CFire *StartFire(CEntity *pBurningEntity, CEntity *pStartedFireEntity, float fFireSize, bool8 bExtinguishEnabled,
                     UInt32 ArgBurnTime, Int8 NumGenerationsAllowed);
    Int32 StartScriptFire(const CVector &Coors, CEntity *pEntity, float fFireSize, bool8 bExtinguishEnabled,
                          Int8 NumGenerationsAllowed, Int32 Strength);
    void Update();
    void ExtinguishPoint(CVector Coors, float Radius);
    bool ExtinguishPointWithWater(CVector Coors, float Radius, float fStrength);
    bool8 IsScriptFireExtinguished(Int16 FireNum);
    void RemoveScriptFire(Int16 FireNum);
    void RemoveAllScriptFires();
    void ClearAllScriptFireFlags();
    void SetScriptFireAudio(Int16 FireNum, bool bAudioFlag);
    CVector &GetScriptFireCoords(Int16 FireNum);
    int32 GetNumFiresInRange(CVector *pos, float range);
    int32 GetNumFiresInArea(float MinX, float MinY, float MinZ, float MaxX, float MaxY, float MaxZ);
    bool PlentyFiresAvailable();
    void DestroyAllFxSystems();
    // real name unknown: named from what it does: a new effect for each burning fire that lost its own (was sub_539d50)
    void RecreateFxSystems();
};

class CCreepingFire
{
public:
    // the DWARF's anonymous enums (Fire.h:149 and 150), as Android has them
    enum
    {
        CRFIRE_GRIDSIZE = 32,
    };

    enum
    {
        CRFRSTAT_READY,
        CRFRSTAT_ALMOSTBURNING1,
        CRFRSTAT_ALMOSTBURNING2,
        CRFRSTAT_ALMOSTBURNING3,
        CRFRSTAT_BURNT1,
        CRFRSTAT_BURNT2,
        CRFRSTAT_BURNT3,
    };

    static UInt8 m_aFireStatus[CRFIRE_GRIDSIZE][CRFIRE_GRIDSIZE];
    static void SetReadyToBurn();
    static void Update();
    static bool TryToStartFireAtCoors(CVector NewFireCoors, Int8 NewNumGenerationsAllowed, bool bIgnoreMaterial,
                                      bool bCreatedByScript, float MaxDownDist);
};

// defined in Fire.cpp
extern CFireManager gFireManager;
