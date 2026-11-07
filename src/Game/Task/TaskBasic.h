// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Task.h"
#include "TaskTypes.h"
#include "../Animation/AnimBlendAssociation.h"
#include "Task.h"
#include "TaskTimer.h"
#include "../Core/dma.h"
#include "../Maths/Vector.h"

class CEntity;
class CEvent;
class CPed;
class CTask;
class IKChain_c;

class CTaskSimpleNone : public CTaskSimple
{
public:
    CTaskSimpleNone() {}
    virtual ~CTaskSimpleNone() {}
    virtual CTask *Clone() const { return new CTaskSimpleNone(); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_NONE; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent) { return true; }
    virtual bool ProcessPed(CPed *pPed) { return true; }
};

class CTaskSimpleFinishBrain : public CTaskSimpleNone
{
public:
    CTaskSimpleFinishBrain() {}
    virtual ~CTaskSimpleFinishBrain() {}
    virtual CTask *Clone() const { return new CTaskSimpleFinishBrain(); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_FINISH_BRAIN; }
};

class CTaskSimpleTired : public CTaskSimple
{
    int m_iDuration;
    CTaskTimer m_timer;
    CAnimBlendAssociation *m_pAnim;
public:
    CTaskSimpleTired(const int);
    virtual ~CTaskSimpleTired();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
};

class CTaskSimplePause : public CTaskSimple
{
    CTaskTimer m_timer;
    int m_iPauseTime;
public:
    CTaskSimplePause(const int iPauseTime);
    virtual ~CTaskSimplePause();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
};

class CTaskSimpleStandStill : public CTaskSimple
{
protected:
    int m_iDuration;
    CTaskTimer m_timer;
    bool m_bForever;
    bool m_bTillStopped;
    float m_fIdleBlendDelta;
public:
    CTaskSimpleStandStill(const int, const bool, const bool, float);
    virtual ~CTaskSimpleStandStill();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
};

class CTaskSimpleUninterruptable : public CTaskSimple
{
public:
    CTaskSimpleUninterruptable() {}
    virtual ~CTaskSimpleUninterruptable() {}
    virtual CTask *Clone() const { return new CTaskSimpleUninterruptable(); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_UNINTERRUPTABLE; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
    {
        return iPriority == ABORT_PRIORITY_IMMEDIATE ? true : false;
    }
    virtual bool ProcessPed(CPed *pPed) { return false; }
};

// 0x40 bytes: CTaskComplexPlayHandSignalAnim::CreateSubTask allocates it
class CTaskComplexSequence : public CTaskComplex
{
    int m_iProgress;
    CTask *m_tasks[8];
    int m_iRepeatMode;
    int m_iRepeatProgress;
    bool m_bCanBeEmptied;
    int m_iRefCount;
public:
    CTaskComplexSequence();
    virtual ~CTaskComplexSequence();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    bool AddTask(CTask *pTask);
};

class CTaskSimpleDie
{
public:
    static void FinishAnimDieCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleSitDown
{
public:
    static void FinishAnimSitDownCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleStandUp
{
public:
    static void FinishAnimStandUpCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleTurn180
{
public:
    static void FinishAnimTurn180CB(CAnimBlendAssociation *pAnim, void *pData);
};

class CScriptedBrainTaskStore
{
public:
    static CTask *GetTask(const CPed *pPed);
    static CTask *SetTask(CPed *pPed, CTask *pTask);
};

class CTaskSimpleIKChain : public CTaskSimple
{
protected:
    int32 m_time;
    int32 m_blendTime;
    IKChain_c *m_pIKChain;
    int16 m_slotID;
    int16 m_pivotBoneTag;
    int16 m_effectorBoneTag;
    RwV3d m_effectorVec;
    CEntity *m_pEntity;
    int32 m_offsetBoneTag;
    RwV3d m_offsetPos;
    float m_speed;
    bool8 m_nonNullEntity;
    float m_blend;
    int32 m_endTime;
    float m_targetBlend;
    int32 m_targetTime;
    int32 m_isBlendingOut;
public:
    CTaskSimpleIKChain() {}
    CTaskSimpleIKChain(char *, int32, RwV3d, int32, CEntity *, int32, RwV3d, float, int32, int32);
    virtual ~CTaskSimpleIKChain();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    virtual bool8 CreateIKChain(CPed *pPed);
    void BlendOut(int32 blendOutTime);
    IKChain_c *GetIKChain();
};

class CTaskSimpleIKLookAt : public CTaskSimpleIKChain
{
public:
    bool8 m_useTorso;
    int8 m_priority;
    CTaskSimpleIKLookAt(char *, CEntity *, int32, int32, RwV3d, bool8, float, int32, int32);
    virtual ~CTaskSimpleIKLookAt();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool8 CreateIKChain(CPed *pPed);
    void UpdateLookAtInfo(char *idString, CPed *pPed, CEntity *pEntity, int32 time, int32 offsetBoneTag,
                          RwV3d offsetPos, bool8 useTorso, float speed, int32 blendTime, int32 priority);
    CEntity *GetLookAtEntity();
    CVector GetLookAtOffset();
};

class CTaskSimpleIKPointArm : public CTaskSimpleIKChain
{
    int32 m_armId;
public:
    CTaskSimpleIKPointArm(char *, int32, CEntity *, int32, RwV3d, float, int32);
    virtual ~CTaskSimpleIKPointArm();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool8 CreateIKChain(CPed *pPed);
    void UpdatePointArmInfo(char *idString, CEntity *pEntity, int32 offsetBoneTag, RwV3d offsetPos, float speed,
                            int32 blendTime);
    CEntity *GetPointAtEntity();
};

class CTaskSimpleIKManager : public CTaskSimple
{
    CTaskSimpleIKChain *m_pIKChainTasks[4];
    bool8 m_aborting;
public:
    CTaskSimpleIKManager();
    virtual ~CTaskSimpleIKManager();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    int32 AddIKChainTask(CTaskSimpleIKChain *pIKChainTask, int32 slotID);
    void RemoveIKChainTask(int32 slotID);
    void BlendOut(int32 slotID, int32 blendOutTime);
    bool8 IsSlotEmpty(int32 slotID);
    CTaskSimpleIKChain *GetTaskAtSlot(int32 slotID);
};

class CPedAttractor;
class CScriptedEffectPair;

// Partial: Clone and GetTaskType are inline in Android's, which needs TaskTypes.h's values for them
// 0x14 bytes, as CPedAttractor::BroadcastArrival allocates it
class CTaskComplexWaitAtAttractor : public CTaskComplex
{
    CPedAttractor *m_pAttractor;
    int m_iSlot;
public:
    CTaskComplexWaitAtAttractor(CPedAttractor *, const int);
    virtual ~CTaskComplexWaitAtAttractor();
    int GetQueueSlot() const { return m_iSlot; }
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

// 0x10 bytes, as CPedAttractor::BroadcastArrival allocates it
class CTaskComplexUseAttractor : public CTaskComplex
{
    CPedAttractor *m_pAttractor;
public:
    CTaskComplexUseAttractor(CPedAttractor *);
    virtual ~CTaskComplexUseAttractor();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

// 0x24 bytes, as CPedAttractor::BroadcastArrival allocates it
class CTaskComplexUsePairedAttractor : public CTaskComplex
{
    CPedAttractor *m_pPedAttractor;
    CPed *m_pPartnerPed;
    bool m_bIsLeader;
    const CScriptedEffectPair *m_pCurrentEffectPair;
    int m_iPartnerProgress;
    int m_iSoloProgress;
public:
    CTaskComplexUsePairedAttractor(CPedAttractor *);
    virtual ~CTaskComplexUsePairedAttractor();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};
