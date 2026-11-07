// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "Task.h"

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

class CTaskSimpleCarDrive
{
public:
    static void FinishAnimCloseDoorRollingCB(CAnimBlendAssociation *pAnim, void *pData);
};
