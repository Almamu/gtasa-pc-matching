// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "Task.h"

class CTaskComplexSignalAtPed : public CTaskComplex
{
    CPed *m_pPed;
    int32 m_initialPause;
    bool8 m_playAnimAtEnd;
    bool8 m_animsReferenced;
public:
    CTaskComplexSignalAtPed(CPed *, int32, bool8);
    virtual ~CTaskComplexSignalAtPed();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};
