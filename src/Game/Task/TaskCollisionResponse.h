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

class CEntity;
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
    const bool GoingForDoor() const;
    const CVehicle *GetVehicle() const { return m_pVehicle; }
    void SetNewVehicle(CVehicle *vehicle, const int iForceThisDirectionRoundCar);
    const int GetDirectionGoingRoundCar() { return m_iDirectionGoingRoundCar; }
    virtual ~CTaskComplexWalkRoundCar();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexEvasiveDiveAndGetUp : public CTaskComplex
{
protected:
    CVehicle *m_pTargetVehicle;
    int m_iUnconsciousTime;
    CVector m_vDiveDir;
    bool m_bAchieveHeadingFirst;
public:
    CTaskComplexEvasiveDiveAndGetUp(CVehicle *, const int, const CVector &, bool);
    virtual ~CTaskComplexEvasiveDiveAndGetUp();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

// 0x24 bytes. Android's constructor is inline; PC calls it (??0CTaskComplexDiveFromAttachedEntityAndGetUp@@QAE@H@Z)
class CTaskComplexDiveFromAttachedEntityAndGetUp : public CTaskComplexEvasiveDiveAndGetUp
{
public:
    CTaskComplexDiveFromAttachedEntityAndGetUp(const int iUnconsciousTime);
    virtual ~CTaskComplexDiveFromAttachedEntityAndGetUp();
};

class CTaskComplexWalkRoundObject : public CTaskComplex
{
    int m_iMoveState;
    CVector m_vTargetPos;
    CEntity *m_pObject;
    CPointRoute *m_pPointRoute;
    CTaskTimer m_timer;
    CVector m_ObjectPos;
    CVector m_ObjectForwardsVec;
    CVector m_ObjectRightVec;
public:
    CTaskComplexWalkRoundObject(const int, const CVector &, CEntity *);
    const CEntity *GetObject() const { return m_pObject; }
    virtual ~CTaskComplexWalkRoundObject();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexWalkRoundFire : public CTaskComplex
{
    const int m_iMoveState;
    CVector m_vFirePos;
    float m_fFireRadius;
    CVector m_vTarget;
    CVector m_vStartPos;
public:
    CTaskComplexWalkRoundFire(const int, const CVector &, const float, const CVector &);
    virtual ~CTaskComplexWalkRoundFire();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexEvasiveStep : public CTaskComplex
{
    CVector m_vMoveDir;
    CEntity *m_pTargetEntity;
public:
    CTaskComplexEvasiveStep(CEntity *, const CVector &);
    virtual ~CTaskComplexEvasiveStep();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

// 0x28 bytes (ComputeVehicleCollisionResponse's operator new)
class CTaskComplexHitPedWithCar : public CTaskComplex
{
    CVehicle *m_pVehicle;
    float m_fImpulseMagnitude;
    int m_iPedHitSide;
    int m_iDownTime;
    CVector m_vMoveDir;
public:
    CTaskComplexHitPedWithCar(CVehicle *, const float);
    CVehicle *GetVehicle() const { return m_pVehicle; }
    virtual ~CTaskComplexHitPedWithCar();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    static CVector ComputeEvasiveStepMoveDir(const CPed &ped, CVehicle *pVehicle);
};

// 0x4c bytes (operator new's size in CEventHandler::ComputeBuildingCollisionResponse)
class CTaskComplexWalkRoundBuildingAttempt : public CTaskComplex
{
public:
    static const int ms_iMaxAttempts;
    static const float ms_SmallMovedEpsSqr;
    static const float ms_LargeMovedEpsSqr;
private:
    CPointRoute *m_pRoute;
    CPointRoute *m_pCrapRoute;
protected:
    CVector m_vTarget;
    CVector m_vPos;
    CVector m_vNormal;
    CEntity *m_TargetEntity;
    CVector m_OffsetVector;
    int8 m_iMoveState;
    uint8 m_bIsHeadOnCollision : 1;
    uint8 m_bRouteComplete : 1;
    uint8 m_bTrackingEntity : 1;
    uint8 m_bCrapRouteComplete : 1;
    uint8 m_bGivingUp : 1;
    uint8 m_bRouteTaskHasBeenSet : 1;
private:
    int8 m_iAttempts;
public:
    CTaskComplexWalkRoundBuildingAttempt(const int, const CVector &, const CVector &, const CVector &, const bool);
    CTaskComplexWalkRoundBuildingAttempt(const int, CEntity *, const CVector &, const CVector &, const CVector &,
                                         const bool);
    virtual ~CTaskComplexWalkRoundBuildingAttempt();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexMoveBackAndJump : public CTaskComplex
{
public:
    CTaskComplexMoveBackAndJump();
    virtual ~CTaskComplexMoveBackAndJump();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};
