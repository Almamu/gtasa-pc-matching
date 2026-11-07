// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Event/EventGroup.h"
#include "../Task/TaskManager.h"

class CPed;
class CTaskSimpleSwim;

class CPedIntelligence
{
    CPed *m_pPed;
    CTaskManager m_taskManager;
    uint8 _pad34[0x34];  // 0x34: m_eventHandler, not declared yet
    CEventGroup m_eventGroup;
    uint8 _padB4[0xE0 - 0xB4];  // 0xB4: not declared yet
    class CEntity *m_nearbyVehicles[16];  // 0xE0: m_vehicleScanner's m_entities, and CVehicleScanner isn't declared yet
    uint8 _pad120[0x130 - 0x120];  // 0x120: not declared yet
    class CEntity *m_nearbyPeds[16];  // 0x130: m_pedScanner's m_entities, and CPedScanner isn't declared yet
    uint8 _pad170[0x294 - 0x170];  // 0x170: not declared yet
public:
    class CEntity **GetNearbyPeds() { return m_nearbyPeds; }
    class CEntity **GetNearbyVehicles() { return m_nearbyVehicles; }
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
    CTask *GetTaskActiveSimplest() const { return m_taskManager.GetSimplestActiveTask(); }
    CTask *GetTaskSecondaryDuck() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_DUCK); }
    class CTask *GetTaskFighting() const;
    CTask *FindTaskByType(Int32 Type) const;
    CEventGroup &GetEventGroup() { return m_eventGroup; }
    CTaskSimpleSwim *GetTaskSwim() const;
    class CTaskSimpleJetPack *GetTaskJetPack() const;
    bool HasTaskSecondary(const CTask *pTaskSecondary) const { return m_taskManager.HasTaskSecondary(pTaskSecondary); }
};
