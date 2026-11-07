// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "Task.h"

class CTaskSimpleHitHead : public CTaskSimple
{
    bool m_bIsFinished;
    CAnimBlendAssociation *m_pAnim;
public:
    CTaskSimpleHitHead();
    virtual ~CTaskSimpleHitHead();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    static void FinishAnimHitHeadCB(CAnimBlendAssociation *pAnim, void *pData);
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

class CTaskComplexWalkRoundCar : public CTaskComplex
{
public:
    const bool GoingForDoor() const;
};
