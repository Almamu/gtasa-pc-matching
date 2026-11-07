// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Task.h"
#include "../Animation/AnimBlendAssociation.h"

class CVehicle;

class CTaskSimpleCarDrive
{
public:
    static void FinishAnimCloseDoorRollingCB(CAnimBlendAssociation *pAnim, void *pData);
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
