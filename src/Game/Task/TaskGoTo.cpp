#include "TaskGoTo.h"
#include "TaskAttack.h"
#include "TaskBasic.h"
#include "TaskCar.h"
#include "TaskManager.h"
#include "../Core/General.h"
#include "../Core/Pad.h"
#include "../Core/Timer.h"
#include "../Core/player.h"
#include "../Event/EventTypes.h"
#include "../Event/Events.h"
#include "../EventHandler/EventHandler.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/pedplacement.h"
#include "../Ragdoll/IKChain.h"
#include "../Weapons/WeaponInfo.h"

// CTaskSimpleGunControl's firing tasks (Android's eFiringTasks)
enum
{
    FTASK_AIM = 0,
    FTASK_FIRE_RANDOM_BURSTS = 3,
};

const float CTaskSimpleGoTo::ms_fTargetRadius = 0.5f;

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
