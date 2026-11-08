// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "Task.h"
#include "TaskTypes.h"

class CEntity;

class CTaskSimpleHitHead : public CTaskSimple
{
    bool m_bIsFinished;
    CAnimBlendAssociation *m_pAnim;
public:
    CTaskSimpleHitHead();
    virtual ~CTaskSimpleHitHead();
    virtual CTask *Clone() const { return new CTaskSimpleHitHead(); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_HIT_HEAD; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    static void FinishAnimHitHeadCB(CAnimBlendAssociation *pAnim, void *pData);
    // inline on PC: ProcessPed has it in place
    void StartAnim(CPed *pPed);
};

class CTaskSimpleEvasiveStep : public CTaskSimple
{
    CEntity *m_pTargetEntity;
    bool m_bIsFinished;
    CAnimBlendAssociation *m_pAnim;
public:
    CTaskSimpleEvasiveStep(CEntity *pTargetEntity);
    virtual ~CTaskSimpleEvasiveStep();
    virtual CTask *Clone() const { return new CTaskSimpleEvasiveStep(m_pTargetEntity); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_EVASIVE_STEP; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    static void FinishAnimEvasiveStepCB(CAnimBlendAssociation *pAnim, void *pData);
private:
    void StartAnim(CPed *pPed);
};

class CTaskSimpleEvasiveDive
{
public:
    static void FinishAnimEvasiveDiveCB(CAnimBlendAssociation *pAnim, void *pData);
};
