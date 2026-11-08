// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "Task.h"
#include "TaskTimer.h"
#include "../Maths/Vector.h"

class CTaskSimpleHitHead : public CTaskSimple
{
    bool m_bIsFinished;
    CAnimBlendAssociation *m_pAnim;
public:
    CTaskSimpleHitHead();
    virtual ~CTaskSimpleHitHead();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    static void FinishAnimHitHeadCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleEvasiveStep
{
public:
    static void FinishAnimEvasiveStepCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleEvasiveDive
{
public:
    static void FinishAnimEvasiveDiveCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CPointRoute;
class CVehicle;

// 0x58 bytes (ComputeVehiclePotentialPassiveCollisionResponse's operator new)
class CTaskComplexWalkRoundCar : public CTaskComplex
{
    int8 m_iMoveState;
    uint8 m_bGoingForDoor : 1;
    uint8 m_bNewVehicle : 1;
    int8 m_iDirectionGoingRoundCar : 4;
    int8 m_iForceThisDirectionRoundCar : 4;
    CVector m_vTargetPos;
    CVehicle *m_pVehicle;
    CPointRoute *m_pPointRoute;
    CTaskTimer m_timer;
    CVector m_VehiclePos;
    CVector m_VehicleForwardsVec;
    CVector m_VehicleRightVec;
    int m_iEnterCarStartTime;
public:
    CTaskComplexWalkRoundCar(const int, const CVector &, const CVehicle *, const bool, const int);
    virtual ~CTaskComplexWalkRoundCar();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};
