// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "Task.h"
#include "TaskTypes.h"

class CTaskSimpleGetUp
{
public:
    static void FinishAnimGetUpCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleFall
{
public:
    static void FinishAnimFallCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleJump
{
public:
    static void FinishAnimLaunchCB(CAnimBlendAssociation *pAnim, void *pData);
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

class CTaskComplexGetUpAndStandStill : public CTaskComplex
{
public:
    CTaskComplexGetUpAndStandStill();
    virtual ~CTaskComplexGetUpAndStandStill();  // vtable 0
    virtual CTask *Clone() const { return new CTaskComplexGetUpAndStandStill(); }  // vtable 1
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GET_UP_AND_STAND_STILL; }  // vtable 4
    virtual CTask *CreateNextSubTask(CPed *pPed);  // vtable 8
    virtual CTask *CreateFirstSubTask(CPed *pPed);  // vtable 9
    virtual CTask *ControlSubTask(CPed *pPed);  // vtable 10
};
