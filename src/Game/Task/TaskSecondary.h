// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "Task.h"

class CTaskSimpleShakeFist
{
public:
    static void FinishAnimShakeFistCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskComplexFacial : public CTaskComplex
{
    uint8 _pad0c[0x20 - 0xc];  // 0x0c: not declared yet
public:
    CTaskComplexFacial();
    virtual ~CTaskComplexFacial();
    virtual CTask *Clone() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskSimpleHoldEntity
{
public:
    static void FinishAnimHoldEntityCB(CAnimBlendAssociation *pAnim, void *pData);
};
