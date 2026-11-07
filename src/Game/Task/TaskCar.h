// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Task.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "../Maths/Vector.h"
#include "TaskTimer.h"

class CTaskUtilityLineUpPedWithCar;
class CEntity;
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

class CTaskComplexLeaveCarAndDie : public CTaskComplexLeaveCar
{
public:
    // not inline here, as Android's is: CTaskComplexDieInCar::CreateSubTask calls a copy (62f1a0)
    CTaskComplexLeaveCarAndDie(CVehicle *pTargetVehicle, const int iTargetDoor, const int iDelayTime);
    virtual ~CTaskComplexLeaveCarAndDie() {}
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateFirstSubTask(CPed *pPed);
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
    virtual bool SetPedPosition(CPed *pPed);
    static void FinishAnimCloseDoorRollingCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarDriveTimed : public CTaskSimpleCarDrive
{
    int m_iTime;
    CTaskTimer m_timer;
public:
    // inline: CTaskComplexSeekEntity::CreateSubTask (script9.cpp) inlines it, and others call a copy (5ff940)
    CTaskSimpleCarDriveTimed(CVehicle *pTargetVehicle, const int iTime)
        : CTaskSimpleCarDrive(pTargetVehicle, NULL, false),
          m_iTime(iTime)
    {
    }
    virtual ~CTaskSimpleCarDriveTimed();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool ProcessPed(CPed *pPed);
};

class CTaskComplexStealCar : public CTaskComplex
{
    uint8 _pad0c[0x20 - 0xc];
public:
    CTaskComplexStealCar(CVehicle *);
    virtual ~CTaskComplexStealCar();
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

// 0x2c bytes
class CTaskComplexCarDriveMission : public CTaskComplexCarDrive
{
protected:
    CEntity *m_pTargetEntity;  // 0x24
    int m_iMission;  // 0x28
public:
    CTaskComplexCarDriveMission(CVehicle *, CEntity *, const int, const int, const float);
    virtual ~CTaskComplexCarDriveMission();
};

// 0x50 bytes
class CTaskComplexEnterCar : public CTaskComplex
{
protected:
    CVehicle *m_pTargetVehicle;  // 0x0c
    uint8 m_bAsDriver : 1;  // 0x10
    uint8 m_bQuitAfterOpeningDoor : 1;
    uint8 m_bQuitAfterDraggingPedOut : 1;
    uint8 m_bCarryOnAfterFallingOff : 1;
    uint8 _pad14[0x50 - 0x14];  // 0x14: not declared yet
public:
    CTaskComplexEnterCar(CVehicle *, const bool, const bool, const bool, const bool);
    virtual ~CTaskComplexEnterCar();
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    virtual CTask *CreateNextSubTask_AfterSimpleCarAlign(CPed *pPed);
};

class CTaskComplexEnterCarAsDriver : public CTaskComplexEnterCar
{
public:
    CTaskComplexEnterCarAsDriver(CVehicle *);
    virtual ~CTaskComplexEnterCarAsDriver();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
};

class CTaskComplexEnterCarAsPassenger : public CTaskComplexEnterCar
{
public:
    CTaskComplexEnterCarAsPassenger(CVehicle *, const int, const bool);
    virtual ~CTaskComplexEnterCarAsPassenger();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
};

class CTaskComplexOpenDriverDoor : public CTaskComplexEnterCar
{
public:
    CTaskComplexOpenDriverDoor(CVehicle *);
    virtual ~CTaskComplexOpenDriverDoor();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    bool AchievedOpenDriverDoor() const { return m_bQuitAfterOpeningDoor; }
};

class CTaskComplexOpenPassengerDoor : public CTaskComplexEnterCar
{
public:
    CTaskComplexOpenPassengerDoor(CVehicle *, const int);
    virtual ~CTaskComplexOpenPassengerDoor();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    bool AchievedOpenPassengerDoor() const { return m_bQuitAfterOpeningDoor; }
};

// 0x54 bytes
class CTaskComplexDragPedFromCar : public CTaskComplexEnterCar
{
    CPed *m_pTargetPed;  // 0x50
public:
    CTaskComplexDragPedFromCar(CPed *, const int);
    virtual ~CTaskComplexDragPedFromCar();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    bool AchievedDragPedFromCar() const { return m_bQuitAfterDraggingPedOut; }
};
