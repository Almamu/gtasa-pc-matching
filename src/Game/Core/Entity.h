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
    struct CFlags
    {
        uint32 bUsesCollision : 1;
        uint32 bCollisionProcessed : 1;
        uint32 bIsStatic : 1;
        uint32 bHasContacted : 1;
        uint32 bIsStuck : 1;
        uint32 bIsInSafePosition : 1;
        uint32 bWasPostponed : 1;
        uint32 bIsVisible : 1;
        uint32 bIsBIGBuilding : 1;
        uint32 bRenderDamaged : 1;
        uint32 bStreamingDontDelete : 1;
        uint32 bRemoveFromWorld : 1;
        uint32 bHasHitWall : 1;
        uint32 bImBeingRendered : 1;
        uint32 bDrawLast : 1;
        uint32 bDistanceFade : 1;
        uint32 bDontCastShadowsOn : 1;
        uint32 bOffscreen : 1;
        uint32 bIsStaticWaitingForCollision : 1;
        uint32 bDontStream : 1;
        uint32 bUnderwater : 1;
        uint32 bHasPreRenderEffects : 1;
        uint32 bIsTempBuilding : 1;
        uint32 bDontUpdateHierarchy : 1;
        uint32 bHasRoadsignText : 1;
        uint32 bDisplayedSuperLowLOD : 1;
        uint32 bIsProcObject : 1;
        uint32 bBackfaceCulled : 1;
        uint32 bLightObject : 1;
        uint32 bUnimportantStream : 1;
        uint32 bTunnel : 1;
        uint32 bTunnelTransition : 1;
        // Android's 32-bit bdummy, which makes CFlags 64 bits there, isn't declared yet
    };
    uint8 _pad04[0x18];  // 0x04: CPlaceable's members and m_pRwObject, not declared yet
    CEntity::CFlags m_nFlags;  // 0x1c: bWasPostponed is bit 6 (CCivilianPed::ProcessControl)
    uint8 _pad20[0x4];  // 0x20: not declared yet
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
    bool GetWasPostponed() const { return m_nFlags.bWasPostponed; }
    void RegisterReference(CEntity **ppAddress);
    void CleanUpOldReference(CEntity **ppAddress);
    void ResolveReferences();
    void PruneReferences();
};
