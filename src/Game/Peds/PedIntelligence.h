// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Event/EventGroup.h"
#include "../EventHandler/EventHandler.h"
#include "../Task/TaskManager.h"
#include "../Task/TaskTimer.h"

class CEntity;
class CPed;
class CTaskSimpleSwim;
class CVehicle;

// from 0x238 of CPedIntelligence: only what's used here, and its end isn't known
class CPedAcquaintanceScanner
{
    friend class CPedIntelligence;
public:
    static float ms_fThresholdDotProduct;
protected:
    CTaskTimer m_timer;  // 0x00
    bool m_bActivatedEverywhere;  // 0x0c
    bool m_bActivatedInVehicle;  // 0x0d
    bool m_bActivatedDuringScriptCommands;  // 0x0e
public:
    CPedAcquaintanceScanner(const bool bActivatedEverywhere, const bool bActivatedInVehicle,
                            const bool bActivatedDuringScriptCommands)
    {
        m_bActivatedEverywhere = bActivatedEverywhere;
        m_bActivatedInVehicle = bActivatedInVehicle;
        m_bActivatedDuringScriptCommands = bActivatedDuringScriptCommands;
    }
    void SetActivationState(const bool bActivatedEverywhere, const bool bActivatedInVehicle,
                            const bool bActivatedDuringScriptCommands)
    {
        m_bActivatedEverywhere = bActivatedEverywhere;
        m_bActivatedInVehicle = bActivatedInVehicle;
        m_bActivatedDuringScriptCommands = bActivatedDuringScriptCommands;
    }
    void FindClosestAcquaintance(CPed &ped, const int iAcquaintanceScanTypeExclusive, CEntity **ppNearbyPeds,
                                 const int iMaxNumPeds, CPed *&pAcquaintancePed, int &iAcquaintancePedScanType);
};

class CInterestingEvents
{
public:
    enum EType
    {
        EPedsChatting = 1,
        EPedRevived = 11,
        EEmergencyServicesArrived,
        EPanickedPed,
        ERoadRage = 18,
        EFistFight,
        EGangAttackingPed = 23,
        EGangFight,
        ECopKillingCriminal,
    };
    uint8 _pad000[0x12c];  // 0x000: not declared yet
    uint8 m_bIsActive : 1;  // 0x12c
    void Add(CInterestingEvents::EType eType, CEntity *pEntity);
    bool IsActive() { return m_bIsActive; }
};

extern CInterestingEvents g_InterestingEvents;

// Only what's used yet of the 0x4c bytes up to CPedIntelligence's next member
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
    uint8 _padB4[0xC4 - 0xB4];  // 0xB4: not declared yet
    int m_iMaxNumFriendsToInform;  // 0xC4
    float m_fMaxInformFriendDistance;  // 0xC8
    uint8 _padCC[0xD4 - 0xCC];  // 0xCC: not declared yet
    CVehicleScanner m_vehicleScanner;  // 0xD4
    uint8 _pad120[0x130 - 0x120];  // 0x120: not declared yet
    class CEntity *m_nearbyPeds[16];  // 0x130: m_pedScanner's m_entities, and CPedScanner isn't declared yet
    uint8 _pad170[0x238 - 0x170];  // 0x170: not declared yet
    CPedAcquaintanceScanner m_acquaintanceScanner;  // 0x238: in m_eventScanner
    uint8 _pad248[0x274 - 0x248];  // 0x248: not declared yet
    int m_iStaticCounter;  // 0x274
    uint8 _pad278[0x294 - 0x278];  // 0x278: not declared yet
public:
    static const int ms_iStaticCounterStuckCount;
    void FlushIntelligence();
    float CanSeeEntityWithLights(const CEntity *pTargetEnt, bool bHasSeenEnt) const;
    void SetInformRespectedFriends(const float f, const int N)
    {
        m_fMaxInformFriendDistance = f;
        m_iMaxNumFriendsToInform = N;
    }
    int GetMaxNumRespectedFriendsToInform() const { return m_iMaxNumFriendsToInform; }
    float GetMaxInformRespectedFriendDistance() const { return m_fMaxInformFriendDistance; }
    int GetStaticCounter() const { return m_iStaticCounter; }
    class CEntity **GetNearbyPeds() { return m_nearbyPeds; }
    CTask *GetTaskSecondaryFacialComplex() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_FACIAL_COMPLEX); }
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
    void ClearTasks(const bool bClearMainTask, const bool bClearSecondaryTask);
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
    void AddTaskSecondaryFacialComplex(CTask *pTask)
    {
        m_taskManager.SetTaskSecondary(pTask, TASK_SECONDARY_FACIAL_COMPLEX);
    }
    void AddTaskDefault(CTask *pTask, const bool bForce) { m_taskManager.SetTask(pTask, TASK_PRIMARY_DEFAULT, bForce); }
    CTask *GetNonTempTaskEventResponse() const
    {
        CTask *p = m_taskManager.GetTask(TASK_PRIMARY_PHYSICAL_RESPONSE);
        if (p == NULL)
            p = m_taskManager.GetTask(TASK_PRIMARY_EVENT_RESPONSE_NONTEMP);
        return p;
    }
    CEvent *GetEventOfType(const int iEventType) const { return m_eventGroup.GetEventOfType(iEventType); }
    CTask *GetTaskPrimary() const { return m_taskManager.GetTask(TASK_PRIMARY_PRIMARY); }
    CTask *GetTaskDefault() const { return m_taskManager.GetTask(TASK_PRIMARY_DEFAULT); }
    CTask *GetTaskActive() const { return m_taskManager.GetActiveTask(); }
    void AddTaskSecondaryPartialAnim(CTask *pTask) { m_taskManager.SetTaskSecondary(pTask, TASK_SECONDARY_PARTIAL_ANIM); }
    CTask *GetTaskSecondaryPartialAnim() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_PARTIAL_ANIM); }
    void AddTaskSecondaryIK(CTask *pTask) { m_taskManager.SetTaskSecondary(pTask, TASK_SECONDARY_IK); }
    CTask *GetTaskSecondaryIK() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_IK); }
    CTask *GetTaskActiveSimplest() const { return m_taskManager.GetSimplestActiveTask(); }
    CTask *GetTaskSecondaryDuck() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_DUCK); }
    void AddTaskSecondaryAttack(CTask *pTask) { m_taskManager.SetTaskSecondary(pTask, TASK_SECONDARY_ATTACK); }
    CTask *GetTaskSecondaryAttack() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_ATTACK); }
    class CTaskSimpleFight *GetTaskFighting() const;
    CTask *FindTaskByType(Int32 Type) const;
    int GetMoveStateFromGoToTask() const;
    CVehicle *IsInACarOrEnteringOne();
    class CTaskSimpleUseGun *GetTaskUseGun() const;
    class CTaskSimpleThrowProjectile *GetTaskThrow() const;
    CTaskManager &GetTaskManager() { return m_taskManager; }
    CTask *FindTaskActiveByType(const int iType) const { return m_taskManager.FindActiveTaskByType(iType); }
    int GetCurrentEventType() const { return m_eventHandler.GetCurrentEventType(); }
    void SetPedThreatScannerActivationState(const bool bActivatedEverywhere, const bool bActivatedInVehicle,
                                            const bool bActivatedDuringScriptCommands)
    {
        m_acquaintanceScanner.SetActivationState(bActivatedEverywhere, bActivatedInVehicle,
                                                 bActivatedDuringScriptCommands);
    }
    CEventGroup &GetEventGroup() { return m_eventGroup; }
    CTaskSimpleSwim *GetTaskSwim() const;
    class CTaskSimpleDuck *GetTaskDuck(bool bSecondaryVersionOnly) const;
    void SetTaskDuckSecondary(uint16 nTime);
    void ClearTaskDuckSecondary();
    class CTaskSimpleHoldEntity *GetTaskHold(bool bIgnoreCheckingForSimplestActiveTask) const;
    class CTaskSimpleJetPack *GetTaskJetPack() const;
    bool HasTaskSecondary(const CTask *pTaskSecondary) const { return m_taskManager.HasTaskSecondary(pTaskSecondary); }
};
