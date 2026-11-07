// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "../Maths/Vector.h"
#include "Task.h"
#include "TaskTypes.h"

class CEntity;
class CPed;
class CVehicle;

class CTaskSimpleGunControl : public CTaskSimple
{
    bool m_bIsFinished;
    CEntity *m_pTargetEntity;
    CVector m_vecTargetPos;
    CVector m_vecMoveTarget;
    int32 m_nDuration;
    int16 m_nBurstLength;
    int8 m_nFiringTask;
    float m_fAttackFreq;
    uint32 m_nNextAttackTime;
    bool m_bFirstTime;
    bool m_bBlockedLOS;
    bool8 m_bAimImmediate;
public:
    CTaskSimpleGunControl(CEntity *, const CVector *, const CVector *, int8, int16, int32);
    virtual ~CTaskSimpleGunControl();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
};

class CTaskSimpleThrowProjectile
{
public:
    static void FinishAnimThrowProjectileCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleBeKickedOnGround
{
public:
    static void FinishAnimBeKickedOnGroundCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleBeHitWhileMoving
{
public:
    static void FinishAnimBeHitWhileMovingCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleBeHit
{
public:
    static void FinishAnimBeHitCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleFight
{
public:
    static void FinishMeleeAnimCB(CAnimBlendAssociation *pAnim, void *pData);
};

enum eGunCommand
{
    GCOMMAND_NONE,
    GCOMMAND_AIM,
    GCOMMAND_FIRE,
    GCOMMAND_FIREBURST,
    GCOMMAND_RELOAD,
    GCOMMAND_PISTOLWHIP,
    GCOMMAND_END_LEISURE,
    GCOMMAND_END_NOW,
};

class CTaskSimpleUseGun : public CTaskSimple
{
    uint8 _pad08[0x10 - 8];
    int8 m_nLastCommand;  // 0x10
    uint8 _pad11[0x3c - 0x11];
public:
    CTaskSimpleUseGun(CEntity *, CVector, int8, int16, bool8);
    virtual ~CTaskSimpleUseGun();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    bool ControlGun(CPed *pPed, CEntity *pTargetEntity, int8 nCommand);
    void ClearAnim(CPed *pPed);
    int8 GetCurrentCommand() const { return m_nLastCommand; }
    static void FinishGunAnimCB(CAnimBlendAssociation *pAnim, void *pData);
};

// 0x38 bytes
class CTaskComplexKillPedOnFoot : public CTaskComplex
{
public:
    // m_nDuckingConditions' bits (the DWARF's anonymous enum, TaskAttack.h:779)
    enum
    {
        NO_DUCKING = 0,
        DUCK_WHEN_PLAYER_SHOOTING = 1,
        DUCK_WHEN_I_SHOOT = 2,
        DUCK_RANDOMLY = 4,
    };
    // m_nCompetence's values (the DWARF's anonymous enum, TaskAttack.h:787)
    enum
    {
        COMPETENCE_CRAP,
        COMPETENCE_AVERAGE,
        COMPETENCE_GOOD,
    };
private:
    uint8 _pad0c[0x10 - 0xc];
    CPed *m_pTargetPed;  // 0x10
    uint8 _pad14[0x38 - 0x14];
public:
    CTaskComplexKillPedOnFoot(CPed *, int32, uint32, uint32, uint32, int32);
    virtual ~CTaskComplexKillPedOnFoot();
    CPed *GetTargetPed() { return m_pTargetPed; }
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

// 0x18 bytes
class CTaskComplexKillAllThreats : public CTaskComplex
{
    uint32 m_nDuckingConditions;
    uint32 m_nTimeToDuck;
    uint32 m_nPercentageDuckChance;
public:
    CTaskComplexKillAllThreats(const uint32, const uint32, const uint32);
    virtual ~CTaskComplexKillAllThreats();  // vtable 0
    virtual CTask *Clone() const  // vtable 2
    {
        return new CTaskComplexKillAllThreats(m_nDuckingConditions, m_nTimeToDuck, m_nPercentageDuckChance);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_KILL_ALL_THREATS; }  // vtable 5
    virtual CTask *CreateNextSubTask(CPed *pPed);  // vtable 10
    virtual CTask *CreateFirstSubTask(CPed *pPed);  // vtable 11
    virtual CTask *ControlSubTask(CPed *pPed);  // vtable 12
private:
    CPed *GetNextThreatPed(CPed &ped) const;
};

// 0x14 bytes
class CTaskComplexKillPedGroupOnFoot : public CTaskComplex
{
    int m_iGroupID;
    CPed *m_pCurrentPed;
public:
    CTaskComplexKillPedGroupOnFoot(const int, CPed *);
    virtual ~CTaskComplexKillPedGroupOnFoot();  // vtable 0
    virtual CTask *Clone() const { return new CTaskComplexKillPedGroupOnFoot(m_iGroupID, m_pCurrentPed); }  // vtable 2
    virtual int GetTaskType() const { return CTaskTypes::TASK_KILL_PED_GROUP_ON_FOOT; }  // vtable 5
    virtual CTask *CreateNextSubTask(CPed *pPed);  // vtable 10
    virtual CTask *CreateFirstSubTask(CPed *pPed);  // vtable 11
    virtual CTask *ControlSubTask(CPed *pPed);  // vtable 12
private:
    CTask *CreateSubTask(const int iSubTaskType, CPed *pPed) const;
    CPed *ComputeNearestLivingGroupPed(const CPed &ped, const bool bFlag) const;
};

// 0x20 bytes
class CTaskSimpleStealthKill : public CTaskSimple
{
    bool m_bAttacker;
    CPed *m_pOtherPed;
    AssocGroupId m_nAnimGroup;
    bool m_bIsFinished;
    bool m_bAnimAdded;
    CAnimBlendAssociation *m_pAnim;
    uint32 m_nWaitForAnimCounter;
public:
    CTaskSimpleStealthKill(bool, CPed *, AssocGroupId);
    virtual ~CTaskSimpleStealthKill();  // vtable 0
    virtual CTask *Clone() const
    {
        return new CTaskSimpleStealthKill(m_bAttacker, m_pOtherPed, m_nAnimGroup);
    }  // vtable 2
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_STEALTH_KILL; }  // vtable 5
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);  // vtable 7
    virtual bool ProcessPed(CPed *pPed);  // vtable 9
    static void FinishAnimStealthKillCB(CAnimBlendAssociation *pAnim, void *pData);
    const bool GetIsAttacker() const { return m_bAttacker; }
    const CPed *GetOtherPed() const;
    const AssocGroupId GetAnimGroup() const { return m_nAnimGroup; }
    CAnimBlendAssociation *GetCurrentAnim() const;
private:
    void ManageAnim(CPed *pPed);
};

// 0x10 bytes
class CTaskComplexKillPedFromBoat : public CTaskComplex
{
    CPed *m_pTargetPed;
public:
    CTaskComplexKillPedFromBoat(CPed *);
    virtual ~CTaskComplexKillPedFromBoat();  // vtable 0
    virtual CTask *Clone() const { return new CTaskComplexKillPedFromBoat(m_pTargetPed); }  // vtable 2
    virtual int GetTaskType() const { return CTaskTypes::TASK_KILL_PED_FROM_BOAT; }  // vtable 5
    virtual CTask *CreateNextSubTask(CPed *pPed);  // vtable 10
    virtual CTask *CreateFirstSubTask(CPed *pPed);  // vtable 11
    virtual CTask *ControlSubTask(CPed *pPed);  // vtable 12
};

class CTaskSimpleSetCharIgnoreWeaponRangeFlag : public CTaskSimple
{
    Bool8 m_bIgnoreRange;
public:
    CTaskSimpleSetCharIgnoreWeaponRangeFlag(const Bool8 bIgnoreRange)
        : CTaskSimple(),
          m_bIgnoreRange(bIgnoreRange)
    {
    }
    virtual ~CTaskSimpleSetCharIgnoreWeaponRangeFlag() {}  // vtable 0
    virtual CTask *Clone() const { return new CTaskSimpleSetCharIgnoreWeaponRangeFlag(m_bIgnoreRange); }  // vtable 2
    virtual int GetTaskType() const  // vtable 5
    {
        return CTaskTypes::TASK_SIMPLE_SET_CHAR_IGNORE_WEAPON_RANGE_FLAG;
    }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent) { return false; }  // vtable 7
    virtual bool ProcessPed(CPed *pPed);  // vtable 9
};

// 0x18 bytes
class CTaskComplexSeekCoverUntilTargetDead : public CTaskComplex
{
    int m_iGroupId;
    CPed *m_pTargetPed;
    CPed *m_pCoverPed;
public:
    CTaskComplexSeekCoverUntilTargetDead(const int);
    CTaskComplexSeekCoverUntilTargetDead(CPed *);
    virtual ~CTaskComplexSeekCoverUntilTargetDead();  // vtable 0
    virtual CTask *Clone() const  // vtable 2
    {
        if (m_iGroupId >= 0)
            return new CTaskComplexSeekCoverUntilTargetDead(m_iGroupId);
        return new CTaskComplexSeekCoverUntilTargetDead(m_pTargetPed);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_SEEK_COVER_UNTIL_TARGET_DEAD; }  // vtable 5
    virtual CTask *CreateNextSubTask(CPed *pPed);  // vtable 10
    virtual CTask *CreateFirstSubTask(CPed *pPed);  // vtable 11
    virtual CTask *ControlSubTask(CPed *pPed);  // vtable 12
private:
    CPed *GetTargetPed() const;
    CPed *GetCoverPed(CPed *pPed) const;
    void SetPedCoverPoint(CPed *, CPed *, CVector &) const;
};

// 0x20 bytes
class CTaskComplexDestroyCar : public CTaskComplex
{
    uint8 _pad0c[0x20 - 0xc];
public:
    CTaskComplexDestroyCar(CVehicle *, uint32, uint32, uint32);
    virtual ~CTaskComplexDestroyCar();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

// 0x10 bytes
class CTaskComplexRoadRage : public CTaskComplex
{
    CPed *m_pTargetPed;
public:
    CTaskComplexRoadRage(CPed *);
    virtual ~CTaskComplexRoadRage();  // vtable 0
    virtual CTask *Clone() const { return new CTaskComplexRoadRage(m_pTargetPed); }  // vtable 2
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_ROAD_RAGE; }  // vtable 5
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);  // vtable 7
    virtual CTask *CreateFirstSubTask(CPed *pPed);  // vtable 11
    virtual CTask *CreateNextSubTask(CPed *pPed);  // vtable 10
    virtual CTask *ControlSubTask(CPed *pPed);  // vtable 12
    void CalculateSearchPositionAndRanges(CPed *);
private:
    CTask *CreateSubTask(const int iSubTaskType, CPed *pPed) const;
};

// 0x44 bytes
class CTaskSimpleGangDriveBy : public CTaskSimple
{
    uint8 _pad08[0x44 - 8];
public:
    CTaskSimpleGangDriveBy(CEntity *, const CVector *, float, int8, int8, bool);
    virtual ~CTaskSimpleGangDriveBy();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
};
