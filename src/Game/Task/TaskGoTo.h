// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Task.h"
#include "TaskTypes.h"
#include "../Maths/Vector.h"

class CObject;

// 0x38 bytes, what CEntryExit::TransitionStarted allocates
class CTaskComplexGotoDoorAndOpen : public CTaskComplex
{
    CObject *m_pDoor;
    CVector m_target1;
    CVector m_target2;
    uint8 _pad28[0x10];  // 0x28: m_timer and the flags, not declared yet
public:
    CTaskComplexGotoDoorAndOpen(CObject *);
    CTaskComplexGotoDoorAndOpen(const CVector &, const CVector &);
    virtual ~CTaskComplexGotoDoorAndOpen();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_GOTO_DOOR_AND_OPEN; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};
