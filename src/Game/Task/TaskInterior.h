// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimManager.h"
#include "../Core/dma.h"
#include "Task.h"
#include "TaskGoTo.h"
#include "TaskTimer.h"
#include "TaskTypes.h"

class CAnimBlendAssociation;
class CEvent;
class CPed;
class CTask;
class InteriorGroup_c;
struct InteriorInfo_t;
class Interior_c;

class CTaskInteriorBeInHouse : public CTaskComplex
{
    InteriorGroup_c *m_pInteriorGroup;
    Interior_c *m_pCurrInterior;
    InteriorInfo_t *m_pCurrInteriorInfo;
public:
    CTaskInteriorBeInHouse(InteriorGroup_c *pInteriorGroup);
    virtual ~CTaskInteriorBeInHouse();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const { return CTaskTypes::TASK_INTERIOR_BE_IN_HOUSE; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
private:
    void GetInfoForPedToUse(CPed *pPed, int32 *pTime);
};

class CTaskInteriorBeInOffice : public CTaskComplex
{
    InteriorGroup_c *m_pInteriorGroup;
    Interior_c *m_pCurrInterior;
    InteriorInfo_t *m_pCurrInteriorInfo;
public:
    CTaskInteriorBeInOffice(InteriorGroup_c *pInteriorGroup);
    virtual ~CTaskInteriorBeInOffice();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const { return CTaskTypes::TASK_INTERIOR_BE_IN_OFFICE; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
private:
    void GetInfoForPedToUse(int32 *pTime);
};

class CTaskInteriorBeInShop : public CTaskComplexWander
{
    InteriorGroup_c *m_pInteriorGroup;
    InteriorInfo_t *m_currInteriorInfo;
    bool8 m_scanForStuff;
public:
    CTaskInteriorBeInShop(InteriorGroup_c *pInteriorGroup);
    virtual ~CTaskInteriorBeInShop();
    virtual CTask *Clone() const;
    virtual int GetWanderType() const { return WANDER_TYPE_SHOP; }
    virtual int GetTaskType() const { return CTaskTypes::TASK_INTERIOR_BE_IN_SHOP; }
    virtual void ScanForStuff(CPed *pPed);
};

class CTaskInteriorShopKeeper : public CTaskComplex
{
public:
    bool8 m_startServeAnim;
private:
    InteriorGroup_c *m_pInteriorGroup;
    bool8 m_isSetup;
    InteriorInfo_t *m_pInteriorInfo;
    Interior_c *m_pInterior;
public:
    CTaskInteriorShopKeeper(InteriorGroup_c *pInteriorGroup, bool8 isSetup);
    virtual ~CTaskInteriorShopKeeper();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const { return CTaskTypes::TASK_INTERIOR_SHOPKEEPER; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskInteriorGoToInfo : public CTaskComplex
{
    InteriorInfo_t *m_pInteriorInfo;
    Interior_c *m_pInterior;
    bool8 m_doInstantly;
public:
    CTaskInteriorGoToInfo(InteriorInfo_t *pInteriorInfo, Interior_c *pInterior, bool8 doInstantly);
    virtual ~CTaskInteriorGoToInfo();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const { return CTaskTypes::TASK_INTERIOR_GOTO_INFO; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskInteriorUseInfo : public CTaskComplex
{
    InteriorInfo_t *m_pInteriorInfo;
    Interior_c *m_pInterior;
    int32 m_duration;
    bool8 m_doInstantly;
public:
    CTaskInteriorUseInfo(InteriorInfo_t *pInteriorInfo, Interior_c *pInterior, int32 duration, bool8 doInstantly);
    virtual ~CTaskInteriorUseInfo();
    virtual CTask *Clone() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual int GetTaskType() const { return CTaskTypes::TASK_INTERIOR_USE_INFO; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskInteriorSitInChair : public CTaskSimple
{
    int32 m_duration;
    InteriorInfo_t *m_pInteriorInfo;
    bool8 m_doInstantly;
    CAnimBlendAssociation *m_pAnim;
    AnimationId m_prevAnimId;
    CTaskTimer m_taskTimer;
    bool8 m_updatePedPos;
    bool8 m_taskFinished;
    bool8 m_taskAborting;
public:
    CTaskInteriorSitInChair(int32 duration, InteriorInfo_t *pInteriorInfo, bool8 doInstantly);
    virtual ~CTaskInteriorSitInChair();
    virtual CTask *Clone() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual int GetTaskType() const { return CTaskTypes::TASK_INTERIOR_SIT_ON_CHAIR; }
    virtual bool ProcessPed(CPed *pPed);
private:
    static void FinishAnimCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskInteriorLieInBed : public CTaskSimple
{
    int32 m_duration;
    InteriorInfo_t *m_pInteriorInfo;
    bool8 m_rightHandSide;
    bool8 m_doInstantly;
    CAnimBlendAssociation *m_pAnim;
    AnimationId m_prevAnimId;
    CTaskTimer m_taskTimer;
    bool8 m_updatePedPos;
    bool8 m_taskFinished;
    bool8 m_taskAborting;
    int32 m_animOffset;
public:
    CTaskInteriorLieInBed(int32 duration, InteriorInfo_t *pInteriorInfo, bool8 rightHandSide, bool8 doInstantly);
    virtual ~CTaskInteriorLieInBed();
    virtual CTask *Clone() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual int GetTaskType() const { return CTaskTypes::TASK_INTERIOR_LIE_IN_BED; }
    virtual bool ProcessPed(CPed *pPed);
private:
    static void FinishAnimCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskInteriorSitAtDesk : public CTaskSimple
{
    int32 m_duration;
    InteriorInfo_t *m_pInteriorInfo;
    bool8 m_doInstantly;
    CAnimBlendAssociation *m_pAnim;
    AnimationId m_prevAnimId;
    CTaskTimer m_taskTimer;
    CTaskTimer m_animTimer;
    bool8 m_updatePedPos;
    bool8 m_taskFinished;
    bool8 m_taskAborting;
public:
    CTaskInteriorSitAtDesk(int32 duration, InteriorInfo_t *pInteriorInfo, bool8 doInstantly);
    virtual ~CTaskInteriorSitAtDesk();
    virtual CTask *Clone() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual int GetTaskType() const { return CTaskTypes::TASK_INTERIOR_SIT_AT_DESK; }
    virtual bool ProcessPed(CPed *pPed);
private:
    void StartRandomLoopAnim(CPed *pPed, float blendSpeed);
    void StartRandomOneOffAnim(CPed *pPed);
    static void FinishAnimCB(CAnimBlendAssociation *pAnim, void *pData);
};
