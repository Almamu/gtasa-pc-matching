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

class CTaskComplexUseSwatRope : public CTaskComplex
{
public:
    static const float ms_fJumpHeight;
    static const float ms_fRopeSpeed;
    static const float ms_fAbseilSpeed;
    static const float ms_fAbseilTurnSpeed;
private:
    int m_iRopeID;  // 0xc
    float m_fPositionAlongRope;  // 0x10
    uint8 m_bAbseilingFromHeli : 1;  // 0x14
    CHeli *m_pHeli;  // 0x18
public:
    CTaskComplexUseSwatRope(const int);
    CTaskComplexUseSwatRope(const int, CHeli *);
    virtual ~CTaskComplexUseSwatRope();
    virtual CTask *Clone() const
    {
        if (m_bAbseilingFromHeli)
            return new CTaskComplexUseSwatRope(m_iRopeID, m_pHeli);
        else
            return new CTaskComplexUseSwatRope(m_iRopeID);
    }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual int GetTaskType() const;
    virtual bool IsInterruptable(const CPed *pPed) const { return false; }
    virtual bool AbortUrgently(CPed *pPed) { return false; }
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
private:
    CTask *CreateSubTask(const int iSubTaskType, CPed *pPed) const;
};
