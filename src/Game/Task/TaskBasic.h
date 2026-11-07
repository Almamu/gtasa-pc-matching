// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Task.h"
#include "TaskTypes.h"
#include "../Animation/AnimBlendAssociation.h"
#include "Task.h"
#include "TaskTimer.h"

class CPed;

class CTaskSimplePause : public CTaskSimple
{
    CTaskTimer m_timer;
    int m_iPauseTime;
public:
    CTaskSimplePause(const int iPauseTime);
    virtual ~CTaskSimplePause();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
};

class CTaskSimpleStandStill : public CTaskSimple
{
protected:
    int m_iDuration;
    CTaskTimer m_timer;
    bool m_bForever;
    bool m_bTillStopped;
    float m_fIdleBlendDelta;
public:
    CTaskSimpleStandStill(const int, const bool, const bool, float);
    virtual ~CTaskSimpleStandStill();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
};

class CTaskSimpleUninterruptable : public CTaskSimple
{
public:
    CTaskSimpleUninterruptable() {}
    virtual ~CTaskSimpleUninterruptable() {}
    virtual CTask *Clone() const { return new CTaskSimpleUninterruptable(); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_UNINTERRUPTABLE; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
    {
        return iPriority == ABORT_PRIORITY_IMMEDIATE ? true : false;
    }
    virtual bool ProcessPed(CPed *pPed) { return false; }
};

class CTaskSimpleDie
{
public:
    static void FinishAnimDieCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleSitDown
{
public:
    static void FinishAnimSitDownCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleStandUp
{
public:
    static void FinishAnimStandUpCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleTurn180
{
public:
    static void FinishAnimTurn180CB(CAnimBlendAssociation *pAnim, void *pData);
};

class CScriptedBrainTaskStore
{
public:
    static CTask *GetTask(const CPed *pPed);
};
