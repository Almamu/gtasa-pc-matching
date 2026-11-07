#include <new>
#include "TaskBasic.h"
#include "../Weapons/WeaponInfo.h"
#include "../Maths/Maths.h"
#include "TaskCarUtils.h"
#include "../Vehicles/WaterLevel.h"
#include "../Renderer/Shadows.h"
#include "../Core/Accident.h"
#include "TaskAnims.h"
#include "TaskAttack.h"
#include "TaskCar.h"
#include "TaskGoTo.h"
#include "TaskJumpFall.h"
#include "TaskManager.h"
#include "TaskSecondary.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "../Animation/AnimManagerData.h"
#include "../Animation/RpAnimBlend.h"
#include "../Audio/PC/GameAudioEvents.h"
#include "../Clothes/clothes.h"
#include "../Control/carctrl.h"
#include "../Control/trafficlights.h"
#include "../Core/General.h"
#include "../Core/localisation.h"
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
#include "../Ragdoll/IKChain.h"
#include "../Renderer/HierarchyIds.h"
#include "../Renderer/Streaming.h"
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

CTaskComplexDie::CTaskComplexDie(const eWeaponType eMeansOfDeath, const AssocGroupId animGroup,
                                 const AnimationId animID, const float fBlendDelta, const float fAnimSpeed,
                                 const bool bBeingKilledByStealth, const bool bFallingToDeath,
                                 const int iFallToDeathDir, const bool bFallToDeathOverRailing)
    : m_eMeansOfDeath(eMeansOfDeath),
      m_animGroup(animGroup),
      m_animID(animID),
      m_fBlendDelta(fBlendDelta),
      m_fAnimSpeed(fAnimSpeed),
      m_bBeingKilledByStealth(bBeingKilledByStealth),
      m_bFallingToDeath(bFallingToDeath),
      m_bFallToDeathOverRailing(bFallToDeathOverRailing),
      m_iFallToDeathDir(iFallToDeathDir)
{
}

CTaskComplexDie::~CTaskComplexDie()
{
}

bool CTaskComplexDie::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
        return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
    return false;
}

void CTaskComplexDie::SayDeathSample(CPed *pPed) const
{
    switch (m_eMeansOfDeath)
    {
    // PC's block order puts drowning first
    case WEAPONTYPE_DROWNING:
        pPed->Say(341, 0, 1.0f, false, false, false);  // CONTEXT_GLOBAL_PAIN_DEATH_DROWN
        break;
    case WEAPONTYPE_RAMMEDBYCAR:
    case WEAPONTYPE_RUNOVERBYCAR:
        pPed->Say(342, 0, 1.0f, false, false, false);  // CONTEXT_GLOBAL_PAIN_DEATH_HIGH
        break;
    case WEAPONTYPE_EXPLOSION:
        break;
    case WEAPONTYPE_FALL:
        pPed->Say(342, 0, 1.0f, false, false, false);  // CONTEXT_GLOBAL_PAIN_DEATH_HIGH
        if (CLocalisation::Blood())
            pPed->m_PedAudioEntity.AddAudioEvent(AUDIO_EVENT_PED_CRUNCH, 0.0f, 1.0f, pPed, 0, 0, 0);
        break;
    default:
        pPed->Say(343, 0, 1.0f, false, false, false);  // CONTEXT_GLOBAL_PAIN_DEATH_LOW
        break;
    }
}

#ifdef NONMATCHING
// Android's form. The original returns NULL straight from the first case (`xor eax, eax`, shared with the failed
// `new`) and each LEAVE_CAR result straight from its own branch, while the end still returns pNextSubTask from edi,
// zeroed before the GetTaskType call. Returning in the cases lets cl fold pNextSubTask to 0 and drop edi; keeping an
// assignment (`pNextSubTask = CreateFirstSubTask(pPed); break;`, with `return NULL` in the first case and `return new`
// for the drown task) gives everything but CreateFirstSubTask's own epilogue, which goes through `mov edi, eax` to the
// shared one. Eleven other arrangements of returns, breaks and assignments were tried.
CTask *CTaskComplexDie::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_DIE:
    case CTaskTypes::TASK_SIMPLE_DROWN:
    case CTaskTypes::TASK_COMPLEX_DIE_IN_CAR:
    case CTaskTypes::TASK_SIMPLE_DROWN_IN_CAR:
        pPed->m_nPedFlags.bKilledByStealth = true;
        break;
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        if (pPed->m_nPedFlags.bInVehicle)
            pNextSubTask = new CTaskSimpleDrownInCar();
        else
            pNextSubTask = CreateFirstSubTask(pPed);
        break;
    }
    return pNextSubTask;
}
#endif

CTask *CTaskComplexDie::CreateFirstSubTask(CPed *pPed)
{
    CTask *pFirstSubTask = NULL;
    SayDeathSample(pPed);
    if (m_eMeansOfDeath == WEAPONTYPE_DROWNING && pPed->m_nPedFlags.bInVehicle && !pPed->m_nPedFlags.bForceDieInCar &&
        (!pPed->m_pMyVehicle || (pPed->m_pMyVehicle->GetVehicleType() != VEHICLE_TYPE_PLANE &&
                                 pPed->m_pMyVehicle->GetVehicleType() != VEHICLE_TYPE_HELI)))
        pFirstSubTask = new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, false, true);
    else
    {
        pPed->SetPedState(PED_DIE);
        pPed->GetPedIntelligence()->ClearTasks(false, true);
        if (pPed->m_nPedFlags.bInVehicle)
            pFirstSubTask = new CTaskComplexDieInCar(m_eMeansOfDeath);
        else if (m_eMeansOfDeath == WEAPONTYPE_DROWNING)
            pFirstSubTask = new CTaskSimpleDrown();
        else if (m_bFallingToDeath)
        {
            CMatrix &mat = pPed->GetMatrix();
            CVector nudgeVec;
            // the way the ped falls: 0 forwards, 1 to its left, 2 backwards, 3 to its right
            switch (m_iFallToDeathDir)
            {
            case 0:
                nudgeVec = mat.GetForward();
                break;
            case 1:
                nudgeVec = mat.GetRight() * -1.0f;
                break;
            case 2:
                nudgeVec = mat.GetForward() * -1.0f;
                break;
            case 3:
                nudgeVec = mat.GetRight();
                break;
            }
            pFirstSubTask = new CTaskComplexFallToDeath(m_iFallToDeathDir, nudgeVec, m_bFallToDeathOverRailing, false);
        }
        else
            pFirstSubTask = new CTaskSimpleDie(m_animGroup, m_animID, m_fBlendDelta, m_fAnimSpeed);
    }
    return pFirstSubTask;
}

CTask *CTaskComplexDie::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

CTaskSimpleDead::CTaskSimpleDead(const int iTimeOfDeath, const bool bHasDrowned)
    : m_iTimeOfDeath(iTimeOfDeath)
{
    m_bFirstTime = true;
    m_bHasDrowned = bHasDrowned;
    m_bBloodPuddleCreated = false;
}

CTaskSimpleDead::~CTaskSimpleDead()
{
}

#ifdef NONMATCHING
// The code is the original's, but for register allocation: the original keeps `this` in ebp and SetUsesCollision's
// 0xfffffffe mask in edi, where cl here keeps `this` in edi and a zero in ebp, so the original's `push 0`s become
// `push ebp`. In the blood loop (unrolled by 8 on both sides) the original has 200 in ebp, kept for the shadows' red,
// and the footprint flag in ebx; here they're swapped, so the shadows push 200 as an immediate and TimeSinceDeath - 2000
// lives in ebp, where the original keeps it in the pPed argument's slot. Swapping the two stores in the loop or making
// the two flags bool8 didn't help. The clamps match as MIN(1.0f, MAX(-1.0f, x)): Android's MIN(MAX(x, -1.0f), 1.0f)
// and CMaths::Clamp test x first.
bool CTaskSimpleDead::ProcessPed(CPed *pPed)
{
    bool bSetSlopeAngles = false;
    bool bTargetedByPlayer = false;
    if (m_bFirstTime)
    {
        if (pPed->m_nPedFlags.bInVehicle)
        {
            const int iTargetDoor = CCarEnterExit::ComputeTargetDoorToExit(*pPed->m_pMyVehicle, *pPed);
            if (iTargetDoor == CAR_DOOR_LF || iTargetDoor == CAR_DOOR_LR)
            {
                CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_DEAD_IN_CAR_LHS,
                                             4.0f);
            }
            else
            {
                CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_DEAD_IN_CAR_RHS,
                                             4.0f);
            }
        }
        pPed->SetPedState(PED_DEAD);
        m_bFirstTime = false;
        if (pPed->GetIsStanding() || pPed->GetWasStanding())
            bSetSlopeAngles = true;
        if (FindPlayerPed(0)->GetWeaponLockOnTarget() == pPed ||
            (FindPlayerPed(1) && FindPlayerPed(1)->GetWeaponLockOnTarget() == pPed))
            bTargetedByPlayer = true;
        if (!this->m_bHasDrowned && !pPed->m_pGroundPhysical && !bTargetedByPlayer)
            pPed->SetUsesCollision(false);
        pPed->m_nHealth = 0.0f;
        pPed->RemoveWeaponModel(CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), 1)->GetModelId());
        pPed->m_nCurrentWeapon = 0;
        if (!pPed->IsPlayer())
        {
            pPed->RemoveWeaponAnims(0, -1000.0f);
            pPed->CreateDeadPedWeaponPickups();
            pPed->CreateDeadPedMoney();
        }
        CEventDeadPed event(pPed, m_bHasDrowned, m_iTimeOfDeath);
        GetEventGlobalGroup()->Add(event, false);
        GetAccidentManager()->ReportAccident(pPed);
    }
    if (!m_bFirstTime && m_bHasDrowned && pPed->GetIsStanding())
    {
        pPed->SetUsesCollision(false);
        m_bHasDrowned = false;
        CAnimBlendAssociation *pAnim =
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_HIT_FLOOR_FRONT, 8.0f);
        pAnim->ClearFlag(ABA_FLAG_ISFINISHAUTOREMOVE);
        bSetSlopeAngles = true;
    }
    else if (pPed->GetUsesCollision() && !m_bHasDrowned && pPed->GetIsStanding() && pPed->m_pGroundPhysical == NULL)
    {
        if (FindPlayerPed(0)->GetWeaponLockOnTarget() == pPed ||
            (FindPlayerPed(1) && FindPlayerPed(1)->GetWeaponLockOnTarget() == pPed))
            bTargetedByPlayer = true;
        if (!bTargetedByPlayer)
        {
            pPed->SetUsesCollision(false);
            bSetSlopeAngles = true;
        }
    }
    if (bSetSlopeAngles)
    {
        float fGroundNormalFwd = DotProduct(pPed->m_vecGroundNormal, pPed->GetMatrix().GetForward());
        float fGroundNormalRight = DotProduct(pPed->m_vecGroundNormal, pPed->GetMatrix().GetRight());
        pPed->m_ik.SetSlopeRollAngle(CMaths::ASin(MIN(1.0f, MAX(-1.0f, fGroundNormalRight))));
        pPed->m_ik.SetSlopeAngle(CMaths::ASin(MIN(1.0f, MAX(-1.0f, fGroundNormalFwd))));
    }
    pPed->DeadPedMakesTyresBloody();
    if (CLocalisation::Blood() && !m_bHasDrowned)
    {
        UInt32 TimeSinceDeath = CTimer::GetTimeInMilliseconds() - m_iTimeOfDeath;
        float fBloodRadius;
        if (TimeSinceDeath < 2000)
            fBloodRadius = 0.0f;
        else if (TimeSinceDeath > 7000)
            fBloodRadius = 5000 * 0.00015f;
        else
            fBloodRadius = (TimeSinceDeath - 2000) * 0.00015f;
        int i;
        const int N = 16;  // CEntityScanner::MAX_NUM_ENTITIES, not declared yet
        CEntity **ppNearbyEntities = pPed->GetPedIntelligence()->GetNearbyPeds();
        for (i = 0; i < N; i++)
        {
            CEntity *pNearbyEntity = ppNearbyEntities[i];
            if (pNearbyEntity)
            {
                CPed *pNearbyPed = (CPed *)pNearbyEntity;
                CVector vDiff;
                vDiff.FromSubtract(pNearbyPed->GetPosition(), pPed->GetPosition());
                if (vDiff.MagnitudeSqr() < fBloodRadius * fBloodRadius)
                {
                    // a living ped's m_nTimeOfDeath counts its bloody footprints down (CPed's footprint code in
                    // Ped.cpp): standing in the pool starts 200 of them
                    pNearbyPed->m_nTimeOfDeath = 200;
                    pNearbyPed->m_nPedFlags.bDoBloodyFootprints = true;
                }
            }
        }
        if (TimeSinceDeath > 2000 && !m_bBloodPuddleCreated)
        {
            CVector TempVec = pPed->GetPosition();
            if (TimeSinceDeath - 2000 <= CTimer::GetTimeInMilliseconds() - CTimer::GetPreviousTimeInMilliseconds())
            {
                float WaterZ;
                if (CWaterLevel::GetWaterLevelNoWaves(pPed->GetPosition().x, pPed->GetPosition().y,
                                                      pPed->GetPosition().z, &WaterZ, NULL, NULL))
                {
                    if (pPed->GetPosition().z <= WaterZ)
                        m_bBloodPuddleCreated = true;
                }
            }
            if (!m_bBloodPuddleCreated && CLocalisation::Blood())
            {
                if (TimeSinceDeath - 2000 < 5000)
                    CShadows::StoreStaticShadow((UInt32)this + 17, SHAD_TYPE_DARK, gpBloodPoolTex, &TempVec,
                                                0.00015f * (TimeSinceDeath - 2000), 0.0f, 0.0f,
                                                -0.00015f * (TimeSinceDeath - 2000), 255, 200, 0, 0, 4.0f, 1.0f, 40.0f,
                                                false, 0.0f);
                else
                {
                    CShadows::AddPermanentShadow(SHAD_TYPE_DARK, gpBloodPoolTex, &TempVec, 5000 * 0.00015f, 0.0f, 0.0f,
                                                 -5000 * 0.00015f, 255, 200, 0, 0, 4.0f, 40000, 1.0f);
                    m_bBloodPuddleCreated = true;
                }
            }
        }
    }
    if (m_bHasDrowned)
    {
        pPed->SetIsStanding(false);
        pPed->SetWasStanding(false);
    }
    else
    {
        pPed->m_ik.SetFlag(PEDIK_SLOPE_PITCH);
        pPed->SetMoveSpeed(0.0f, 0.0f, 0.0f);
    }
    return false;
}
#endif

CTaskSimpleTired::CTaskSimpleTired(const int iDuration)
    : m_iDuration(iDuration),
      m_timer(),
      m_pAnim(NULL)
{
}

CTaskSimpleTired::~CTaskSimpleTired()
{
}

bool CTaskSimpleTired::ProcessPed(CPed *pPed)
{
    if (!m_pAnim)
        StartAnim(pPed);
    if (m_timer.IsOutOfTime())
    {
        MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, NULL);
        return true;
    }
    return false;
}

void CTaskSimpleTired::StartAnim(CPed *pPed)
{
    pPed->SetMoveState(PEDMOVE_STILL);
    pPed->SetMoveAnim();
    m_timer.Set(CTimer::GetTimeInMilliseconds(), m_iDuration);
    if (pPed == FindPlayerPed(-1) && CClothes::GetDefaultPlayerMotionGroup() == ANIM_PLAYER_FAT_PED)
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_PLAYER_FAT_TIRED_PED,
                                               ANIM_STD_IDLE_TIRED, 4.0f);
    else
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_IDLE_TIRED, 4.0f);
}

bool CTaskSimpleTired::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (m_pAnim && m_pAnim == RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_IDLE_TIRED))
        m_pAnim->SetBlendDelta(-4.0f);
    return true;
}

CTaskSimpleSitDown::CTaskSimpleSitDown(bool8 sitOnStep)
    : m_sitOnStep(sitOnStep),
      m_bIsFinished(false),
      m_pAnim(NULL)
{
}

CTaskSimpleSitDown::~CTaskSimpleSitDown()
{
    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

bool CTaskSimpleSitDown::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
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
    else if (iPriority == ABORT_PRIORITY_URGENT)
    {
        if (m_pAnim)
        {
            m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        return true;
    }
    if (m_pAnim)
    {
        m_pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
        m_pAnim->SetBlendDelta(-4.0f);
    }
    return false;
}

bool CTaskSimpleSitDown::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;
    if (!m_pAnim)
        StartAnim(pPed);
    return false;
}

void CTaskSimpleSitDown::StartAnim(CPed *pPed)
{
    if (m_sitOnStep)
        m_pAnim =
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_ATTR_PED, ANIM_ATTR_SEATSTEP_DOWN, 4.0f);
    else
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_SEAT_DOWN, 4.0f);
    m_pAnim->SetFinishCallback(FinishAnimSitDownCB, this);
}

void CTaskSimpleSitDown::FinishAnimSitDownCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleSitDown *p = (CTaskSimpleSitDown *)pData;
    p->m_pAnim = NULL;
    p->m_bIsFinished = true;
}

CTaskSimpleSitIdle::CTaskSimpleSitIdle(const int iDuration, bool8 sitOnStep)
    : m_sitOnStep(sitOnStep),
      m_iDuration(iDuration),
      m_pAnim(NULL),
      m_timer()
{
}

CTaskSimpleSitIdle::~CTaskSimpleSitIdle()
{
}

void CTaskSimpleSitIdle::SetTimer(const int iDuration)
{
    m_iDuration = iDuration;
    m_timer.Set(CTimer::GetTimeInMilliseconds(), iDuration);
}

bool CTaskSimpleSitIdle::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
        {
            m_pAnim->SetBlendDelta(-1000.0f);
            m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        if (g_ikChainMan.IsLooking(pPed))
            g_ikChainMan.AbortLookAt(pPed, 750);
        return true;
    }
    SetTimer(-1);
    return false;
}

bool CTaskSimpleSitIdle::ProcessPed(CPed *pPed)
{
    if (!m_pAnim)
        StartAnim(pPed);

    if (!g_ikChainMan.IsLooking(pPed))
    {
        if (CGeneral::GetRandomNumberInRange(0, 100) < 5)
        {
            CPed *pClosestPed = pPed->GetPedIntelligence()->GetClosestPedInRange();
            bool8 triggeredLookAt = false;
            float timeToLook = CGeneral::GetRandomNumberInRange(3000, 8000);
            if (pClosestPed)
            {
                CVector pedToPed = pClosestPed->GetPosition() - pPed->GetPosition();
                float dot = DotProduct(pedToPed, pPed->GetForward());
                if (dot > 0.2f && CGeneral::GetRandomNumberInRange(0, 100) < 25)
                {
                    g_ikChainMan.LookAt("TaskSitIdle", pPed, pClosestPed, (int32)timeToLook, BONETAG_HEAD, NULL, false,
                                        0.25f, 750, 3, false);
                    triggeredLookAt = true;
                }
            }
            if (!triggeredLookAt)
            {
                CVector lookAtPos = pPed->GetPosition();
                lookAtPos += pPed->GetForward() * CGeneral::GetRandomNumberInRange(1.0f, 5.0f);
                lookAtPos += pPed->GetRight() * CGeneral::GetRandomNumberInRange(-4.0f, 4.0f);
                g_ikChainMan.LookAt("TaskSitIdle", pPed, NULL, (int32)timeToLook, -1, &lookAtPos, false, 0.25f, 750, 3,
                                    false);
            }
        }
    }

    if (m_timer.IsOutOfTime())
    {
        if (g_ikChainMan.IsLooking(pPed))
            g_ikChainMan.AbortLookAt(pPed, 750);
        return true;
    }
    return false;
}

void CTaskSimpleSitIdle::StartAnim(CPed *pPed)
{
    m_timer.Set(CTimer::GetTimeInMilliseconds(), m_iDuration);
    if (m_sitOnStep)
        m_pAnim =
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_ATTR_PED, ANIM_ATTR_SEATSTEP_IDLE, 256.0f);
    else
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_SEAT_IDLE, 256.0f);
    if (m_pAnim)
        m_pAnim->SetSpeed(CGeneral::GetRandomNumberInRange(0.9f, 1.5f));
}

CTaskSimpleStandUp::CTaskSimpleStandUp(bool8 sitOnStep)
    : m_sitOnStep(sitOnStep),
      m_bIsFinished(false),
      m_pAnim(NULL)
{
}

CTaskSimpleStandUp::~CTaskSimpleStandUp()
{
    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

bool CTaskSimpleStandUp::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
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
    else if (iPriority == ABORT_PRIORITY_URGENT)
    {
        if (m_pAnim)
        {
            m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        return true;
    }
    if (m_pAnim)
    {
        m_pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
        m_pAnim->SetBlendDelta(-4.0f);
    }
    return false;
}

bool CTaskSimpleStandUp::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;
    if (!m_pAnim)
        StartAnim(pPed);
    return false;
}

void CTaskSimpleStandUp::FinishAnimStandUpCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleStandUp *p = (CTaskSimpleStandUp *)pData;
    p->m_pAnim = NULL;
    p->m_bIsFinished = true;
}

void CTaskSimpleStandUp::StartAnim(CPed *pPed)
{
    if (m_sitOnStep)
        m_pAnim =
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_ATTR_PED, ANIM_ATTR_SEATSTEP_UP, 4.0f);
    else
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_SEAT_UP, 4.0f);
    m_pAnim->SetFinishCallback(FinishAnimStandUpCB, this);
}

const int CTaskComplexSitDownThenIdleThenStandUp::ms_iDuration = 20000;

CTaskComplexSitDownThenIdleThenStandUp::CTaskComplexSitDownThenIdleThenStandUp(const int iDuration, bool8 sitOnStep,
                                                                               bool8 doInstantly)
    : m_iDuration(iDuration),
      m_sitOnStep(sitOnStep),
      m_doInstantly(doInstantly),
      m_animsReferenced(false)
{
}

CTaskComplexSitDownThenIdleThenStandUp::~CTaskComplexSitDownThenIdleThenStandUp()
{
    if (m_animsReferenced)
    {
        int32 blockIndex = CAnimManager::GetAnimationBlockIndex("attractors");
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        m_animsReferenced = false;
    }
}

bool CTaskComplexSitDownThenIdleThenStandUp::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
        return m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_IMMEDIATE, pEvent);
    m_iDuration = 0;
    m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, pEvent);
    return false;
}

CTask *CTaskComplexSitDownThenIdleThenStandUp::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        if (m_sitOnStep)
        {
            if (m_animsReferenced)
            {
                if (m_doInstantly)
                    return CreateSubTask(CTaskTypes::TASK_SIMPLE_SIT_IDLE);
                else
                    return CreateSubTask(CTaskTypes::TASK_SIMPLE_SIT_DOWN);
            }
            else
                return new CTaskSimpleStandStill(100, false, false, 8.0f);
        }
        else
        {
            if (m_doInstantly)
                return CreateSubTask(CTaskTypes::TASK_SIMPLE_SIT_IDLE);
            else
                return CreateSubTask(CTaskTypes::TASK_SIMPLE_SIT_DOWN);
        }
        break;
    case CTaskTypes::TASK_SIMPLE_SIT_DOWN:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_SIT_IDLE);
        break;
    case CTaskTypes::TASK_SIMPLE_SIT_IDLE:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_UP);
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_UP:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED);
        break;
    }
    return pNextSubTask;
}

CTask *CTaskComplexSitDownThenIdleThenStandUp::CreateSubTask(const int iSubTaskType)
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_SIT_DOWN:
        pSubTask = new CTaskSimpleSitDown(m_sitOnStep);
        break;
    case CTaskTypes::TASK_SIMPLE_SIT_IDLE:
        pSubTask = new CTaskSimpleSitIdle(m_iDuration, m_sitOnStep);
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_UP:
        pSubTask = new CTaskSimpleStandUp(m_sitOnStep);
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexSitDownThenIdleThenStandUp::CreateFirstSubTask(CPed *pPed)
{
    return new CTaskSimpleStandStill(100, false, false, 8.0f);
}

CTask *CTaskComplexSitDownThenIdleThenStandUp::ControlSubTask(CPed *pPed)
{
    if (!m_animsReferenced && m_sitOnStep)
    {
        int32 blockIndex = CAnimManager::GetAnimationBlockIndex("attractors");
        CAnimBlock *pAnimBlock = CAnimManager::GetAnimationBlock(blockIndex);
        if (pAnimBlock->m_loaded != true)
        {
            CStreaming::RequestAnimations(blockIndex, STREAMING_KEEP_IN_MEMORY);
        }
        else
        {
            CAnimManager::AddAnimBlockRef(blockIndex);
            m_animsReferenced = true;
        }
    }
    return m_pSubTask;
}

CTaskComplexObserveTrafficLights::CTaskComplexObserveTrafficLights()
    : m_timer()
{
}

CTaskComplexObserveTrafficLights::~CTaskComplexObserveTrafficLights()
{
}

bool CTaskComplexObserveTrafficLights::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    return true;
}

CTask *CTaskComplexObserveTrafficLights::CreateNextSubTask(CPed *pPed)
{
    if (!m_pSubTask || m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_STAND_STILL)
        return new CTaskSimpleRunAnim(pPed->m_motionAnimGroup, ANIM_STD_ROADCROSS, 4.0f, false);
    else if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_ANIM)
    {
        int32 time = CGeneral::GetRandomNumberInRange(3000, 5000);
        return new CTaskSimpleStandStill(time, false, false, 8.0f);
    }
    return NULL;
}

CTask *CTaskComplexObserveTrafficLights::CreateFirstSubTask(CPed *pPed)
{
    return CreateNextSubTask(pPed);
}

CTask *CTaskComplexObserveTrafficLights::ControlSubTask(CPed *pPed)
{
    if (CTrafficLights::LightForPeds() == 0 && m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, NULL))
        return NULL;
    return m_pSubTask;
}

CTaskComplexObserveTrafficLightsAndAchieveHeading::CTaskComplexObserveTrafficLightsAndAchieveHeading(
    const int iDuration, const float fTargetHeading)
    : m_iDuration(iDuration),
      m_fTargetHeading(fTargetHeading)
{
}

CTaskComplexObserveTrafficLightsAndAchieveHeading::~CTaskComplexObserveTrafficLightsAndAchieveHeading()
{
}

CTask *CTaskComplexObserveTrafficLightsAndAchieveHeading::CreateSubTask(const int iSubTaskType) const
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING:
        pSubTask = new CTaskSimpleAchieveHeading(m_fTargetHeading, CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                 CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
        break;
    case CTaskTypes::TASK_COMPLEX_OBSERVE_TRAFFIC_LIGHTS:
        pSubTask = new CTaskComplexObserveTrafficLights();
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexObserveTrafficLightsAndAchieveHeading::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_OBSERVE_TRAFFIC_LIGHTS);
        break;
    case CTaskTypes::TASK_COMPLEX_OBSERVE_TRAFFIC_LIGHTS:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED);
        break;
    }
    return pNextSubTask;
}

CTask *CTaskComplexObserveTrafficLightsAndAchieveHeading::CreateFirstSubTask(CPed *pPed)
{
    return CreateSubTask(CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING);
}

CTask *CTaskComplexObserveTrafficLightsAndAchieveHeading::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

CTaskComplexCrossRoadLookAndAchieveHeading::CTaskComplexCrossRoadLookAndAchieveHeading(const int iDuration,
                                                                                       const float fTargetHeading)
    : m_iDuration(iDuration),
      m_fTargetHeading(fTargetHeading)
{
}

CTaskComplexCrossRoadLookAndAchieveHeading::~CTaskComplexCrossRoadLookAndAchieveHeading()
{
}

CTask *CTaskComplexCrossRoadLookAndAchieveHeading::CreateSubTask(const int iSubTaskType, CPed *pPed) const
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING:
        pSubTask = new CTaskSimpleAchieveHeading(m_fTargetHeading, CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                 CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
        break;
    case CTaskTypes::TASK_SIMPLE_ANIM:
        pSubTask = new CTaskSimpleRunAnim(pPed->m_motionAnimGroup, ANIM_STD_ROADCROSS, 4.0f, false);
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexCrossRoadLookAndAchieveHeading::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_ANIM, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_ANIM:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    }
    return pNextSubTask;
}

CTask *CTaskComplexCrossRoadLookAndAchieveHeading::CreateFirstSubTask(CPed *pPed)
{
    return CreateSubTask(CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING, pPed);
}

CTask *CTaskComplexCrossRoadLookAndAchieveHeading::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

CTaskSimpleTurn180::CTaskSimpleTurn180()
    : m_bIsFinished(false),
      m_pAnim(NULL)
{
}

CTaskSimpleTurn180::~CTaskSimpleTurn180()
{
    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

bool CTaskSimpleTurn180::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
    {
        pPed->RestoreHeadingRate();
        return true;
    }
    if (!m_pAnim)
    {
        pPed->SetHeadingRate(0.0f);
        StartAnim(pPed);
    }
    return false;
}

void CTaskSimpleTurn180::StartAnim(CPed *pPed)
{
    m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_TURN180, 4.0f);
    m_pAnim->SetFinishCallback(FinishAnimTurn180CB, this);
}

void CTaskSimpleTurn180::FinishAnimTurn180CB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleTurn180 *p = (CTaskSimpleTurn180 *)pData;
    p->m_bIsFinished = true;
    p->m_pAnim = NULL;
}

CTaskComplexHitResponse::CTaskComplexHitResponse(const int iHitSide)
    : m_iHitSide(iHitSide)
{
}

CTaskComplexHitResponse::~CTaskComplexHitResponse()
{
}

CTask *CTaskComplexHitResponse::CreateNextSubTask(CPed *pPed)
{
    return NULL;
}

CTask *CTaskComplexHitResponse::CreateFirstSubTask(CPed *pPed)
{
    CTask *pFirstSubTask = NULL;
    // m_iHitSide: 0 front, 1 left, 2 back, 3 right
    switch (m_iHitSide)
    {
    case 1:
        pFirstSubTask = new CTaskSimpleHitFromLeft();
        break;
    case 3:
        pFirstSubTask = new CTaskSimpleHitFromRight();
        break;
    case 0:
        pFirstSubTask = new CTaskSimpleHitFromFront();
        break;
    case 2:
        pFirstSubTask = new CTaskSimpleHitFromBack();
        break;
    }
    return pFirstSubTask;
}

CTask *CTaskComplexHitResponse::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

CTaskComplexHitByGunResponse::CTaskComplexHitByGunResponse(const int iHitSide)
    : m_iHitSide(iHitSide)
{
}

CTaskComplexHitByGunResponse::~CTaskComplexHitByGunResponse()
{
}

CTask *CTaskComplexHitByGunResponse::CreateNextSubTask(CPed *pPed)
{
    return NULL;
}

CTask *CTaskComplexHitByGunResponse::CreateFirstSubTask(CPed *pPed)
{
    CTask *pFirstSubTask = NULL;
    // m_iHitSide: 0 front, 1 left, 2 back, 3 right
    switch (m_iHitSide)
    {
    case 1:
        pFirstSubTask = new CTaskSimpleHitByGunFromLeft();
        break;
    case 3:
        pFirstSubTask = new CTaskSimpleHitByGunFromRight();
        break;
    case 0:
        pFirstSubTask = new CTaskSimpleHitByGunFromFront();
        break;
    case 2:
        pFirstSubTask = new CTaskSimpleHitByGunFromRear();
        break;
    }
    return pFirstSubTask;
}

CTask *CTaskComplexHitByGunResponse::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}
