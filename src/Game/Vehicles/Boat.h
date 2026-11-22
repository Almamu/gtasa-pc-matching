// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "../Maths/Vector2D.h"
#include "Vehicle.h"
#include "door.h"
#include "handlingMgr.h"

class CEntity;
class CPed;
class FxSystem_c;

// 0x7e8 bytes
class CBoat : public CVehicle
{
public:
    float m_fScan;  // 0x5a0
    float m_fEngineSpeed;  // 0x5a4
    float m_fPropellerAngle;  // 0x5a8
    struct CBoatFlags
    {
        UInt8 bBoatInWater : 1;
        UInt8 bBoatEngineInWater : 1;
        UInt8 bLockedToXY : 1;
    };
    CBoat::CBoatFlags m_nBoatFlags;  // 0x5ac
    uint8 nCurrentLOD;  // 0x5ad
    RwFrame *m_aBoatNodes[12];  // 0x5b0
    CDoor BoatDoor;  // 0x5e0
    tBoatHandlingData *pBoatHandling;  // 0x5f8
    float fLockedHeading;  // 0x5fc
    UInt32 m_nNextTalkTimer;  // 0x600
    UInt32 TimeOfLastParticle;  // 0x604
    float m_BlowUpTimer;  // 0x608
    CEntity *pEntityThatSetUsOnFire;  // 0x60c
    CVector m_vecOldMoveSpeed;  // 0x610
    CVector m_vecOldTurnSpeed;  // 0x61c
    FxSystem_c *m_fxSysProp[2];  // 0x628
    CVector m_fxBuoyancyForce;  // 0x630
    uint8 nCurrentField;  // 0x63c
    uint8 nPadNum;  // 0x63d
    float fPrevVolume;  // 0x640
    uint16 m_nNumWakeCoords;  // 0x644
    CVector2D m_vecWakeCoords[32];  // 0x648
    float m_fWakePtCounters[32];  // 0x748
    uint8 m_fWakeBoatSpeed[32];  // 0x7c8
    static CBoat *apFrameWakeGeneratingBoats[4];
    static float MAX_WAKE_LENGTH;
    static float MIN_WAKE_INTERVAL;
    static float WAKE_LIFETIME;
    CBoat(int, UInt8);
    // the virtuals are in the order of _ZTV5CBoat
    virtual ~CBoat();  // vtable 0
    virtual void SetModelIndex(uint32 index);  // vtable 5
    virtual void ProcessControl();  // vtable 10
    virtual void Teleport(CVector NewCoors, Bool8 bClearOrientation);  // vtable 14
    virtual void PreRender();  // vtable 17
    virtual void Render();  // vtable 18
    virtual void ProcessControlInputs(uint8 CtrlNum);  // vtable 24
    virtual void GetComponentWorldPosition(int32 component, CVector &posn);  // vtable 25
    virtual bool IsComponentPresent(int32 component) const;  // vtable 26
    virtual void ProcessOpenDoor(CPed *pPed, uint32 nDoor, uint32 nimGroupId, uint32 nAnimId, float fCurrTime) {
    }  // vtable 28
    virtual void BlowUpCar(CEntity *pCulprit, Bool8 bInACutscene);  // vtable 41
    void SetupModelNodes();
    void DisplayHandlingData();
    void ModifyHandlingValue(const bool &bPlus);
    // libGTASA's DWARF declares these (Boat.h:140, :147); no libGTASA unit defines them
    void NextHandlingField();
    void PrevHandlingField();
    void DebugCode();
    void PruneWakeTrail();
    void AddWakePoint(CVector pos);
    static void FillBoatList();
    static bool IsSectorAffectedByWake(CVector2D CentreCoords, float SemiSize, CBoat **apBoatList);
    static float IsVertexAffectedByWake(CVector Coords, CBoat *pBoat, int16 nWakeQuadrant, bool bForceCheck);
    static void CheckForSkippingCalculations();
};
