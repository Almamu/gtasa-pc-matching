// Partial: declarations are added as decompiled units need them. The virtuals are in the order of _ZTV7CObject.
#pragma once

#include <stddef.h>
#include "../Core/Physical.h"
#include "../Core/dma.h"

class CDummyObject;
class CObjectInfo;
class CPtrNodeDoubleLink;

// ObjectCreatedBy values: the DWARF's anonymous enum of Object.h
enum
{
    UNUSED_OBJECT,
    RANDOM_OBJECT,
    MISSION_OBJECT,
    TEMP_OBJECT,
    CUTSCENE_OBJECT,
    GAME_OBJECT,
    MISSION_BRAIN_OBJECT
};

// CObjectInfo::m_nCollisionSpecial values: an anonymous enum in the DWARF (Object.h:57)
enum
{
    OB_COL_DEFAULT,
    OB_COL_LPOST,
    OB_COL_SMALLBOX,
    OB_COL_BIGBOX,
    OB_COL_FENCE,
    OB_COL_GRENADE,
    OB_COL_SWINGDOOR,
    OB_COL_LOCKDOOR,
    OB_COL_HANGING,
    OB_COL_POOLBALL,
};

// 0x17c bytes: CObject::Init writes m_pControlListNode at 0x138 and ObjectCreatedBy at 0x13c, and CCutsceneObject's
// own members start at 0x17c (CCutsceneObject::CCutsceneObject)
class CObject : public CPhysical
{
public:
    CPtrNodeDoubleLink *m_pControlListNode;  // 0x138
    UInt8 ObjectCreatedBy;  // 0x13c
    uint8 _pad13d[0x3];  // 0x13d: not declared yet
    struct CObjectFlags
    {
        uint32 bIsPickUp : 1;
        uint32 bNoPickUpEffects : 1;
        uint32 bPickUpCostsMoney : 1;
        uint32 bPickUpOutOfStock : 1;
        uint32 bGlassShattered : 1;
        uint32 bGlassBrokenAltogether : 1;
        uint32 bHasExploded : 1;
        uint32 bParentIsACar : 1;
        uint32 bLampPostCollision : 1;
        uint32 bCanBeTargettedByPlayer : 1;
        uint32 bHasBeenShattered : 1;
        uint32 bTrainNearby : 1;
        uint32 bHasBeenPhotographed : 1;
        uint32 bIsStealable : 1;
        uint32 bWasDoorLocked : 1;
        uint32 bDoorOpenedEnough : 1;
        uint32 bReferencedCollision : 1;
        uint32 bScaled : 1;
        uint32 bWinchCanPickMeUp : 1;
        uint32 bLandedOnMovingCol : 1;
        uint32 ScriptBrainStatus : 2;
        uint32 bFadeOut : 1;
        uint32 bCalculateLighting : 1;
        uint32 bEnableDisabledAttractors : 1;
        uint32 bDoPreRenderButDontRender : 1;
    };
    CObject::CObjectFlags m_nObjectFlags;  // 0x140
    Bool8 CanBeDeleted();
    uint8 m_nCollisionDamageEffect;  // 0x144
    uint8 _pad145[0xb];  // 0x145: not declared yet
    UInt32 m_nEndOfLifeTime;  // 0x150
    uint8 _pad154[0xc];  // 0x154: not declared yet
    CObjectInfo *m_pObjectInfo;  // 0x160
    class CFire *m_pFire;  // 0x164
    uint8 _pad168[0x14];  // 0x168: CObject's other members, not declared yet

    static int16 nNoTempObjects;

    CObject();
    CObject(int32 nModelIndex, bool bCreate);
    static void *operator new(size_t nSize);
    virtual ~CObject();  // vtable 0
    static CObject *Create(CDummyObject *pDummyObject);
    void SetDamageEffect(int nEffect) { m_nCollisionDamageEffect = nEffect; }
    static void operator delete(void *pVoid);
    virtual bool SetupLighting();  // vtable 19
    virtual void RemoveLighting(bool reset);  // vtable 20
    virtual void CreateRwObject();  // vtable 7
    virtual void ProcessControl();  // vtable 10
    virtual void PreRender();  // vtable 17
    virtual void Render();  // vtable 18
    virtual void SpecialEntityPreCollisionStuff(CPhysical *pPhysical, bool bDoingShift, bool &bSkipTestEntirely,
                                                bool &bSkipCol, bool &bForceBuildingCol,
                                                bool &bForceSoftCol);  // vtable 15
    virtual uint8 SpecialEntityCalcCollisionSteps(bool &bDoPreCheckAtFullSpeed,
                                                  bool &bDoPreCheckAtHalfSpeed);  // vtable 16
    virtual void SetIsStatic(bool bIsStatic);  // vtable 4
    virtual void Teleport(CVector NewCoors, Bool8 bClearOrientation);  // vtable 14
};
