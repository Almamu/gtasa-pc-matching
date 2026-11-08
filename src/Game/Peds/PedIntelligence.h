// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>

#include "../Core/dma.h"
#include "../Event/EventGroup.h"
#include "../EventHandler/EventHandler.h"
#include "../Task/TaskManager.h"
#include "../Task/TaskTimer.h"

class C2dEffect;
class CEntity;
class CObject;
class CPed;
class CTaskSimpleSwim;
class CVector;
class CVehicle;

class CVehiclePotentialCollisionScanner
{
public:
    static const float ms_fMinAvoidSpeed;
};

class CPedPotentialCollisionScanner
{
public:
    static const float ms_fPedAvoidDistance;
};

class CObjectPotentialCollisionScanner
{
public:
    static const float ms_fObjectAvoidDistance;
};

class CEntityScanner
{
    friend class CPedIntelligence;
public:
    // ScanForEntitiesInRange's iScanType: which sector list it scans (the DWARF's anonymous enum, PedIntelligence.h:87)
    enum
    {
        VEHICLE_SCAN,
        PED_SCAN,
        OBJECT_SCAN,
    };
    enum
    {
        MAX_NUM_ENTITIES = 16
    };
protected:
    CTickCounter m_timer;  // 0x04
    CEntity *m_entities[MAX_NUM_ENTITIES];  // 0x0c
    CEntity *m_pClosestEntity;  // 0x4c
public:
    ~CEntityScanner();
    CEntity **GetEntitiesInRange() { return m_entities; }
protected:
    virtual void ScanForEntitiesInRange(const int iScanType, const CPed &ped);  // vtable 0
    CEntity *GetClosestEntity() const { return m_pClosestEntity; }
public:
    void Clear();
};

class CVehicleScanner : public CEntityScanner
{
public:
    void ScanForVehiclesInRange(const CPed &ped);
    CVehicle *GetClosestVehicleInRange() const;
};

class CPedScanner : public CEntityScanner
{
public:
    void ScanForPedsInRange(const CPed &ped);
    CPed *GetClosestPedInRange() const;
};

class CObjectScanner : public CEntityScanner
{
public:
    void ScanForObjectsInRange(const CPed &ped);
    CObject *GetClosestObjectInRange() const;
};

class CAttractorScanner
{
    friend class CPedIntelligence;
    bool m_bActivated;  // 0x00
    CTaskTimer m_timer;  // 0x04
    C2dEffect *m_pPreviousEffect;  // 0x10
    CEntity *m_pPreviousEntity;  // 0x14
    CEntity *m_entities[10];  // 0x18
    C2dEffect *m_effects[10];  // 0x40
    float m_minDistanceSquared[10];  // 0x68
public:
    ~CAttractorScanner();
    void Clear();
    void SetEffectInUse(C2dEffect *pEffect) { m_pPreviousEffect = pEffect; }
    C2dEffect *GetEffectInUse() const { return m_pPreviousEffect; }
};

class CBuildingPotentialCollisionScanner
{
    CTaskTimer m_timer;
public:
    void ScanForBuildingPotentialCollisionEvents(const CPed &ped);
};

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
    void SetTimer(int32 msTime);
};

class CSexyPedScanner
{
    friend class CPedIntelligence;
    CTaskTimer m_timer;
private:
    bool IsScanPermitted(const CPed &ped) const;
};

class CVehicleThreats;

class CVehicleThreatScanner
{
public:
    void ScanForVehicleThreatEvents(const CPed &ped, const CVehicleThreats &vehicleThreats, CEntity **ppNearbyVehicles,
                                    const int iMaxNumVehicles, CEventGroup *pEventGroup) const;
};

// 0xd4 bytes, from 0x18c of CPedIntelligence
class CEventScanner
{
    friend class CPedIntelligence;
public:
    // ScanForEventsNow's iScanType: which scanner to run at once (the DWARF's anonymous enum, PedIntelligence.h:844)
    enum
    {
        VEHICLE_POTENTIAL_COLLISION_SCAN,
        BUILDING_POTENTIAL_COLLISION_SCAN,
        OBJECT_POTENTIAL_COLLISION_SCAN,
        PED_POTENTIAL_COLLISION_SCAN,
        ATTRACTOR_SCAN,
        PED_ACQUAINTANCE_SCAN,
        SEXY_PED_SCAN,
    };
private:
    int32 m_startTime;  // 0x00
    uint8 _pad04[0x18];  // 0x04: m_vehicleCollisionScanner and m_objectCollisionScanner, not declared yet
    CAttractorScanner m_attractorScanner;  // 0x1c
    CPedAcquaintanceScanner m_acquaintanceScanner;  // 0xac
    uint8 _padBC[0x18];  // 0xbc: m_sexyPedScanner and m_fireScanner, not declared yet
public:
    ~CEventScanner();
    void Clear();
    void ScanForEventsNow(const CPed &ped, const int iScanType);
};

class CInterestingEvents
{
public:
    enum EType
    {
        EPedsChatting = 1,
        EPedSunbathing,
        EPedUsingAttractor,
        ESexyCar = 8,
        EPedRevived = 11,
        EEmergencyServicesArrived,
        EPanickedPed,
        ECarCrash = 17,
        ERoadRage = 18,
        EFistFight,
        ECarJacking,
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

class CPedIntelligence
{
    friend class CRunningScript;
    CPed *m_pPed;
    CTaskManager m_taskManager;
    CEventHandler m_eventHandler;  // 0x34
    CEventGroup m_eventGroup;  // 0x68
    int m_iDecisionMakerType;  // 0xB4
    int m_iDecisionMakerTypeInGroup;  // 0xB8
    float m_fHearingRange;  // 0xBC
    float m_fSeeingRange;  // 0xC0
    int m_iMaxNumFriendsToInform;  // 0xC4
    float m_fMaxInformFriendDistance;  // 0xC8
    float m_fFollowNodeThresholdDistance;  // 0xCC
    int8 m_iNextEventResponseSequence;  // 0xD0
    uint8 m_iHighestPriorityEventType;  // 0xD1
    uint8 m_iHighestPriorityEventPriority;  // 0xD2
    CVehicleScanner m_vehicleScanner;  // 0xD4
    CPedScanner m_pedScanner;  // 0x124
    uint8 _pad174[0x18C - 0x174];  // 0x174: m_mentalState, not declared yet
    CEventScanner m_eventScanner;  // 0x18C
    uint8 _pad260[0x274 - 0x260];  // 0x260: not declared yet
    int m_iStaticCounter;  // 0x274
    uint8 _pad278[0x294 - 0x278];  // 0x278: not declared yet
public:
    float CanSeeEntityWithLights(const CEntity *pTargetEnt, bool bHasSeenEnt) const;
    CPedIntelligence(CPed *pPed);
    void ProcessFirst();
    ~CPedIntelligence();
    static void *operator new(size_t nSize);
    static void *operator new(size_t nSize, int32 index);
    static void operator delete(void *pVoid);
    static void operator delete(void *pVoid, int32 index);
    static const int ms_iStaticCounterStuckCount;
    static const float ms_fSenseRangeOfMissionPeds;
    static int ms_iDesiredMoveState;
    void FlushIntelligence();
    void SetFollowNodeThresholdDistance(const float f) { m_fFollowNodeThresholdDistance = f; }
    CEventScanner *GetEventScanner() { return &m_eventScanner; }
    float GetFollowNodeThresholdDistance() const { return m_fFollowNodeThresholdDistance; }
    int GetMaxNumRespectedFriendsToInform() const { return m_iMaxNumFriendsToInform; }
    float GetMaxInformRespectedFriendDistance() const { return m_fMaxInformFriendDistance; }
    int GetStaticCounter() const { return m_iStaticCounter; }
    class CEntity **GetNearbyPeds() { return m_pedScanner.GetEntitiesInRange(); }
    CTask *GetTaskSecondaryFacialComplex() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_FACIAL_COMPLEX); }
    void AddTaskPrimary(CTask *pTask, const bool bForceNewTask)
    {
        m_taskManager.SetTask(pTask, TASK_PRIMARY_PRIMARY, bForceNewTask);
    }
    class CEntity **GetNearbyVehicles() { return m_vehicleScanner.GetEntitiesInRange(); }
    CVehicle *GetClosestVehicleInRange() const { return m_vehicleScanner.GetClosestVehicleInRange(); }
    // inline in Android; PC calls an out-of-line copy (421050)
    void IncrementAngerAtPlayer(const int iAnger);
    CPed *GetClosestPedInRange() const { return m_pedScanner.GetClosestPedInRange(); }
    // inline in Android; PC calls an out-of-line copy (421050)
    CEvent *AddEvent(CEvent &rEvent, const bool bForcePersistence)
    {
        return m_eventGroup.Add(rEvent, bForcePersistence);
    }
    bool HasEvent(const CEvent *pEvent) const { return m_eventGroup.HasEvent(pEvent); }
    void FlushImmediately(const bool bLocked);
    void ClearTasks(const bool bClearMainTask, const bool bClearSecondaryTask);
    bool IsFriendlyWith(const CPed &otherPed) const;
    bool IsThreatenedBy(const CPed &otherPed) const;
    bool IsPedGoingForCarDoor();
    void ClearTaskEventResponse() { m_taskManager.ClearTaskEventResponse(); }
    void AddTaskSecondarySay(CTask *pTask) { m_taskManager.SetTaskSecondary(pTask, TASK_SECONDARY_SAY); }
    void RemoveEvent(CEvent *pEvent) { m_eventGroup.Remove(pEvent); }
    void TickEvents() { m_eventGroup.TickEvents(); }
    void RemoveInvalidEvents(bool bEverythingButScriptEvents)
    {
        m_eventGroup.RemoveInvalidEvents(bEverythingButScriptEvents);
    }
    void ReorganiseEvents() { m_eventGroup.Reorganise(); }
    CEvent *GetHighestPriorityEvent() const { return m_eventGroup.GetHighestPriorityEvent(); }
    void StopTimers(const CEvent *pEvent) { m_taskManager.StopTimers(pEvent); }
    int GetNextEventResponseSequence() const { return m_iNextEventResponseSequence; }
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
    int GetPedDecisionMakerType() const { return m_iDecisionMakerType; }
    void AddTaskSecondaryFacialComplex(CTask *pTask)
    {
        m_taskManager.SetTaskSecondary(pTask, TASK_SECONDARY_FACIAL_COMPLEX);
    }
    void ProcessAfterPreRender();
    void ProcessEventHandler();
    void Process();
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
    void AddTaskSecondary(CTask *pTask, const int iType) { m_taskManager.SetTaskSecondary(pTask, iType); }
    void AddTaskSecondaryPartialAnim(CTask *pTask) { m_taskManager.SetTaskSecondary(pTask, TASK_SECONDARY_PARTIAL_ANIM); }
    CTask *GetTaskSecondaryPartialAnim() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_PARTIAL_ANIM); }
    void AddTaskSecondaryIK(CTask *pTask) { m_taskManager.SetTaskSecondary(pTask, TASK_SECONDARY_IK); }
    CTask *GetTaskSecondaryIK() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_IK); }
    CTask *GetTaskActiveSimplest() const { return m_taskManager.GetSimplestActiveTask(); }
    CTask *GetTaskSecondaryDuck() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_DUCK); }
    void AddTaskSecondaryAttack(CTask *pTask) { m_taskManager.SetTaskSecondary(pTask, TASK_SECONDARY_ATTACK); }
    CTask *GetTaskSecondaryAttack() const { return m_taskManager.GetTaskSecondary(TASK_SECONDARY_ATTACK); }
    class CTaskSimpleFight *GetTaskFighting() const;
    CTask *FindTaskEventResponseByType(const int iType) const
    {
        CTask *p = m_taskManager.FindTaskByType(TASK_PRIMARY_EVENT_RESPONSE_TEMP, iType);
        if (!p)
            p = m_taskManager.FindTaskByType(TASK_PRIMARY_EVENT_RESPONSE_NONTEMP, iType);
        return p;
    }
    CTask *FindTaskPrimaryByType(const int iType) const { return m_taskManager.FindTaskByType(TASK_PRIMARY_PRIMARY, iType); }
    CTask *FindTaskDefaultByType(const int iType) const { return m_taskManager.FindTaskByType(TASK_PRIMARY_DEFAULT, iType); }
    CTask *FindTaskByType(Int32 Type) const;
    int GetMoveStateFromGoToTask() const;
    CVehicle *IsInACarOrEnteringOne();
    class CTaskSimpleUseGun *GetTaskUseGun() const;
    CTaskManager &GetTaskManager() { return m_taskManager; }
    CTask *FindTaskActiveByType(const int iType) const { return m_taskManager.FindActiveTaskByType(iType); }
    int GetCurrentEventType() const { return m_eventHandler.GetCurrentEventType(); }
    void SetPedThreatScannerActivationState(const bool bActivatedEverywhere, const bool bActivatedInVehicle,
                                            const bool bActivatedDuringScriptCommands)
    {
        m_eventScanner.m_acquaintanceScanner.SetActivationState(bActivatedEverywhere, bActivatedInVehicle,
                                                                bActivatedDuringScriptCommands);
    }
    CEventGroup &GetEventGroup() { return m_eventGroup; }
    CTaskSimpleSwim *GetTaskSwim() const;
    void SetTaskDuckSecondary(uint16 nTime);
    class CTaskSimpleHoldEntity *GetTaskHold(bool bIgnoreCheckingForSimplestActiveTask) const;
    class CTaskSimpleJetPack *GetTaskJetPack() const;
    class CTaskSimpleInAir *GetTaskInAir() const;
    class CTaskSimpleClimb *GetTaskClimb() const;
    bool HasTaskSecondary(const CTask *pTaskSecondary) const { return m_taskManager.HasTaskSecondary(pTaskSecondary); }
    void SetPedDecisionMakerTypeInGroup(const int iType);
    void RestorePedDecisionMakerType();
    void SetInformRespectedFriends(const float f, const int N)
    {
        m_fMaxInformFriendDistance = f;
        m_iMaxNumFriendsToInform = N;
    }
    void SetHearingRange(const float fRange);
    void SetSeeingRange(const float fRange);
    bool IsInHearingRange(const CVector &vTarget) const;
    bool IsInSeeingRange(const CVector &vTarget) const;
    int GetMaxNumPedsInRange() const { return CEntityScanner::MAX_NUM_ENTITIES; }
    bool FindRespectedFriendInInformRange();
    bool IsRespondingToEvent(const int iEventType) const;
    void AddTaskPhysResponse(CTask *pTask, const bool bForce);
    void AddTaskEventResponseTemp(CTask *pTask, const bool bForce);
    void AddTaskEventResponseNonTemp(CTask *pTask, const bool bForce);
    void AddTaskPrimaryMaybeInGroup(CTask *pTask, const bool bAcceptWhenDead);
    class CTaskSimpleThrowProjectile *GetTaskThrow() const;
    bool GetUsingParachute() const;
    void ClearTaskDuckSecondary();
    C2dEffect *GetEffectInUse() const;
    void SetEffectInUse(C2dEffect *pEffect);
    void AddTaskSecondaryDuck(CTask *pTask) { m_taskManager.SetTaskSecondary(pTask, TASK_SECONDARY_DUCK); }
    class CTaskSimpleDuck *GetTaskDuck(bool bSecondaryVersionOnly) const;
    CEvent *GetCurrentEvent() const { return m_eventHandler.GetCurrentEvent(); }
    static bool8 AreFriends(const CPed &ped1, const CPed &ped2);
};
