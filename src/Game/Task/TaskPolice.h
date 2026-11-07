// Partial: declarations are added as decompiled units need them.
#pragma once

#include "TaskGoTo.h"
#include "TaskTypes.h"
#include "../Animation/AnimBlendAssociation.h"

class CTaskSimpleArrestPed
{
public:
    static void FinishAnimArrestPedCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskComplexBeCop : public CTaskComplexWanderCop
{
public:
    CTaskComplexBeCop(const int iMoveState, const int iDir, CTask *pTask)
        : CTaskComplexWanderCop(iMoveState, iDir)
    {
        m_pTaskToPerform = pTask;
    }
    virtual ~CTaskComplexBeCop() {}
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_BE_COP; }
    virtual CTask *Clone() const
    {
        CTask *pTask = NULL;
        if (m_pTaskToPerform)
            pTask = m_pTaskToPerform->Clone();
        return new CTaskComplexBeCop(m_iMoveState, m_iDir, pTask);
    }
};
