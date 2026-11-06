// Partial: declarations are added as decompiled units need them. The virtuals are in the order of _ZTV7CObject.
#pragma once

#include <stddef.h>
#include "../Core/Physical.h"
#include "../Core/dma.h"

class CDummyObject;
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

// 0x17c bytes: CObject::Init writes m_pControlListNode at 0x138 and ObjectCreatedBy at 0x13c, and CCutsceneObject's
// own members start at 0x17c (CCutsceneObject::CCutsceneObject)
class CObject : public CPhysical
{
public:
    CPtrNodeDoubleLink *m_pControlListNode;  // 0x138
    UInt8 ObjectCreatedBy;  // 0x13c
    uint8 _pad13d[0x3f];  // 0x13d: CObject's other members, not declared yet

    CObject();
    virtual ~CObject();  // vtable 0
    static CObject *Create(CDummyObject *pDummyObject);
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
