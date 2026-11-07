// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "Task.h"
#include "TaskTypes.h"

class CTaskSimpleShakeFist : public CTaskSimple
{
    bool m_bIsFinished;
    CAnimBlendAssociation *m_pAnim;
public:
    CTaskSimpleShakeFist();
    virtual ~CTaskSimpleShakeFist();
    virtual CTask *Clone() const { return new CTaskSimpleShakeFist(); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_SHAKE_FIST; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    static void FinishAnimShakeFistCB(CAnimBlendAssociation *pAnim, void *pData);
private:
    void StartAnim(CPed *pPed);
};

class CTaskSimpleHoldEntity
{
public:
    static void FinishAnimHoldEntityCB(CAnimBlendAssociation *pAnim, void *pData);
};
