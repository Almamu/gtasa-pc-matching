// Partial: declarations are added as decompiled units need them.
#pragma once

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

// 0x40 bytes: CTaskComplexPlayHandSignalAnim::CreateSubTask allocates it
class CTaskComplexSequence : public CTaskComplex
{
    int m_iProgress;
    CTask *m_tasks[8];
    int m_iRepeatMode;
    int m_iRepeatProgress;
    bool m_bCanBeEmptied;
    int m_iRefCount;
public:
    CTaskComplexSequence();
    virtual ~CTaskComplexSequence();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    bool AddTask(CTask *pTask);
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
