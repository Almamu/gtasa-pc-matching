// Partial: declarations are added as decompiled units need them.
#pragma once

#include "TaskGoTo.h"
#include "TaskTimer.h"
#include "TaskTypes.h"
#include "../Animation/AnimBlendAssociation.h"

class CCopPed;
class CPlayerPed;
class CVehicle;

class CTaskSimpleArrestPed : public CTaskSimple
{
    CPed *m_pArrestedPed;
    bool m_bIsFinished;
    CAnimBlendAssociation *m_pAnim;
public:
    CTaskSimpleArrestPed(CPed *pPed);
    virtual ~CTaskSimpleArrestPed();
    virtual CTask *Clone() const { return new CTaskSimpleArrestPed(m_pArrestedPed); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_ARREST_PED; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    static void FinishAnimArrestPedCB(CAnimBlendAssociation *pAnim, void *pData);
    CPed *GetTargetPed() { return m_pArrestedPed; }
private:
    void StartAnim(CPed *pPed);
};

class CTaskComplexArrestPed : public CTaskComplex
{
public:
    static const float ms_fArrestRange;
    static const float ms_fArrestAssistRange;
private:
    bool m_bNewTarget;
    CPed *m_pTargetPed;
    float m_fDistanceToTarget;
    float m_fAttackRange;
    float m_fArriveRange;
    const CVehicle *m_pVehicleAttemptedWithLockedDoor;
public:
    CTaskComplexArrestPed(CPed *pTargetPed);
    virtual ~CTaskComplexArrestPed();
    virtual CTask *Clone() const { return new CTaskComplexArrestPed(m_pTargetPed); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_ARREST_PED; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    CPed *GetTargetPed() { return m_pTargetPed; }
private:
    CTask *CreateSubTask(const int iSubTaskType, CPed *pPed);
};

class CTaskComplexPolicePursuit : public CTaskComplex
{
    uint8 m_bRoadBlockCop : 1;
    uint8 m_bPlayerInCullZone : 1;
    uint8 m_bCouldJoinPursuit : 1;
    CPed *m_pCopPed;
    CPlayerPed *m_pClosestPlayer;
public:
    CTaskComplexPolicePursuit();
    virtual ~CTaskComplexPolicePursuit();
    virtual CTask *Clone() const { return new CTaskComplexPolicePursuit(); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_POLICE_PURSUIT; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    bool CouldJoinPursuit() { return m_bCouldJoinPursuit; }
private:
    bool SetPursuit(CPed *pPed);
    void ClearPursuit(CPed *pPed);
    bool PersistPursuit(CPed *pPed);
    void SetWeapon(CPed *pPed);
    CTask *CreateSubTask(const int iSubTaskType, CPed *pPed) const;
};

class CTaskComplexBeCop : public CTaskComplexWanderCop
{
public:
    CTaskComplexBeCop(const int iMoveState, const int iDir, CTask *pTask)
        : CTaskComplexWanderCop(iMoveState, iDir)
    {
        m_pTaskToPerform = pTask;
    }
    virtual ~CTaskComplexBeCop() {}
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_BE_COP; }
    virtual CTask *Clone() const
    {
        CTask *pClone = NULL;
        if (m_pTaskToPerform)
            pClone = m_pTaskToPerform->Clone();
        return new CTaskComplexBeCop(m_iMoveState, m_iDir, pClone);
    }
};

class CTaskComplexKillCriminal : public CTaskComplex
{
    CPed *m_pCriminal;
    CCopPed *m_pCopPed;
    float m_timeToGetOutOfCar;
    bool m_bRandomise;
    bool m_bIAmFinished;
    bool m_bCantGetInCar;
    Int8 m_origDrivingMode;
    Int8 m_origMission;
    UInt8 m_origCruiseSpeed;
    bool m_bSetUp;
public:
    CTaskComplexKillCriminal(CPed *pCriminal, bool bRandomise);
    virtual ~CTaskComplexKillCriminal();
    virtual CTask *Clone() const { return new CTaskComplexKillCriminal(m_pCriminal, false); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_KILL_CRIMINAL; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    CPed *GetCriminal() { return m_pCriminal; }
    // libGTASA's DWARF declares this (TaskPolice.h:180); no libGTASA unit defines it: a payment (#2103)
    bool AddCriminalToKill(CPed *);
private:
    CTask *CreateSubTask(const int iSubTaskType, CPed *pPed, bool bForce) const;
    CPed *FindNextCriminalToKill(CPed *pPed, bool bAny);
    bool ChangeTarget(CPed *pPed);
};

class CTaskComplexCopInCar : public CTaskComplex
{
    CVehicle *m_pCopVehicle;
    CPed *m_pColleague;
    CPed *m_pTargetPed;
    CTaskTimer m_DriverGetOutTimer;
    CTaskTimer m_NextPursuitAttemptTimer;
    uint8 m_bIsDriver : 1;
    uint8 m_bArrivedAtDestination : 1;
    uint8 m_bFirstTimeStoppedVehicle : 1;
    uint8 m_bTargetInVehicleAtDriveMissionStart : 1;
public:
    CTaskComplexCopInCar(CVehicle *pCopVehicle, CPed *pColleague, CPed *pTargetPed, bool bIsDriver);
    virtual ~CTaskComplexCopInCar();
    virtual CTask *Clone() const
    {
        return new CTaskComplexCopInCar(m_pCopVehicle, m_pColleague, m_pTargetPed, m_bIsDriver);
    }
    virtual int GetTaskType() const { return CTaskTypes::TASK_COMPLEX_COP_IN_CAR; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    // the DWARF's declarations; nothing here calls them
    CPed *GetTargetPed();
    CVehicle *GetCopVehicle();
    void SetArrivedAtDestination() { m_bArrivedAtDestination = true; }
private:
    CTask *CreateSubTask(const int iSubTaskType, CPed *pPed) const;
};
