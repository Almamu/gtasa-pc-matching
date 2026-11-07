// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Event/EventGroup.h"
#include "../Task/TaskManager.h"

class CPed;
class CTaskSimpleSwim;

// 0x34 bytes: the members aren't declared yet
class CEventHandler
{
    uint8 _pad00[0x34];
public:
    int GetCurrentEventType() const;
};

class CPedIntelligence
{
    CPed *m_pPed;
    CTaskManager m_taskManager;
    CEventHandler m_eventHandler;  // 0x34
    CEventGroup m_eventGroup;
    uint8 _padB4[0x130 - 0xB4];  // 0xB4: not declared yet
    class CEntity *m_nearbyPeds[16];  // 0x130: m_pedScanner's m_entities, and CPedScanner isn't declared yet
    uint8 _pad170[0x294 - 0x170];  // 0x170: not declared yet
public:
    class CEntity **GetNearbyPeds() { return m_nearbyPeds; }
    void AddTaskPrimary(CTask *pTask, const bool bForceNewTask)
    {
        m_taskManager.SetTask(pTask, TASK_PRIMARY_PRIMARY, bForceNewTask);
    }
    CEvent *AddEvent(CEvent &rEvent, const bool bForcePersistence)
    {
        return m_eventGroup.Add(rEvent, bForcePersistence);
    }
    bool HasEvent(const CEvent *pEvent) const { return m_eventGroup.HasEvent(pEvent); }
    bool IsFriendlyWith(const CPed &otherPed) const;
    bool IsThreatenedBy(const CPed &otherPed) const;
    void RecordEventForScript(const int iEventType, const int iEventPriority);
    CTask *GetTaskEventResponse() const
    {
        CTask *p = m_taskManager.GetTask(TASK_PRIMARY_PHYSICAL_RESPONSE);
        if (p == NULL)
            p = m_taskManager.GetTask(TASK_PRIMARY_EVENT_RESPONSE_TEMP);
        if (p == NULL)
            p = m_taskManager.GetTask(TASK_PRIMARY_EVENT_RESPONSE_NONTEMP);
        return p;
    }
    CTask *GetTaskPrimary() const { return m_taskManager.GetTask(TASK_PRIMARY_PRIMARY); }
    CTask *GetTaskDefault() const { return m_taskManager.GetTask(TASK_PRIMARY_DEFAULT); }
    CTask *GetTaskActive() const { return m_taskManager.GetActiveTask(); }
    CTask *GetTaskSecondaryIK() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_IK); }
    class CTask *GetTaskFighting() const;
    CTask *FindTaskByType(Int32 Type) const;
    CTask *FindTaskActiveByType(const int iType) const { return m_taskManager.FindActiveTaskByType(iType); }
    void SetPedDecisionMakerType(const int iType);
    int GetCurrentEventType() const { return m_eventHandler.GetCurrentEventType(); }
    CEventGroup &GetEventGroup() { return m_eventGroup; }
    CTaskSimpleSwim *GetTaskSwim() const;
    class CTaskSimpleJetPack *GetTaskJetPack() const;
    bool HasTaskSecondary(const CTask *pTaskSecondary) const { return m_taskManager.HasTaskSecondary(pTaskSecondary); }
};
