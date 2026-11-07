// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>
#include "../Core/dma.h"
#include "../Maths/Vector.h"

class CEntity;
class CPed;
class CPedGroup;
class CTask;
class CVector;
class CVehicle;

class CEvent
{
    int m_iAccumulatedTime;
    bool m_bIsPersistent;
public:
    CEvent();
    virtual ~CEvent();  // vtable 0
    static void *operator new(size_t nSize);
    static void operator delete(void *pVoid);
    void ForcePersistence(const bool b) { m_bIsPersistent = b; }
    virtual int GetEventType() const = 0;  // vtable 1
    virtual int GetEventPriority() const = 0;  // vtable 2
    virtual int GetLifeTime() const = 0;  // vtable 3
    virtual CEvent *Clone() const = 0;  // vtable 4
    virtual bool AffectsPed(CPed *pPed) const { return true; }  // vtable 5
    virtual bool AffectsPedGroup(CPedGroup *pPedGroup) const { return true; }  // vtable 6
    virtual bool IsCriminalEvent() const { return false; }  // vtable 7
    virtual void ReportCriminalEvent(CPed *pPed) const {}  // vtable 8
    virtual bool HasEditableResponse() const { return false; }  // vtable 9
    virtual CEntity *GetSourceEntity() const { return NULL; }  // vtable 10
    virtual bool TakesPriorityOver(const CEvent &otherEvent) const
    {
        return GetEventPriority() >= otherEvent.GetEventPriority();
    }  // vtable 11
    virtual float GetLocalSoundLevel() const { return 0.0f; }  // vtable 12
    virtual bool DoInformVehicleOccupants(CPed *pPed) const { return false; }  // vtable 13
    float GetSoundLevel(const CEntity *pSourceEnt, const CVector &vecMicPos) const;
    static float CalcSoundLevelIncrement(float fOrig, float fAdd);
    void Tick() { m_iAccumulatedTime++; }
    void UnTick() { m_iAccumulatedTime--; }
    virtual bool IsValid(CPed *pPed) const;  // vtable 14
    virtual bool CanBeInterruptedBySameEvent() const { return false; }  // vtable 15
};

class CInformFriendsEvent
{
    friend class CInformFriendsEventQueue;
    CPed *m_pPedToInform;
    CEvent *m_pEvent;
    int m_informTime;
public:
    CInformFriendsEvent();
    ~CInformFriendsEvent();
    void Process();
    void Set(CPed *pPed, CEvent *pEvent, const int iTime);
    void Flush();
};

class CInformFriendsEventQueue
{
    static CInformFriendsEvent ms_informFriendsEvents[8];
public:
    CInformFriendsEventQueue();
    ~CInformFriendsEventQueue();
    static void Init();
    static bool Add(CPed *pPedToInform, CEvent *pEvent);
    static void Process();
    static void Flush();
};

class CInformGroupEvent
{
    friend class CInformGroupEventQueue;
    CPed *m_pPedWhoInformed;
    CPedGroup *m_pPedWhoInformedGroup;
    CEvent *m_pEvent;
    int m_informTime;
public:
    CInformGroupEvent();
    ~CInformGroupEvent();
    void Process();
    void Set(CPed *pPed, CPedGroup *pGroup, CEvent *pEvent, const int iTime);
    void Flush();
};

class CInformGroupEventQueue
{
    static CInformGroupEvent ms_informGroupEvents[8];
public:
    CInformGroupEventQueue();
    ~CInformGroupEventQueue();
    static void Init();
    static bool Add(CPed *pPedWhoInformed, CPedGroup *pPedGroup, CEvent *pEvent);
    static void Process();
    static void Flush();
};

class CEventEditableResponse : public CEvent
{
public:
    bool m_bWitnessedFirstHand;  // 0x0c
protected:
    int16 m_iTaskType;  // 0x0e
    int16 m_iFacialTaskType;  // 0x10
public:
    CEventEditableResponse();
    virtual ~CEventEditableResponse();  // vtable 0
    virtual CEvent *Clone() const  // vtable 4
    {
        CEventEditableResponse *pClone = (CEventEditableResponse *)CloneEditable();
        pClone->m_iTaskType = m_iTaskType;
        pClone->m_iFacialTaskType = m_iFacialTaskType;
        pClone->m_bWitnessedFirstHand = m_bWitnessedFirstHand;
        return pClone;
    }
    virtual bool HasEditableResponse() const { return true; }  // vtable 9
    virtual CEvent *CloneEditable() const = 0;  // vtable 16
    void SetResponseTaskType(const int iTaskType) { m_iTaskType = iTaskType; }
    void ComputeResponseTaskType(CPed *pPed, const bool bUseInGroupDecisionMaker);
    void ComputeResponseTaskType(CPedGroup *pPedGroup);
    int GetResponseTaskType() const { return m_iTaskType; }
    bool ComputeResponseTaskOfType(CPed *pPed, const int iTaskTypeToSeek) const;
    bool WillRespond() const;
    bool InformGroup(CPed *pPed) const;
    bool InformRespectedFriends(CPed *pPed) const;
    bool InformVehicleOccupants(CPed *pPed) const;
    bool TriggerLookAt(CPed *pPed) const;
};

class CEventDamage : public CEventEditableResponse
{
    uint8 _pad14[0x24 - 0x14];  // 0x14: m_pInflictor, m_nDamageTime, m_eWeaponUsed, m_eHitZone, not declared yet
    uint8 m_iPedHitDir;  // 0x24
    uint8 m_bJumpedOutOfMovingCar : 1;  // 0x25
    uint8 m_bFallDown : 1;
    uint8 m_bAnimAdded : 1;
    uint8 m_bWitnessedInVehicle : 1;
    uint8 m_bStealthMode : 1;
    uint8 _pad26[0x40 - 0x26];  // 0x26: m_nAnimGroup to m_fAnimPlaySpeed and the start of m_pedDamageResponse, not declared yet
    bool m_bKilled;  // 0x40: m_pedDamageResponse's, not declared yet
public:
    bool GetIsStealthMode() const { return m_bStealthMode; }
    bool HasKilledPed() const { return m_bKilled && m_bWitnessedFirstHand; }
};

class CEventScriptCommand : public CEvent
{
protected:
    int m_iTaskPriority;  // 0x0c
    CTask *m_pTask;  // 0x10
    bool m_bAcceptWhenDead;  // 0x14
public:
    CEventScriptCommand(const int, CTask *, const bool);
    virtual ~CEventScriptCommand();  // vtable 0
    virtual int GetEventType() const { return 32; }  // vtable 1
    virtual int GetEventPriority() const;  // vtable 2
    virtual int GetLifeTime() const { return 0; }  // vtable 3
    virtual CEvent *Clone() const;  // vtable 4
    virtual bool AffectsPed(CPed *pPed) const;  // vtable 5
    virtual bool IsValid(CPed *pPed) const;  // vtable 14
    virtual bool TakesPriorityOver(const CEvent &otherEvent) const;  // vtable 11
    virtual CTask *CloneScriptTask() const;  // vtable 16
    CTask *GetTask() const { return m_pTask; }
};

// 0x24 bytes (CWaterCannon::PushPeds' local). Android's inline virtuals are declared without their bodies until
// Events.cpp is decompiled
class CEventHitByWaterCannon : public CEvent
{
    CVector m_vPos;  // 0x0c
    CVector m_vVel;  // 0x18
public:
    CEventHitByWaterCannon(const CVector &, const CVector &);
    virtual ~CEventHitByWaterCannon();  // vtable 0
    virtual int GetEventType() const;  // vtable 1
    virtual int GetEventPriority() const;  // vtable 2
    virtual int GetLifeTime() const;  // vtable 3
    virtual CEvent *Clone() const;  // vtable 4
    virtual bool AffectsPed(CPed *pPed) const;  // vtable 5
    virtual float GetLocalSoundLevel() const;  // vtable 12
    const CVector &GetPosition() const { return m_vPos; }
    const CVector &GetVelocity() const { return m_vVel; }
};

class CEventDraggedOutCar : public CEventEditableResponse
{
    CPed *m_pDraggingPed;  // 0x14
    CVehicle *m_pVehicle;  // 0x18
    bool m_bWasDriver;  // 0x1c
public:
    CEventDraggedOutCar(const CVehicle *, const CPed *, const bool);
    virtual ~CEventDraggedOutCar();  // vtable 0
    virtual int GetEventType() const;  // vtable 1
    virtual int GetEventPriority() const;  // vtable 2
    virtual int GetLifeTime() const;  // vtable 3
    virtual CEvent *CloneEditable() const;  // vtable 16
};

class CEventPedEnteredMyVehicle : public CEventEditableResponse
{
    CPed *m_pPedThatEnteredVehicle;  // 0x14
    CVehicle *m_pVehicle;  // 0x18
    int m_iTargetDoor;  // 0x1c
public:
    CEventPedEnteredMyVehicle(const CPed *, const CVehicle *, const int);
    virtual ~CEventPedEnteredMyVehicle();  // vtable 0
    virtual int GetEventType() const;  // vtable 1
    virtual int GetEventPriority() const;  // vtable 2
    virtual int GetLifeTime() const;  // vtable 3
    virtual CEvent *CloneEditable() const;  // vtable 16
};

class CEventVehicleToSteal : public CEvent
{
    CVehicle *m_pVehicle;  // 0x0c
public:
    CEventVehicleToSteal(CVehicle *);
    virtual ~CEventVehicleToSteal();  // vtable 0
    virtual int GetEventType() const;  // vtable 1
    virtual int GetEventPriority() const;  // vtable 2
    virtual int GetLifeTime() const;  // vtable 3
    virtual CEvent *Clone() const;  // vtable 4
    virtual bool AffectsPed(CPed *pPed) const;  // vtable 5
};

class CEventAcquaintancePed : public CEventEditableResponse
{
protected:
    CPed *m_pAcquaintancePed;  // 0x14
public:
    CEventAcquaintancePed(CPed *);
    virtual ~CEventAcquaintancePed();  // vtable 0
    virtual int GetEventType() const = 0;  // vtable 1
    virtual int GetEventPriority() const = 0;  // vtable 2
    virtual int GetLifeTime() const;  // vtable 3
    virtual bool AffectsPed(CPed *pPed) const;  // vtable 5
    virtual bool AffectsPedGroup(CPedGroup *pPedGroup) const;  // vtable 6
    virtual CEntity *GetSourceEntity() const;  // vtable 10
    virtual bool TakesPriorityOver(const CEvent &otherEvent) const;  // vtable 11
    virtual bool CanBeInterruptedBySameEvent() const;  // vtable 15
    virtual CEvent *CloneEditable() const = 0;  // vtable 16
    CPed *GetAcquaintancePed() const { return m_pAcquaintancePed; }
};

class CEventAcquaintancePedHate : public CEventAcquaintancePed
{
public:
    CEventAcquaintancePedHate(CPed *pAcquaintancePed);
    virtual ~CEventAcquaintancePedHate() {}  // vtable 0
    virtual int GetEventType() const;  // vtable 1
    virtual int GetEventPriority() const;  // vtable 2
    virtual CEvent *CloneEditable() const;  // vtable 16
};

class CEventGroupEvent : public CEvent
{
    CPed *m_pDistressedPed;  // 0x0c
    CEvent *m_pEvent;  // 0x10
public:
    CEventGroupEvent(CPed *, CEvent *);
    virtual ~CEventGroupEvent();  // vtable 0
    virtual int GetEventType() const { return 47; }  // vtable 1
    virtual int GetEventPriority() const { return 41; }  // vtable 2
    virtual int GetLifeTime() const { return 0; }  // vtable 3
    virtual CEvent *Clone() const { return new CEventGroupEvent(m_pDistressedPed, m_pEvent->Clone()); }  // vtable 4
    virtual bool AffectsPed(CPed *pPed) const;  // vtable 5
    virtual bool AffectsPedGroup(CPedGroup *pPedGroup) const;  // vtable 6
    virtual float GetLocalSoundLevel() const { return 100.0f; }  // vtable 12
    CPed *GetDistressedPed() const { return m_pDistressedPed; }
    CEvent *GetBaseEvent() const { return m_pEvent; }
    bool BaseEventTakesPriorityOverBaseEvent(const CEventGroupEvent &other) const;
};

class CEventPlayerCommandToGroup : public CEventEditableResponse
{
protected:
    int m_iType;  // 0x14
    CPed *m_pPed;  // 0x18
public:
    CEventPlayerCommandToGroup(const int, CPed *);
    virtual ~CEventPlayerCommandToGroup();  // vtable 0
    virtual int GetLifeTime() const { return 0; }  // vtable 3
    virtual bool AffectsPed(CPed *pPed) const { return false; }  // vtable 5
    virtual bool AffectsPedGroup(CPedGroup *pPedGroup) const;  // vtable 6
    virtual CEntity *GetSourceEntity() const { return (CEntity *)m_pPed; }  // vtable 10
    virtual bool TakesPriorityOver(const CEvent &otherEvent) const;  // vtable 11
    int GetCommandType() const { return m_iType; }
    CPed *GetSourcePed() const { return m_pPed; }
};

class CEventPlayerCommandToGroupAttack : public CEventPlayerCommandToGroup
{
public:
    CEventPlayerCommandToGroupAttack(CPed *pPed)
        : CEventPlayerCommandToGroup(0, pPed)
    {
    }
    virtual int GetEventType() const { return 71; }  // vtable 1
    virtual int GetEventPriority() const { return 44; }  // vtable 2
    virtual CEvent *CloneEditable() const { return new CEventPlayerCommandToGroupAttack(m_pPed); }  // vtable 16
    virtual bool AffectsPedGroup(CPedGroup *pPedGroup) const;  // vtable 6
};

class CEventPlayerCommandToGroupGather : public CEventPlayerCommandToGroup
{
public:
    CEventPlayerCommandToGroupGather(CPed *pPed)
        : CEventPlayerCommandToGroup(2, pPed)
    {
    }
    virtual ~CEventPlayerCommandToGroupGather() {}  // vtable 0
    virtual int GetEventType() const { return 76; }  // vtable 1
    virtual int GetEventPriority() const { return 45; }  // vtable 2
    virtual CEvent *CloneEditable() const { return new CEventPlayerCommandToGroupGather(m_pPed); }  // vtable 16
};
