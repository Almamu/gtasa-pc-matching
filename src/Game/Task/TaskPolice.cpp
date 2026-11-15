#include <float.h>
#include "TaskPolice.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "../Collision/ColModel.h"
#include "../Control/carai.h"
#include "../Control/carctrl.h"
#include "../Core/General.h"
#include "../Core/LoadMonitor.h"
#include "../Core/Timer.h"
#include "../Core/Wanted.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Event/EventGroup.h"
#include "../Event/EventTypes.h"
#include "../Event/Events.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/copped.h"
#include "../Renderer/zonecull.h"
#include "../Vehicles/Vehicle.h"
#include "../Vehicles/handlingMgr.h"
#include "../Weapons/WeaponInfo.h"
#include "TaskAnims.h"
#include "TaskAttack.h"
#include "TaskBasic.h"
#include "TaskCar.h"
#include "TaskCarAccessories.h"
#include "TaskCarUtils.h"
#include "TaskJumpFall.h"

// CTaskComplexSeekEntity isn't in a header yet: #750 brings TaskSeekEntity.h, and this is only what's used here
class CEntitySeekPosCalculatorStandard;

template <typename T>
class CTaskComplexSeekEntity : public CTaskComplex
{
    uint8 _pad0c[0x48 - 0xc];
    uint8 m_bPlayTiredAnim : 1;  // 0x48
    uint8 m_bFaceEntityWhenDone : 1;
    uint8 m_bAchievedSeekEntity : 1;
public:
    CTaskComplexSeekEntity(CEntity *pEntity, const int iMaxSeekTime, const int iPeriod, const float fTargetRadius,
                           const float fSlowDownDistance, const float fFollowNodeThresholdHeightChange,
                           const bool8 bPlayTiredAnim, const bool8 bFaceEntityWhenDone = true);
    virtual ~CTaskComplexSeekEntity();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
    bool AchievedSeekEntity() const { return m_bAchievedSeekEntity; }
    static const float ms_fSlowDownDistance;
    static const float ms_fFollowNodeThresholdHeightChange;
};

typedef class CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard> TTaskComplexSeekEntityStandard;

CTaskSimpleArrestPed::CTaskSimpleArrestPed(CPed *pPed)
    : CTaskSimple(),
      m_pArrestedPed(pPed),
      m_bIsFinished(false),
      m_pAnim(NULL)
{
    if (m_pArrestedPed)
        m_pArrestedPed->RegisterReference((CEntity **)&m_pArrestedPed);
}

CTaskSimpleArrestPed::~CTaskSimpleArrestPed()
{
    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);

    if (m_pArrestedPed)
        m_pArrestedPed->CleanUpOldReference((CEntity **)&m_pArrestedPed);

    if (m_pAnim)
    {
        if (m_pArrestedPed)
        {
            if (!m_pArrestedPed->IsPlayer())
            {
                if (m_pArrestedPed->m_nPedFlags.bInVehicle)
                {
                    if (m_pArrestedPed->GetPedState() == PED_ARRESTED)
                        m_pArrestedPed->SetPedState(PED_DRIVING);
                }
            }
        }
    }
}

bool CTaskSimpleArrestPed::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
        {
            m_pAnim->SetBlendDelta(-1000.0f);
            m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        return true;
    }

    if (pEvent && pEvent->GetEventType() == CEventTypes::EVENT_DAMAGE)
    {
        CEventDamage *pEventDamage = (CEventDamage *)pEvent;
        if (pEventDamage->HasKilledPed())
        {
            if (m_pArrestedPed->m_nPedFlags.bInVehicle)
                m_pArrestedPed->SetPedState(PED_DRIVING);
            else
                m_pArrestedPed->SetPedState(PED_NONE);
            m_pArrestedPed->m_nPedFlags.bIsBeingArrested = false;
        }
        return true;
    }

    return false;
}

void CTaskSimpleArrestPed::FinishAnimArrestPedCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleArrestPed *pTask = (CTaskSimpleArrestPed *)pData;
    pTask->m_bIsFinished = true;
    pTask->m_pAnim = NULL;
}

// The null test reads the officer through GetPlayerData() itself and the local is taken inside the block: with the
// test on the local, cl adds 8 for the member's address ahead of the test
void CTaskSimpleArrestPed::StartAnim(CPed *pPed)
{
    m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_ARREST, 4.0f);
    m_pAnim->SetFlag(ASSOC_RUNNING);
    m_pAnim->SetDeleteCallback(FinishAnimArrestPedCB, this);

    if (m_pArrestedPed->IsPlayer())
        pPed->Say(13, 0, 1.0f, true, true, true);

    if (m_pArrestedPed->CanSetPedState())
        m_pArrestedPed->SetPedState(PED_ARRESTED);

    if (pPed->GetPedType() == PEDTYPE_COP &&
        (m_pArrestedPed->GetPedType() == PEDTYPE_PLAYER1 || m_pArrestedPed->GetPedType() == PEDTYPE_PLAYER2))
    {
        if (m_pArrestedPed->GetPlayerData()->m_ArrestingOfficer == NULL)
        {
            CPlayerPedData *pPlayerData = m_pArrestedPed->GetPlayerData();
            pPlayerData->m_ArrestingOfficer = (CCopPed *)pPed;
            pPed->RegisterReference((CEntity **)&pPlayerData->m_ArrestingOfficer);
        }
    }

    m_pArrestedPed->m_nPedFlags.bIsBeingArrested = true;

    pPed->SetPedState(PED_ARREST_PLAYER);
}

bool CTaskSimpleArrestPed::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return false;

    if (m_pAnim == NULL)
    {
        if (pPed->GetWeapon()->IsTypeMelee())
        {
            pPed->GiveWeapon(WEAPONTYPE_PISTOL, 10, false);
            pPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
        }
        StartAnim(pPed);
    }
    else
    {
        CVector vecArrestedPedTorsoPosn;
        if (m_pArrestedPed)
            m_pArrestedPed->GetBonePosition(vecArrestedPedTorsoPosn, BONETAG_SPINE1, false);

        pPed->m_fDesiredHeading = CGeneral::GetRadianAngleBetweenPoints(
            vecArrestedPedTorsoPosn.x, vecArrestedPedTorsoPosn.y, pPed->GetPosition().x, pPed->GetPosition().y);
        pPed->m_fCurrentHeading = pPed->m_fDesiredHeading;
        pPed->SetOrientation(0.0f, 0.0f, pPed->m_fCurrentHeading);

        pPed->m_ik.PointGunAtPosition(vecArrestedPedTorsoPosn, m_pAnim->GetBlendAmount());
    }

    return false;
}

const float CTaskComplexArrestPed::ms_fArrestRange = 3.0f;
const float CTaskComplexArrestPed::ms_fArrestAssistRange = 4.0f;

CTaskComplexArrestPed::CTaskComplexArrestPed(CPed *pTargetPed)
    : CTaskComplex(),
      m_pTargetPed(pTargetPed),
      m_pVehicleAttemptedWithLockedDoor(NULL)
{
    if (m_pTargetPed)
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
}

CTaskComplexArrestPed::~CTaskComplexArrestPed()
{
    if (m_pTargetPed)
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
}

bool CTaskComplexArrestPed::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
}

CTask *CTaskComplexArrestPed::CreateNextSubTask(CPed *pPed)
{
    CTask *p = NULL;

    if (m_pTargetPed == NULL)
        p = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
    else if (m_pTargetPed->m_nPedFlags.bIsBeingArrested && m_pSubTask->GetTaskType() != CTaskTypes::TASK_SIMPLE_ARREST_PED)
    {
        if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_SEEK_ENTITY)
        {
            if (((TTaskComplexSeekEntityStandard *)m_pSubTask)->AchievedSeekEntity())
                p = CreateSubTask(CTaskTypes::TASK_SIMPLE_ARREST_PED, pPed);
            else
                p = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        }
        else
            p = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
    }
    else
    {
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_COMPLEX_CAR_OPEN_DRIVER_DOOR:
            if (!((CTaskComplexOpenDriverDoor *)m_pSubTask)->AchievedOpenDriverDoor() && m_pTargetPed->m_pMyVehicle &&
                !m_pTargetPed->m_pMyVehicle->CanPedOpenLocks(pPed))
                m_pVehicleAttemptedWithLockedDoor = m_pTargetPed->m_pMyVehicle;
            if (!m_pTargetPed->IsAlive())
                p = CreateSubTask(CTaskTypes::TASK_SIMPLE_ARREST_PED, pPed);
            else if (m_pTargetPed->m_nPedFlags.bInVehicle && ((CTaskComplexOpenDriverDoor *)m_pSubTask)->AchievedOpenDriverDoor())
            {
                if (m_pTargetPed->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_LEAVE_CAR))
                    p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
                else
                    p = CreateSubTask(CTaskTypes::TASK_SIMPLE_ARREST_PED, pPed);
            }
            else
                p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
            break;
        case CTaskTypes::TASK_COMPLEX_CAR_OPEN_PASSENGER_DOOR:
            if (!((CTaskComplexOpenPassengerDoor *)m_pSubTask)->AchievedOpenPassengerDoor() && m_pTargetPed->m_pMyVehicle &&
                !m_pTargetPed->m_pMyVehicle->CanPedOpenLocks(pPed))
                m_pVehicleAttemptedWithLockedDoor = m_pTargetPed->m_pMyVehicle;
            if (!m_pTargetPed->IsAlive())
                p = CreateSubTask(CTaskTypes::TASK_SIMPLE_ARREST_PED, pPed);
            else if (m_pTargetPed->m_nPedFlags.bInVehicle && ((CTaskComplexOpenPassengerDoor *)m_pSubTask)->AchievedOpenPassengerDoor())
            {
                if (m_pTargetPed->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_LEAVE_CAR))
                    p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
                else
                    p = CreateSubTask(CTaskTypes::TASK_SIMPLE_ARREST_PED, pPed);
            }
            else
                p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
            break;
        case CTaskTypes::TASK_COMPLEX_DRAG_PED_FROM_CAR:
        {
            CTaskComplexFallAndGetUp *pTaskFallAndGetUp =
                (CTaskComplexFallAndGetUp *)m_pTargetPed->GetPedIntelligence()->FindTaskActiveByType(
                    CTaskTypes::TASK_COMPLEX_FALL_AND_GET_UP);
            if (pTaskFallAndGetUp && pTaskFallAndGetUp->IsFalling() &&
                ((CTaskComplexDragPedFromCar *)m_pSubTask)->AchievedDragPedFromCar())
            {
                CVector vDiff;
                vDiff.FromSubtract(m_pTargetPed->GetPosition(), pPed->GetPosition());
                const float dz = CMaths::Abs(vDiff.z);
                vDiff.z = 0.0f;
                if (dz > 2.0f || vDiff.MagnitudeSqr() > ms_fArrestRange * ms_fArrestRange)
                    p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
                else
                {
                    pTaskFallAndGetUp->SetDownTime(100000);
                    p = CreateSubTask(CTaskTypes::TASK_SIMPLE_ARREST_PED, pPed);
                }
            }
            else
                p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
            break;
        }
        case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        {
            CTaskComplexFallAndGetUp *pTaskFall =
                (CTaskComplexFallAndGetUp *)m_pTargetPed->GetPedIntelligence()->FindTaskActiveByType(
                    CTaskTypes::TASK_COMPLEX_FALL_AND_GET_UP);
            if (pTaskFall && pTaskFall->IsFalling() && ((TTaskComplexSeekEntityStandard *)m_pSubTask)->AchievedSeekEntity())
            {
                CVector vDiff;
                vDiff.FromSubtract(m_pTargetPed->GetPosition(), pPed->GetPosition());
                const float dz = CMaths::Abs(vDiff.z);
                vDiff.z = 0.0f;
                if (dz > 2.0f || vDiff.MagnitudeSqr() > ms_fArrestRange * ms_fArrestRange)
                    p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
                else
                {
                    pTaskFall->SetDownTime(100000);
                    p = CreateSubTask(CTaskTypes::TASK_SIMPLE_ARREST_PED, pPed);
                }
            }
            else
                p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
            break;
        }
        case CTaskTypes::TASK_SIMPLE_WAIT_UNTIL_PED_OUT_CAR:
            p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
            break;
        case CTaskTypes::TASK_SIMPLE_ARREST_PED:
            p = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        case CTaskTypes::TASK_COMPLEX_DESTROY_CAR:
            p = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
            if (m_pTargetPed->m_nHealth <= 0.0f)
                p = CreateSubTask(CTaskTypes::TASK_SIMPLE_ARREST_PED, pPed);
            else
            {
                CTaskComplexFallAndGetUp *pTaskFall =
                    (CTaskComplexFallAndGetUp *)m_pTargetPed->GetPedIntelligence()->FindTaskActiveByType(
                        CTaskTypes::TASK_COMPLEX_FALL_AND_GET_UP);
                if (pTaskFall && pTaskFall->IsFalling())
                {
                CVector vDiff;
                vDiff.FromSubtract(m_pTargetPed->GetPosition(), pPed->GetPosition());
                const float dz = CMaths::Abs(vDiff.z);
                vDiff.z = 0.0f;
                if (dz > 2.0f || vDiff.MagnitudeSqr() > ms_fArrestRange * ms_fArrestRange)
                    p = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
                else
                {
                    pTaskFall->SetDownTime(100000);
                    p = CreateSubTask(CTaskTypes::TASK_SIMPLE_ARREST_PED, pPed);
                }
                }
                else if (pPed->GetPedType() != PEDTYPE_COP && m_pTargetPed->IsPlayer() &&
                         m_pTargetPed->GetPlayerWanted()->m_nCopsInPursuit > 0)
                    p = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
                else
                    p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
            }
            break;
        }
    }

    return p;
}

CTask *CTaskComplexArrestPed::CreateFirstSubTask(CPed *pPed)
{
    if (m_pTargetPed == NULL)
        return NULL;

    m_bNewTarget = false;

    if (m_pTargetPed->m_nPedFlags.bInVehicle)
    {
        if (m_pTargetPed->m_pMyVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE ||
            m_pTargetPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_QUADBIKE)
            return CreateSubTask(CTaskTypes::TASK_COMPLEX_DRAG_PED_FROM_CAR, pPed);

        if (m_pTargetPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_BOAT)
        {
            if (pPed->GetWeapon()->IsTypeMelee())
            {
                if (pPed->DoWeHaveWeaponAvailable(WEAPONTYPE_SHOTGUN))
                    pPed->SetCurrentWeapon(WEAPONTYPE_SHOTGUN);
                else
                {
                    if (!pPed->DoWeHaveWeaponAvailable(WEAPONTYPE_PISTOL))
                        pPed->GiveWeapon(WEAPONTYPE_PISTOL, 10, false);
                    pPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
                }
            }
            return CreateSubTask(CTaskTypes::TASK_COMPLEX_DESTROY_CAR, pPed);
        }

        if (m_pTargetPed->m_pMyVehicle->IsUpsideDown() || m_pTargetPed->m_pMyVehicle->IsOnItsSide())
            return CreateSubTask(CTaskTypes::TASK_COMPLEX_DESTROY_CAR, pPed);

        return CreateSubTask(CTaskTypes::TASK_COMPLEX_CAR_OPEN_DRIVER_DOOR, pPed);
    }

    return CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
}

CTask *CTaskComplexArrestPed::CreateSubTask(const int iSubTaskType, CPed *pPed)
{
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        return new CTaskComplexKillPedOnFoot(m_pTargetPed, -1, 0, 0, 0, 1);
    case CTaskTypes::TASK_COMPLEX_CAR_OPEN_DRIVER_DOOR:
        return new CTaskComplexOpenDriverDoor(m_pTargetPed->m_pMyVehicle);
    case CTaskTypes::TASK_COMPLEX_CAR_OPEN_PASSENGER_DOOR:
        return new CTaskComplexOpenPassengerDoor(m_pTargetPed->m_pMyVehicle, 8);
    case CTaskTypes::TASK_COMPLEX_DRAG_PED_FROM_CAR:
        return new CTaskComplexDragPedFromCar(m_pTargetPed, 100000);
    case CTaskTypes::TASK_SIMPLE_ARREST_PED:
        if (m_pTargetPed->m_pMyVehicle && m_pTargetPed->m_pMyVehicle->IsDriver(m_pTargetPed))
        {
            m_pTargetPed->m_pMyVehicle->SetIsHandbrakeOn(true);
            m_pTargetPed->m_pMyVehicle->SetStatus(9);
        }
        return new CTaskSimpleArrestPed(m_pTargetPed);
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
    {
        float fTargetRadius = ms_fArrestRange;
        if (m_pTargetPed->m_nPedFlags.bIsBeingArrested)
            fTargetRadius = ms_fArrestAssistRange;
        return new TTaskComplexSeekEntityStandard(m_pTargetPed, 50000, 1000, fTargetRadius,
                                                  TTaskComplexSeekEntityStandard::ms_fSlowDownDistance,
                                                  TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange,
                                                  true, true);
    }
    case CTaskTypes::TASK_COMPLEX_DESTROY_CAR:
        return new CTaskComplexDestroyCar(m_pTargetPed->m_pMyVehicle, 0, 0, 0);
    case CTaskTypes::TASK_SIMPLE_WAIT_UNTIL_PED_OUT_CAR:
    {
        CVector vDir = m_pTargetPed->GetPosition() - pPed->GetPosition();
        return new CTaskSimpleWaitUntilPedIsOutCar(m_pTargetPed, vDir);
    }
    case CTaskTypes::TASK_FINISHED:
        return NULL;
    }
    return NULL;
}

CTask *CTaskComplexArrestPed::ControlSubTask(CPed *pPed)
{
    int32 newTaskType = CTaskTypes::TASK_NONE;
    CTask *pNewSubTask = m_pSubTask;
    float d2;

    if (m_pTargetPed == NULL)
        newTaskType = CTaskTypes::TASK_FINISHED;
    else if (m_pTargetPed->m_nHealth <= 0.0f)
        newTaskType = CTaskTypes::TASK_FINISHED;
    else if (m_bNewTarget)
    {
        if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            pNewSubTask = CreateFirstSubTask(pPed);
    }
    else if (m_pTargetPed->m_nPedFlags.bIsBeingArrested &&
             m_pSubTask->GetTaskType() != CTaskTypes::TASK_SIMPLE_ARREST_PED &&
             m_pSubTask->GetTaskType() != CTaskTypes::TASK_COMPLEX_SEEK_ENTITY)
        newTaskType = CTaskTypes::TASK_COMPLEX_SEEK_ENTITY;
    else
    {
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        {
            CTaskComplexFallAndGetUp *pTaskFallAndGetUp =
                (CTaskComplexFallAndGetUp *)m_pTargetPed->GetPedIntelligence()->FindTaskActiveByType(
                    CTaskTypes::TASK_COMPLEX_FALL_AND_GET_UP);
            if (pTaskFallAndGetUp && pTaskFallAndGetUp->IsFalling())
            {
                CVector vDiff;
                vDiff.FromSubtract(pPed->GetPosition(), m_pTargetPed->GetPosition());
                const float dz = CMaths::Abs(vDiff.z);
                vDiff.z = 0.0f;
                if (dz > 2.0f || vDiff.MagnitudeSqr() > ms_fArrestRange * ms_fArrestRange)
                    newTaskType = CTaskTypes::TASK_COMPLEX_SEEK_ENTITY;
                else
                {
                    pTaskFallAndGetUp->SetDownTime(100000);
                    newTaskType = CTaskTypes::TASK_SIMPLE_ARREST_PED;
                }
            }
            else if (m_pTargetPed->m_nPedFlags.bInVehicle && m_pTargetPed->m_pMyVehicle)
            {
                if (m_pTargetPed->m_pMyVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BOAT ||
                    m_pTargetPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_PLANE ||
                    m_pTargetPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_HELI)
                {
                    if (pPed->GetWeapon()->IsTypeMelee())
                    {
                        if (pPed->DoWeHaveWeaponAvailable(WEAPONTYPE_SHOTGUN))
                            pPed->SetCurrentWeapon(WEAPONTYPE_SHOTGUN);
                        else
                            pPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
                    }
                    newTaskType = CTaskTypes::TASK_COMPLEX_DESTROY_CAR;
                }
                else if (!pPed->GetWeapon()->IsTypeMelee() && !FindPlayerWanted(-1)->IsClosestCop(pPed, 2))
                    newTaskType = CTaskTypes::TASK_COMPLEX_DESTROY_CAR;
                else if (m_pVehicleAttemptedWithLockedDoor != m_pTargetPed->m_pMyVehicle &&
                         m_pTargetPed->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_LEAVE_CAR) ==
                             NULL)
                {
                    if (m_pTargetPed->m_pMyVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE ||
                        m_pTargetPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_QUADBIKE)
                        newTaskType = CTaskTypes::TASK_COMPLEX_DRAG_PED_FROM_CAR;
                    else if (m_pTargetPed->m_pMyVehicle->IsUpsideDown() || m_pTargetPed->m_pMyVehicle->IsOnItsSide())
                        newTaskType = CTaskTypes::TASK_COMPLEX_DESTROY_CAR;
                    else
                        newTaskType = CTaskTypes::TASK_COMPLEX_CAR_OPEN_DRIVER_DOOR;
                }
            }
            break;
        }
        case CTaskTypes::TASK_COMPLEX_CAR_OPEN_DRIVER_DOOR:
        {
            CTaskComplexLeaveCar *leaveCarTask1 =
                (CTaskComplexLeaveCar *)m_pTargetPed->GetPedIntelligence()->FindTaskActiveByType(
                    CTaskTypes::TASK_COMPLEX_LEAVE_CAR);
            d2 = (m_pTargetPed->GetPosition() - pPed->GetPosition()).MagnitudeSqr();
            if (leaveCarTask1 && m_pTargetPed->m_nPedFlags.bInVehicle && d2 < 25.0f)
                newTaskType = CTaskTypes::TASK_SIMPLE_WAIT_UNTIL_PED_OUT_CAR;
            else if (!m_pTargetPed->m_nPedFlags.bInVehicle)
                newTaskType = CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT;
            else if (!CCarEnterExit::IsRoomForPedToLeaveCar(*m_pTargetPed->m_pMyVehicle, 10, NULL) &&
                     CCarEnterExit::IsRoomForPedToLeaveCar(*m_pTargetPed->m_pMyVehicle, 8, NULL))
                newTaskType = CTaskTypes::TASK_COMPLEX_CAR_OPEN_PASSENGER_DOOR;
            break;
        }
        case CTaskTypes::TASK_COMPLEX_CAR_OPEN_PASSENGER_DOOR:
        {
            CTaskComplexLeaveCar *leaveCarTask2 =
                (CTaskComplexLeaveCar *)m_pTargetPed->GetPedIntelligence()->FindTaskActiveByType(
                    CTaskTypes::TASK_COMPLEX_LEAVE_CAR);
            d2 = (m_pTargetPed->GetPosition() - pPed->GetPosition()).MagnitudeSqr();
            if (leaveCarTask2 && m_pTargetPed->m_nPedFlags.bInVehicle && d2 < 25.0f)
                newTaskType = CTaskTypes::TASK_SIMPLE_WAIT_UNTIL_PED_OUT_CAR;
            else if (!m_pTargetPed->m_nPedFlags.bInVehicle)
                newTaskType = CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT;
            else if (!CCarEnterExit::IsRoomForPedToLeaveCar(*m_pTargetPed->m_pMyVehicle, 8, NULL))
            {
                if (CCarEnterExit::IsRoomForPedToLeaveCar(*m_pTargetPed->m_pMyVehicle, 10, NULL))
                    newTaskType = CTaskTypes::TASK_COMPLEX_CAR_OPEN_DRIVER_DOOR;
                else
                {
                    if (pPed->GetWeapon()->IsTypeMelee())
                    {
                        if (pPed->DoWeHaveWeaponAvailable(WEAPONTYPE_SHOTGUN))
                            pPed->SetCurrentWeapon(WEAPONTYPE_SHOTGUN);
                        else
                            pPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
                    }
                    newTaskType = CTaskTypes::TASK_COMPLEX_DESTROY_CAR;
                }
            }
            break;
        }
        case CTaskTypes::TASK_COMPLEX_DRAG_PED_FROM_CAR:
        case CTaskTypes::TASK_COMPLEX_DESTROY_CAR:
            if (!m_pTargetPed->m_nPedFlags.bInVehicle)
                newTaskType = CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT;
            break;
        }
    }

    if (m_pTargetPed && m_pTargetPed->IsPlayer())
    {
        if (FindPlayerWanted(-1)->m_nCopsInPursuit == 1)
            pPed->Say(199, 0, 1.0f, false, false, false);
        else if (FindPlayerWanted(-1)->m_nCopsInPursuit > 1)
        {
        }
    }

    if (newTaskType != CTaskTypes::TASK_NONE)
    {
        if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            pNewSubTask = CreateSubTask(newTaskType, pPed);
    }

    return pNewSubTask;
}

CTaskComplexPolicePursuit::CTaskComplexPolicePursuit()
    : CTaskComplex(),
      m_bRoadBlockCop(false),
      m_bPlayerInCullZone(false),
      m_bCouldJoinPursuit(true),
      m_pCopPed(NULL),
      m_pClosestPlayer(NULL)
{
}

CTaskComplexPolicePursuit::~CTaskComplexPolicePursuit()
{
    if (m_pCopPed)
        ClearPursuit(m_pCopPed);
    if (m_pClosestPlayer)
        m_pClosestPlayer->CleanUpOldReference((CEntity **)&m_pClosestPlayer);
}

bool CTaskComplexPolicePursuit::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
}

CTask *CTaskComplexPolicePursuit::CreateNextSubTask(CPed *pPed)
{
    return NULL;
}

CTask *CTaskComplexPolicePursuit::CreateFirstSubTask(CPed *pPed)
{
    m_pCopPed = pPed;
    if (SetPursuit(pPed))
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_ARREST_PED, pPed);
    m_bCouldJoinPursuit = false;
    return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
}

CTask *CTaskComplexPolicePursuit::ControlSubTask(CPed *pPed)
{
    int32 newTaskType = CTaskTypes::TASK_NONE;
    CWanted *pWanted = FindPlayerWanted(-1);

    if (!PersistPursuit(pPed))
    {
        if (m_bRoadBlockCop && (!pPed->m_nPedFlags.bStayInSamePlace || pPed->GetWeapon() == NULL ||
                                pPed->GetWeapon()->GetWeaponType() != WEAPONTYPE_PISTOL))
        {
            pPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
            pPed->SetStayInSamePlaceFlag(true);
            newTaskType = CTaskTypes::TASK_COMPLEX_ARREST_PED;
        }
        else if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_ARREST_PED)
        {
            if (!pPed->m_nPedFlags.bInVehicle)
            {
                if (pPed->m_pMyVehicle)
                {
                    if (pWanted->GetWantedLevel() == 0)
                        newTaskType = CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER;
                    else
                    {
                        CVector vDiff;
                        vDiff.FromSubtract(pPed->m_pMyVehicle->GetPosition(), pPed->GetPosition());
                        if (vDiff.MagnitudeSqr() < 25.0f)
                            newTaskType = CTaskTypes::TASK_COMPLEX_SEEK_ENTITY;
                        else
                            newTaskType = CTaskTypes::TASK_SIMPLE_STAND_STILL;
                    }
                }
                else
                    newTaskType = CTaskTypes::TASK_SIMPLE_STAND_STILL;
            }
            else
                newTaskType = CTaskTypes::TASK_FINISHED;
        }
    }

    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_ARREST_PED ||
        newTaskType == CTaskTypes::TASK_COMPLEX_ARREST_PED)
        SetWeapon(pPed);

    CTask *pReturnTask = m_pSubTask;
    if (newTaskType != CTaskTypes::TASK_NONE && m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
    {
        if (newTaskType == CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER)
        {
            CEventVehicleToSteal event(pPed->m_pMyVehicle);
            pPed->GetPedIntelligence()->AddEvent(event, false);
            pReturnTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_SCRATCH_HEAD, pPed);
        }
        else
            pReturnTask = CreateSubTask(newTaskType, pPed);
    }
    return pReturnTask;
}

void CTaskComplexPolicePursuit::SetWeapon(CPed *pPed)
{
    CWanted *pWanted = FindPlayerWanted(-1);
    const int WantedLevel = pWanted->GetWantedLevel();

    if (WantedLevel > 1 && pPed->GetWeapon()->GetWeaponType() == WEAPONTYPE_UNARMED)
    {
        if (pPed->DoWeHaveWeaponAvailable(WEAPONTYPE_SHOTGUN))
            pPed->SetCurrentWeapon(WEAPONTYPE_SHOTGUN);
        else
            pPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
    }
    else if (WantedLevel == 1 && !FindPlayerPed(-1)->m_pGroundPhysical && pPed->GetPedState() != PED_ARREST_PLAYER)
    {
        if (pPed->DoWeHaveWeaponAvailable(WEAPONTYPE_NIGHTSTICK) &&
            CWeaponInfo::GetWeaponInfo(FindPlayerPed(-1)->GetWeapon()->GetWeaponType(), WEAPONSKILL_STD)
                    ->GetWeaponFireType() != FIRETYPE_INSTANT_HIT &&
            CWeaponInfo::GetWeaponInfo(FindPlayerPed(-1)->GetWeapon()->GetWeaponType(), WEAPONSKILL_STD)
                    ->GetWeaponFireType() != FIRETYPE_PROJECTILE)
            pPed->SetCurrentWeapon(WEAPONTYPE_NIGHTSTICK);
        else if (pPed->DoWeHaveWeaponAvailable(WEAPONTYPE_SHOTGUN))
            pPed->SetCurrentWeapon(WEAPONTYPE_SHOTGUN);
        else
            pPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
    }
}

bool CTaskComplexPolicePursuit::SetPursuit(CPed *pPed)
{
    CPlayerPed *pClosestPlayer = NULL;
    float fClosest2 = FLT_MAX;
    for (int i = 0; i < 2; i++)
    {
        if (CWorld::Players[i].pPed)
        {
            CVector vDiff;
            vDiff.FromSubtract(CWorld::Players[i].pPed->GetPosition(), pPed->GetPosition());
            const float fDist2 = vDiff.MagnitudeSqr();
            if (fDist2 < fClosest2 &&
                (!CWorld::Players[i].pPed->m_nPedFlags.bInVehicle ||
                 fDist2 * CWorld::Players[i].pPed->m_pMyVehicle->m_vecMoveSpeed.MagnitudeSqr() < 16.0f))
            {
                pClosestPlayer = CWorld::Players[i].pPed;
                fClosest2 = fDist2;
            }
        }
    }

    if (m_pClosestPlayer)
        m_pClosestPlayer->CleanUpOldReference((CEntity **)&m_pClosestPlayer);

    CWanted *pWanted = FindPlayerWanted(-1);
    if (pClosestPlayer && pWanted->SetPursuitCop((CCopPed *)pPed))
    {
        m_pClosestPlayer = pClosestPlayer;
        m_pClosestPlayer->RegisterReference((CEntity **)&m_pClosestPlayer);
        return true;
    }

    m_pClosestPlayer = NULL;
    return false;
}

void CTaskComplexPolicePursuit::ClearPursuit(CPed *pPed)
{
    if (FindPlayerPed(-1))
    {
        CWanted *pWanted = FindPlayerWanted(-1);
        pWanted->RemovePursuitCop((CCopPed *)pPed);
    }
}

bool CTaskComplexPolicePursuit::PersistPursuit(CPed *pPed)
{
    CWanted *pWanted = FindPlayerWanted(-1);

    if (pPed->m_nHealth <= 0.0f)
        ClearPursuit(pPed);
    else if (CCullZones::NoPolice() && !m_bRoadBlockCop)
    {
        if (pPed->m_nPedFlags.bHitSomethingLastFrame)
        {
            m_bRoadBlockCop = true;
            m_bPlayerInCullZone = true;
            ClearPursuit(pPed);
        }
    }
    else if (m_bPlayerInCullZone && !CCullZones::NoPolice())
    {
        m_bRoadBlockCop = false;
        m_bPlayerInCullZone = false;
        ClearPursuit(pPed);
    }
    else if (pWanted->GetWantedLevel() == 0 && m_bRoadBlockCop && !m_bPlayerInCullZone)
    {
        m_bRoadBlockCop = false;
        m_bPlayerInCullZone = false;
        ClearPursuit(pPed);
    }

    pWanted->RemoveExcessPursuitCops();
    return pWanted->IsInPursuit((CCopPed *)pPed);
}

CTask *CTaskComplexPolicePursuit::CreateSubTask(const int iSubTaskType, CPed *pPed) const
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_ARREST_PED:
        if (m_pClosestPlayer)
            pSubTask = new CTaskComplexArrestPed(m_pClosestPlayer);
        else
            pSubTask = NULL;
        break;
    case CTaskTypes::TASK_SIMPLE_SCRATCH_HEAD:
        pSubTask = new CTaskSimpleScratchHead();
        break;
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        pSubTask = new TTaskComplexSeekEntityStandard(
            pPed->m_pMyVehicle, 50000, 1000,
            CModelInfo::GetColModel(pPed->m_pMyVehicle->GetModelIndex()).GetBoundRadius() + 1.0f,
            TTaskComplexSeekEntityStandard::ms_fSlowDownDistance,
            TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange, true, true);
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        pSubTask = new CTaskSimpleStandStill(0, false, false, 8.0f);
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CTaskComplexKillCriminal::CTaskComplexKillCriminal(CPed *pCriminal, bool bRandomise)
    : CTaskComplex(),
      m_pCriminal(pCriminal),
      m_pCopPed(NULL),
      m_timeToGetOutOfCar(3.0f),
      m_bRandomise(bRandomise),
      m_bIAmFinished(false),
      m_bCantGetInCar(false),
      m_bSetUp(false)
{
    if (m_pCriminal)
    {
        if (m_pCriminal->IsPlayer() || m_pCriminal->GetPedType() == PEDTYPE_COP ||
            m_pCriminal->GetPedType() == PEDTYPE_MEDIC || m_pCriminal->GetPedType() == PEDTYPE_FIRE ||
            m_pCriminal->GetPedType() >= PEDTYPE_MISSION1 || m_pCriminal->GetCharCreatedBy() == MISSION_CHAR)
            m_pCriminal = NULL;
        else
            m_pCriminal->RegisterReference((CEntity **)&m_pCriminal);
    }
}

CTaskComplexKillCriminal::~CTaskComplexKillCriminal()
{
    if (m_pCriminal)
        m_pCriminal->CleanUpOldReference((CEntity **)&m_pCriminal);

    if (m_pCopPed)
    {
        m_pCopPed->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds();
        m_pCopPed->m_nPedFlags.bCullExtraFarAway = false;
        m_pCopPed->fRemoveRangeMultiplier = 1.0f;
        if (m_pCopPed->m_pMyVehicle)
        {
            m_pCopPed->m_pMyVehicle->ExtendedRemovalRange = 0;
            m_pCopPed->m_pMyVehicle->m_nVehicleFlags.bNeverUseSmallerRemovalRange = false;
            if (m_pCopPed->m_pMyVehicle->pDriver == m_pCopPed)
            {
                m_pCopPed->m_pMyVehicle->AutoPilot.DrivingMode = 2;
                m_pCopPed->m_pMyVehicle->AutoPilot.Mission = 1;
                m_pCopPed->m_pMyVehicle->AutoPilot.CruiseSpeed = 10;
                if (m_pCopPed->m_pMyVehicle->GetStatus() != 2)
                    CCarCtrl::JoinCarWithRoadSystem(m_pCopPed->m_pMyVehicle);
                m_pCopPed->m_pMyVehicle->m_nVehicleFlags.bSirenOrAlarm = false;
            }
        }
        if (m_pCopPed)
            m_pCopPed->CleanUpOldReference((CEntity **)&m_pCopPed);
    }
}

bool CTaskComplexKillCriminal::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (pEvent)
    {
        const int iEvent = pEvent->GetEventType();
        if (pEvent->GetSourceEntity() == m_pCriminal && m_pCriminal)
        {
            if (iEvent == CEventTypes::EVENT_DAMAGE || iEvent == CEventTypes::EVENT_ACQUAINTANCE_PED_HATE ||
                iEvent == CEventTypes::EVENT_VEHICLE_DAMAGE_WEAPON ||
                iEvent == CEventTypes::EVENT_VEHICLE_DAMAGE_COLLISION || iEvent == CEventTypes::EVENT_GUN_AIMED_AT ||
                iEvent == CEventTypes::EVENT_SHOT_FIRED)
            {
                ((CEvent *)pEvent)->Tick();
                return false;
            }
        }
        else
        {
            if (iEvent == CEventTypes::EVENT_ACQUAINTANCE_PED_HATE ||
                iEvent == CEventTypes::EVENT_VEHICLE_DAMAGE_COLLISION)
            {
                ((CEvent *)pEvent)->Tick();
                return false;
            }
            else if (iEvent == CEventTypes::EVENT_DAMAGE || iEvent == CEventTypes::EVENT_VEHICLE_DAMAGE_WEAPON ||
                     iEvent == CEventTypes::EVENT_GUN_AIMED_AT || iEvent == CEventTypes::EVENT_SHOT_FIRED)
            {
                if (pEvent->GetSourceEntity() && pEvent->GetSourceEntity()->GetType() == ENTITY_TYPE_PED &&
                    !((CPed *)pEvent->GetSourceEntity())->IsPlayer() && m_pCopPed)
                {
                    if (m_pCopPed->AddCriminalToKill((CPed *)pEvent->GetSourceEntity()) &&
                        (iEvent == CEventTypes::EVENT_DAMAGE || iEvent == CEventTypes::EVENT_VEHICLE_DAMAGE_WEAPON))
                    {
                        if (m_pCriminal)
                        {
                            CVector DirToTarget = m_pCriminal->GetPosition() - pPed->GetPosition();
                            float DistToTarget = DirToTarget.MagnitudeSqr();
                            if (DistToTarget < 625.0f)
                                ChangeTarget((CPed *)pEvent->GetSourceEntity());
                        }
                        else
                            ChangeTarget((CPed *)pEvent->GetSourceEntity());
                    }
                }
                ((CEvent *)pEvent)->Tick();
                return false;
            }
        }
    }
    return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
}

CTask *CTaskComplexKillCriminal::CreateSubTask(const int iSubTaskType, CPed *pPed, bool bForce) const
{
    CTask *pSubTask = NULL;
    if (!bForce && m_pSubTask && m_pSubTask->GetTaskType() == iSubTaskType)
        return m_pSubTask;

    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION:
        if (pPed->m_pMyVehicle)
        {
            if (m_pCriminal->m_nPedFlags.bInVehicle && m_pCriminal->m_pMyVehicle)
            {
                if (pPed->m_pMyVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
                    pSubTask = new CTaskComplexCarDriveMission(pPed->m_pMyVehicle, m_pCriminal->m_pMyVehicle, 53, 2,
                                                               m_pCriminal->m_pMyVehicle->AutoPilot.CruiseSpeed + 10.0f);
                else
                    pSubTask = new CTaskComplexCarDriveMission(pPed->m_pMyVehicle, m_pCriminal->m_pMyVehicle, 18, 2,
                                                               m_pCriminal->m_pMyVehicle->AutoPilot.CruiseSpeed + 10.0f);
            }
            else
                pSubTask = new CTaskComplexCarDriveMission(pPed->m_pMyVehicle, m_pCriminal, 55, 2, 20.0f);
        }
        break;
    case CTaskTypes::TASK_FINISHED:
        if (m_pCriminal)
            m_pCriminal->SetPedDefaultDecisionMaker();
        pSubTask = NULL;
        break;
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        pSubTask = new CTaskComplexKillPedOnFoot(m_pCriminal, -1, 0, 0, 0, 1);
        pPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER:
        pSubTask = new CTaskComplexEnterCarAsDriver(pPed->m_pMyVehicle);
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER:
        pSubTask = new CTaskComplexEnterCarAsPassenger(pPed->m_pMyVehicle, 0, false);
        break;
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE:
        pSubTask = new CTaskSimpleCarDrive(pPed->m_pMyVehicle, NULL, false);
        break;
    case CTaskTypes::TASK_SIMPLE_GANG_DRIVEBY:
        pSubTask = new CTaskSimpleGangDriveBy(m_pCriminal, NULL, 70.0f, 70, 8, false);
        pPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
        break;
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        pSubTask = new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, true, false);
        break;
    }
    return pSubTask;
}

// (asm3, 2026-11-15) The `volatile uint16` store in a dead `if (0) { KeepModel: ...; return NULL; }` block right after
// the partner loop, reached by a goto from the mad-driver test (one `||` goto or three ifs): the optimiser lays the
// block out right after its goto before register allocation, so the layout and the pull stay (1689-1695 bytes).
// (steamdr, 2026-11-15) VC10 against Steam's 6badf0 from this text: 1444 bytes (37 masked instructions), same frame. No
// form tested.
// (deadst, 2026-11-15) The store itself comes from a reader cl folds late, not volatile: in the not-mad-driver arm,
// `uint16 mi = m_pCriminal->m_nModelIndex; int32 s; if (mi) s = (int32)CModelInfo::GetModelInfo(mi); else s = 0;
// if (bDebug) printf("%d", s); return NULL;` (bool bDebug = false in the m_bRandomise block) gives the original's
// `xor edx, edx; mov dx, [eax + 22h]; mov [esp + 58h], edx` in pPed's slot, right before the return. The value has to
// be used twice by live code that dies only with the flag (a test and an index); one use (`if (bDebug) printf(mi)`,
// a switch on it, a test with constant arms) is forwarded to m_pCriminal and leaves nothing. Not kept: the text is
// invented (libGTASA has no rows for 1531-1534 or 1539-1556, so something there was compiled out, but not what), and
// the store block still lands after the random test (1689 bytes; the same with Android's bProbabilityOfChase if/else,
// the flag at the top, the test either way round or a branching dead block). See docs/symptoms/2026-11-15-1112-*.
// (pullsweep, 2026-11-15) In the original the store block falls into the shared `return NULL`, right after the partner
// loop, so the late layout pass can't pull that return behind the eventHate return's `jmp` (it jumps back to it). With
// the store kept (`volatile uint16`, after the positive test with an else, or after the negated one), the store block
// lands after the random test at order regs and the return is pulled (`pull L47791 after jmp@1062/1065`). An empty
// block jumping to the store block, placed right after the partner loop, would give the original's pull.
// (idadse, 2026-11-15) Read in C2 (docs/symptoms/2026-11-15-0143-*): an escaped local's store right before the return is
// always deleted (with or without an EH frame), so this store isn't one; a reader killed by a false local flag in the
// not-mad-driver arm leaves nothing either (the load goes with the dead block). Only `volatile` gives it so far.
// (tri2, 2026-11-13) Triage, first difference by the stage that decides it: source (dead store). the original keeps a
// dead `mov [esp+58h], edx` (model index into pPed's slot); per #2173 a callee that only stores through a pointer
// parameter lets a caller drop such stores, so look at how the inlined/called helper uses its pointer parameter Lead:
// missed-techniques #11 (`bool bDebug = false; if (bDebug) ...` keeps dead stores of an address-taken local). [33/1405]
// Still a draft, but compiled in the matching build (its asm is what's linked) so that this file emits
// CLoadMonitor::IsAmbientCrimeEnabled's copy (68b610).
// Differs only around one dead store: where the criminal isn't a mad driver, the original keeps
// `xor edx, edx; mov dx, [eax + 0x22]; mov [esp + 0x58], edx`, which is the zero-extended model index written to
// pPed's stack slot and never read, and it needs m_pCriminal to stay in eax. Locals, structs, references, float
// conversions and volatile don't reproduce it. CreateSubTask has to be defined first, to inline here. The parentheses
// search (2026-11-11) changes nothing.
// (solo2, 2026-11-13) The store is in the source: Steam's VC10 build has it too (6bafe6: movzx eax, word ptr [eax+22h];
// ...; mov [ebp+8], eax, pPed's slot again, on the same path to the return). The `xor edx, edx; mov dx` form is what cl
// 13 gives for a 16-bit value with a 4-byte home: a uint16 argument, or `volatile uint16` (stored as a dword), where an
// int32 of any kind, volatile too, gets movzx. `{ volatile uint16 nModel = m_pCriminal->m_nModelIndex; return NULL; }`
// after the mad-driver test gives the original's three instructions and keeps m_pCriminal in eax (80 -> 47 differing
// instructions), but the layout pass pulls the shared `return NULL` block after the random test's jump (log: `pull
// L38894@991 after jmp@1022`), where the original has it after the partner loop with the store block falling into it;
// an if/else either way round and `!(...)` lay it out the same. Not kept, as nothing says the original had a volatile.
// Also tried (nslot, 2026-11-12): every block-scope local declared at the function's top (all at once and one at a
// time), each function-scope local moved into the innermost block that holds its uses or into a block of its own,
// class-type locals declared and then assigned, and chained assignments split: no change.
// (u6scan, 2026-11-13) The dead store's slot is pPed's own argument slot in both builds ([esp + 58h] here, [ebp + 8]
// in Steam's), as 563950's is its `list` argument's. Not it either: `return U7Probe(m_pCriminal->m_nModelIndex);` on
// the store's path, with `static CTask *U7Probe(uint16) { return NULL; }` defined ahead (a uint16 argument inlined
// away leaves nothing, 29 differing instructions as before).
// (solo29, 2026-11-14) Android's DWARF has a local Android's text lacks: `int bProbabilityOfChase` (line 1530, in the
// m_bRandomise block, 0 from the in-vehicle test on and the random number's result after it), with lines 1531-1534
// giving no code. Declared there, set to 0 and then to GetRandomNumberInRange(0, 3) and tested, or set from the model
// index first: the same 21 differing instructions (1405 bytes); as a flag the mad-driver test sets, 26. The dead
// store isn't it, but a statement on 1531-1534 that Android compiled to nothing may be.
// (solo37, 2026-11-14) VC10 against Steam's 6badf0 (certain): with the DWARF's pPassenger local in the first passenger
// loop (line 1518) VC10 loads each passenger once, as Steam does (48 -> 43 normalised instructions off; cl 13 unchanged
// at 35, 1405 bytes). Everything VC10 still differs in is the dead store: Steam has it as `movzx eax, word ptr
// [eax + 22h]; mov [ebp + 8], eax` in a NULL-returning block of its own, reached from the three mad-driver tests (not
// the random one) and laid out after the partner loop, as 1.0 has it. Keeping m_pCriminal in eax for it is why both
// exes have the vehicle in ecx there and the AddCriminalToKill argument in another register. So both builds' source
// has a statement storing the criminal's model index, zero-extended (uint16, where CEntity's is read signed here) to a
// 4-byte home. `volatile uint16` and `volatile int32` in that block don't give it in VC10 either: a word store or a
// movsx, and a frame 0x18 bigger.
// (solo41, 2026-11-14) No change in either compiler (VC10 43 masked instructions off Steam, cl 13 1405 bytes) from a
// uint16 taken on the mad-driver path's return by an inline: `return f(mi)` with `CTask *f(uint16) { return NULL; }`,
// `f(mi); return NULL;` with f empty taking uint16 or `const uint16 &`, a plain `uint16 mi` local, an inline switch
// on it, or an address-taken Int32 or uint16 local passed under `if (bDebug)`, `if (0)` or to an empty inline. All
// leave nothing. The line table's 1535 has `&&`s at 43 and 72 and loads at 59 and 75, which is the test written
// positively, `if (m_pCriminal->m_nPedFlags.bInVehicle && m_pCriminal->m_pMyVehicle &&
// m_pCriminal->m_pMyVehicle->m_nVehicleFlags.bMadDriver)` at two indents. With the random test inside it and an else
// returning NULL it's the same bytes; with bProbabilityOfChase set in it and tested after, 47 and 1583 bytes.
// (solo43, 2026-11-14) The partner's task test is the original's text (tools/line-diff.py): the DWARF's pDriverTask
// (1606) and eventHate (1612), the test negated with the event first and SetIAmDriver(false) after it (1619), and
// `!pDriverTask || pDriverTask->GetCriminal() != m_pCriminal`, whose columns are the original's. Same bytes in cl 13
// and VC10.
CTask *CTaskComplexKillCriminal::CreateFirstSubTask(CPed *pPed)
{
    CTask *pSubTask = NULL;

    if (m_pCriminal == NULL || m_pCriminal->IsPlayer())
        return NULL;
    if (FindPlayerPed(-1)->GetPlayerWanted()->GetWantedLevel() != 0)
        return NULL;
    if (!g_LoadMonitor.IsAmbientCrimeEnabled())
        return NULL;
    if (pPed->GetPedType() != PEDTYPE_COP)
        return NULL;

    if (m_pCriminal->m_pMyVehicle)
    {
        if (m_pCriminal->m_pMyVehicle->pDriver && m_pCriminal->m_pMyVehicle->pDriver->IsPlayer())
            return NULL;
        for (int i = 0; i < m_pCriminal->m_pMyVehicle->m_nMaxPassengers; i++)
        {
            // the DWARF's local (line 1518), which Android's text doesn't have
            CPed *pPassenger = m_pCriminal->m_pMyVehicle->pPassengers[i];
            if (pPassenger && pPassenger->IsPlayer())
                return NULL;
        }
    }

    m_pCopPed = (CCopPed *)pPed;
    m_pCopPed->RegisterReference((CEntity **)&m_pCopPed);

    if (m_bRandomise && !m_pCriminal->m_nPedFlags.bWantedByPolice)
    {
        if (!m_pCriminal->m_nPedFlags.bInVehicle || !m_pCriminal->m_pMyVehicle ||
            !m_pCriminal->m_pMyVehicle->m_nVehicleFlags.bMadDriver)
            return NULL;
        if (CGeneral::GetRandomNumberInRange(0, 3) != 0)
            return NULL;
    }

    m_pCopPed->AddCriminalToKill(m_pCriminal);

    if (m_pCriminal->m_nPedFlags.bInVehicle)
        m_pCriminal->GetPedIntelligence()->SetPedDecisionMakerType(6);

    if (m_pCopPed->m_nPedFlags.bInVehicle && m_pCopPed->m_pMyVehicle)
    {
        if (m_pCopPed->m_pMyVehicle->pDriver == pPed)
        {
            m_pCopPed->SetIAmDriver(true);
            if (m_pCopPed->GetPartner() == NULL)
            {
                for (int i = 0; i < m_pCopPed->m_pMyVehicle->m_nMaxPassengers; i++)
                {
                    CPed *pPassenger = m_pCopPed->m_pMyVehicle->pPassengers[i];
                    if (pPassenger && pPassenger->GetPedType() == PEDTYPE_COP)
                    {
                        m_pCopPed->SetPartner((CCopPed *)pPassenger);
                        break;
                    }
                }
            }
            if (m_pCopPed->GetPartner())
            {
                CEventAcquaintancePedHate event(m_pCriminal);
                event.SetResponseTaskType(CTaskTypes::TASK_COMPLEX_KILL_CRIMINAL);
                m_pCopPed->GetPartner()->GetPedIntelligence()->AddEvent(event, false);
            }
        }
        else
        {
            CPed *pDriver = m_pCopPed->m_pMyVehicle->pDriver;
            if (pDriver && pDriver->GetPedType() == PEDTYPE_COP)
            {
                m_pCopPed->SetPartner((CCopPed *)pDriver);
                ((CCopPed *)m_pCopPed->m_pMyVehicle->pDriver)->SetIAmDriver(true);
            }
            if (m_pCopPed->GetPartner())
            {
                if (m_pCopPed->GetPartner()->IAmDriver())
                {
                    CTaskComplexKillCriminal *pDriverTask =
                        (CTaskComplexKillCriminal *)m_pCopPed->GetPartner()->GetPedIntelligence()->FindTaskByType(
                            CTaskTypes::TASK_COMPLEX_KILL_CRIMINAL);
                    if (!pDriverTask || pDriverTask->GetCriminal() != m_pCriminal)
                    {
                        CEventAcquaintancePedHate eventHate(m_pCriminal);
                        eventHate.SetResponseTaskType(CTaskTypes::TASK_COMPLEX_KILL_CRIMINAL);
                        m_pCopPed->GetPartner()->GetPedIntelligence()->AddEvent(eventHate, false);
                        return NULL;
                    }
                    m_pCopPed->SetIAmDriver(false);
                    m_pCopPed->m_nPedFlags.bDontDragMeOutCar = true;
                }
            }
            else
            {
                m_pCopPed->SetIAmDriver(true);
                pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR, pPed, false);
            }
        }
        if (pSubTask == NULL)
        {
            if (m_pCriminal->m_nPedFlags.bInVehicle && m_pCriminal->m_pMyVehicle)
            {
                if (m_pCopPed->IAmDriver())
                    pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION, pPed, false);
                else
                    pSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed, false);
            }
            else
                pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed, false);
        }
    }
    else
    {
        if (m_pCopPed->GetPartner() == NULL || m_pCopPed->GetPartner()->m_nHealth <= 0.0f)
            m_pCopPed->SetIAmDriver(true);
        pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed, false);
    }

    if (pPed->m_pMyVehicle && m_pCopPed->IAmDriver())
    {
        m_origDrivingMode = pPed->m_pMyVehicle->AutoPilot.DrivingMode;
        m_origMission = pPed->m_pMyVehicle->AutoPilot.Mission;
        m_origCruiseSpeed = pPed->m_pMyVehicle->AutoPilot.CruiseSpeed;
        m_bSetUp = true;
    }

    if (m_pCriminal->m_pMyVehicle)
    {
        if (m_pCriminal->m_pMyVehicle->m_nVehicleFlags.bMadDriver)
        {
            if (m_pCriminal->m_pMyVehicle->m_nNumPassengers > 0)
            {
                m_pCriminal->GiveWeapon(WEAPONTYPE_PISTOL, 1000, true);
                m_pCriminal->SetCurrentWeapon(WEAPONTYPE_PISTOL);
                for (int i = 0; i < m_pCriminal->m_pMyVehicle->m_nMaxPassengers; i++)
                {
                    CPed *pPassenger = m_pCriminal->m_pMyVehicle->pPassengers[i];
                    if (pPassenger)
                    {
                        pPassenger->GiveWeapon(WEAPONTYPE_PISTOL, 1000, true);
                        pPassenger->SetCurrentWeapon(WEAPONTYPE_PISTOL);
                        m_pCopPed->AddCriminalToKill(pPassenger);
                    }
                }
            }
            else if (rand() & 1)
            {
                m_pCriminal->GiveWeapon(WEAPONTYPE_PISTOL, 1000, true);
                m_pCriminal->SetCurrentWeapon(WEAPONTYPE_PISTOL);
            }
        }
    }
    else if (rand() & 1)
    {
        m_pCriminal->GiveWeapon(WEAPONTYPE_PISTOL, 1000, true);
        m_pCriminal->SetCurrentWeapon(WEAPONTYPE_PISTOL);
        CEventAcquaintancePedHate event(pPed);
        event.SetResponseTaskType(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT);
        m_pCriminal->GetPedIntelligence()->AddEvent(event, false);
    }

    pPed->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 300000;
    pPed->m_nPedFlags.bCullExtraFarAway = true;
    pPed->fRemoveRangeMultiplier = 0.3f;
    if (pPed->m_pMyVehicle)
    {
        pPed->m_pMyVehicle->ExtendedRemovalRange = 255;
        pPed->m_pMyVehicle->m_nVehicleFlags.bNeverUseSmallerRemovalRange = true;
        if (pPed->m_pMyVehicle && pPed->m_nPedFlags.bInVehicle)
            pPed->m_pMyVehicle->m_nVehicleFlags.bSirenOrAlarm = true;
    }
    g_InterestingEvents.Add(CInterestingEvents::ECopKillingCriminal, pPed);

    return pSubTask;
}

CTask *CTaskComplexKillCriminal::CreateNextSubTask(CPed *pPed)
{
    CTask *pSubTask = NULL;
    CPed *pNewTarget;
    CCopPed *pPartner = m_pCopPed->GetPartner();

    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER:
        if (!pPed->m_nPedFlags.bInVehicle)
        {
            m_bCantGetInCar = true;
            if (!m_bIAmFinished && m_pCriminal && m_pCriminal->m_nHealth > 0.0f)
                pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed, false);
            else
                pSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed, false);
        }
        else
        {
            bool bCanDriveOff = (!pPartner || pPartner->m_nHealth <= 0.0f || pPartner->m_nPedFlags.bInVehicle);
            if (m_bIAmFinished || !m_pCriminal || m_pCriminal->m_nHealth <= 0.0f)
            {
                pNewTarget = FindNextCriminalToKill(pPed, true);
                if (pNewTarget && ChangeTarget(pNewTarget))
                    pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed, true);
                else
                {
                    if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
                        pPed->m_pMyVehicle->m_nVehicleFlags.bSirenOrAlarm = false;
                    if (bCanDriveOff)
                        pSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed, false);
                    else
                        pSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed, false);
                }
            }
            else if (m_pCriminal->m_nPedFlags.bInVehicle && m_pCriminal->m_pMyVehicle)
            {
                if (bCanDriveOff)
                    pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION, pPed, false);
                else
                    pSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed, false);
            }
            else if (pPed->m_pMyVehicle &&
                     (pPed->m_pMyVehicle->GetPosition() - m_pCriminal->GetPosition()).MagnitudeSqr() > 625.0f)
            {
                if (bCanDriveOff)
                    pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION, pPed, false);
                else
                    pSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed, false);
            }
            else
                pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed, false);
        }
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER:
        if (!pPed->m_nPedFlags.bInVehicle)
        {
            m_bCantGetInCar = true;
            if (!m_bIAmFinished && m_pCriminal && m_pCriminal->m_nHealth > 0.0f)
                pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed, false);
            else
                pSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed, false);
        }
        else
            pSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed, false);
        break;

    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        if (m_pCriminal && m_pCriminal->m_nHealth > 0.0f)
            pNewTarget = m_pCriminal;
        else
            pNewTarget = FindNextCriminalToKill(pPed, true);
        if (pNewTarget && ChangeTarget(pNewTarget))
            pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed, true);
        else
        {
            if (m_bCantGetInCar || !pPed->m_pMyVehicle)
                pSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed, false);
            else
            {
                if (m_pCopPed->IAmDriver())
                    pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER, pPed, false);
                else
                {
                    if (!pPartner || pPartner->m_nHealth <= 0.0f)
                    {
                        m_pCopPed->SetIAmDriver(true);
                        m_pCopPed->SetPartner(NULL);
                        pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER, pPed, false);
                    }
                    else
                        pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER, pPed, false);
                }
            }
            m_bIAmFinished = true;
        }
        break;
    case CTaskTypes::TASK_SIMPLE_GANG_DRIVEBY:
        if (m_pCopPed->IAmDriver())
            pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION, pPed, false);
        else
            pSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed, false);
        break;
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        if (pPed->m_pMyVehicle && !m_bCantGetInCar &&
            (m_bIAmFinished || m_pCriminal == NULL || m_pCriminal->m_nHealth <= 0.0f ||
             (m_pCriminal->m_nPedFlags.bInVehicle && m_pCriminal->m_pMyVehicle) ||
             (pPed->GetPosition() - m_pCriminal->GetPosition()).MagnitudeSqr() > 625.0f))
            pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER, pPed, false);
        else
            pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed, false);
        break;
    }
    return pSubTask;
}

// Read off the asm statement by statement (u45): the !IAmDriver arm sets newTaskType = KILL_PED_ON_FOOT once at its
// start (one fewer 0x3e8 lets cl keep the bInVehicle mask 0x100 in ebx and pPed in ebp, as the original does), the kill
// task is set before FindNextCriminalToKill, both evacuate tests go through DirToTarget, the response type is stored in
// each arm (a word store per arm), stopDist is 16 then 5 for bikes, the missions are tested 55 then 54, and
// CreateSubTask's TASK_FINISHED case has Android's `pSubTask = NULL;`. PC's float `CruiseSpeed + 10.0f` (fild / fadd /
// __ftol2) and the evacuate event's weapon test (neg / sbb on the criminal's weapon slot) are the original's. The
// weapon test is an `else if` with a store in each arm (x87c): written as a ?: inside SetResponseTaskType, the ?:'s
// front-end temporary is a live range of its own (prio 32, eax in the allocator log) and the first AddEvent's
// `lea edx, [esp + 0x38]` came out as eax.
CTask *CTaskComplexKillCriminal::ControlSubTask(CPed *pPed)
{
    CTaskTypes::eTaskType newTaskType = CTaskTypes::TASK_NONE;
    CTask *pReturnTask = m_pSubTask;
    CVector DirToTarget;
    float DistToTarget;
    int32 i;

    if (m_pCriminal &&
        (m_pCriminal->IsPlayer() || m_pCriminal->GetPedType() == PEDTYPE_COP ||
         m_pCriminal->GetPedType() == PEDTYPE_MEDIC || m_pCriminal->GetPedType() == PEDTYPE_FIRE ||
         m_pCriminal->GetPedType() >= PEDTYPE_MISSION1 || m_pCriminal->GetCharCreatedBy() == MISSION_CHAR))
        return NULL;

    if (FindPlayerPed(-1)->GetPlayerWanted()->GetWantedLevel() != 0 &&
        FindPlayerWanted(-1)->CanCopJoinPursuit((CCopPed *)pPed))
    {
        if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            return NULL;
    }

    if (!g_LoadMonitor.IsAmbientCrimeEnabled())
        return NULL;

    CCopPed *pPartner = m_pCopPed->GetPartner();
    if (!m_pCopPed->IAmDriver() && (!pPartner || pPartner->m_nHealth <= 0.0f))
    {
        m_pCopPed->SetIAmDriver(true);
        m_pCopPed->SetPartner(NULL);
        if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
            newTaskType = CTaskTypes::TASK_COMPLEX_LEAVE_CAR;
    }

    if (pPed->m_nHealth <= 0.0f)
        newTaskType = CTaskTypes::TASK_FINISHED;
    else if (!m_pCriminal || m_pCriminal->m_nHealth <= 0.0f)
    {
        bool bFinish = true;
        if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT)
            bFinish = false;
        else
        {
            CPed *pNewTarget = FindNextCriminalToKill(pPed, true);
            if (pNewTarget && ChangeTarget(pNewTarget))
                bFinish = false;
        }
        if (bFinish)
        {
            if (m_pSubTask->GetTaskType() != CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER &&
                m_pSubTask->GetTaskType() != CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER)
            {
                if (!pPed->m_pMyVehicle || pPed->m_nPedFlags.bInVehicle || m_bCantGetInCar)
                {
                    if (pPed->m_nPedFlags.bInVehicle && m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_CAR_DRIVE)
                    {
                        bool bCanDriveOff =
                            (!pPartner || pPartner->m_nHealth <= 0.0f || pPartner->m_nPedFlags.bInVehicle);
                        if (bCanDriveOff)
                            newTaskType = CTaskTypes::TASK_FINISHED;
                    }
                    else
                        newTaskType = CTaskTypes::TASK_FINISHED;
                }
                else
                {
                    if (m_pCopPed->IAmDriver())
                        newTaskType = CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER;
                    else
                        newTaskType = CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER;
                }
            }
        }
    }
    else
    {
        if (!m_pCopPed->IAmDriver())
        {
            newTaskType = CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT;
            if (pPartner->m_nPedFlags.bInVehicle ||
                pPartner->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER))
            {
                if (pPed->m_pMyVehicle && !m_bCantGetInCar)
                {
                    if (!pPed->m_nPedFlags.bInVehicle)
                        newTaskType = CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER;
                    else if (pPartner->m_nPedFlags.bInVehicle)
                    {
                        DirToTarget = m_pCriminal->GetPosition() - pPed->m_pMyVehicle->GetPosition();
                        DistToTarget = DirToTarget.Magnitude();
                        if (DistToTarget < 60.0f)
                            newTaskType = CTaskTypes::TASK_SIMPLE_GANG_DRIVEBY;
                        else
                            newTaskType = CTaskTypes::TASK_SIMPLE_CAR_DRIVE;
                    }
                    else
                        newTaskType = CTaskTypes::TASK_SIMPLE_CAR_DRIVE;
                }
            }
        }
        else
        {
            if (pPed->m_pMyVehicle && pPed->m_nPedFlags.bInVehicle)
                pPed->m_pMyVehicle->m_nVehicleFlags.bSirenOrAlarm = true;

            if (m_pCriminal->m_nPedFlags.bInVehicle && m_pCriminal->m_pMyVehicle)
            {
                bool bEvacuateCar = false;
                if (m_pCriminal->m_pMyVehicle->m_nHealth < 250.0f)
                    bEvacuateCar = true;

                if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
                {
                    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION ||
                        m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GANG_DRIVEBY)
                    {
                        if (m_pCriminal->m_pMyVehicle->m_vecMoveSpeed.Magnitude() < 0.12f)
                        {
                            m_timeToGetOutOfCar -= CTimer::GetTimeStepInSeconds();
                            if (m_timeToGetOutOfCar <= 0.0f &&
                                m_pCriminal->GetPedIntelligence()->GetCurrentEventType() !=
                                    CEventTypes::EVENT_ACQUAINTANCE_PED_HATE)
                            {
                                DirToTarget =
                                    m_pCriminal->m_pMyVehicle->GetPosition() - pPed->m_pMyVehicle->GetPosition();
                                DistToTarget = DirToTarget.MagnitudeSqr();
                                if (DistToTarget < 225.0f)
                                {
                                    newTaskType = CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT;
                                    CPed *pNewTarget = FindNextCriminalToKill(pPed, false);
                                    if (pNewTarget)
                                        ChangeTarget(pNewTarget);
                                }
                            }
                        }
                        else
                            m_timeToGetOutOfCar = 1.0f;
                    }
                    else if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_CAR_DRIVE)
                    {
                        bool bCanDriveOff =
                            (!pPartner || pPartner->m_nHealth <= 0.0f || pPartner->m_nPedFlags.bInVehicle);
                        if (bCanDriveOff)
                            newTaskType = CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION;
                    }
                }
                else
                {
                    if (m_pCriminal->m_pMyVehicle->m_vecMoveSpeed.Magnitude() < 0.2f)
                    {
                        DirToTarget = m_pCriminal->GetPosition() - pPed->GetPosition();
                        if (DirToTarget.MagnitudeSqr() < 36.0f)
                            bEvacuateCar = true;
                        else if (pPartner && !pPartner->m_nPedFlags.bInVehicle)
                        {
                            DirToTarget = m_pCriminal->GetPosition() - pPartner->GetPosition();
                            if (DirToTarget.MagnitudeSqr() < 36.0f)
                                bEvacuateCar = true;
                        }
                    }
                    else if (pPed->m_pMyVehicle && !m_bCantGetInCar &&
                             m_pSubTask->GetTaskType() != CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER &&
                             m_pSubTask->GetTaskType() != CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER)
                    {
                        DirToTarget = m_pCriminal->m_pMyVehicle->GetPosition() - pPed->m_pMyVehicle->GetPosition();
                        DistToTarget = DirToTarget.MagnitudeSqr();
                        if (m_pCriminal->m_pMyVehicle->m_vecMoveSpeed.Magnitude() >= 0.2f || DistToTarget > 400.0f)
                        {
                            if (m_pCopPed->IAmDriver())
                                newTaskType = CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER;
                            else
                                newTaskType = CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER;
                        }
                    }
                }

                if (bEvacuateCar)
                {
                    CEventAcquaintancePedHate event(pPed);
                    // PC tests the criminal's weapon slot for the second choice, where Android's has only the
                    // re-enter task
                    if (m_pCriminal->m_pMyVehicle->m_nHealth < 250.0f)
                        event.SetResponseTaskType(CTaskTypes::TASK_COMPLEX_LEAVE_CAR);
                    else if (m_pCriminal->GetWeapon())
                        event.SetResponseTaskType(CTaskTypes::TASK_COMPLEX_KILL_PED_AND_REENTER_CAR);
                    else
                        event.SetResponseTaskType(CTaskTypes::TASK_COMPLEX_SMART_FLEE_ENTITY);
                    m_pCriminal->GetPedIntelligence()->AddEvent(event, false);
                    m_pCriminal->SetPedDefaultDecisionMaker();
                    if (m_pCriminal != m_pCriminal->m_pMyVehicle->pDriver && m_pCriminal->m_pMyVehicle->pDriver &&
                        !m_pCriminal->m_pMyVehicle->pDriver->IsPlayer())
                        m_pCriminal->m_pMyVehicle->pDriver->GetPedIntelligence()->AddEvent(event, false);
                    for (int32 i = 0; i < m_pCriminal->m_pMyVehicle->m_nMaxPassengers; i++)
                    {
                        CPed *pPassenger = m_pCriminal->m_pMyVehicle->pPassengers[i];
                        if (pPassenger && pPassenger != m_pCriminal && !pPassenger->IsPlayer())
                        {
                            pPassenger->GetPedIntelligence()->AddEvent(event, false);
                            pPassenger->SetPedDefaultDecisionMaker();
                        }
                    }
                }
            }
            else
            {
                if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
                {
                    DirToTarget = m_pCriminal->GetPosition() - pPed->m_pMyVehicle->GetPosition();
                    DistToTarget = DirToTarget.MagnitudeSqr();
                    bool bCanDriveOff = (!pPartner || pPartner->m_nHealth <= 0.0f || pPartner->m_nPedFlags.bInVehicle);
                    if (DistToTarget > 225.0f)
                    {
                        if (bCanDriveOff)
                            newTaskType = CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION;
                    }
                    else
                    {
                        float stopDist = 16.0f;
                        if (pPed->m_pMyVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
                            stopDist = 5.0f;
                        if ((pPed->m_pMyVehicle->AutoPilot.Mission != 55 &&
                             pPed->m_pMyVehicle->AutoPilot.Mission != 54) ||
                            DistToTarget < stopDist)
                            newTaskType = CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT;
                    }
                }
                else if (!m_bCantGetInCar && pPed->m_pMyVehicle)
                {
                    bool bCrimTooFarAway = false;
                    DirToTarget = m_pCriminal->GetPosition() - pPed->GetPosition();
                    DistToTarget = DirToTarget.MagnitudeSqr();
                    if (DistToTarget > 625.0f)
                        bCrimTooFarAway = true;
                    if (!bCrimTooFarAway)
                    {
                        DirToTarget = pPed->m_pMyVehicle->GetPosition() - pPed->GetPosition();
                        DistToTarget = DirToTarget.MagnitudeSqr();
                        if (DistToTarget > 250.0f)
                            bCrimTooFarAway = true;
                    }
                    if (bCrimTooFarAway)
                    {
                        CPed *pNewTarget = FindNextCriminalToKill(pPed, false);
                        if (pNewTarget && ChangeTarget(pNewTarget))
                            newTaskType = CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT;
                        else
                            newTaskType = CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER;
                    }
                }
            }
        }

        if (pPed->m_pMyVehicle && pPed->m_pMyVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
        {
            if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION &&
                (newTaskType == CTaskTypes::TASK_NONE || newTaskType == CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION))
            {
                DirToTarget = m_pCriminal->GetPosition() - pPed->m_pMyVehicle->GetPosition();
                DistToTarget = DirToTarget.Magnitude();
                if (DistToTarget < 60.0f)
                    newTaskType = CTaskTypes::TASK_SIMPLE_GANG_DRIVEBY;
            }
            if (newTaskType == CTaskTypes::TASK_SIMPLE_GANG_DRIVEBY ||
                m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GANG_DRIVEBY)
            {
                if (m_pCriminal->m_nPedFlags.bInVehicle && m_pCriminal->m_pMyVehicle)
                {
                    pPed->m_pMyVehicle->SetStatus(STATUS_PHYSICS);
                    pPed->m_pMyVehicle->AutoPilot.Mission = 53;
                    pPed->m_pMyVehicle->AutoPilot.CruiseSpeed = m_pCriminal->m_pMyVehicle->AutoPilot.CruiseSpeed + 10.0f;
                    pPed->m_pMyVehicle->AutoPilot.ActualSpeed = pPed->m_pMyVehicle->AutoPilot.CruiseSpeed;
                    pPed->m_pMyVehicle->AutoPilot.DrivingMode = 2;
                    pPed->m_pMyVehicle->AutoPilot.pTargetEntity = m_pCriminal->m_pMyVehicle;
                }
                else
                {
                    pPed->m_pMyVehicle->SetStatus(STATUS_PHYSICS);
                    pPed->m_pMyVehicle->AutoPilot.Mission = 55;
                    pPed->m_pMyVehicle->AutoPilot.CruiseSpeed = 20;
                    pPed->m_pMyVehicle->AutoPilot.ActualSpeed = pPed->m_pMyVehicle->AutoPilot.CruiseSpeed;
                    pPed->m_pMyVehicle->AutoPilot.DrivingMode = 2;
                    pPed->m_pMyVehicle->AutoPilot.pTargetEntity = m_pCriminal;
                }
            }
        }
    }

    if (m_pCriminal && m_pCriminal->m_nPedFlags.bInVehicle && m_pCriminal->m_pMyVehicle &&
        m_pCriminal->m_pMyVehicle->m_nNumPassengers > 0)
    {
        DirToTarget = m_pCriminal->m_pMyVehicle->GetPosition() - pPed->GetPosition();
        DistToTarget = DirToTarget.Magnitude();
        if (DistToTarget < 60.0f)
        {
            for (i = 0; i < m_pCriminal->m_pMyVehicle->m_nMaxPassengers; i++)
            {
                CPed *pPassenger = m_pCriminal->m_pMyVehicle->pPassengers[i];
                if (pPassenger && pPassenger->m_nPedFlags.bInVehicle)
                {
                    if (!pPassenger->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_SIMPLE_GANG_DRIVEBY))
                    {
                        CTask *pTask = new CTaskSimpleGangDriveBy(pPed, NULL, 70.0f, 70, 8, false);
                        pPassenger->GetPedIntelligence()->AddTaskPrimary(pTask, false);
                    }
                }
            }
        }
    }

    if (newTaskType != CTaskTypes::TASK_NONE)
    {
        if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            pReturnTask = CreateSubTask(newTaskType, pPed, false);
    }

    return pReturnTask;
}

CPed *CTaskComplexKillCriminal::FindNextCriminalToKill(CPed *pPed, bool bAny)
{
    CPed *pNextCrim = NULL;
    float closestDist = 0.0f;
    if (!bAny && m_pCriminal && m_pCriminal->m_nHealth > 0.0f)
    {
        CVector dir;
        dir.FromSubtract(m_pCriminal->GetPosition(), pPed->GetPosition());
        closestDist = dir.MagnitudeSqr();
    }
    for (int i = 0; i < 5; i++)
    {
        CPed *pCriminal = m_pCopPed->GetCriminalToKill(i);
        if (pCriminal && pCriminal->m_nHealth > 0.0f && pCriminal != m_pCriminal)
        {
            float thisDist = (pCriminal->GetPosition() - pPed->GetPosition()).MagnitudeSqr();
            if (thisDist < closestDist || closestDist == 0.0f)
                pNextCrim = pCriminal;
        }
    }
    return pNextCrim;
}

bool CTaskComplexKillCriminal::ChangeTarget(CPed *pPed)
{
    if (pPed == m_pCriminal)
        return true;
    if (pPed == NULL || pPed->m_nHealth <= 0.0f)
        return false;
    if (m_pCriminal && m_pCriminal->m_nPedFlags.bInVehicle)
        return false;
    if (m_pSubTask && m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT &&
        !m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
        return false;

    int32 i;
    for (i = 0; i < 5; i++)
    {
        CPed *pCriminal = m_pCopPed->GetCriminalToKill(i);
        if (pCriminal == pPed && pCriminal->m_nHealth > 0.0f)
        {
            if (m_pCriminal)
                m_pCriminal->CleanUpOldReference((CEntity **)&m_pCriminal);
            m_pCriminal = pCriminal;
            m_pCriminal->RegisterReference((CEntity **)&m_pCriminal);
            break;
        }
    }
    if (i == 5)
        return false;

    CCopPed *pPartner = m_pCopPed->GetPartner();
    if (pPartner && pPartner->m_nPedFlags.bInVehicle)
    {
        CTaskComplexKillCriminal *pPartnersTask =
            (CTaskComplexKillCriminal *)pPartner->GetPedIntelligence()->FindTaskByType(
                CTaskTypes::TASK_COMPLEX_KILL_CRIMINAL);
        if (pPartnersTask)
            pPartnersTask->ChangeTarget(pPed);
    }
    m_bIAmFinished = false;
    return true;
}

CTaskComplexCopInCar::CTaskComplexCopInCar(CVehicle *pCopVehicle, CPed *pColleague, CPed *pTargetPed, bool bIsDriver)
    : CTaskComplex(),
      m_pCopVehicle(pCopVehicle),
      m_pColleague(pColleague),
      m_pTargetPed(pTargetPed)
{
    m_bIsDriver = bIsDriver;
    m_bFirstTimeStoppedVehicle = true;
    if (m_pCopVehicle)
        m_pCopVehicle->RegisterReference((CEntity **)&m_pCopVehicle);
    if (m_pColleague)
        m_pColleague->RegisterReference((CEntity **)&m_pColleague);
    if (m_pTargetPed)
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
}

CTaskComplexCopInCar::~CTaskComplexCopInCar()
{
    if (m_pCopVehicle)
        m_pCopVehicle->CleanUpOldReference((CEntity **)&m_pCopVehicle);
    if (m_pColleague)
        m_pColleague->CleanUpOldReference((CEntity **)&m_pColleague);
    if (m_pTargetPed)
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
}

bool CTaskComplexCopInCar::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (m_pSubTask)
    {
        bool ret = m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
        if (ret && pEvent && pEvent->GetEventType() == CEventTypes::EVENT_DAMAGE &&
            ((CEventDamage *)pEvent)->HasKilledPed() && pPed->m_nPedFlags.bInVehicle &&
            pPed->m_pMyVehicle == m_pCopVehicle && m_pCopVehicle && m_pCopVehicle->IsDriver(pPed))
        {
            m_pCopVehicle->SetStatus(STATUS_ABANDONED);
            m_pCopVehicle->AutoPilot.Mission = 0;
            m_pCopVehicle->AutoPilot.CruiseSpeed = 0;
        }
        return ret;
    }
    return true;
}

CTask *CTaskComplexCopInCar::CreateFirstSubTask(CPed *pPed)
{
    pPed->GetPedIntelligence()->SetPedDecisionMakerType(6);
    if (m_pColleague == NULL)
        m_bIsDriver = true;
    if (m_bIsDriver)
        return CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed);
    return CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed);
}

CTask *CTaskComplexCopInCar::CreateSubTask(const int iSubTaskType, CPed *pPed) const
{
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_FINISHED:
        return NULL;
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE:
        return new CTaskSimpleCarDrive(m_pCopVehicle, NULL, false);
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        pPed->GetPedIntelligence()->SetPedDecisionMakerType(1);
        return new CTaskComplexLeaveCar(m_pCopVehicle, 0, 0, true, false);
    case CTaskTypes::TASK_COMPLEX_POLICE_PURSUIT:
        return new CTaskComplexPolicePursuit();
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER:
        pPed->GetPedIntelligence()->SetPedDecisionMakerType(6);
        return new CTaskComplexEnterCarAsDriver(m_pCopVehicle);
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER:
        pPed->GetPedIntelligence()->SetPedDecisionMakerType(6);
        return new CTaskComplexEnterCarAsPassenger(m_pCopVehicle, 0, false);
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        return new CTaskSimpleStandStill(1000, true, false, 8.0f);
    case CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION:
    {
        int32 mission;
        float speed;
        if (m_pTargetPed->IsPlayer())
        {
            if (m_pTargetPed->m_nPedFlags.bInVehicle)
            {
                mission = CCarAI::FindPoliceCarMissionForWantedLevel();
                speed = CCarAI::FindPoliceCarSpeedForWantedLevel(m_pCopVehicle);
            }
            else
            {
                mission = 43;
                speed = CCarAI::FindPoliceCarSpeedForWantedLevel(m_pCopVehicle);
            }
        }
        else
        {
            speed = m_pCopVehicle->pHandling->Transmission.m_fMaxFlatVelocity * 60.0f * 0.9f;
            if (m_pTargetPed->m_nPedFlags.bInVehicle)
                mission = (rand() & 3) < 2 ? 4 : 2;
            else
                mission = 55;
        }
        return new CTaskComplexCarDriveMission(
            m_pCopVehicle, m_pTargetPed->m_nPedFlags.bInVehicle ? (CEntity *)m_pTargetPed->m_pMyVehicle : m_pTargetPed,
            mission, (int32)speed, 10.0f);
    }
    case CTaskTypes::TASK_COMPLEX_WANDER:
        return new CTaskComplexWanderCop(PEDMOVE_WALK, CGeneral::GetRandomNumberInRange(0, 8));
    }
    return NULL;
}

CTask *CTaskComplexCopInCar::CreateNextSubTask(CPed *pPed)
{
    if (m_pTargetPed == NULL || m_pTargetPed->GetPedState() == PED_DEAD)
        return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);

    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        if (m_bIsDriver)
            return CreateSubTask(CTaskTypes::TASK_COMPLEX_POLICE_PURSUIT, pPed);
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_POLICE_PURSUIT, pPed);
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER:
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER:
        if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
        {
            pPed->m_pMyVehicle->ChangeLawEnforcerState(true);
            m_bFirstTimeStoppedVehicle = false;
            m_bTargetInVehicleAtDriveMissionStart = m_pTargetPed->m_nPedFlags.bInVehicle;
            return CreateSubTask(CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION, pPed);
        }
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_POLICE_PURSUIT, pPed);
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE:
        m_pCopVehicle->AutoPilot.Mission = 0;
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR, pPed);
    case CTaskTypes::TASK_COMPLEX_POLICE_PURSUIT:
    {
        CTaskComplexPolicePursuit *taskPursuit = (CTaskComplexPolicePursuit *)m_pSubTask;
        CWanted *pWanted = FindPlayerWanted(-1);
        if (pWanted->GetWantedLevel() == 0)
            return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        if (pWanted->CanCopJoinPursuit((CCopPed *)pPed) && taskPursuit->CouldJoinPursuit())
        {
            if (m_pTargetPed->m_nPedFlags.bIsBeingArrested)
                return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            if (!m_pTargetPed->m_nPedFlags.bInVehicle || m_pTargetPed->m_pMyVehicle == m_pCopVehicle)
            {
                m_NextPursuitAttemptTimer.Set(CTimer::GetTimeInMilliseconds(), 3000);
                return CreateSubTask(CTaskTypes::TASK_COMPLEX_WANDER, pPed);
            }
            if (m_pCopVehicle)
            {
                CVector vDiff = pPed->GetPosition() - m_pCopVehicle->GetPosition();
                if (m_bIsDriver)
                {
                    if (pPed->m_nPedFlags.bInVehicle)
                        return CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed);
                    else if (vDiff.MagnitudeSqr() < 16.0f)
                        return CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER, pPed);
                    else
                    {
                        m_NextPursuitAttemptTimer.Set(CTimer::GetTimeInMilliseconds(), 3000);
                        return CreateSubTask(CTaskTypes::TASK_COMPLEX_WANDER, pPed);
                    }
                }
                else
                {
                    m_NextPursuitAttemptTimer.Set(CTimer::GetTimeInMilliseconds(), 3000);
                    return CreateSubTask(CTaskTypes::TASK_COMPLEX_WANDER, pPed);
                }
            }
            m_NextPursuitAttemptTimer.Set(CTimer::GetTimeInMilliseconds(), 3000);
            return CreateSubTask(CTaskTypes::TASK_COMPLEX_WANDER, pPed);
        }
        m_NextPursuitAttemptTimer.Set(CTimer::GetTimeInMilliseconds(), 3000);
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_WANDER, pPed);
    }
    case CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION:
        m_bArrivedAtDestination = true;
        return CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed);
    }
    return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
}

CTask *CTaskComplexCopInCar::ControlSubTask(CPed *pPed)
{
    CTask *pSubTask = m_pSubTask;

    if (m_pTargetPed == NULL || m_pTargetPed->GetPedState() == PED_DEAD)
    {
        if (pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        return pSubTask;
    }

    if (m_pCopVehicle && m_pCopVehicle->pDriver == NULL && m_pCopVehicle->AutoPilot.Mission)
        m_pCopVehicle->AutoPilot.Mission = 0;

    if (!m_bIsDriver && (m_pColleague == NULL || m_pColleague->GetPedState() == PED_DEAD))
        m_bIsDriver = true;

    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION:
        if (m_pTargetPed->m_nPedFlags.bInVehicle != m_bTargetInVehicleAtDriveMissionStart &&
            pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
        {
            m_bTargetInVehicleAtDriveMissionStart = m_pTargetPed->m_nPedFlags.bInVehicle;
            pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION, pPed);
        }
        else if (m_bArrivedAtDestination && pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            pSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE:
        if (!m_bArrivedAtDestination)
            break;
        if (!m_bIsDriver)
        {
            if (pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            {
                m_bArrivedAtDestination = false;
                pSubTask = CreateNextSubTask(pPed);
                break;
            }
            break;
        }
        if (!m_DriverGetOutTimer.IsSet())
        {
            int delay;
            if (m_bFirstTimeStoppedVehicle)
                delay = 3000 + CGeneral::GetRandomNumberInRange(0, 2000);
            else
                delay = 250 + CGeneral::GetRandomNumberInRange(0, 1250);
            m_DriverGetOutTimer.Set(CTimer::GetTimeInMilliseconds(), delay);
            break;
        }
        if (m_pTargetPed->m_nPedFlags.bInVehicle && m_pTargetPed->m_pMyVehicle &&
            m_pTargetPed->m_pMyVehicle != m_pCopVehicle)
        {
            CVehicle *pTargetVehicle = m_pTargetPed->m_pMyVehicle;
            CVector vVecToTargetCar = pTargetVehicle->GetPosition() - pPed->GetPosition();
            CVector vTargetCarMoveSpeed = pTargetVehicle->m_vecMoveSpeed;
            if ((vTargetCarMoveSpeed.MagnitudeSqr() * CTimer::ms_fTimeStep * 50.0f > 1.0f ||
                 vVecToTargetCar.MagnitudeSqr() > 100.0f) &&
                pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            {
                m_bArrivedAtDestination = false;
                m_bFirstTimeStoppedVehicle = false;
                m_DriverGetOutTimer.Unset();
                m_bTargetInVehicleAtDriveMissionStart = m_pTargetPed->m_nPedFlags.bInVehicle;
                pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_CAR_DRIVE_MISSION, pPed);
                break;
            }
        }
        if (m_DriverGetOutTimer.IsOutOfTime() && pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
        {
            m_bArrivedAtDestination = false;
            m_DriverGetOutTimer.Unset();
            pSubTask = CreateNextSubTask(pPed);
            break;
        }
        break;
    case CTaskTypes::TASK_COMPLEX_WANDER:
        if (m_NextPursuitAttemptTimer.IsOutOfTime() && pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_POLICE_PURSUIT, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_POLICE_PURSUIT:
        if (m_pTargetPed->m_nPedFlags.bInVehicle && m_pTargetPed->m_pMyVehicle &&
            m_pTargetPed->m_pMyVehicle != m_pCopVehicle && m_pCopVehicle && m_bIsDriver &&
            m_pCopVehicle->m_nHealth > 0.0f && m_pCopVehicle->m_pFire == NULL && !m_pCopVehicle->IsUpsideDown() &&
            !m_pCopVehicle->IsOnItsSide())
        {
            CVehicle *pTargetVehicle = m_pTargetPed->m_pMyVehicle;
            CVector vVecToCopCar = m_pCopVehicle->GetPosition() - pPed->GetPosition();
            float fDistToCopCarSqr = vVecToCopCar.MagnitudeSqr();
            CVector vVecToTargetCar = pTargetVehicle->GetPosition() - pPed->GetPosition();
            CVector vTargetCarMoveSpeed = pTargetVehicle->m_vecMoveSpeed;
            if ((vTargetCarMoveSpeed.MagnitudeSqr() * CTimer::ms_fTimeStep * 50.0f > 1.0f ||
                 vVecToTargetCar.MagnitudeSqr() > 100.0f) &&
                fDistToCopCarSqr < 16.0f && pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER, pPed);
        }
        break;
    }
    return pSubTask;
}
