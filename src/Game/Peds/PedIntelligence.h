// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Event/EventGroup.h"
#include "../Task/TaskManager.h"

class CEntity;
class CPed;
class CTaskSimpleSwim;
class CVehicle;

// 0x34 bytes: the members aren't declared yet
class CEventHandler
{
    uint8 _pad00[0x34];
public:
    int GetCurrentEventType() const;
};

// Only what's used yet of the 0x4c bytes up to CPedIntelligence's next member
class CInterestingEvents
{
public:
    enum EType
    {
        EPedRevived = 11,
        EEmergencyServicesArrived,
        EPanickedPed,
        ECopKillingCriminal = 25,
    };
    void Add(CInterestingEvents::EType eType, CEntity *pEntity);
};

extern CInterestingEvents g_InterestingEvents;

class CVehicleScanner
{
    uint8 _pad00[0xc];
public:
    class CEntity *m_entities[16];  // 0x0c
    CVehicle *GetClosestVehicleInRange() const;
};

class CPedIntelligence
{
    CPed *m_pPed;
    CTaskManager m_taskManager;
    CEventHandler m_eventHandler;  // 0x34
    CEventGroup m_eventGroup;
    uint8 _padB4[0xD4 - 0xB4];  // 0xB4: not declared yet
    CVehicleScanner m_vehicleScanner;  // 0xD4
    uint8 _pad120[0x130 - 0x120];  // 0x120: not declared yet
    class CEntity *m_nearbyPeds[16];  // 0x130: m_pedScanner's m_entities, and CPedScanner isn't declared yet
    uint8 _pad170[0x274 - 0x170];  // 0x170: not declared yet
    int m_iStaticCounter;  // 0x274
    uint8 _pad278[0x294 - 0x278];  // 0x278: not declared yet
public:
    static const int ms_iStaticCounterStuckCount;
    int GetStaticCounter() const { return m_iStaticCounter; }
    class CEntity **GetNearbyPeds() { return m_nearbyPeds; }
    void AddTaskPrimary(CTask *pTask, const bool bForceNewTask)
    {
        m_taskManager.SetTask(pTask, TASK_PRIMARY_PRIMARY, bForceNewTask);
    }
    class CEntity **GetNearbyVehicles() { return m_vehicleScanner.m_entities; }
    CVehicle *GetClosestVehicleInRange() const { return m_vehicleScanner.GetClosestVehicleInRange(); }
    CEvent *AddEvent(CEvent &rEvent, const bool bForcePersistence)
    {
        return m_eventGroup.Add(rEvent, bForcePersistence);
    }
    bool HasEvent(const CEvent *pEvent) const { return m_eventGroup.HasEvent(pEvent); }
    void FlushImmediately(const bool bLocked);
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
    void SetPedDecisionMakerType(const int iType);
    void AddTaskDefault(CTask *pTask, const bool bForce) { m_taskManager.SetTask(pTask, TASK_PRIMARY_DEFAULT, bForce); }
    CTask *GetTaskPrimary() const { return m_taskManager.GetTask(TASK_PRIMARY_PRIMARY); }
    CTask *GetTaskDefault() const { return m_taskManager.GetTask(TASK_PRIMARY_DEFAULT); }
    CTask *GetTaskActive() const { return m_taskManager.GetActiveTask(); }
    void AddTaskSecondaryIK(CTask *pTask) { m_taskManager.SetTaskSecondary(pTask, TASK_SECONDARY_IK); }
    CTask *GetTaskSecondaryIK() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_IK); }
    CTask *GetTaskActiveSimplest() const { return m_taskManager.GetSimplestActiveTask(); }
    CTask *GetTaskSecondaryDuck() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_DUCK); }
    void AddTaskSecondaryAttack(CTask *pTask) { m_taskManager.SetTaskSecondary(pTask, TASK_SECONDARY_ATTACK); }
    CTask *GetTaskSecondaryAttack() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_ATTACK); }
    class CTask *GetTaskFighting() const;
    CTask *FindTaskByType(Int32 Type) const;
    CTaskManager &GetTaskManager() { return m_taskManager; }
    CTask *FindTaskActiveByType(const int iType) const { return m_taskManager.FindActiveTaskByType(iType); }
    int GetCurrentEventType() const { return m_eventHandler.GetCurrentEventType(); }
    CEventGroup &GetEventGroup() { return m_eventGroup; }
    CTaskSimpleSwim *GetTaskSwim() const;
    class CTaskSimpleJetPack *GetTaskJetPack() const;
    bool HasTaskSecondary(const CTask *pTaskSecondary) const { return m_taskManager.HasTaskSecondary(pTaskSecondary); }
};
