// Partial: declarations are added as decompiled units need them. Of the members only pReferences is here yet, and the
// virtuals are in the order of _ZTV7CEntity.
#pragma once

#include "Placeable.h"
#include "dma.h"
#include "../Maths/Vector.h"

class CPhysical;
class CRect;
class CReference;

class CEntity : public CPlaceable
{
public:
    uint8 _pad04[0x20];  // 0x04: CPlaceable's members and CEntity's first ones, not declared yet
    CReference *pReferences;  // 0x24
    CEntity();
    virtual ~CEntity();  // vtable 0
    virtual void Add();  // vtable 2
    virtual void Add(const CRect &unclippedRect);  // vtable 1
    virtual void Remove();  // vtable 3
    virtual void SetIsStatic(bool bIsStatic);  // vtable 4
    virtual void SetModelIndex(uint32 index);  // vtable 5
    virtual void SetModelIndexNoCreate(uint32 index);  // vtable 6
    virtual void CreateRwObject();  // vtable 7
    virtual void DeleteRwObject();  // vtable 8
    virtual CRect GetBoundRect() const;  // vtable 9
    virtual void ProcessControl();  // vtable 10
    virtual void ProcessCollision();  // vtable 11
    virtual void ProcessShift();  // vtable 12
    virtual bool TestCollision(bool bApplySpeed);  // vtable 13
    virtual void Teleport(CVector NewCoors, Bool8 bClearOrientation);  // vtable 14
    virtual void SpecialEntityPreCollisionStuff(CPhysical *pPhysical, bool bDoingShift, bool &bSkipTestEntirely,
                                                bool &bSkipCol, bool &bForceBuildingCol, bool &bForceSoftCol);  // vtable 15
    virtual uint8 SpecialEntityCalcCollisionSteps(bool &bDoPreCheckAtFullSpeed,
                                                  bool &bDoPreCheckAtHalfSpeed);  // vtable 16
    virtual void PreRender();  // vtable 17
    virtual void Render();  // vtable 18
    virtual bool SetupLighting();  // vtable 19
    virtual void RemoveLighting(bool reset);  // vtable 20
    virtual void FlagToDestroyWhenNextProcessed();  // vtable 21
    void RegisterReference(CEntity **ppAddress);
    void CleanUpOldReference(CEntity **ppAddress);
    void ResolveReferences();
    void PruneReferences();
};
