// Partial: declarations are added as decompiled units need them.
#pragma once

class CPed;
class CTask;

enum
{
    TASK_PRIMARY_PHYSICAL_RESPONSE = 0,
    TASK_PRIMARY_EVENT_RESPONSE_TEMP,
    TASK_PRIMARY_EVENT_RESPONSE_NONTEMP,
    TASK_PRIMARY_PRIMARY,
    TASK_PRIMARY_DEFAULT,
    TASK_PRIMARY_MAX
};

enum
{
    TASK_SECONDARY_ATTACK = 0,
    TASK_SECONDARY_DUCK,
    TASK_SECONDARY_SAY,
    TASK_SECONDARY_FACIAL_COMPLEX,
    TASK_SECONDARY_PARTIAL_ANIM,
    TASK_SECONDARY_IK,
    TASK_SECONDARY_MAX
};

class CTaskManager
{
    CTask *m_tasks[TASK_PRIMARY_MAX];
    CTask *m_tasksSecondary[TASK_SECONDARY_MAX];
    CPed *m_pPed;
public:
    CTask *GetTask(const int iTaskPriority) const { return m_tasks[iTaskPriority]; }
    CTask *GetActiveTask() const;
    bool HasTaskSecondary(const CTask *pTaskSecondary) const;
};
