// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Task.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "../Maths/Vector.h"
#include "TaskTimer.h"

class CTaskUtilityLineUpPedWithCar;
class CVehicle;

class CTaskComplexLeaveCar : public CTaskComplex
{
protected:
    CVehicle *m_pTargetVehicle;
    int m_iTargetDoor;
    int m_iDelayTime;
    bool m_bSensibleLeaveCar;
    bool m_bForceGetOut;
    bool m_bDie;
    CTaskUtilityLineUpPedWithCar *m_pTaskUtilityLineUpPedWithCar;
private:
    uint8 m_nDoorFlagsSet;
    uint8 m_nNumGettingInSet;
    AnimationId m_dieAnim;
    float m_fDieAnimBlendDelta;
    float m_fDieAnimSpeed;
    uint8 m_bIsInAir;
public:
    CTaskComplexLeaveCar(CVehicle *, const int, const int, const bool, const bool);
    virtual ~CTaskComplexLeaveCar();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskSimpleCarDrive : public CTaskSimple
{
    uint8 _pad08[0x60 - 8];
public:
    CTaskSimpleCarDrive(CVehicle *pTargetVehicle, CTaskUtilityLineUpPedWithCar *pUtility, const bool bAsDriver);
    virtual ~CTaskSimpleCarDrive();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    static void FinishAnimCloseDoorRollingCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarDriveTimed : public CTaskSimpleCarDrive
{
    int m_iTime;
    CTaskTimer m_timer;
public:
    CTaskSimpleCarDriveTimed(CVehicle *pTargetVehicle, const int iTime);
    virtual ~CTaskSimpleCarDriveTimed();
};

class CTaskComplexEnterCarAsPassenger : public CTaskComplex
{
    uint8 _pad0c[0x50 - 0xc];
public:
    CTaskComplexEnterCarAsPassenger(CVehicle *, const int, const bool);
    virtual ~CTaskComplexEnterCarAsPassenger();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexLeaveAnyCar : public CTaskComplex
{
    int m_iDelayTime;
    bool m_bSensibleLeaveCar;
    bool m_bForcePedOut;
public:
    CTaskComplexLeaveAnyCar(const int iDelayTime, const bool bSensibleLeaveCar, const bool bForcePedOut)
        : m_iDelayTime(iDelayTime),
          m_bSensibleLeaveCar(bSensibleLeaveCar),
          m_bForcePedOut(bForcePedOut)
    {
    }
    virtual ~CTaskComplexLeaveAnyCar();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

class CTaskComplexDriveToPoint : public CTaskComplex
{
    uint8 _pad0c[0x18];
    CVector m_vTarget;  // 0x24
    uint8 _pad30[0xc];
public:
    CTaskComplexDriveToPoint(CVehicle *, const CVector &, const float, const int, const int, const float, const int);
    virtual ~CTaskComplexDriveToPoint();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void SetTarget(const CVector &vNewTarget) { m_vTarget = vNewTarget; }
};

class CTaskComplexCarDrive : public CTaskComplex
{
protected:
    CVehicle *m_pVehicle;  // 0x0c
    float m_fCruiseSpeed;  // 0x10
    int m_iDesiredCarModel;  // 0x14
    int m_iDrivingStyle;  // 0x18
    bool m_bAsDriver;  // 0x1c
    Int8 m_origDrivingMode;  // 0x1d
    Int8 m_origMission;  // 0x1e
    UInt8 m_origCruiseSpeed;  // 0x1f
    bool m_bIsCarSetUp;  // 0x20
public:
    CTaskComplexCarDrive(CVehicle *);
    virtual ~CTaskComplexCarDrive();  // vtable 0
    virtual CTask *Clone() const;  // vtable 1
    virtual int GetTaskType() const;  // vtable 4
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    void SetAsDriver(const bool b) { m_bAsDriver = b; }
};

class CTaskComplexCarDriveWander : public CTaskComplexCarDrive
{
public:
    CTaskComplexCarDriveWander(CVehicle *, const int, const float);
    virtual ~CTaskComplexCarDriveWander();  // vtable 0
};
