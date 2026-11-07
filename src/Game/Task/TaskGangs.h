// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimManager.h"
#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "Task.h"
#include "TaskGoTo.h"
#include "TaskTimer.h"
#include "TaskTypes.h"

class CEntity;
class CEvent;
class CPed;
class CPedGroup;
class CTask;
class CVehicle;

class CTaskComplexGangLeader
{
public:
    static AnimationId GetRandomGangAmbientAnim(CPed *pPed, CEntity *objectBeingHeld);
    static bool8 ShouldLoadGangAnims();
    static void DoGangAbuseSpeech(CPed *pPed1, CPed *pPed2);
};

class CTaskSimpleGoToPointFine : public CTaskSimpleGoTo
{
    float m_moveBlendRatio;
public:
    CTaskSimpleGoToPointFine(float, CVector, float, CEntity *);
    virtual ~CTaskSimpleGoToPointFine();
    virtual CTask *Clone() const
    {
        return new CTaskSimpleGoToPointFine(m_moveBlendRatio, m_vTarget, m_fTargetRadius, NULL);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_GO_TO_POINT_FINE; }
    void Finish(CPed *pPed);
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    void SetTargetPos(CVector targetPos);
    void SetMoveRatio(float moveRatio);
};

// 0x58 bytes
class CTaskComplexTrackEntity : public CTaskComplex
{
    CEntity *m_pEntity;  // 0xc
    CVector m_offsetPos;  // 0x10
    bool8 m_useSprint;  // 0x1c
    int32 m_giveUpTime;  // 0x20
    float m_nodeRouteDist;  // 0x24
    float m_giveUpDist;  // 0x28
    bool8 m_localOffset;  // 0x2c
    CTaskTimer m_timer;  // 0x30
    float m_moveBlendRatio;  // 0x3c
    float m_targetBlendRatio;  // 0x40
    CVector m_targetPos;  // 0x44
    float m_distToTargetSq;  // 0x50
    bool8 m_entityStopped;  // 0x54
public:
    CTaskComplexTrackEntity(CEntity *, CVector, bool8, int32, float, float, bool8);
    virtual ~CTaskComplexTrackEntity();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_TRACK_ENTITY; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    float GetDistToTargetSq();
    void SetOffsetPos(CVector offsetPos);
private:
    void CalcTargetPos(CPed *pPed);
    void CalcMoveRatio(CPed *pPed);
};

class CTaskSimpleDoHandSignal : public CTaskSimple
{
    bool8 m_initialised;
public:
    CTaskSimpleDoHandSignal();
    virtual ~CTaskSimpleDoHandSignal();
    virtual CTask *Clone() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_DO_HAND_SIGNAL; }
    virtual bool ProcessPed(CPed *pPed);
};

class CTaskComplexSignalAtPed : public CTaskComplex
{
    CPed *m_pPed;
    int32 m_initialPause;
    bool8 m_playAnimAtEnd;
    bool8 m_animsReferenced;
public:
    CTaskComplexSignalAtPed(CPed *, int32, bool8);
    virtual ~CTaskComplexSignalAtPed();
    virtual CTask *Clone() const { return new CTaskComplexSignalAtPed(m_pPed, 0, m_playAnimAtEnd); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_SIGNAL_AT_PED; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};
