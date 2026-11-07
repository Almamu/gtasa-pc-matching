// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>
#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "../ModelInfo/PedModelInfo.h"
#include "../Weapons/WeaponInfo.h"

class CEntity;
class CPed;
class CPedGroup;
class CTask;
struct InteriorInfo_t;
class Interior_c;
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
    virtual CEvent *Clone() const;  // vtable 4
    virtual bool HasEditableResponse() const { return true; }  // vtable 9
    virtual CEvent *CloneEditable() const = 0;  // vtable 16
    void SetResponseTaskType(const int iTaskType) { m_iTaskType = iTaskType; }
    void ComputeResponseTaskType(CPed *pPed, const bool bUseInGroupDecisionMaker);
    bool ComputeResponseTaskOfType(CPed *pPed, const int iTaskTypeToSeek) const;
    bool WillRespond() const;
    bool InformGroup(CPed *pPed) const;
    bool InformRespectedFriends(CPed *pPed) const;
    bool InformVehicleOccupants(CPed *pPed) const;
    bool TriggerLookAt(CPed *pPed) const;
};

// Partial: of Android's eEventPriorityList, only what's been needed
enum eEventPriorityList
{
    E_PRIORITY_IN_AIR = 61,
    E_PRIORITY_KNOCK_OFF_BIKE = 70,
    E_PRIORITY_SCRIPT_COMMAND_SP,
};

class CPedDamageResponse
{
public:
    float m_fHealthLost;
    float m_fArmourLost;
    bool m_bKilled;
    bool m_bInstantKill;
    bool m_bDamageCalculated;
    bool m_bAffectsPed;
    void SetDamageCalculated() { m_bDamageCalculated = true; }
};

class CPedDamageResponseCalculator
{
    const CEntity *m_pInflictor;
    float m_fRawDamage;
    ePedPieceTypes m_eHitZone;
    eWeaponType m_eWeaponUsed;
    bool m_bJumpedOutOfMovingCar;
public:
    CPedDamageResponseCalculator(const CEntity *, const float, const eWeaponType, const ePedPieceTypes, const bool);
    ~CPedDamageResponseCalculator();
    void ComputeDamageResponse(CPed *pVictim, CPedDamageResponse &damageResponse, const bool bTriggerPainAudio);
};

class CEventDamage : public CEventEditableResponse
{
    CEntity *m_pInflictor;  // 0x14
    uint32 m_nDamageTime;  // 0x18
    eWeaponType m_eWeaponUsed;  // 0x1c
    int32 m_eHitZone;  // 0x20: ePedPieceTypes, not declared yet
    uint8 m_iPedHitDir;  // 0x24
    uint8 m_bJumpedOutOfMovingCar : 1;  // 0x25
    uint8 m_bFallDown : 1;
    uint8 m_bAnimAdded : 1;
    uint8 m_bWitnessedInVehicle : 1;
    uint8 m_bStealthMode : 1;
    uint8 _pad26[0x38 - 0x26];  // 0x26: m_nAnimGroup to m_fAnimPlaySpeed, not declared yet
    CPedDamageResponse m_pedDamageResponse;  // 0x38
public:
    CEventDamage(CEntity *, const uint32, const eWeaponType, const ePedPieceTypes, const uint8, const bool, const bool);
    virtual ~CEventDamage();  // vtable 0
    virtual int GetEventType() const;  // vtable 1
    virtual int GetEventPriority() const;  // vtable 2
    virtual int GetLifeTime() const;  // vtable 3
    virtual bool AffectsPed(CPed *pPed) const;  // vtable 5
    virtual CEvent *CloneEditable() const;  // vtable 16
    CPedDamageResponse &GetDamageResponseData() { return m_pedDamageResponse; }
    bool GetIsStealthMode() const { return m_bStealthMode; }
    bool HasKilledPed() const { return m_pedDamageResponse.m_bKilled && m_bWitnessedFirstHand; }
    eWeaponType GetWeaponUsed() const { return m_eWeaponUsed; }
    bool GetFallDown() { return m_bFallDown; }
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

class CEventInteriorUseInfo : public CEvent
{
public:
    InteriorInfo_t *m_pInteriorInfo;  // 0x0c
    Interior_c *m_pInterior;  // 0x10
    int32 m_duration;  // 0x14
    bool8 m_doInstantly;  // 0x18
    CEventInteriorUseInfo(InteriorInfo_t *pInteriorInfo, Interior_c *pInterior, int32 duration, bool8 doInstantly);
    virtual ~CEventInteriorUseInfo() {}  // vtable 0
    virtual int GetEventType() const;  // vtable 1
    virtual int GetEventPriority() const;  // vtable 2
    virtual int GetLifeTime() const;  // vtable 3
    virtual CEvent *Clone() const;  // vtable 4
    virtual bool AffectsPed(CPed *pPed) const;  // vtable 5
    virtual bool IsValid(CPed *pPed) const;  // vtable 14
};
