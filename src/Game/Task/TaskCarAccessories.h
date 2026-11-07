// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Task.h"
#include "TaskTimer.h"
#include "TaskTypes.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Maths/Vector.h"

class CTaskUtilityLineUpPedWithCar;
class CVehicle;

class CTaskSimpleCarAlign
{
public:
    static void FinishAnimCarAlignCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarOpenDoorFromOutside
{
public:
    static void FinishAnimCarOpenDoorFromOutsideCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarOpenLockedDoorFromOutside
{
public:
    static void FinishAnimCarOpenLockedDoorFromOutsideCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimplePickUpBike
{
public:
    static void FinishAnimPickUpBikeCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarCloseDoorFromInside
{
public:
    static void FinishAnimCarCloseDoorFromInsideCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarCloseDoorFromOutside
{
public:
    static void FinishAnimCarCloseDoorFromOutsideCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarGetIn
{
public:
    static void FinishAnimCarGetInCB(CAnimBlendAssociation *pAnim, void *pData);
};

// 0x1c bytes
class CTaskSimpleCarShuffle : public CTaskSimple
{
    bool m_bIsFinished;  // 0x08
    CAnimBlendAssociation *m_pAnim;  // 0x0c
    CVehicle *m_pTargetVehicle;  // 0x10
    int m_iTargetDoor;  // 0x14
    CTaskUtilityLineUpPedWithCar *m_pUtility;  // 0x18
public:
    CTaskSimpleCarShuffle(CVehicle *pTargetVehicle, const int iTargetDoor, CTaskUtilityLineUpPedWithCar *pUtility);
    virtual ~CTaskSimpleCarShuffle();
    virtual CTask *Clone() const { return new CTaskSimpleCarShuffle(m_pTargetVehicle, m_iTargetDoor, m_pUtility); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_CAR_SHUFFLE; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
    virtual bool SetPedPosition(CPed *pPed);
    static void FinishAnimCarShuffleCB(CAnimBlendAssociation *pAnim, void *pData);
private:
    void StartAnim(const CPed *pPed);
};

class CTaskSimpleCarGetOut
{
public:
    static void FinishAnimCarGetOutCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarJumpOut
{
public:
    static void FinishAnimCarJumpOutCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarSlowDragPedOut
{
public:
    static void FinishAnimCarSlowDragPedOutCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarSlowBeDraggedOut
{
public:
    static void FinishAnimCarSlowBeDraggedOutCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleBikeJacked
{
public:
    static void FinishAnimBikeHitCB(CAnimBlendAssociation *pAnim, void *pData);
};

class CTaskSimpleCarSetPedOut : public CTaskSimple
{
    CVehicle *m_pTargetVehicle;  // 0x08
    int m_iTargetDoor;  // 0x0c
    bool m_bSwitchOffEngine;  // 0x10
    bool m_bWarpingOutOfCar;  // 0x11
    bool m_bFallingOutOfCar;  // 0x12
    bool m_bKnockedOffBike;  // 0x13
    uint8 m_nDoorFlagsToClear;  // 0x14
    uint8 m_nNumGettingInToClear;  // 0x15
public:
    CTaskSimpleCarSetPedOut(CVehicle *pTargetVehicle, const int iTargetDoor, const bool bSwitchOffEngine);
    virtual ~CTaskSimpleCarSetPedOut();  // vtable 0
    virtual CTask *Clone() const;  // vtable 1
    virtual int GetTaskType() const;  // vtable 4
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);  // vtable 6
    virtual bool ProcessPed(CPed *pPed);  // vtable 7
    // the body is from its inlined copy (CCutsceneMgr::LoadCutsceneData_preload)
    void SetIsWarpingPedOutOfCar() { m_bWarpingOutOfCar = true; }
};

class CTaskSimpleCarSetPedInAsPassenger : public CTaskSimple
{
    bool m_bIsFinished;  // 0x08
    CAnimBlendAssociation *m_pAnim;  // 0x0c
    CVehicle *m_pTargetVehicle;  // 0x10
    int m_iTargetDoor;  // 0x14
    CTaskUtilityLineUpPedWithCar *m_pUtility;  // 0x18
    bool m_bWarpingInToCar;  // 0x1c
    uint8 m_nDoorFlagsToClear;  // 0x1d
    uint8 m_nNumGettingInToClear;  // 0x1e
public:
    CTaskSimpleCarSetPedInAsPassenger(CVehicle *pTargetVehicle, const int iTargetDoor,
                                      CTaskUtilityLineUpPedWithCar *pUtility);
    virtual ~CTaskSimpleCarSetPedInAsPassenger();  // vtable 0
    virtual CTask *Clone() const;  // vtable 1
    virtual int GetTaskType() const;  // vtable 4
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);  // vtable 6
    virtual bool ProcessPed(CPed *pPed);  // vtable 7
    void SetIsWarpingPedIntoCar() { m_bWarpingInToCar = true; }
};

class CTaskSimpleCarSetPedInAsDriver : public CTaskSimple
{
    bool m_bIsFinished;  // 0x08
    CAnimBlendAssociation *m_pAnim;  // 0x0c
    CVehicle *m_pTargetVehicle;  // 0x10
    CTaskUtilityLineUpPedWithCar *m_pUtility;  // 0x14
    bool m_bWarpingInToCar;  // 0x18
    uint8 m_nDoorFlagsToClear;  // 0x19
    uint8 m_nNumGettingInToClear;  // 0x1a
public:
    CTaskSimpleCarSetPedInAsDriver(CVehicle *pTargetVehicle, CTaskUtilityLineUpPedWithCar *pUtility);
    virtual ~CTaskSimpleCarSetPedInAsDriver();  // vtable 0
    virtual CTask *Clone() const;  // vtable 1
    virtual int GetTaskType() const;  // vtable 4
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);  // vtable 6
    virtual bool ProcessPed(CPed *pPed);  // vtable 7
    void SetIsWarpingPedIntoCar() { m_bWarpingInToCar = true; }
};

// 0x34 bytes
class CTaskSimpleCreateCarAndGetIn : public CTaskSimple
{
    CVector m_vPedPos;  // 0x08
    int m_iDesiredCarModel;  // 0x14
    CVehicle *m_pVehicle;  // 0x18
    CVector m_vPos;  // 0x1c
    CTaskTimer m_timer;  // 0x28
public:
    CTaskSimpleCreateCarAndGetIn(const CVector &vPedPos, const int iDesiredCarModel);
    virtual ~CTaskSimpleCreateCarAndGetIn();
    virtual CTask *Clone() const { return new CTaskSimpleCreateCarAndGetIn(m_vPedPos, m_iDesiredCarModel); }
    virtual int GetTaskType() const { return CTaskTypes::TASK_SIMPLE_CREATE_CAR_AND_GET_IN; }
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent) { return true; }
    virtual bool ProcessPed(CPed *pPed);
};

// 0x1c bytes
class CTaskSimpleWaitUntilPedIsOutCar : public CTaskSimple
{
    CPed *m_pTargetPed;  // 0x08
    bool m_bFirstTime;  // 0x0c
    CVector m_vDir;  // 0x10
public:
    CTaskSimpleWaitUntilPedIsOutCar(CPed *pTargetPed, const CVector &vDir);
    virtual ~CTaskSimpleWaitUntilPedIsOutCar();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
};
