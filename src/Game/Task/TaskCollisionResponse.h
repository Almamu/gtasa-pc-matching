// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "Task.h"
#include "TaskTypes.h"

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

class CTaskSimpleEvasiveStep
{
public:
    static void FinishAnimEvasiveStepCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleEvasiveDive
{
public:
    static void FinishAnimEvasiveDiveCB(CAnimBlendAssociation *pAnim, void *pData);
};
