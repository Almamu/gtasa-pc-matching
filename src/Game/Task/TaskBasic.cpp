#include <new>
#include "TaskBasic.h"
#include "TaskAnims.h"
#include "TaskAttack.h"
#include "TaskCar.h"
#include "TaskManager.h"
#include "TaskSecondary.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "../Animation/RpAnimBlend.h"
#include "../Control/carctrl.h"
#include "../Core/General.h"
#include "../Core/ModelIndices.h"
#include "../Core/Physical.h"
#include "../Core/Stats.h"
#include "../Core/Timer.h"
#include "../Core/player.h"
#include "../Event/EventGroup.h"
#include "../Event/Events.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Vehicles/Vehicle.h"

CTaskSimpleStandStill::CTaskSimpleStandStill(const int iDuration, const bool bForever, const bool bTillStopped,
                                             float fIdleBlendDelta)
    : m_iDuration(iDuration),
      m_timer(),
      m_bForever(bForever),
      m_bTillStopped(bTillStopped),
      m_fIdleBlendDelta(fIdleBlendDelta)
{
}

CTaskSimpleStandStill::~CTaskSimpleStandStill()
{
}

bool CTaskSimpleStandStill::ProcessPed(CPed *pPed)
{
    if (!m_timer.IsSet() && m_iDuration >= 0)
    {
        m_timer.Set(CTimer::GetTimeInMilliseconds(), m_iDuration);
        if (!pPed->m_nPedFlags.bInVehicle)
        {
            pPed->SetMoveState(PEDMOVE_STILL);
            pPed->m_eMoveStateAnim = PEDMOVE_STILL;
            if (pPed->m_nPedFlags.bIsDucking && pPed->GetPedIntelligence()->GetTaskDuck(false))
                pPed->GetPedIntelligence()->GetTaskDuck(false)->ControlDuckMove(CVector2D(0.0f, 0.0f));
            else
                CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_IDLE,
                                             m_fIdleBlendDelta);
            if (pPed->GetPlayerData())
                pPed->GetPlayerData()->m_moveBlendRatio = 0.0f;
        }
    }

    if (pPed->m_nPedFlags.bIsDucking && pPed->GetPedIntelligence()->GetTaskDuck(false))
        pPed->GetPedIntelligence()->GetTaskDuck(false)->ControlDuckMove(CVector2D(0.0f, 0.0f));
    else
        pPed->SetMoveState(PEDMOVE_STILL);

    if (m_bTillStopped)
    {
        CAnimBlendAssociation *pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_IDLE);
        if (pAnim && pAnim->GetBlendAmount() > 0.99f)
            return true;
    }

    return !m_bForever && m_timer.IsOutOfTime();
}

bool CTaskSimpleOnEscalator::ProcessPed(CPed *pPed)
{
    CTaskSimpleStandStill::ProcessPed(pPed);
    if (pPed->m_pEntityStandingOn && (pPed->m_pEntityStandingOn->GetModelIndex() == MI_ESCALATORSTEP ||
                                      pPed->m_pEntityStandingOn->GetModelIndex() == MI_ESCALATORSTEP8))
    {
        // face the way the step moves
        CPhysical *pPhysical = (CPhysical *)pPed->m_pEntityStandingOn;
        float fAngle = CGeneral::GetRadianAngleBetweenPoints(pPhysical->m_vecMoveSpeed.x, pPhysical->m_vecMoveSpeed.y,
                                                             0.0f, 0.0f);
        pPed->SetDesiredHeading(CGeneral::LimitRadianAngle(fAngle));
        return false;
    }
    return true;
}

CTaskSimpleSetStayInSamePlace::CTaskSimpleSetStayInSamePlace(const bool bStayInSamePlace)
    : m_bStayInSamePlace(bStayInSamePlace)
{
}

CTaskSimpleSetStayInSamePlace::~CTaskSimpleSetStayInSamePlace()
{
}

bool CTaskSimpleSetStayInSamePlace::ProcessPed(CPed *pPed)
{
    pPed->m_nPedFlags.bStayInSamePlace = m_bStayInSamePlace;
    return true;
}

CTaskSimpleSetKindaStayInSamePlace::CTaskSimpleSetKindaStayInSamePlace(const bool bKindaStayInSamePlace)
    : m_bKindaStayInSamePlace(bKindaStayInSamePlace)
{
}

CTaskSimpleSetKindaStayInSamePlace::~CTaskSimpleSetKindaStayInSamePlace()
{
}

bool CTaskSimpleSetKindaStayInSamePlace::ProcessPed(CPed *pPed)
{
    pPed->m_nPedFlags.bKindaStayInSamePlace = m_bKindaStayInSamePlace;
    return true;
}

CTaskSimpleDuckToggle::CTaskSimpleDuckToggle(int nToggleType)
    : m_nToggleType(nToggleType)
{
}

CTaskSimpleDuckToggle::~CTaskSimpleDuckToggle()
{
}

bool CTaskSimpleDuckToggle::ProcessPed(CPed *pPed)
{
    if ((m_nToggleType == TOGGLE_DUCK_OFF || m_nToggleType == TOGGLE_DUCK_AUTO) &&
        pPed->GetPedIntelligence()->GetTaskDuck(false))
    {
        pPed->GetPedIntelligence()->GetTaskDuck(false)->MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, NULL);
        if (pPed->GetPedIntelligence()->GetTaskUseGun())
            pPed->GetPedIntelligence()->GetTaskUseGun()->ClearAnim(pPed);
    }
    else if (m_nToggleType == TOGGLE_DUCK_ON || m_nToggleType == TOGGLE_DUCK_AUTO)
    {
        CTaskSimpleDuck *pUncontrolledDuck = NULL;
        if (pPed->GetPedIntelligence()->GetTaskActiveSimplest() &&
            pPed->GetPedIntelligence()->GetTaskActiveSimplest()->GetTaskType() == CTaskTypes::TASK_SIMPLE_DUCK)
            pUncontrolledDuck = (CTaskSimpleDuck *)pPed->GetPedIntelligence()->GetTaskActiveSimplest();

        if (pPed->GetPedIntelligence()->GetTaskDuck(true) == NULL)
        {
            if (pUncontrolledDuck)
                pUncontrolledDuck->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
            pPed->GetPedIntelligence()->AddTaskSecondaryDuck(new CTaskSimpleDuck(DUCK_SCRIPT_CONTROLLED, 0, -1));
            if (pPed->GetPedIntelligence()->GetTaskUseGun())
                pPed->GetPedIntelligence()->GetTaskUseGun()->ClearAnim(pPed);
        }
        else
        {
            if (pPed->GetPedIntelligence()->GetTaskDuck(true)->GetControlType() != DUCK_SCRIPT_CONTROLLED)
            {
                if (pUncontrolledDuck)
                    pUncontrolledDuck->AbortBecauseOfOtherDuck(pPed);

                if (!pPed->GetPedIntelligence()->GetTaskDuck(true)->SetControlType(DUCK_SCRIPT_CONTROLLED))
                {
                    pPed->GetPedIntelligence()->GetTaskDuck(true)->AbortBecauseOfOtherDuck(pPed);
                    pPed->GetPedIntelligence()->AddTaskSecondaryDuck(
                        new CTaskSimpleDuck(DUCK_SCRIPT_CONTROLLED, 0, -1));
                }
            }
        }
    }

    return true;
}

CTask *CTaskComplexBeStill::CreateNextSubTask(CPed *pPed)
{
    CTask *p = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE:
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        p = CreateFirstSubTask(pPed);
        break;
    }
    return p;
}

CTask *CTaskComplexBeStill::CreateFirstSubTask(CPed *pPed)
{
    if (pPed->m_nPedFlags.bInVehicle)
        return new CTaskSimpleCarDrive(pPed->m_pMyVehicle, NULL, false);
    return new CTaskSimpleStandStill(0, true, false, 8.0f);
}

CTask *CTaskComplexBeStill::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

CTaskSimpleDie::CTaskSimpleDie(const AssocGroupId animGroup, const AnimationId animID, const float fBlendDelta,
                               const float fAnimSpeed)
    : m_animGroup(animGroup),
      m_animID(animID),
      m_pAnimHierarchy(NULL),
      m_flags(0),
      m_fBlendDelta(fBlendDelta),
      m_fAnimSpeed(fAnimSpeed),
      m_bIsFinished(false),
      m_bSentDeathEvent(false),
      m_pAnim(NULL)
{
}

CTaskSimpleDie::CTaskSimpleDie(const char *pAnimName, const char *pAnimBlockName, const int32 flags,
                               const float fBlendDelta, const float fAnimSpeed)
    : m_animGroup(ANIM_STD_PED),
      m_animID(ANIM_STD_KO_FRONT),
      m_pAnimHierarchy(NULL),
      m_flags(flags),
      m_fBlendDelta(fBlendDelta),
      m_fAnimSpeed(fAnimSpeed),
      m_bIsFinished(false),
      m_bSentDeathEvent(false),
      m_pAnim(NULL)
{
    CAnimBlock *pAnimBlock = CAnimManager::GetAnimationBlock(pAnimBlockName);
    m_pAnimHierarchy = CAnimManager::GetAnimation(pAnimName, pAnimBlock);
}

CTaskSimpleDie::CTaskSimpleDie(CAnimBlendHierarchy *pAnimHierarchy, const int32 flags, const float fBlendDelta,
                               const float fAnimSpeed)
    : m_animGroup(ANIM_STD_PED),
      m_animID(ANIM_STD_KO_FRONT),
      m_pAnimHierarchy(pAnimHierarchy),
      m_flags(flags),
      m_fBlendDelta(fBlendDelta),
      m_fAnimSpeed(fAnimSpeed),
      m_bIsFinished(false),
      m_bSentDeathEvent(false),
      m_pAnim(NULL)
{
}

CTaskSimpleDie::~CTaskSimpleDie()
{
    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

bool CTaskSimpleDie::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
            m_pAnim->SetBlendDelta(-1000.0f);
        pPed->SetPedState(PED_IDLE);
        pPed->SetMoveState(PEDMOVE_STILL);
        pPed->SetMoveAnim();
        pPed->m_nPedFlags.bIsDyingStuck = false;
        return true;
    }
    else if (pEvent && pEvent->GetEventType() == CEventTypes::EVENT_DEATH)
    {
        pPed->m_nPedFlags.bIsDyingStuck = false;
        return true;
    }
    return false;
}

bool CTaskSimpleDie::ProcessPed(CPed *pPed)
{
    pPed->m_ik.SetFlag(PEDIK_SLOPE_PITCH);
    if (m_bIsFinished || m_animID == ANIM_STD_NUM)
    {
        pPed->m_nPedFlags.bIsDyingStuck = true;
        if (!m_bSentDeathEvent &&
            (pPed->m_nPhysicalFlags.bIsInWater || !pPed->GetUsesCollision() ||
             pPed->m_nPhysicalFlags.bCoorsFrozenByScript ||
             (pPed->GetIsStanding() && (pPed->m_pGroundPhysical == NULL || pPed->IsPlayer() ||
                                        pPed->m_pGroundPhysical->m_nPhysicalFlags.bInfiniteMass))))
        {
            CEventDeath event(m_animID == ANIM_STD_DROWN);
            pPed->GetPedIntelligence()->AddEvent(event, false);
            m_bSentDeathEvent = true;
            pPed->m_nPedFlags.bIsDyingStuck = false;
        }
    }
    else if (!m_pAnim)
    {
        StartAnim(pPed);
        pPed->SetPedState(PED_DIE);
    }
    return false;
}

void CTaskSimpleDie::StartAnim(CPed *pPed)
{
    if (m_pAnimHierarchy)
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_pAnimHierarchy, m_flags, m_fBlendDelta);
    else
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_animGroup, m_animID, m_fBlendDelta);
    m_pAnim->SetFinishCallback(FinishAnimDieCB, this);
    m_pAnim->ClearFlag(ABA_FLAG_ISFINISHAUTOREMOVE);
    if (m_fAnimSpeed > 0.0f)
        m_pAnim->SetSpeed(m_fAnimSpeed);
    pPed->ClearAll();
    pPed->m_nHealth = 0.0f;
    pPed->StopNonPartialAnims();
    pPed->m_nTimeOfDeath = CTimer::GetTimeInMilliseconds();
}

void CTaskSimpleDie::FinishAnimDieCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleDie *p = (CTaskSimpleDie *)pData;
    p->m_bIsFinished = true;
    p->m_pAnim = NULL;
}

CTaskSimpleDieInCar::CTaskSimpleDieInCar(const AssocGroupId animGroup, const AnimationId animID)
    : CTaskSimpleDie(animGroup, animID, 4.0f, 0.0f)
{
}

CTaskSimpleDieInCar::~CTaskSimpleDieInCar()
{
}

bool CTaskSimpleDieInCar::ProcessPed(CPed *pPed)
{
    return CTaskSimpleDie::ProcessPed(pPed);
}

CTaskComplexDieInCar::CTaskComplexDieInCar(const eWeaponType eMeansOfDeath)
    : m_eMeansOfDeath(eMeansOfDeath),
      m_pauseTimer()
{
}

CTaskComplexDieInCar::~CTaskComplexDieInCar()
{
}

void CTaskComplexDieInCar::PreparePedVehicleForPedDeath(CVehicle *pVehicle) const
{
    if (pVehicle->GetStatus() == STATUS_SIMPLE)
        CCarCtrl::SwitchVehicleToRealPhysics(pVehicle);
    pVehicle->AutoPilot.CruiseSpeed = 0;
    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
    pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_HANDBRAKESTRAIGHT;
    pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 2000;
}

CTask *CTaskComplexDieInCar::CreateFirstSubTask(CPed *pPed)
{
    pPed->SetPedState(PED_DIE);
    CEvent *pCurrentEvent = pPed->GetPedIntelligence()->GetCurrentEvent();
    if (pCurrentEvent && pCurrentEvent->GetEventType() == CEventTypes::EVENT_DAMAGE)
    {
        CPed *pDriver = pPed->m_pMyVehicle->pDriver;
        if (pDriver && pDriver != pPed)
        {
            CEventDamage *pClone = (CEventDamage *)pCurrentEvent->Clone();
            pClone->m_bWitnessedFirstHand = false;
            pDriver->GetPedIntelligence()->AddEvent(*pClone, false);
            delete pClone;
        }
        int i;
        for (i = 0; i < pPed->m_pMyVehicle->m_nMaxPassengers; i++)
        {
            CPed *pPassenger = pPed->m_pMyVehicle->pPassengers[i];
            if (pPassenger && pPassenger != pPed)
            {
                CEventDamage *pClone = (CEventDamage *)pCurrentEvent->Clone();
                pClone->m_bWitnessedFirstHand = false;
                pPassenger->GetPedIntelligence()->AddEvent(*pClone, false);
                delete pClone;
            }
        }
    }

    CTask *pFirstSubTask;
    if (!pPed->m_nPedFlags.bForceDieInCar && m_eMeansOfDeath != WEAPONTYPE_EXPLOSION &&
        pPed->m_pMyVehicle->GetVehicleType() != VEHICLE_TYPE_PLANE &&
        pPed->m_pMyVehicle->GetVehicleType() != VEHICLE_TYPE_HELI)
    {
        if (pPed->m_pMyVehicle->CanPedStepOutCar(false))
        {
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR_AND_DIE, pPed);
        }
        else if (pPed->m_pMyVehicle->GetVehicleAppearance() == APR_CAR && pPed->m_pMyVehicle->pDriver == pPed)
        {
            PreparePedVehicleForPedDeath(pPed->m_pMyVehicle);
            m_pauseTimer.Set(CTimer::GetTimeInMilliseconds(), 2000);
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed);
        }
        else
        {
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_DIE_IN_CAR, pPed);
        }
    }
    else
    {
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_DIE_IN_CAR, pPed);
    }
    return pFirstSubTask;
}

CTask *CTaskComplexDieInCar::ControlSubTask(CPed *pPed)
{
    CTask *pReturnTask = m_pSubTask;
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_CAR_DRIVE)
    {
        if (m_pauseTimer.IsOutOfTime())
        {
            if (pPed->GetCharCreatedBy() == MISSION_CHAR || pPed->m_pMyVehicle->CanPedStepOutCar(false))
                pReturnTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR_AND_DIE, pPed);
            else
                pReturnTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_DIE_IN_CAR, pPed);
        }
    }
    return pReturnTask;
}

CTask *CTaskComplexDieInCar::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR_AND_DIE:
        if (pPed->m_pMyVehicle && pPed->m_nPedFlags.bInVehicle)
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_DIE_IN_CAR, pPed);
        else
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_DIE_IN_CAR:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    }
    return pNextSubTask;
}

CTask *CTaskComplexDieInCar::CreateSubTask(const int iSubTaskType, CPed *pPed) const
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE:
        pSubTask = new CTaskSimpleCarDrive(pPed->m_pMyVehicle, NULL, false);
        break;
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR_AND_DIE:
        pSubTask = new CTaskComplexLeaveCarAndDie(pPed->m_pMyVehicle, 0, 0);
        break;
    case CTaskTypes::TASK_SIMPLE_DIE_IN_CAR:
        if (pPed->m_pMyVehicle->IsDriver(pPed))
            pSubTask = new CTaskSimpleDieInCar(ANIM_STD_PED, ANIM_STD_DEAD_IN_CAR_LHS);
        else
            pSubTask = new CTaskSimpleDieInCar(ANIM_STD_PED, ANIM_STD_DEAD_IN_CAR_RHS);
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CTaskSimpleDrown::CTaskSimpleDrown()
    : CTaskSimpleDie(ANIM_STD_PED, ANIM_STD_DROWN, 4.0f, 0.0f)
{
    m_bFirstTime = true;
}

CTaskSimpleDrown::~CTaskSimpleDrown()
{
}

bool CTaskSimpleDrown::ProcessPed(CPed *pPed)
{
    if (m_bFirstTime)
    {
        pPed->SetPedState(PED_DIE);
        pPed->m_nPedFlags.bIsInTheAir = false;
        if (pPed == FindPlayerPed(-1))
            CStats::IncrementStat(TIMES_DROWNED, 1.0f);
        m_bFirstTime = false;
    }
    return CTaskSimpleDie::ProcessPed(pPed);
}

CTaskSimpleDrownInCar::CTaskSimpleDrownInCar()
{
}

CTaskSimpleDrownInCar::~CTaskSimpleDrownInCar()
{
}

bool CTaskSimpleDrownInCar::ProcessPed(CPed *pPed)
{
    pPed->SetPedState(PED_DIE);
    pPed->m_nPedFlags.bIsInTheAir = false;
    if (pPed == FindPlayerPed(-1))
        CStats::IncrementStat(TIMES_DROWNED, 1.0f);
    if (pPed == FindPlayerPed(-1))
        pPed->m_pMyVehicle->SetStatus(STATUS_PLAYER_DISABLED);
    CEventDeath event(true);
    pPed->GetPedIntelligence()->AddEvent(event, false);
    return true;
}
