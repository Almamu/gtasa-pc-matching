// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "Task.h"
#include "TaskTypes.h"

class CEntity;
class CPed;
class CVector;

class CTaskSimpleGetUp
{
public:
    static void FinishAnimGetUpCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleFall : public CTaskSimple
{
public:
    static const float ms_fFallingLoopStart;
    static const float ms_fFallingLoopEnd;
private:
    bool m_bIsFinished;  // 0x08
    AnimationId m_animID;  // 0x0c
    AssocGroupId m_animGroup;  // 0x10
    CAnimBlendAssociation *m_pAnim;  // 0x14
    uint32 m_nPauseLength;
    uint32 m_nPauseCountdown;
public:
    CTaskSimpleFall(const AnimationId, const AssocGroupId, uint32);
    virtual ~CTaskSimpleFall();  // vtable 0
    virtual CTask *Clone() const { return new CTaskSimpleFall(m_animID, m_animGroup, m_nPauseLength); }  // vtable 2
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_FALL; }  // vtable 5
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);  // vtable 7
    virtual bool ProcessPed(CPed *pPed);  // vtable 9
    CAnimBlendAssociation *GetAnim() { return m_pAnim; }
    static void FinishAnimFallCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleJump
{
public:
    static void FinishAnimLaunchCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleClimb
{
public:
    // sub_6803a0: it calls ScanToGrab (sub_67fd30) with the last three arguments false, as Android's does
    static CEntity *TestForClimb(CPed *pPed, CVector &vecTargetPos, float &fGrabHeading, uint8 &nSurfaceType,
                                 bool bLaunch);
};

class CTaskSimpleInAir
{
public:
    static void DeleteInAirAnimCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleLand
{
public:
    static void FinishAnimLandCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskComplexFallAndGetUp : public CTaskComplex
{
    AnimationId m_animID;  // 0x0c
    AssocGroupId m_animGroup;  // 0x10
    int m_iDownTime;  // 0x14
public:
    CTaskComplexFallAndGetUp(const AnimationId, const AssocGroupId, const int);
    CTaskComplexFallAndGetUp(const int, const int);
    virtual ~CTaskComplexFallAndGetUp();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void SetDownTime(const int iDownTime);
    bool IsFalling() const;
};
