#include <float.h>
#include "TaskGoTo.h"
#include "TaskAttack.h"
#include "TaskBasic.h"
#include "TaskCar.h"
#include "TaskCollisionResponse.h"
#include "TaskGangs.h"
#include "TaskManager.h"
#include "../Control/Route.h"
#include "../Core/General.h"
#include "../Core/Pad.h"
#include "../Core/Timer.h"
#include "../Core/player.h"
#include "../Event/EventTypes.h"
#include "../Event/Events.h"
#include "../EventHandler/EventHandler.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGeometryAnalyser.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/pedplacement.h"
#include "../Ragdoll/IKChain.h"
#include "../Vehicles/Vehicle.h"
#include "../Weapons/WeaponInfo.h"

// CTaskSimpleGunControl's firing tasks (Android's eFiringTasks)
enum
{
    FTASK_AIM = 0,
    FTASK_FIRE_RANDOM_BURSTS = 3,
};

const float CTaskSimpleGoTo::ms_fTargetRadius = 0.5f;

// the squared speed below which a vehicle counts as stopped
const float g_VehicleAtRestSqr = 0.015625f;

// = CMaths::Cos(PI / 8.0f), the cosine of 22.5 degrees: set by a static initializer, so it can't be defined here yet
extern const float g_PedIkDiffDot;

CTaskSimpleGoTo::CTaskSimpleGoTo(const int iMoveState, const CVector &vTarget, const float fTargetRadius)
    : CTaskSimple(),
      m_iMoveState(iMoveState),
      m_vTarget(vTarget),
      m_fTargetRadius(fTargetRadius)
{
    m_TargetSideFlags = 0;
    m_bDoingIK = false;
    m_bNewTarget = false;
}

CTaskSimpleGoTo::~CTaskSimpleGoTo()
{
}

bool CTaskSimpleGoTo::HasCircledTarget(CPed *pPed)
{
    CVector pos = pPed->GetPosition();
    if (pPed->m_nPedFlags.bIgnoreHeightCheckOnGotoPointTask || CMaths::Abs(pos.z - m_vTarget.z) < 2.0f)
    {
        if (pos.x < m_vTarget.x)
            m_TargetSideFlags |= 1;
        else if (pos.x > m_vTarget.x)
            m_TargetSideFlags |= 2;
        if (pos.y < m_vTarget.y)
            m_TargetSideFlags |= 4;
        else if (pos.y > m_vTarget.y)
            m_TargetSideFlags |= 8;
        if (m_TargetSideFlags == 15)
            return true;
    }
    return false;
}

void CTaskSimpleGoTo::SetUpIK(CPed *pPed)
{
    CPad *pPad = CPad::GetPad(0);
    if (!pPed->GetIsOnScreen() || m_bDoingIK || g_ikChainMan.GetLookAtEntity(pPed) ||
        pPed->GetPedIntelligence()->GetTaskSecondaryIK())
        return;
    if (pPed == FindPlayerPed(-1) && !pPad->DisablePlayerControls)
        return;
    if (m_pParent && (m_pParent->GetTaskType() == CTaskTypes::TASK_COMPLEX_AVOID_OTHER_PED_WHILE_WANDERING ||
                      m_pParent->GetTaskType() == CTaskTypes::TASK_COMPLEX_AVOID_ENTITY))
        return;
    CVector vecToTarget = m_vTarget - pPed->GetPosition();
    float distToTargetSqr = vecToTarget.MagnitudeSqr();
    if (distToTargetSqr > 9.0f)
    {
        vecToTarget.Normalise();
        CMatrix &mat = pPed->GetMatrix();
        float dot = DotProduct(vecToTarget, mat.GetForward());
        if (dot < g_PedIkDiffDot)
        {
            CVector lookAtPos = m_vTarget;
            lookAtPos.z = pPed->GetPosition().z;
            lookAtPos += vecToTarget * 2.0f;
            lookAtPos.z += 0.61f;
            RwV3d offsetPos = lookAtPos;
            g_ikChainMan.LookAt("TaskGoTo", pPed, NULL, 5000, -1, &offsetPos, false, 0.25f, 500, 3, false);
            m_bDoingIK = true;
        }
    }
}

void CTaskSimpleGoTo::QuitIK(CPed *pPed)
{
    if (m_bDoingIK && g_ikChainMan.IsLooking(pPed))
        g_ikChainMan.AbortLookAt(pPed, 250);
}

CTaskSimpleGoToPoint::CTaskSimpleGoToPoint(const int iMoveState, const CVector &vTarget, const float fTargetRadius,
                                           const bool bSlowSmoothlyApproachTarget, const bool bMustOverShootTarget)
    : CTaskSimpleGoTo(iMoveState, vTarget, fTargetRadius)
{
    m_bSlowSmoothlyApproachTarget = bSlowSmoothlyApproachTarget;
    m_bAborting = false;
    m_bSuccessful = false;
    m_bMustOverShootTarget = bMustOverShootTarget;
    m_bDontCompleteThisFrame = false;
}

CTaskSimpleGoToPoint::~CTaskSimpleGoToPoint()
{
}

bool CTaskSimpleGoToPoint::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    QuitIK(pPed);
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (iPriority == ABORT_PRIORITY_IMMEDIATE)
        {
            CTaskSimpleStandStill task(0, false, false, 8.0f);
            task.ProcessPed(pPed);
        }
        return true;
    }
    m_bAborting = true;
    return false;
}

const float CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac = 0.5f;
const float CTaskSimpleAchieveHeading::ms_fHeadingTolerance = 0.2f;

CTaskSimpleAchieveHeading::CTaskSimpleAchieveHeading(const float fDesiredHeading, const float fHeadingChangeRateFrac,
                                                     const float fHeadingTolerance)
    : CTaskSimple(),
      m_bDoingIK(false)
{
    SetHeading(fDesiredHeading, fHeadingChangeRateFrac, fHeadingTolerance, true);
}

CTaskSimpleAchieveHeading::~CTaskSimpleAchieveHeading()
{
}

void CTaskSimpleAchieveHeading::QuitIK(CPed *pPed)
{
    if (m_bDoingIK && g_ikChainMan.IsLooking(pPed))
        g_ikChainMan.AbortLookAt(pPed, 250);
}

bool CTaskSimpleAchieveHeading::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    QuitIK(pPed);
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        pPed->SetDesiredHeading(pPed->GetCurrentHeading());
        pPed->RestoreHeadingRate();
        return true;
    }
    m_fHeadingTolerance = TWOPI;
    pPed->SetDesiredHeading(pPed->GetCurrentHeading());
    return false;
}

void CTaskSimpleAchieveHeading::SetUpIK(CPed *pPed)
{
    CPad *pPad = CPad::GetPad(0);
    if (pPed == FindPlayerPed(-1) && !pPad->DisablePlayerControls)
        return;
    if (!pPed->GetIsOnScreen() || m_bDoingIK || g_ikChainMan.GetLookAtEntity(pPed) ||
        pPed->GetPedIntelligence()->GetTaskSecondaryIK())
        return;
    if (m_pParent && (m_pParent->GetTaskType() == CTaskTypes::TASK_COMPLEX_AVOID_OTHER_PED_WHILE_WANDERING ||
                      m_pParent->GetTaskType() == CTaskTypes::TASK_COMPLEX_AVOID_ENTITY))
        return;
    CVector lookAtPos;
    lookAtPos.x = pPed->GetPosition().x + 2.0f * CMaths::Sin(m_fDesiredHeading);
    lookAtPos.y = pPed->GetPosition().y + 2.0f * CMaths::Cos(m_fDesiredHeading);
    lookAtPos.z = pPed->GetPosition().z + 0.61f;
    RwV3d offsetPos = lookAtPos;
    g_ikChainMan.LookAt("TaskAchvHeading", pPed, NULL, 5000, -1, &offsetPos, false, 0.25f, 500, 3, false);
    m_bDoingIK = true;
}

bool CTaskSimpleAchieveHeading::ProcessPed(CPed *pPed)
{
    if (pPed->m_nPedFlags.bInVehicle)
        return true;
    pPed->RestoreHeadingRate();
    pPed->SetHeadingChangeRate(pPed->GetHeadingChangeRate() * m_fHeadingChangeRateFrac);
    pPed->SetMoveState(PEDMOVE_STILL);
    pPed->SetMoveAnim();
    pPed->SetDesiredHeading(m_fDesiredHeading);
    float fDiff = CMaths::Abs(CGeneral::LimitRadianAngle(CMaths::Abs(m_fDesiredHeading - pPed->GetCurrentHeading())));
    if (fDiff < m_fHeadingTolerance)
    {
        pPed->SetDesiredHeading(pPed->GetCurrentHeading());
        pPed->RestoreHeadingRate();
        QuitIK(pPed);
        return true;
    }
    SetUpIK(pPed);
    return false;
}

const float CTaskComplexGoToPointAndStandStill::ms_fTargetRadius = 0.5f;
const float CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance = 2.0f;

CTaskComplexGoToPointAndStandStill::CTaskComplexGoToPointAndStandStill(const int iMoveState, const CVector &vTarget,
                                                                       const float fTargetRadius,
                                                                       const float fSlowDownDistance,
                                                                       const bool bMustOverShootTarget,
                                                                       const bool bStopExactly)
    : CTaskComplex(),
      m_iMoveState(iMoveState)
{
    m_bMustOverShootTarget = bMustOverShootTarget;
    m_bStopExactly = bStopExactly;
    m_bTrackingEntity = false;
    m_bWasSuccessful = false;
    SetTarget(vTarget, fTargetRadius, fSlowDownDistance, false);
    if (m_bStopExactly)
    {
        m_bMustOverShootTarget = false;
        if (iMoveState > PEDMOVE_WALK)
            m_fTargetRadius = 1.0f > m_fTargetRadius ? 1.0f : m_fTargetRadius;
        else
            m_fTargetRadius = 0.5f > m_fTargetRadius ? 0.5f : m_fTargetRadius;
        m_fSlowDownDistance = 0.0f;
    }
}

CTaskComplexGoToPointAndStandStill::~CTaskComplexGoToPointAndStandStill()
{
}

CTask *CTaskComplexGoToPointAndStandStill::CreateNextSubTask(CPed *pPed)
{
    CTask *p = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        if (pPed->m_nPedFlags.bInVehicle)
            p = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        else
            p = CreateSubTask(CTaskTypes::TASK_SIMPLE_GO_TO_POINT, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        p = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_GO_TO_POINT:
        m_bWasSuccessful = ((CTaskSimpleGoToPoint *)m_pSubTask)->WasTaskSuccessful();
        p = CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_STILL, pPed);
        break;
    }
    return p;
}

void CTaskComplexGoToPointAndStandStill::SelectMoveState(CTaskSimpleGoToPoint *pGoToPoint, CPed *pPed,
                                                         float fRunDistance, float fSprintDistance) const
{
    CVector vDiff = pPed->GetPosition() - pGoToPoint->GetTarget();
    vDiff.z = 0.0f;
    float fDistSqr = vDiff.MagnitudeSqr();
    if (fDistSqr < fRunDistance * fRunDistance)
        pGoToPoint->SetMoveState(PEDMOVE_WALK);
    else if (fDistSqr < fSprintDistance * fSprintDistance)
        pGoToPoint->SetMoveState(PEDMOVE_RUN);
    else
        pGoToPoint->SetMoveState(PEDMOVE_SPRINT);
}

CTask *CTaskComplexGoToPointAndStandStill::CreateFirstSubTask(CPed *pPed)
{
    m_bNewTarget = false;
    if (pPed->m_nPedFlags.bInVehicle)
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR, pPed);
    return CreateSubTask(CTaskTypes::TASK_SIMPLE_GO_TO_POINT, pPed);
}

CTask *CTaskComplexGoToPointAndStandStill::CreateSubTask(int iSubTaskType, CPed *pPed) const
{
    CTask *pSubTask;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        pSubTask = new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, true, false);
        break;
    case CTaskTypes::TASK_SIMPLE_GO_TO_POINT:
        pSubTask = new CTaskSimpleGoToPoint(m_iMoveState, m_vTarget, m_fTargetRadius, false, m_bMustOverShootTarget);
        {
            CTaskSimpleGoToPoint *p = (CTaskSimpleGoToPoint *)pSubTask;
            if (m_bTrackingEntity)
                p->SetDontCompleteThisFrame();
            if (m_iMoveState == PEDMOVE_RUN)
                SelectMoveState(p, pPed, m_fSlowDownDistance, 100000000.0f);
            else if (m_iMoveState == PEDMOVE_SPRINT)
                SelectMoveState(p, pPed, m_fSlowDownDistance, 10.0f);
        }
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        if (m_bStopExactly && m_pSubTask && m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GO_TO_POINT)
        {
            float fDist = DotProduct(m_vTarget - pPed->GetPosition(), pPed->m_pMat->GetForward());
            if (pPed->m_extractedVelocity.y < 0.01f)
                fDist = 8.0f;
            else
            {
                if (fDist > 0.01f)
                {
                    fDist = fDist / (pPed->m_extractedVelocity.y * 0.5f);
                    fDist = 50.0f / ((fDist - 1.0f) * CTimer::GetTimeStep());
                    if (fDist > 16.0f)
                        fDist = 16.0f;
                }
                else
                    fDist = 16.0f;
            }
            pSubTask = new CTaskSimpleStandStill(2000, false, true, fDist);
        }
        else
            pSubTask = new CTaskSimpleStandStill(1, false, false, 8.0f);
        break;
    case CTaskTypes::TASK_SIMPLE_PAUSE:
        pSubTask = new CTaskSimplePause(1);
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    default:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexGoToPointAndStandStill::ControlSubTask(CPed *pPed)
{
    if (m_bNewTarget)
    {
        if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            return CreateFirstSubTask(pPed);
    }
    else if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GO_TO_POINT)
    {
        CTaskSimpleGoToPoint *p = (CTaskSimpleGoToPoint *)m_pSubTask;
        if (m_iMoveState == PEDMOVE_RUN)
            SelectMoveState(p, pPed, m_fSlowDownDistance, 100000000.0f);
        else if (m_iMoveState == PEDMOVE_SPRINT)
            SelectMoveState(p, pPed, m_fSlowDownDistance, 10.0f);
    }
    return m_pSubTask;
}

const int CTaskComplexGoToPointAndStandStillTimed::ms_iTime = 20000;

CTaskComplexGoToPointAndStandStillTimed::CTaskComplexGoToPointAndStandStillTimed(const int iMoveState,
                                                                                 const CVector &vTarget,
                                                                                 const float fTargetRadius,
                                                                                 const float fSlowDownDistance,
                                                                                 const int iTime)
    : CTaskComplexGoToPointAndStandStill(iMoveState, vTarget, fTargetRadius, fSlowDownDistance, false, false),
      m_iTime(iTime)
{
}

CTaskComplexGoToPointAndStandStillTimed::~CTaskComplexGoToPointAndStandStillTimed()
{
}

#ifdef NONMATCHING
// CTaskTimer::Stop's inlined copy differs (here and in StopTimer): the original computes now - start and subtracts that
// from m_iDuration (sub eax, edx / sub ecx, eax), where cl turns every form tried into m_iDuration + (start - now):
// `x = x - GetTimeElapsed()`, `-=`, a local, casts, and unsigned members
bool CTaskComplexGoToPointAndStandStillTimed::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    const bool b = m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
    if (b && iPriority == ABORT_PRIORITY_URGENT && (!pEvent || !CEventHandler::IsTemporaryEvent(*pEvent)))
        m_timer.Stop();
    return b;
}
#endif

CTask *CTaskComplexGoToPointAndStandStillTimed::CreateFirstSubTask(CPed *pPed)
{
    if (m_iTime >= 0)
        m_timer.Set(CTimer::GetTimeInMilliseconds(), m_iTime);
    return CTaskComplexGoToPointAndStandStill::CreateFirstSubTask(pPed);
}

CTask *CTaskComplexGoToPointAndStandStillTimed::ControlSubTask(CPed *pPed)
{
    if (m_timer.IsOutOfTime() && m_pSubTask->GetTaskType() != CTaskTypes::TASK_SIMPLE_STAND_STILL &&
        CPedPlacement::FindZCoorForPed(&m_vTarget))
        pPed->SetPosition(m_vTarget);
    return CTaskComplexGoToPointAndStandStill::ControlSubTask(pPed);
}

#ifdef NONMATCHING
// CTaskTimer::Stop's inlined copy computes m_iDuration + (start - now), where the original has
// m_iDuration - (now - start), as in MakeAbortable
void CTaskComplexGoToPointAndStandStillTimed::StopTimer(const CEvent *pEvent)
{
    if (!CEventHandler::IsTemporaryEvent(*pEvent))
        m_timer.Stop();
}
#endif

bool CTaskComplexGoToPointUntilCollisionAndStandStill::MakeAbortable(CPed *pPed, const int iPriority,
                                                                     const CEvent *pEvent)
{
    if (!pEvent)
        return CTaskComplex::MakeAbortable(pPed, iPriority, pEvent);
    switch (pEvent->GetEventType())
    {
    case CEventTypes::EVENT_VEHICLE_COLLISION:
    case CEventTypes::EVENT_OBJECT_COLLISION:
    case CEventTypes::EVENT_BUILDING_COLLISION:
    case CEventTypes::EVENT_POTENTIAL_WALK_INTO_BUILDING:
        CTaskComplex::MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, pEvent);
        return false;
    default:
        return CTaskComplex::MakeAbortable(pPed, iPriority, pEvent);
    }
}

const float CTaskComplexGoToPointAiming::ms_fTargetRadius = 0.5f;
const float CTaskComplexGoToPointAiming::ms_fSlowDownDistance = 4.0f;

CTaskComplexGoToPointAiming::CTaskComplexGoToPointAiming(const int iMoveState, const CVector &vMovePos,
                                                         CEntity *pAimEntity, CVector vecAimPos,
                                                         const float fTargetRadius, const float fSlowDownDistance)
    : CTaskComplex(),
      m_iMoveState(iMoveState),
      m_pAimEntity(pAimEntity),
      m_vecAimPos(vecAimPos)
{
    if (m_pAimEntity)
        m_pAimEntity->RegisterReference(&m_pAimEntity);
    SetTarget(vMovePos, fTargetRadius, fSlowDownDistance, false);
}

CTaskComplexGoToPointAiming::~CTaskComplexGoToPointAiming()
{
    if (m_pAimEntity)
        m_pAimEntity->CleanUpOldReference(&m_pAimEntity);
}

CTask *CTaskComplexGoToPointAiming::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_GUN_CTRL:
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED);
        break;
    }
    return pNextSubTask;
}

CTask *CTaskComplexGoToPointAiming::CreateFirstSubTask(CPed *pPed)
{
    CTask *pNewTask;
    m_bNewTarget = false;
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
    if (pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_AIMWITHARM))
    {
        if (!pPed->GetPedIntelligence()->GetTaskSecondaryAttack())
        {
            if (GetTaskType() == CTaskTypes::TASK_COMPLEX_GO_TO_POINT_SHOOTING)
                pPed->GetPedIntelligence()->AddTaskSecondaryAttack(
                    new CTaskSimpleUseGun(m_pAimEntity, m_vecAimPos, GCOMMAND_FIREBURST, 3, false));
            else
                pPed->GetPedIntelligence()->AddTaskSecondaryAttack(
                    new CTaskSimpleUseGun(m_pAimEntity, m_vecAimPos, GCOMMAND_AIM, 1, false));
        }
        else
            pPed->GetPedIntelligence()->GetTaskSecondaryAttack()->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
        pNewTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL);
    }
    else if (pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_CANAIM) &&
             (pWeaponInfo->GetWeaponFireType() == FIRETYPE_INSTANT_HIT ||
              pWeaponInfo->GetWeaponFireType() == FIRETYPE_AREA_EFFECT))
        pNewTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL);
    else
        pNewTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL);
    return pNewTask;
}

CTask *CTaskComplexGoToPointAiming::CreateSubTask(int iSubTaskType) const
{
    CTask *pSubTask;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        pSubTask = new CTaskComplexGoToPointAndStandStill(m_iMoveState, m_vecMovePos, m_fMoveTargetRadius,
                                                          m_fSlowDownDistance, false, false);
        break;
    case CTaskTypes::TASK_SIMPLE_GUN_CTRL:
        if (GetTaskType() == CTaskTypes::TASK_COMPLEX_GO_TO_POINT_SHOOTING)
            pSubTask = new CTaskSimpleGunControl(m_pAimEntity, &m_vecAimPos, NULL, FTASK_FIRE_RANDOM_BURSTS, 1, 600000);
        else
            pSubTask = new CTaskSimpleGunControl(m_pAimEntity, &m_vecAimPos, NULL, FTASK_AIM, 1, 600000);
        break;
    default:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexGoToPointAiming::ControlSubTask(CPed *pPed)
{
    CTask *pReturnTask = m_pSubTask;
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
    if (m_bNewTarget)
        pReturnTask = CreateFirstSubTask(pPed);
    else
    {
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
            ((CTaskComplexGoToPointAndStandStill *)m_pSubTask)->SetTarget(m_vecMovePos);
            if (pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_AIMWITHARM))
            {
                if (!pPed->GetPedIntelligence()->GetTaskSecondaryAttack())
                    pPed->GetPedIntelligence()->AddTaskSecondaryAttack(
                        new CTaskSimpleUseGun(m_pAimEntity, m_vecAimPos, GCOMMAND_AIM, 1, false));
                else if (pPed->GetPedIntelligence()->GetTaskUseGun())
                {
                    if (GetTaskType() == CTaskTypes::TASK_COMPLEX_GO_TO_POINT_SHOOTING &&
                        (CGeneral::GetRandomNumber() & 0x3f) == 0)
                        ((CTaskSimpleUseGun *)pPed->GetPedIntelligence()->GetTaskSecondaryAttack())
                            ->ControlGun(pPed, m_pAimEntity, GCOMMAND_FIRE);
                    else
                        ((CTaskSimpleUseGun *)pPed->GetPedIntelligence()->GetTaskSecondaryAttack())
                            ->ControlGun(pPed, m_pAimEntity, GCOMMAND_AIM);
                }
                else
                    pPed->GetPedIntelligence()->GetTaskSecondaryAttack()->MakeAbortable(pPed, ABORT_PRIORITY_URGENT,
                                                                                         NULL);
            }
            break;
        case CTaskTypes::TASK_SIMPLE_GUN_CTRL:
            if (pPed->GetPedIntelligence()->GetTaskUseGun())
            {
                CVector vecToTarget = m_vecMovePos - pPed->GetPosition();
                CVector2D vecGunStrafe;
                vecGunStrafe.x = DotProduct(vecToTarget, pPed->m_pMat->GetRight());
                // multiplied by -1 after the sum (fmul), where a negation is fchs and -1.0f * DotProduct is spread
                // over the sum's terms
                vecGunStrafe.y = DotProduct(vecToTarget, pPed->m_pMat->GetForward());
                vecGunStrafe.y *= -1.0f;
                float fStrafeRange = vecGunStrafe.MagnitudeSqr();
                if (fStrafeRange > m_fMoveTargetRadius * m_fMoveTargetRadius)
                    vecGunStrafe /= CMaths::Sqrt(fStrafeRange);
                else
                    vecGunStrafe = CVector2D(0.0f, 0.0f);
                ((CTaskSimpleUseGun *)pPed->GetPedIntelligence()->GetTaskSecondaryAttack())
                    ->ControlGunMove(&vecGunStrafe);
            }
            break;
        }
    }
    return pReturnTask;
}

CTaskComplexGoToPointShooting::CTaskComplexGoToPointShooting(const int iMoveState, const CVector &vecMovePos,
                                                             CEntity *pAimEntity, CVector vecAimPos,
                                                             const float fTargetRadius, const float fSlowDownDistance)
    : CTaskComplexGoToPointAiming(iMoveState, vecMovePos, pAimEntity, vecAimPos, fTargetRadius, fSlowDownDistance)
{
}

CTaskComplexGoToPointAndStandStillAndAchieveHeading::CTaskComplexGoToPointAndStandStillAndAchieveHeading(
    const int iMoveState, const CVector &vTarget, const float fDesiredHeading, const float fTargetRadius,
    const float fHeadingChangeRateFrac, const float fHeadingTolerance)
    : CTaskComplex(),
      m_iMoveState(iMoveState)
{
    SetTargetAndHeading(vTarget, fTargetRadius, fDesiredHeading, fHeadingChangeRateFrac, fHeadingTolerance, true);
}

CTaskComplexGoToPointAndStandStillAndAchieveHeading::~CTaskComplexGoToPointAndStandStillAndAchieveHeading()
{
}

CTask *CTaskComplexGoToPointAndStandStillAndAchieveHeading::CreateNextSubTask(CPed *pPed)
{
    CTask *p = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_GO_TO_POINT:
        p = CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_STILL);
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        p = CreateSubTask(CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING);
        break;
    case CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING:
        p = CreateSubTask(CTaskTypes::TASK_FINISHED);
        break;
    }
    return p;
}

CTask *CTaskComplexGoToPointAndStandStillAndAchieveHeading::CreateFirstSubTask(CPed *pPed)
{
    m_bNewTarget = false;
    return CreateSubTask(CTaskTypes::TASK_SIMPLE_GO_TO_POINT);
}

CTask *CTaskComplexGoToPointAndStandStillAndAchieveHeading::CreateSubTask(int iSubTaskType)
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_GO_TO_POINT:
        pSubTask = new CTaskSimpleGoToPoint(m_iMoveState, m_vTarget, m_fTargetRadius, false, false);
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        pSubTask = new CTaskSimpleStandStill(0, false, false, 8.0f);
        break;
    case CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING:
        pSubTask = new CTaskSimpleAchieveHeading(m_fDesiredHeading, m_fHeadingChangeRateFrac, m_fHeadingTolerance);
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexGoToPointAndStandStillAndAchieveHeading::ControlSubTask(CPed *pPed)
{
    if (m_bNewTarget)
        return CreateFirstSubTask(pPed);
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GO_TO_POINT)
    {
        CTaskSimpleGoToPoint *p = (CTaskSimpleGoToPoint *)m_pSubTask;
        p->SetMoveState(m_iMoveState);
    }
    return m_pSubTask;
}

const float CTaskComplexFollowPointRoute::ms_fTargetRadius = 0.5f;
const float CTaskComplexFollowPointRoute::ms_fSlowDownDistance = 5.0f;

CTaskComplexFollowPointRoute::CTaskComplexFollowPointRoute(const int iMoveState, const CPointRoute &route,
                                                           const int iMode, const float fTargetRadius,
                                                           const float fSlowDownDistance,
                                                           const bool bMustOvershootTarget, const bool bUseBlending,
                                                           const bool bStandStillAfterMove)
    : m_iMode(iMode),
      m_iMoveState(iMoveState)
{
    m_bMustOvershootTarget = bMustOvershootTarget;
    m_bStandStillAfterMove = bStandStillAfterMove;
    m_bUseBlending = bUseBlending;
    if (m_bUseBlending)
    {
        m_bSlowingDown = false;
        m_bSpeedingUp = false;
        m_SpeedDecreaseDistance = 0.0f;
        m_SpeedIncreaseDistance = 0.0f;
        m_SpeedDecreaseAmt = 0.0f;
        m_SpeedIncreaseAmt = 0.0f;
    }
    m_pRoute = new CPointRoute;
    SetRoute(route, fTargetRadius, fSlowDownDistance, true);
}

CTaskComplexFollowPointRoute::~CTaskComplexFollowPointRoute()
{
    if (m_pRoute)
        delete m_pRoute;
}

bool CTaskComplexFollowPointRoute::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (pEvent && m_iProgress + 1 < m_pRoute->GetSize())
    {
        const CVehicle *pVehicle;
        CTaskSimpleGoTo *gotoTask = NULL;
        switch (pEvent->GetEventType())
        {
        case CEventTypes::EVENT_POTENTIAL_WALK_INTO_VEHICLE:
            pVehicle = ((const CEventPotentialWalkIntoVehicle *)pEvent)->GetThreatVehicle();
            break;
        case CEventTypes::EVENT_VEHICLE_COLLISION:
            pVehicle = ((const CEventVehicleCollision *)pEvent)->GetVehicle();
            break;
        default:
            pVehicle = NULL;
            break;
        }
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_SIMPLE_GO_TO_POINT_FINE:
        case CTaskTypes::TASK_SIMPLE_GO_TO_POINT:
            gotoTask = (CTaskSimpleGoTo *)m_pSubTask;
            break;
        }
        if (gotoTask && pVehicle && ((CVehicle *)pVehicle)->m_vecMoveSpeed.MagnitudeSqr() < g_VehicleAtRestSqr &&
            CPedGeometryAnalyser::IsEntityBlockingTarget((CEntity *)pVehicle, gotoTask->GetTarget(),
                                                         gotoTask->GetTargetRadius()))
            gotoTask->SetTargetRadius((pPed->GetPosition() - pVehicle->GetPosition()).Magnitude2D());
    }
    if (iPriority == ABORT_PRIORITY_LEISURE)
        m_pRoute->Clear();
    return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
}

int CTaskComplexFollowPointRoute::GetSubTaskType()
{
    int iSubTaskType = CTaskTypes::TASK_NONE;
    if (m_pRoute->GetSize() == 0)
        iSubTaskType = CTaskTypes::TASK_FINISHED;
    else if (m_iProgress + 1 < m_pRoute->GetSize())
        iSubTaskType = CTaskTypes::TASK_SIMPLE_GO_TO_POINT;
    else if (m_iProgress + 1 == m_pRoute->GetSize())
    {
        if (m_bStandStillAfterMove)
            iSubTaskType = CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL;
        else
            iSubTaskType = CTaskTypes::TASK_SIMPLE_GO_TO_POINT;
    }
    else if (m_iProgress == m_pRoute->GetSize())
    {
        m_iRouteTraversals++;
        switch (m_iMode)
        {
        case TICKET_SINGLE:
            iSubTaskType = CTaskTypes::TASK_FINISHED;
            if (m_bUseBlending)
            {
                m_bWillSlowDown = false;
                m_bSlowingDown = false;
                m_bSpeedingUp = false;
            }
            break;
        case TICKET_RETURN:
            if (m_iRouteTraversals == 1)
            {
                m_pRoute->Reverse();
                m_iProgress = 0;
                iSubTaskType = GetSubTaskType();
            }
            else
                iSubTaskType = CTaskTypes::TASK_FINISHED;
            break;
        case TICKET_SEASON:
            m_pRoute->Reverse();
            m_iProgress = 0;
            iSubTaskType = GetSubTaskType();
            break;
        case TICKET_LOOP:
            m_iProgress = 0;
            iSubTaskType = GetSubTaskType();
            break;
        }
    }
    return iSubTaskType;
}

CTask *CTaskComplexFollowPointRoute::CreateSubTask(const int iTaskType, CPed *pPed)
{
    CTask *p = NULL;
    switch (iTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        p = new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, true, false);
        break;
    case CTaskTypes::TASK_SIMPLE_GO_TO_POINT:
        p = new CTaskSimpleGoToPoint(m_iMoveState, m_pRoute->Get(m_iProgress), CTaskSimpleGoTo::ms_fTargetRadius, false,
                                     m_bMustOvershootTarget);
        break;
    case CTaskTypes::TASK_SIMPLE_GO_TO_POINT_FINE:
        p = new CTaskSimpleGoToPointFine(CTaskSimpleGoToPointFine::BaseRatio((eMoveState)m_iMoveState),
                                         m_pRoute->Get(m_iProgress), CTaskSimpleGoTo::ms_fTargetRadius, NULL);
        if (m_bSlowingDown && m_pSubTask && m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GO_TO_POINT)
            ((CTaskSimpleGoTo *)p)->SetTargetSideFlags(((CTaskSimpleGoTo *)m_pSubTask)->GetTargetSideFlags());
        break;
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
    {
        float fSlowDownDistance = m_fSlowDownDistance;
        switch (m_iMode)
        {
        case TICKET_RETURN:
            if (m_iRouteTraversals == 0)
                fSlowDownDistance = 0.0f;
            break;
        case TICKET_SEASON:
            fSlowDownDistance = 0.0f;
            break;
        case TICKET_LOOP:
            fSlowDownDistance = 0.0f;
            break;
        }
        bool bStopExactly = false;
        if (GetParent() && GetParent()->GetTaskType() == CTaskTypes::TASK_COMPLEX_WALK_ROUND_CAR &&
            ((CTaskComplexWalkRoundCar *)GetParent())->GoingForDoor())
            bStopExactly = true;
        p = new CTaskComplexGoToPointAndStandStill(m_iMoveState, m_pRoute->Get(m_iProgress), m_fTargetRadius,
                                                   fSlowDownDistance, false, bStopExactly);
        break;
    }
    case CTaskTypes::TASK_NONE:
        p = new CTaskSimpleNone();
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        p = new CTaskSimpleStandStill(CTaskSimpleStandStill::ms_iStandStillTime, false, false, 8.0f);
        break;
    case CTaskTypes::TASK_FINISHED:
        p = NULL;
        break;
    }
    return p;
}

#ifdef NONMATCHING
// The original places the shared `return NULL` right after the TASK_FINISHED test, where cl puts it after the
// bInVehicle test (38 bytes of layout, the code is otherwise the same). Early returns, nested ifs, an else-if chain with
// one exit and a ternary all gave this layout.
CTask *CTaskComplexFollowPointRoute::CreateNextSubTask(CPed *pPed)
{
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_FINISHED)
        return NULL;
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_LEAVE_CAR)
    {
        if (pPed->m_nPedFlags.bInVehicle)
            return NULL;
        return CreateFirstSubTask(pPed);
    }
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_NONE)
        return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_STAND_STILL)
        return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GO_TO_POINT && m_iProgress + 1 == m_pRoute->GetSize() &&
        !m_bStandStillAfterMove)
        return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
    m_iProgress++;
    int iSubTaskType = GetSubTaskType();
    if (m_bUseBlending)
        iSubTaskType = CalcGoToTaskType(pPed, iSubTaskType);
    return CreateSubTask(iSubTaskType, pPed);
}
#endif

int CTaskComplexFollowPointRoute::CalcGoToTaskType(CPed *pPed, int iSubTaskType)
{
    m_bWillSlowDown = false;
    m_SpeedIncreaseAmt = m_SpeedDecreaseAmt;
    if (m_iMoveState > PEDMOVE_WALK)
    {
        int index = m_iProgress;
        if (index >= m_pRoute->GetSize())
            index = m_pRoute->GetSize() - 1;
        if (index < 0)
            return iSubTaskType;
        CVector vec_to_current;
        vec_to_current = m_pRoute->Get(index) - GetLastWaypoint(pPed);
        vec_to_current.z = 0.0f;
        vec_to_current.Normalise();
        CVector vec_to_next = GetNextWaypoint(pPed) - m_pRoute->Get(index);
        vec_to_next.z = 0.0f;
        vec_to_next.Normalise();
        float dot = DotProduct(vec_to_current, vec_to_next);
        if (dot < 0.707f)
        {
            float amt = (dot + 1.0f) / -1.707f + 1.0f;
            if (amt < 0.0f)
                amt = 0.0f;
            else if (amt > 1.0f)
                amt = 1.0f;
            if (m_iMoveState == PEDMOVE_SPRINT)
            {
                amt *= 3.0f;
                m_SpeedDecreaseDistance = 5.0f;
                m_SpeedIncreaseDistance = 5.0f;
            }
            else
            {
                amt *= 1.5f;
                m_SpeedDecreaseDistance = 4.0f;
                m_SpeedIncreaseDistance = 4.0f;
            }
            m_SpeedDecreaseAmt = amt;
            m_bWillSlowDown = true;
        }
        else
            m_bWillSlowDown = false;
    }
    if (m_bSlowingDown && (iSubTaskType == CTaskTypes::TASK_SIMPLE_GO_TO_POINT ||
                           iSubTaskType == CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL))
    {
        m_bSlowingDown = false;
        m_bSpeedingUp = true;
        iSubTaskType = CTaskTypes::TASK_SIMPLE_GO_TO_POINT_FINE;
    }
    else
    {
        m_bSlowingDown = false;
        m_bSpeedingUp = false;
    }
    return iSubTaskType;
}

#ifdef NONMATCHING
// The first loop's dot product sums its products z, x, y where the original sums z, y, x (547 bytes from there on,
// as the frame differs too). Written out as w.x * vDiff.x + w.y * vDiff.y + w.z * vDiff.z the dot product matches,
// but then w.Magnitude()'s squares come out x and y swapped (4 bytes); no order of them written out fixed both.
CTask *CTaskComplexFollowPointRoute::CreateFirstSubTask(CPed *pPed)
{
    m_bNewRoute = false;
    if (m_bUseBlending)
    {
        m_SpeedDecreaseDistance = 0.0f;
        m_SpeedIncreaseDistance = 0.0f;
        m_SpeedDecreaseAmt = 0.0f;
        m_SpeedIncreaseAmt = 0.0f;
    }
    if (m_pRoute->GetSize() == 0)
        return CreateSubTask(CTaskTypes::TASK_NONE, pPed);
    else if (pPed->m_nPedFlags.bInVehicle)
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR, pPed);
    else
    {
        if (m_iMode != TICKET_SINGLE)
        {
            int iBestProgress = -1;
            float fMinDist = FLT_MAX;
            int i;
            const CVector &vPos = pPed->GetPosition();
            const int N = m_pRoute->GetSize();
            for (i = 0; i < N; i++)
            {
                const int i0 = i % N;
                const int i1 = (i + 1) % N;
                const CVector &v0 = m_pRoute->Get(i0);
                const CVector &v1 = m_pRoute->Get(i1);
                CVector w;
                w.FromSubtract(v1, v0);
                const float l = w.Magnitude();
                w.Normalise();
                CVector vDiff;
                vDiff.FromSubtract(vPos, v0);
                const float t = DotProduct(vDiff, w);
                if (t > 0.0f && t < l)
                {
                    CVector p = w;
                    p *= t;
                    p += v0;
                    vDiff.FromSubtract(vPos, p);
                    const float f2 = vDiff.MagnitudeSqr();
                    if (f2 < fMinDist * fMinDist)
                    {
                        fMinDist = f2;
                        iBestProgress = i1;
                    }
                }
            }
            fMinDist = FLT_MAX;
            if (iBestProgress == -1)
            {
                for (i = 0; i < N; i++)
                {
                    CVector vDiff;
                    vDiff.FromSubtract(vPos, m_pRoute->Get(i));
                    const float f2 = vDiff.MagnitudeSqr();
                    if (f2 < fMinDist * fMinDist)
                    {
                        fMinDist = f2;
                        iBestProgress = i;
                    }
                }
            }
            m_iProgress = iBestProgress;
        }
        int iSubTaskType = GetSubTaskType();
        if (m_bUseBlending)
            iSubTaskType = CalcGoToTaskType(pPed, iSubTaskType);
        return CreateSubTask(iSubTaskType, pPed);
    }
}

#endif

float CTaskComplexFollowPointRoute::CalcBlendRatio(CPed *ped, bool slowing)
{
    float sd2, d2, s, m;
    if (slowing)
    {
        d2 = (m_pRoute->Get(m_iProgress) - ped->GetPosition()).MagnitudeSqr();
        sd2 = m_SpeedDecreaseDistance * m_SpeedDecreaseDistance;
    }
    else
    {
        d2 = (ped->GetPosition() - GetLastWaypoint(ped)).MagnitudeSqr();
        sd2 = m_SpeedIncreaseDistance * m_SpeedIncreaseDistance;
    }
    if (d2 < sd2)
    {
        s = d2 / sd2;
        if (s < 0.0f)
            s = 0.0f;
        else if (s > 1.0f)
            s = 1.0f;
        // FAKEMATCH (no issue yet): two statements, as in one expression cl factors Cos(s * PI) * 0.5f + 0.5f into
        // (Cos(s * PI) + 1.0f) * 0.5f, where the original multiplies and then adds
        m = CMaths::Cos(s * PI) * 0.5f;
        m += 0.5f;
        if (slowing)
            m *= m_SpeedDecreaseAmt;
        else
            m *= m_SpeedIncreaseAmt;
        return CMaths::Max(CTaskSimpleGoToPointFine::BaseRatio(PEDMOVE_WALK),
                           CTaskSimpleGoToPointFine::BaseRatio((eMoveState)m_iMoveState) - m);
    }
    return -1.0f;
}

CVector CTaskComplexFollowPointRoute::GetLastWaypoint(CPed *ped)
{
    if (m_pRoute->GetSize() == 1)
        return m_pRoute->Get(0);
    switch (m_iMode)
    {
    case TICKET_SINGLE:
    case TICKET_RETURN:
    case TICKET_SEASON:
    case TICKET_LOOP:
        if (m_iProgress == 0)
        {
            if (m_iRouteTraversals > 0)
                return m_pRoute->Get(m_pRoute->GetSize() - 1);
            return ped->GetPosition();
        }
        return m_pRoute->Get(m_iProgress - 1);
    }
    return CVector(0.0f, 0.0f, 0.0f);
}

#ifdef NONMATCHING
// Block layout: the original's TICKET_LOOP case joins its Get(0) to the size-1 return and its Get(m_iProgress + 1) to
// the other modes' copy, where cl joins both of its returns to the size-1 copy (83 bytes with the != form, 98 as
// here). Either order of the TICKET_LOOP test, >= in the other modes and either case first didn't change it.
CVector CTaskComplexFollowPointRoute::GetNextWaypoint(CPed *ped)
{
    if (m_pRoute->GetSize() == 1)
        return m_pRoute->Get(0);
    switch (m_iMode)
    {
    case TICKET_SINGLE:
    case TICKET_RETURN:
    case TICKET_SEASON:
        if (m_iProgress + 1 < m_pRoute->GetSize())
            return m_pRoute->Get(m_iProgress + 1);
        return m_pRoute->Get(m_iProgress - 1);
    case TICKET_LOOP:
        if (m_iProgress + 1 == m_pRoute->GetSize())
            return m_pRoute->Get(0);
        return m_pRoute->Get(m_iProgress + 1);
    }
    return CVector(0.0f, 0.0f, 0.0f);
}
#endif

CTask *CTaskComplexFollowPointRoute::ControlSubTask(CPed *pPed)
{
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_LEAVE_CAR)
        return m_pSubTask;
    if (pPed->GetPedIntelligence()->GetStaticCounter() > CPedIntelligence::ms_iStaticCounterStuckCount)
        return NULL;
    if (m_pRoute->GetSize() <= 0)
        return NULL;
    if (m_bNewRoute)
        return CreateFirstSubTask(pPed);
    if (m_bUseBlending && m_pSubTask->GetTaskType() == CTaskTypes::TASK_NONE)
    {
        m_bWillSlowDown = false;
        m_bSlowingDown = false;
        m_bSpeedingUp = false;
        return m_pSubTask;
    }
    if (m_bUseBlending)
    {
        float r;
        if (m_bSlowingDown && m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GO_TO_POINT_FINE)
        {
            r = CalcBlendRatio(pPed, true);
            if (r < 0.0f)
                r = CTaskSimpleGoToPointFine::BaseRatio((eMoveState)m_iMoveState);
            ((CTaskSimpleGoToPointFine *)m_pSubTask)->SetMoveRatio(r);
        }
        else if (m_bSpeedingUp && m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GO_TO_POINT_FINE)
        {
            r = CalcBlendRatio(pPed, false);
            if (r >= 0.0f)
                ((CTaskSimpleGoToPointFine *)m_pSubTask)->SetMoveRatio(r);
            else
            {
                m_bSpeedingUp = false;
                ((CTaskSimpleGoToPointFine *)m_pSubTask)
                    ->SetMoveRatio(CTaskSimpleGoToPointFine::BaseRatio((eMoveState)m_iMoveState));
                return CreateSubTask(CTaskTypes::TASK_SIMPLE_GO_TO_POINT, pPed);
            }
        }
        if (m_bWillSlowDown && !m_bSlowingDown)
        {
            r = CalcBlendRatio(pPed, true);
            if (r >= 0.0f)
            {
                m_bWillSlowDown = false;
                m_bSlowingDown = true;
                m_bSpeedingUp = false;
                if (m_pSubTask->GetTaskType() != CTaskTypes::TASK_SIMPLE_GO_TO_POINT_FINE)
                {
                    CTask *gtpf = CreateSubTask(CTaskTypes::TASK_SIMPLE_GO_TO_POINT_FINE, pPed);
                    ((CTaskSimpleGoToPointFine *)gtpf)->SetMoveRatio(r);
                    return gtpf;
                }
                ((CTaskSimpleGoToPointFine *)m_pSubTask)->SetMoveRatio(r);
            }
        }
    }
    return m_pSubTask;
}

void CTaskComplexFollowPointRoute::SetRoute(const CPointRoute &route, const float fTargetRadius,
                                            const float fSlowDownDistance, const bool bForce)
{
    if (bForce || *m_pRoute != route || m_fTargetRadius != fTargetRadius || m_fSlowDownDistance != fSlowDownDistance)
    {
        *m_pRoute = route;
        m_fTargetRadius = fTargetRadius;
        m_fSlowDownDistance = fSlowDownDistance;
        m_iProgress = 0;
        m_iRouteTraversals = 0;
        m_bNewRoute = true;
        if (m_bUseBlending)
        {
            m_SpeedDecreaseDistance = 0.0f;
            m_SpeedIncreaseDistance = 0.0f;
            m_SpeedDecreaseAmt = 0.0f;
            m_SpeedIncreaseAmt = 0.0f;
            m_bSlowingDown = false;
            m_bSpeedingUp = true;
        }
    }
}
