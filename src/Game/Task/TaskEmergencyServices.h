// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "../Core/dma.h"
#include "Task.h"
#include "TaskTypes.h"

class CHeli;

class CTaskSimpleGiveCPR
{
public:
    static void FinishGiveCPRAnimCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskComplexPresentIDToCop : public CTaskComplex
{
    CPed *m_pHassleCop;
public:
    CTaskComplexPresentIDToCop(CPed *);
    virtual ~CTaskComplexPresentIDToCop();
    virtual CTask *Clone() const { return new CTaskComplexPresentIDToCop(m_pHassleCop); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_PRESENT_ID_TO_COP; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
private:
    CTask *CreateSubTask(const int iSubTaskType, const CPed *pPed) const;
    float ComputeTargetHeading(const CPed &ped) const;
};
