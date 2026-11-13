#include <float.h>
#include "TaskGoTo.h"
#include "TaskAnims.h"
#include "TaskAttack.h"
#include "TaskBasic.h"
#include "TaskCar.h"
#include "TaskCarAccessories.h"
#include "TaskCarUtils.h"
#include "TaskCollisionResponse.h"
#include "TaskGangs.h"
#include "TaskManager.h"
#include "TaskPolice.h"
#include "TaskSecondary.h"
#include "TaskSeekEntity.h"
#include "../Animation/AnimManager.h"
#include "../Animation/RpAnimBlend.h"
#include "../Audio/PC/GlobalSpeechContexts.h"
#include "../Control/Route.h"
#include "../Control/entryexits.h"
#include "../Control/gamelogic.h"
#include "../Core/General.h"
#include "../Core/Pad.h"
#include "../Core/SurfaceTable.h"
#include "../Core/Timer.h"
#include "../Core/Wanted.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Event/EventTypes.h"
#include "../Event/EventGroup.h"
#include "../Event/Events.h"
#include "../EventHandler/EventHandler.h"
#include "../Interiors/Interior.h"
#include "../Interiors/InteriorManager.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Objects/Object.h"
#include "../Peds/Ped.h"
#include "../Collision/ColSphere.h"
#include "../Peds/PedAttractor.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedGeometryAnalyser.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PedType.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/copped.h"
#include "../Peds/pedplacement.h"
#include "../Ragdoll/IKChain.h"
#include "../Renderer/Streaming.h"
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

// the cosine of 22.5 degrees, which cl works out at startup (the file's static initializer at 852840)
const float g_PedIkDiffDot = CMaths::Cos(PI / 8.0f);

// a cosine ease from 1 down to 0 over s in [0, 1] (placeholder name), as both CalcBlendRatio functions write it.
// Its own parentheses are what they need, as written out once cl factors it into (Cos(s * PI) + 1.0f) * 0.5f (#998)
#define UNK_MACRO_66E710(s) ((CMaths::Cos((s) * PI) * 0.5f) + 0.5f)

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

bool CTaskSimpleGoToPoint::ProcessPed(CPed *pPed)
{
    pPed->m_ik.SetFlag(PEDIK_SLOPE_PITCH);
    if (HasCircledTarget(pPed) && !m_bDontCompleteThisFrame)
    {
        m_bSuccessful = true;
        QuitIK(pPed);
        return true;
    }
    if (pPed->m_nPedFlags.bHasJustLeftCar)
    {
        pPed->GetPedIntelligence()->GetEventScanner()->ScanForEventsNow(
            *pPed, CEventScanner::VEHICLE_POTENTIAL_COLLISION_SCAN);
        pPed->m_nPedFlags.bHasJustLeftCar = false;
    }
    else if (pPed->m_nPedFlags.bHasJustSoughtCover)
    {
        pPed->GetPedIntelligence()->GetEventScanner()->ScanForEventsNow(
            *pPed, CEventScanner::BUILDING_POTENTIAL_COLLISION_SCAN);
        pPed->m_nPedFlags.bHasJustSoughtCover = false;
    }
    else
    {
        const CVector &vPedPos = pPed->GetPosition();
        const CVector &vTarget = m_vTarget;
        CVector vDiff;
        CVector2D vDir;
        vDiff.FromSubtract(vTarget, vPedPos);
        const float dz = CMaths::Abs(vPedPos.z - vTarget.z);
        vDir.x = vDiff.x;
        vDir.y = vDiff.y;
        const float fDistSqr = vDir.MagnitudeSqr();
        vDir.Normalise();
        if (pPed->GetPedIntelligence()->GetTaskDuck(false))
        {
            float fSpeed = 1.1f;
            if (m_iMoveState == PEDMOVE_WALK)
                fSpeed = 0.75f;
            pPed->GetPedIntelligence()->GetTaskDuck(false)->ControlDuckMove(CVector2D(0.0f, -fSpeed));
        }
        else
        {
            pPed->SetMoveState((eMoveState)m_iMoveState);
            if (pPed->IsPlayer())
            {
                if (CPad::GetPad(0)->DisablePlayerControls)
                {
                    ((CPlayerPed *)pPed)->SetPlayerMoveBlendRatio(NULL);
                    ((CPlayerPed *)pPed)->SetRealMoveAnim();
                }
                else
                {
                    bool bCanSprint = true;
                    if (CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), WEAPONSKILL_STD)
                            ->IsWeaponFlagSet(WEAPONINFO_HEAVY) ||
                        (pPed->GetPedIntelligence()->GetTaskHold(false) &&
                         pPed->GetPedIntelligence()->GetTaskHold(false)->GetIsAnimPlaying()))
                        bCanSprint = false;
                    else
                    {
                        CAnimBlendAssocGroup *pAssocGroup = CAnimManager::GetAnimBlendAssoc(pPed->m_motionAnimGroup);
                        if (pPed->GetPlayerData()->m_bPlayerSprintDisabled ||
                            g_surfaceInfos.CantSprintOn(pPed->m_LastMaterialToHaveBeenStandingOn) ||
                            pAssocGroup->GetAnimation(ANIM_STD_RUN)->GetAnimHierarchy() ==
                                pAssocGroup->GetAnimation(ANIM_STD_RUNFAST)->GetAnimHierarchy())
                            bCanSprint = false;
                    }
                    if (bCanSprint && ((CPlayerPed *)pPed)->ControlButtonSprint(SPRINT_ON_FOOT) >= 1.0f)
                        pPed->SetMoveState(PEDMOVE_SPRINT);
                    else if (pPed->GetMoveState() == PEDMOVE_SPRINT)
                        pPed->SetMoveState(PEDMOVE_RUN);
                    if (m_bSlowSmoothlyApproachTarget)
                        ((CPlayerPed *)pPed)->SetPlayerMoveBlendRatio(&m_vTarget);
                    else
                        ((CPlayerPed *)pPed)->SetPlayerMoveBlendRatio(NULL);
                    ((CPlayerPed *)pPed)->SetRealMoveAnim();
                }
            }
            else
                pPed->SetMoveAnim();
        }
        const bool bInRange = fDistSqr < m_fTargetRadius * m_fTargetRadius;
        CVector vDiffLast;
        vDiffLast.FromSubtract(vTarget, m_vLastPedPos);
        const bool bHasOverShotTarget = vDiff.x * vDiffLast.x + vDiff.y * vDiffLast.y < 0.0f;
        m_vLastPedPos = vPedPos;
        if (bInRange && !m_bDontCompleteThisFrame &&
            (pPed->m_nPedFlags.bIgnoreHeightCheckOnGotoPointTask || dz < 2.0f) &&
            (!m_bMustOverShootTarget || bHasOverShotTarget))
        {
            m_bSuccessful = true;
            QuitIK(pPed);
            return true;
        }
        if (!m_bMustOverShootTarget)
        {
            CVector projDiff;
            projDiff.FromAdd(vPedPos, pPed->m_vecMoveSpeed * CTimer::GetTimeStep());
            projDiff.FromSubtract(vTarget, projDiff);
            float d1 = vDiff.x * projDiff.x + vDiff.y * projDiff.y;
            if (d1 <= 0.0f && !m_bDontCompleteThisFrame)
            {
                m_bSuccessful = true;
                QuitIK(pPed);
                return true;
            }
        }
        if (m_bAborting)
        {
            QuitIK(pPed);
            return true;
        }
        float fDesiredHeading = CGeneral::GetRadianAngleBetweenPoints(vDir.x, vDir.y, 0.0f, 0.0f);
        fDesiredHeading = CGeneral::LimitRadianAngle(fDesiredHeading);
        pPed->SetDesiredHeading(fDesiredHeading);
    }
    if (m_bNewTarget)
    {
        QuitIK(pPed);
        m_bNewTarget = false;
    }
    SetUpIK(pPed);
    m_bDontCompleteThisFrame = false;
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

bool CTaskComplexGoToPointAndStandStillTimed::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    const bool b = m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
    if (b && iPriority == ABORT_PRIORITY_URGENT && (!pEvent || !CEventHandler::IsTemporaryEvent(*pEvent)))
        m_timer.Stop();
    return b;
}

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

void CTaskComplexGoToPointAndStandStillTimed::StopTimer(const CEvent *pEvent)
{
    if (!CEventHandler::IsTemporaryEvent(*pEvent))
        m_timer.Stop();
}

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
CPointRoute CTaskComplexFollowPointRoute::ms_pointRoute;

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

// The rest is in an `else` after the TASK_FINISHED test's `return NULL`, which keeps that test's copy of the shared
// return: without it cl keeps the bInVehicle test's copy (early returns, nested ifs, an else-if chain with one exit and a
// ternary all did that).
CTask *CTaskComplexFollowPointRoute::CreateNextSubTask(CPed *pPed)
{
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_FINISHED)
        return NULL;
    else
    {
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
}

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

// Android has w.Magnitude() and DotProduct(vDiff, w): the first sums the dot product's products z, x, y and the
// second w's squares x, y swapped; the original sums both z, y, x, as these do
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
                const float l = CMaths::Sqrt(w.MagnitudeSqr());
                w.Normalise();
                CVector vDiff;
                vDiff.FromSubtract(vPos, v0);
                const float t = DotProduct(w, vDiff);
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
        m = UNK_MACRO_66E710(s);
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

// The other modes' test written >=, and the zero vector returned from the switch's default
CVector CTaskComplexFollowPointRoute::GetNextWaypoint(CPed *ped)
{
    if (m_pRoute->GetSize() == 1)
        return m_pRoute->Get(0);
    switch (m_iMode)
    {
    case TICKET_SINGLE:
    case TICKET_RETURN:
    case TICKET_SEASON:
        if (m_iProgress + 1 >= m_pRoute->GetSize())
            return m_pRoute->Get(m_iProgress - 1);
        return m_pRoute->Get(m_iProgress + 1);
    case TICKET_LOOP:
        if (m_iProgress + 1 == m_pRoute->GetSize())
            return m_pRoute->Get(0);
        return m_pRoute->Get(m_iProgress + 1);
    default:
        return CVector(0.0f, 0.0f, 0.0f);
    }
}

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

const float CTaskComplexFollowNodeRoute::ms_fTargetRadius = 0.5f;
const float CTaskComplexFollowNodeRoute::ms_fSlowDownDistance = 3.0f;
const float CTaskComplexFollowNodeRoute::ms_fFollowNodeThresholdHeightChange = 2.0f;
const int CTaskComplexFollowNodeRoute::ms_iDefaultTime = 50000;

CTaskComplexFollowNodeRoute::CTaskComplexFollowNodeRoute(const int iMoveState, const CVector &vTarget,
                                                         const float fTargetRadius, const float fSlowDownDistance,
                                                         const float fFollowNodeThresholdHeightChange,
                                                         const bool bKeepNodesHeadingAwayFromTarget, const int iTime,
                                                         const bool bUseBlending)
    : m_vTarget(vTarget),
      m_iMoveState(iMoveState),
      m_fTargetRadius(fTargetRadius),
      m_fSlowDownDistance(fSlowDownDistance),
      m_fFollowNodeThresholdHeightChange(fFollowNodeThresholdHeightChange),
      m_iProgress(0),
      m_iTime(iTime)
{
    m_bKeepNodesHeadingAwayFromTarget = bKeepNodesHeadingAwayFromTarget;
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
    m_pPointRoute = new CPointRoute;
    m_pNodeRoute = new CNodeRoute;
    m_CurrentNode.SetEmpty();
    m_startNode = EmptyNodeAddress;
}

CTaskComplexFollowNodeRoute::~CTaskComplexFollowNodeRoute()
{
    if (m_pPointRoute)
        delete m_pPointRoute;
    if (m_pNodeRoute)
        delete m_pNodeRoute;
}

void CTaskComplexFollowNodeRoute::StopTimer(const CEvent *pEvent)
{
    if (!CEventHandler::IsTemporaryEvent(*pEvent))
        m_timer.Stop();
}

bool CTaskComplexFollowNodeRoute::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (pEvent && m_iProgress + 1 != m_pPointRoute->GetSize())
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
    return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
}

void CTaskComplexFollowNodeRoute::SetTarget(const CPed *pPed, const CVector &vTarget, const float fTargetRadius,
                                            const float fSlowDownDistance, const float fFollowNodeThresholdHeightChange,
                                            const bool bForce)
{
    if (bForce || m_vTarget != vTarget || m_fTargetRadius != fTargetRadius ||
        m_fSlowDownDistance != fSlowDownDistance ||
        m_fFollowNodeThresholdHeightChange != fFollowNodeThresholdHeightChange)
    {
        m_vTarget = vTarget;
        m_fTargetRadius = fTargetRadius;
        m_fSlowDownDistance = fSlowDownDistance;
        m_fFollowNodeThresholdHeightChange = fFollowNodeThresholdHeightChange;
        if (m_bUseBlending)
        {
            m_SpeedDecreaseDistance = 0.0f;
            m_SpeedIncreaseDistance = 0.0f;
            m_SpeedDecreaseAmt = 0.0f;
            m_SpeedIncreaseAmt = 0.0f;
            m_bSlowingDown = false;
            m_bSpeedingUp = true;
        }
        ComputePathNodes(pPed);
        ComputeRoute();
        m_bNewTarget = true;
    }
}

int CTaskComplexFollowNodeRoute::GetRouteSize()
{
    return m_pPointRoute ? m_pPointRoute->GetSize() : 0;
}

#ifdef NONMATCHING
// (mtx, 2026-11-13) Unchanged: the index as Android's ternary with each comparison written the other way round
// (`GetSize() > m_iProgress`, `>=`/`<=` with the arms swapped) and as if/else either way, each also with Android's
// direct-initialised vec_to_current and `>= PEDMOVE_JOG` (1 to 36 instructions; none below the 1 here).
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: operand order (commute log, line 1461): `add
// tv313 (4e40) [tv305+0] (4008) #4` puts index*12 first. A temporary pointer hashes (n mod 4)*4000h+8, so the reloaded
// route needs n = 2 or 3 mod 4: one or two more C2 temporaries ahead of it. Probe: `(m_SpeedDecreaseAmt * 1.0f)` once
// or twice MATCHES (three times: tv308, 1 byte). Android's ternary index fixes the lea but loads GetSize before
// m_iProgress (4 bytes, a scheduler tie on block order); every two-arm index form does the same.
// (tiny6, 2026-11-12) Also no change: all gen.py generators (176 variants: tail shapes, else wraps, swaps, moves, call
// brackets) and the second Get written as `m_pPointRoute->m_routePoints[index]` at any subset of sites: the lea stays.
// (gp3a, 2026-11-12) Also tried: statement-level batch variants (adjacent swaps, sinks/hoists, tail-merge shapes,
// if/else arm swaps, call brackets per callee, accessor subsets, 1-7 valued-local probes): the lea stays.
// (ntiny, 2026-11-12) The base is picked by cl's own operand order (see ProcessAnimGroups in PlayerPed.cpp): the
// index*12 kept from the first Get goes first whatever the source says. Also no change: the route through a CPointRoute
// * local, (*m_pPointRoute).Get(index), a const reference to the point (3 bytes).
// One byte: vec_to_next's m_pPointRoute->Get(index) is lea edi, [edx + edi + 4] in the original (route, then index) and
// lea edi, [edi + edx + 4] here, though CTaskComplexFollowPointRoute::CalcGoToTaskType, written the same, matches with
// the latter. An assignment to a declared vector, as for vec_to_current, made it worse.
// Also no change (2026-11-11): every parentheses search, 1-8 valued dummy locals, parentheses round either Get() or
// either waypoint call, and leaving out each other draft; Android's ternary index, >= PEDMOVE_JOG and direct
// initialisation were worse. The original FollowPointRoute's copy has [edi + edx + 4], so the two sources differ.
// Also unchanged (p2d): a const CVector & for the point (3 bytes), vec_to_next built from a copy of GetNextWaypoint or
// with -=, brackets round Get() or the whole difference, vec_to_next declared at the top.
// Also tried (p3b): Android's single `if (iSubTaskType == TASK_SIMPLE_GO_TO_POINT)` round the body instead of the early
// return, with either order of the slowing-down stores (45 bytes; the lea stays).
// (na6, 2026-11-12) Not the valued-locals count: 0 to 40 `int zzN = 0;` probes at the top of the body all leave this
// one byte (the same probes move float operand orders elsewhere). The original's second Get reloads m_pPointRoute
// (edx, after Normalise) and makes it the base, where its first Get, [edi + ebx + 4], has the cached index*12 first.
int CTaskComplexFollowNodeRoute::CalcGoToTaskType(CPed *pPed, int iSubTaskType)
{
    if (iSubTaskType != CTaskTypes::TASK_SIMPLE_GO_TO_POINT)
        return iSubTaskType;
    m_bWillSlowDown = false;
    m_SpeedIncreaseAmt = m_SpeedDecreaseAmt;
    if (m_iMoveState > PEDMOVE_WALK)
    {
        int index = m_iProgress;
        if (index >= m_pPointRoute->GetSize())
            index = m_pPointRoute->GetSize() - 1;
        if (index < 0)
            return iSubTaskType;
        CVector vec_to_current;
        vec_to_current = m_pPointRoute->Get(index) - GetLastWaypoint(pPed);
        vec_to_current.z = 0.0f;
        vec_to_current.Normalise();
        CVector vec_to_next = GetNextWaypoint(pPed) - m_pPointRoute->Get(index);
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
    if (m_bSlowingDown)
    {
        iSubTaskType = CTaskTypes::TASK_SIMPLE_GO_TO_POINT_FINE;
        m_bSlowingDown = false;
        m_bSpeedingUp = true;
    }
    else
    {
        m_bSlowingDown = false;
        m_bSpeedingUp = false;
    }
    return iSubTaskType;
}
#endif

int CTaskComplexFollowNodeRoute::GetSubTaskType(const int iProgress, const bool bLastRoutePointIsTarget,
                                                const CPointRoute &route)
{
    int iSubTaskType = CTaskTypes::TASK_NONE;
    if (bLastRoutePointIsTarget)
    {
        if (iProgress == route.GetSize())
            iSubTaskType = CTaskTypes::TASK_FINISHED;
        else if (iProgress + 1 == route.GetSize())
            iSubTaskType = CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL;
        else
            iSubTaskType = CTaskTypes::TASK_SIMPLE_GO_TO_POINT;
    }
    else
        iSubTaskType = CTaskTypes::TASK_SIMPLE_GO_TO_POINT;
    return iSubTaskType;
}

CTask *CTaskComplexFollowNodeRoute::CreateSubTask(const int iSubTaskType, CPed *pPed) const
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_GO_TO_POINT:
        pSubTask = new CTaskSimpleGoToPoint(m_iMoveState, m_pPointRoute->Get(m_iProgress),
                                            CTaskSimpleGoTo::ms_fTargetRadius, false, false);
        break;
    case CTaskTypes::TASK_SIMPLE_GO_TO_POINT_FINE:
        pSubTask = new CTaskSimpleGoToPointFine(CTaskSimpleGoToPointFine::BaseRatio((eMoveState)m_iMoveState),
                                                m_pPointRoute->Get(m_iProgress), CTaskSimpleGoTo::ms_fTargetRadius,
                                                NULL);
        break;
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        pSubTask = new CTaskComplexGoToPointAndStandStill(m_iMoveState, m_pPointRoute->Get(m_iProgress),
                                                          m_fTargetRadius, m_fSlowDownDistance, false, false);
        break;
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        pSubTask = new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, true, false);
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        pSubTask = new CTaskSimpleStandStill(0, false, false, 8.0f);
        pPed->Teleport(m_vTarget, false);
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexFollowNodeRoute::CreateFirstSubTask(CPed *pPed)
{
    if (m_iTime >= 0)
        m_timer.Set(CTimer::GetTimeInMilliseconds(), m_iTime);
    if (m_bUseBlending)
    {
        m_SpeedDecreaseDistance = 0.0f;
        m_SpeedIncreaseDistance = 0.0f;
        m_SpeedDecreaseAmt = 0.0f;
        m_SpeedIncreaseAmt = 0.0f;
    }
    if (pPed->m_nPedFlags.bInVehicle)
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR, pPed);
    else
    {
        SetTarget(pPed, m_vTarget, m_fTargetRadius, m_fSlowDownDistance, m_fFollowNodeThresholdHeightChange, true);
        m_bNewTarget = false;
        int iSubTask = GetSubTaskType(m_iProgress, m_bLastRoutePointIsTarget, *m_pPointRoute);
        if (m_bUseBlending)
            iSubTask = CalcGoToTaskType(pPed, iSubTask);
        return CreateSubTask(iSubTask, pPed);
    }
}

CTask *CTaskComplexFollowNodeRoute::CreateNextSubTask(CPed *pPed)
{
    CTask *pSubTask = NULL;
    if (m_timer.IsSet() && m_timer.IsOutOfTime() && m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_STAND_STILL)
    {
        pPed->Teleport(m_vTarget, false);
        pSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
    }
    else if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_LEAVE_CAR)
    {
        if (pPed->m_nPedFlags.bInVehicle)
            pSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        else
            pSubTask = CreateFirstSubTask(pPed);
    }
    else if (m_bLastRoutePointIsTarget)
    {
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_SIMPLE_STAND_STILL:
            pSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        case CTaskTypes::TASK_SIMPLE_GO_TO_POINT_FINE:
        case CTaskTypes::TASK_SIMPLE_GO_TO_POINT:
        {
            m_iProgress++;
            if (m_iProgress < m_pNodeRoute->GetSize())
                m_CurrentNode = m_pNodeRoute->Get(m_iProgress);
            int iSubTaskType = GetSubTaskType(m_iProgress, m_bLastRoutePointIsTarget, *m_pPointRoute);
            if (m_bUseBlending)
                iSubTaskType = CalcGoToTaskType(pPed, iSubTaskType);
            pSubTask = CreateSubTask(iSubTaskType, pPed);
            break;
        }
        case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        {
            m_iProgress++;
            int iSubTaskType = GetSubTaskType(m_iProgress, m_bLastRoutePointIsTarget, *m_pPointRoute);
            if (m_bUseBlending)
                iSubTaskType = CalcGoToTaskType(pPed, iSubTaskType);
            pSubTask = CreateSubTask(iSubTaskType, pPed);
            break;
        }
        }
    }
    else if (m_iProgress + 1 == m_pPointRoute->GetSize())
    {
        SetTarget(pPed, m_vTarget, m_fTargetRadius, m_fSlowDownDistance, m_fFollowNodeThresholdHeightChange, true);
        pSubTask = CreateFirstSubTask(pPed);
    }
    else
    {
        m_iProgress++;
        m_CurrentNode = m_pNodeRoute->Get(m_iProgress);
        int iSubTaskType = GetSubTaskType(m_iProgress, m_bLastRoutePointIsTarget, *m_pPointRoute);
        if (m_bUseBlending)
            iSubTaskType = CalcGoToTaskType(pPed, iSubTaskType);
        pSubTask = CreateSubTask(iSubTaskType, pPed);
    }
    return pSubTask;
}

CTask *CTaskComplexFollowNodeRoute::ControlSubTask(CPed *pPed)
{
    if (m_bNewTarget && m_pSubTask->GetTaskType() != CTaskTypes::TASK_COMPLEX_LEAVE_CAR)
        return CreateFirstSubTask(pPed);
    if (m_timer.IsOutOfTime() && m_pSubTask->GetTaskType() != CTaskTypes::TASK_SIMPLE_STAND_STILL)
    {
        if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            return CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_STILL, pPed);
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
        if (m_bWillSlowDown && !m_bSlowingDown &&
            m_pSubTask->GetTaskType() != CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL)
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

float CTaskComplexFollowNodeRoute::CalcBlendRatio(CPed *ped, bool slowing)
{
    float sd2, d2, s, m;
    if (slowing)
    {
        d2 = (m_pPointRoute->Get(m_iProgress) - ped->GetPosition()).MagnitudeSqr();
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
        m = UNK_MACRO_66E710(s);
        if (slowing)
            m *= m_SpeedDecreaseAmt;
        else
            m *= m_SpeedIncreaseAmt;
        return CMaths::Max(CTaskSimpleGoToPointFine::BaseRatio(PEDMOVE_WALK) + 0.75f,
                           CTaskSimpleGoToPointFine::BaseRatio((eMoveState)m_iMoveState) - m);
    }
    return -1.0f;
}

CVector CTaskComplexFollowNodeRoute::GetLastWaypoint(CPed *ped)
{
    if (m_pPointRoute->GetSize() == 1)
        return m_pPointRoute->Get(0);
    if (m_iProgress == 0)
        return ped->GetPosition();
    return m_pPointRoute->Get(m_iProgress - 1);
}

CVector CTaskComplexFollowNodeRoute::GetNextWaypoint(CPed *ped)
{
    if (m_pPointRoute->GetSize() == 1)
        return m_pPointRoute->Get(0);
    if (m_iProgress + 1 >= m_pPointRoute->GetSize())
        return m_pPointRoute->Get(m_iProgress - 1);
    return m_pPointRoute->Get(m_iProgress + 1);
}

bool CTaskComplexFollowNodeRoute::CanGoStraightThere(const CPed &ped, const CVector &vStart, const CVector &vTarget,
                                                     const float fFollowNodeThresholdDistance) const
{
    CVector vDiff;
    vDiff.FromSubtract(vStart, vTarget);
    const float fDist = vDiff.Magnitude();
    if (fDist > fFollowNodeThresholdDistance)
        return false;
    if (ped.m_nPedFlags.bIgnoreHeightDifferenceFollowingNodes)
        return true;
    return CPedGeometryAnalyser::IsWanderPathClear(vStart, vTarget, m_fFollowNodeThresholdHeightChange, 4) ==
           CPedGeometryAnalyser::WANDER_PATH_CLEAR;
}

void CTaskComplexFollowNodeRoute::ComputePathNodes(const CPed *pPed)
{
    int i;
    m_pNodeRoute->Clear();
    bool bFoundGround = false;
    const float fGroundHeight =
        CWorld::FindGroundZFor3DCoord(m_vTarget.x, m_vTarget.y, m_vTarget.z + 1.0f, &bFoundGround, NULL);
    if (bFoundGround)
        m_vTarget.z = fGroundHeight + 1.0f;
    if (!CanGoStraightThere(*pPed, pPed->GetPosition(), m_vTarget,
                            pPed->GetPedIntelligence()->GetFollowNodeThresholdDistance()))
    {
        ThePaths.ComputeRoute(PFGRAPH_PEDS, pPed->GetPosition(), m_vTarget, m_startNode, *m_pNodeRoute);
        m_startNode = EmptyNodeAddress;
    }
    const float dz = CMaths::Abs(pPed->GetPosition().z - m_vTarget.z);
    if (dz < m_fFollowNodeThresholdHeightChange && m_pNodeRoute->GetSize() > 0 && !m_bKeepNodesHeadingAwayFromTarget)
    {
        const CNodeAddress &Node = m_pNodeRoute->Get(0);
        CVector vPos;
        if (!Node.IsEmpty() && ThePaths.IsRegionLoaded(Node))
        {
            ThePaths.FindNodePointer(Node)->GetCoors(vPos);
            CVector v1;
            v1.FromSubtract(m_vTarget, vPos);
            v1.z = 0.0f;
            CVector v2;
            v2.FromSubtract(m_vTarget, pPed->GetPosition());
            v2.z = 0.0f;
            const float f1 = v1.Magnitude();
            const float f2 = v2.Magnitude();
            if (f1 > f2 + 3.0f)
                m_pNodeRoute->SetSize(0);
        }
    }
    else if (m_pNodeRoute->GetSize() > 0 && !m_bKeepNodesHeadingAwayFromTarget)
    {
        const CNodeAddress &Node = m_pNodeRoute->Get(0);
        CVector vPos;
        if (!Node.IsEmpty() && ThePaths.IsRegionLoaded(Node))
        {
            ThePaths.FindNodePointer(Node)->GetCoors(vPos);
            CVector v1;
            v1.FromSubtract(m_vTarget, vPos);
            v1.z = 0.0f;
            CVector v2;
            v2.FromSubtract(m_vTarget, pPed->GetPosition());
            v2.z = 0.0f;
            const float f1 = v1.Magnitude();
            const float f2 = v2.Magnitude();
            if (f1 > f2 + 50.0f)
                m_pNodeRoute->SetSize(0);
        }
    }
    if (!g_interiorMan.GetPedsInteriorGroup((CPed *)pPed))
    {
        for (i = 0; i < m_pNodeRoute->GetSize(); i++)
        {
            CNodeAddress Node = m_pNodeRoute->Get(i);
            CVector vPos;
            if (!Node.IsEmpty() && ThePaths.IsRegionLoaded(Node))
                ThePaths.FindNodePointer(Node)->GetCoors(vPos);
            vPos.z += 1.0f;
            if (CanGoStraightThere(*pPed, vPos, m_vTarget,
                                   pPed->GetPedIntelligence()->GetFollowNodeThresholdDistance()))
            {
                m_pNodeRoute->SetSize(i + 1);
                break;
            }
        }
    }
    else if (m_pNodeRoute->GetSize() != 0)
    {
        const CNodeAddress &Node = m_pNodeRoute->Get(0);
        if (!Node.IsEmpty() && ThePaths.IsRegionLoaded(Node))
        {
            Interior_c *pInterior1 = g_interiorMan.GetPedsInterior((CPed *)pPed);
            CVector vPos;
            ThePaths.FindNodePointer(Node)->GetCoors(vPos);
            vPos.z += 1.0f;
            Interior_c *pInterior2 = g_interiorMan.GetVectorsInterior(&vPos);
            if (pInterior1 && pInterior1 != pInterior2)
            {
                if (!ThePaths.These2NodesAreAdjacent(Node, pInterior1->m_doorAddr))
                {
                    m_pNodeRoute->Clear();
                    ThePaths.ComputeRoute(PFGRAPH_PEDS, pPed->GetPosition(), m_vTarget, pInterior1->m_doorAddr,
                                          *m_pNodeRoute);
                }
            }
            else if (!pInterior1 && pInterior2)
            {
                if (!ThePaths.These2NodesAreAdjacent(Node, pInterior2->m_doorAddr))
                {
                    m_pNodeRoute->Clear();
                    ThePaths.ComputeRoute(PFGRAPH_PEDS, m_vTarget, pPed->GetPosition(), pInterior2->m_doorAddr,
                                          *m_pNodeRoute);
                    m_pNodeRoute->Reverse();
                }
            }
        }
    }
    m_iProgress = 0;
    const int N = m_pNodeRoute->GetSize();
    if (m_CurrentNode.IsEmpty())
        m_iProgress = 0;
    else
    {
        for (i = 0; i < N; i++)
        {
            if (m_CurrentNode == m_pNodeRoute->Get(i))
            {
                m_iProgress = i;
                break;
            }
        }
    }
    if (m_pNodeRoute->GetSize() > 0)
        m_CurrentNode = m_pNodeRoute->Get(m_iProgress);
}

void CTaskComplexFollowNodeRoute::ComputeRoute()
{
    int i;
    m_pPointRoute->Clear();
    const int N = m_pNodeRoute->GetSize();
    for (i = 0; i < N; i++)
    {
        const CNodeAddress p = m_pNodeRoute->Get(i);
        CVector v;
        if (ThePaths.IsRegionLoaded(p))
        {
            ThePaths.FindNodePointer(p)->GetCoors(v);
            m_pPointRoute->Add(v);
        }
    }
    m_bLastRoutePointIsTarget = m_pPointRoute->Add(m_vTarget);
}

const float CTaskComplexWander::ms_fTargetRadius = 0.5f;
const int CTaskComplexWander::ms_iTrafficLightWaitTime = 2000;
const int CTaskComplexWander::ms_iCrossRoadLookTime = 2000;
const float CTaskComplexWander::ms_fBlockedNodeDistance = 3.0f;

CTaskComplexWander *CTaskComplexWander::GetWanderTaskByPedType(const CPed &ped)
{
    CTaskComplexWander *pTaskWander;
    switch (ped.GetPedType())
    {
    case PEDTYPE_COP:
        pTaskWander = new CTaskComplexWanderCop(PEDMOVE_WALK, CGeneral::GetRandomNumberInRange(0, 8));
        break;
    case PEDTYPE_MEDIC:
        pTaskWander = new CTaskComplexWanderMedic(PEDMOVE_WALK, CGeneral::GetRandomNumberInRange(0, 8));
        break;
    case PEDTYPE_CRIMINAL:
        pTaskWander = new CTaskComplexWanderCriminal(PEDMOVE_WALK, CGeneral::GetRandomNumberInRange(0, 8));
        break;
    case PEDTYPE_PROSTITUTE:
        pTaskWander = new CTaskComplexWanderProstitute(PEDMOVE_WALK, CGeneral::GetRandomNumberInRange(0, 8), true);
        break;
    default:
        pTaskWander = new CTaskComplexWanderStandard(PEDMOVE_WALK, CGeneral::GetRandomNumberInRange(0, 8));
        break;
    }
    return pTaskWander;
}

CTaskComplexWander *CTaskComplexWander::GetWanderTaskByPedType(const int32 pedType)
{
    CTaskComplexWander *pTaskWander;
    switch (pedType)
    {
    case PEDTYPE_COP:
        pTaskWander = new CTaskComplexWanderCop(PEDMOVE_WALK, CGeneral::GetRandomNumberInRange(0, 8));
        break;
    case PEDTYPE_MEDIC:
        pTaskWander = new CTaskComplexWanderMedic(PEDMOVE_WALK, CGeneral::GetRandomNumberInRange(0, 8));
        break;
    case PEDTYPE_CRIMINAL:
        pTaskWander = new CTaskComplexWanderCriminal(PEDMOVE_WALK, CGeneral::GetRandomNumberInRange(0, 8));
        break;
    case PEDTYPE_PROSTITUTE:
        pTaskWander = new CTaskComplexWanderProstitute(PEDMOVE_WALK, CGeneral::GetRandomNumberInRange(0, 8), true);
        break;
    default:
        pTaskWander = new CTaskComplexWanderStandard(PEDMOVE_WALK, CGeneral::GetRandomNumberInRange(0, 8));
        break;
    }
    return pTaskWander;
}

CTaskComplexWander::CTaskComplexWander(const int iMoveState, const UINT8 iDir, const bool bWanderSensibly,
                                       float fTargetRadius)
    : CTaskComplex(),
      m_iMoveState(iMoveState),
      m_iDir(iDir),
      m_targetRadius(fTargetRadius),
      m_lastUpdateDirFrameCount(0)
{
    m_bWanderSensibly = bWanderSensibly;
    m_bNewDir = false;
    m_bNewNodes = false;
    m_bAllNodesBlocked = false;
}

CTaskComplexWander::~CTaskComplexWander()
{
}

void CTaskComplexWander::SetDir(const int iDir)
{
    if (m_iDir != iDir)
    {
        m_iDir = iDir;
        m_bNewDir = true;
    }
}

void CTaskComplexWander::ContinueFrom(const CTaskComplexWander &taskWander)
{
    if (m_LastNode != taskWander.m_LastNode || m_NextNode != taskWander.m_NextNode)
    {
        m_LastNode = taskWander.m_LastNode;
        m_NextNode = taskWander.m_NextNode;
        m_iDir = taskWander.m_iDir;
        m_bNewNodes = true;
    }
}

CTask *CTaskComplexWander::CreateFirstSubTask(CPed *pPed)
{
    if (pPed->m_nPedFlags.bInVehicle)
        return CreateSubTask(pPed, CTaskTypes::TASK_COMPLEX_LEAVE_CAR);
    UpdateDir(pPed);
    UpdatePathNodes(pPed, m_iDir, m_LastNode, m_NextNode, m_iDir);
    return CreateSubTask(pPed, CTaskTypes::TASK_SIMPLE_GO_TO_POINT);
}

CTask *CTaskComplexWander::CreateNextSubTask(CPed *pPed)
{
    CTask *pSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        if (pPed->m_nPedFlags.bInVehicle)
            pSubTask = CreateSubTask(pPed, CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED);
        else
            pSubTask = CreateFirstSubTask(pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED:
        pSubTask = CreateFirstSubTask(pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_SEQUENCE:
    case CTaskTypes::TASK_SIMPLE_GO_TO_POINT:
        if (m_bAllNodesBlocked)
        {
            m_bAllNodesBlocked = false;
            pSubTask = CreateSubTask(pPed, CTaskTypes::TASK_SIMPLE_SCRATCH_HEAD);
        }
        else
        {
            UpdateDir(pPed);
            CNodeAddress lastNode = m_LastNode;
            UpdatePathNodes(pPed, m_iDir, m_LastNode, m_NextNode, m_iDir);
            if (m_NextNode == lastNode)
            {
                CTaskComplexSequence *pTaskSeq = new CTaskComplexSequence();
                pTaskSeq->AddTask(new CTaskSimpleStandStill(500, false, false, 8.0f));
                pTaskSeq->AddTask(new CTaskSimpleRunAnim(pPed->m_motionAnimGroup, ANIM_STD_ROADCROSS, 4.0f, false));
                pTaskSeq->AddTask(new CTaskSimpleScratchHead());
                CVector vTargetPos;
                ComputeTargetPos(pPed, vTargetPos, m_NextNode);
                CTask *pTaskGoTo = new CTaskSimpleGoToPoint(m_iMoveState, vTargetPos, m_targetRadius, false, false);
                pTaskSeq->AddTask(pTaskGoTo);
                return pTaskSeq;
            }
            else if (!ValidNodes())
            {
                pSubTask = CreateSubTask(pPed, CTaskTypes::TASK_SIMPLE_SCRATCH_HEAD);
            }
            else if (m_bWanderSensibly && ThePaths.TestForPedTrafficLight(m_LastNode, m_NextNode))
            {
                pSubTask = CreateSubTask(pPed, CTaskTypes::TASK_COMPLEX_OBSERVE_TRAFFIC_LIGHTS_AND_ACHIEVE_HEADING);
            }
            else if (m_bWanderSensibly && ThePaths.TestCrossesRoad(m_LastNode, m_NextNode))
            {
                pSubTask = CreateSubTask(pPed, CTaskTypes::TASK_COMPLEX_CROSS_ROAD_LOOK_AND_ACHIEVE_HEADING);
            }
            else
            {
                pSubTask = CreateSubTask(pPed, CTaskTypes::TASK_SIMPLE_GO_TO_POINT);
            }
        }
        break;
    case CTaskTypes::TASK_SIMPLE_SCRATCH_HEAD:
        m_iDir++;
        UpdatePathNodes(pPed, m_iDir, m_LastNode, m_NextNode, m_iDir);
        if (ValidNodes())
            pSubTask = CreateSubTask(pPed, CTaskTypes::TASK_SIMPLE_GO_TO_POINT);
        else
            pSubTask = CreateSubTask(pPed, CTaskTypes::TASK_SIMPLE_SCRATCH_HEAD);
        break;
    case CTaskTypes::TASK_COMPLEX_OBSERVE_TRAFFIC_LIGHTS_AND_ACHIEVE_HEADING:
        pSubTask = CreateSubTask(pPed, CTaskTypes::TASK_SIMPLE_GO_TO_POINT);
        break;
    case CTaskTypes::TASK_COMPLEX_CROSS_ROAD_LOOK_AND_ACHIEVE_HEADING:
        pSubTask = CreateSubTask(pPed, CTaskTypes::TASK_SIMPLE_GO_TO_POINT);
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexWander::CreateSubTask(const CPed *pPed, const int iSubTaskType)
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        pSubTask = new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, true, false);
        break;
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED:
        pSubTask = new CTaskSimpleCarDriveTimed(pPed->m_pMyVehicle, 2000);
        break;
    case CTaskTypes::TASK_SIMPLE_GO_TO_POINT:
    {
        CVector vTargetPos;
        ComputeTargetPos(pPed, vTargetPos, m_NextNode);
        pSubTask = new CTaskSimpleGoToPoint(m_iMoveState, vTargetPos, m_targetRadius, false, false);
        break;
    }
    case CTaskTypes::TASK_COMPLEX_OBSERVE_TRAFFIC_LIGHTS_AND_ACHIEVE_HEADING:
        pSubTask =
            new CTaskComplexObserveTrafficLightsAndAchieveHeading(ms_iTrafficLightWaitTime, ComputeTargetHeading(pPed));
        break;
    case CTaskTypes::TASK_COMPLEX_CROSS_ROAD_LOOK_AND_ACHIEVE_HEADING:
        pSubTask = new CTaskComplexCrossRoadLookAndAchieveHeading(ms_iCrossRoadLookTime, ComputeTargetHeading(pPed));
        break;
    case CTaskTypes::TASK_SIMPLE_SCRATCH_HEAD:
        pSubTask = new CTaskSimpleScratchHead();
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexWander::ControlSubTask(CPed *pPed)
{
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_LEAVE_CAR ||
        m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED)
        return m_pSubTask;
    CTask *pReturnTask = m_pSubTask;
    if (m_bNewDir && pReturnTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GO_TO_POINT)
    {
        m_bNewDir = false;
        m_NextNode.SetEmpty();
        m_LastNode.SetEmpty();
        return CreateFirstSubTask(pPed);
    }
    if (m_bNewNodes && m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GO_TO_POINT)
    {
        m_bNewNodes = false;
        CVector vTargetPos;
        ComputeTargetPos(pPed, vTargetPos, m_NextNode);
        CTaskSimpleGoToPoint *pTaskSimpleGoToPoint = (CTaskSimpleGoToPoint *)m_pSubTask;
        pTaskSimpleGoToPoint->SetTarget(vTargetPos, CTaskSimpleGoTo::ms_fTargetRadius, false);
        pReturnTask = m_pSubTask;
    }
    else
    {
        ScanForBlockedNodes(pPed);
        ScanForStuff(pPed);
    }
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GO_TO_POINT)
    {
        CTaskSimpleGoToPoint *pTaskSimpleGoToPoint = (CTaskSimpleGoToPoint *)m_pSubTask;
        pTaskSimpleGoToPoint->SetMoveState(m_iMoveState);
        if (m_iMoveState <= PEDMOVE_WALK)
            pPed->Say(CONTEXT_GLOBAL_CHAT, 0, 0.1f, false, false, false);
    }
    if (pPed->GetPedIntelligence()->GetStaticCounter() > CPedIntelligence::ms_iStaticCounterStuckCount &&
        m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
        pReturnTask = CreateSubTask(pPed, CTaskTypes::TASK_SIMPLE_SCRATCH_HEAD);
    return pReturnTask;
}

// PC passes the local iDir by value where Android passes m_iDir: the original pushes the dword at iDir's stack slot
void CTaskComplexWander::ScanForBlockedNodes(CPed *pPed)
{
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GO_TO_POINT && !m_NextNode.IsEmpty() &&
        ScanForBlockedNode(pPed, m_NextNode))
    {
        m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, NULL);
        CNodeAddress lastNode = m_LastNode;
        CNodeAddress nextNode = m_NextNode;
        uint8 iDir = m_iDir;
        UpdatePathNodes(pPed, iDir, lastNode, nextNode, iDir);
        if (ScanForBlockedNode(pPed, nextNode) || nextNode == m_LastNode)
            m_bAllNodesBlocked = true;
    }
}

bool CTaskComplexWander::ScanForBlockedNode(CPed *pPed, const CNodeAddress &nextNode) const
{
    CVector vTarget;
    ComputeTargetPos(pPed, vTarget, nextNode);
    CVector vDiff;
    vDiff.FromSubtract(vTarget, pPed->GetPosition());
    vDiff.z = 0.0f;
    if (vDiff.MagnitudeSqr() > ms_fBlockedNodeDistance * ms_fBlockedNodeDistance)
        return false;
    if (ScanForBlockedNode(vTarget, pPed->GetPedIntelligence()->GetClosestPedInRange()) ||
        ScanForBlockedNode(vTarget, pPed->GetPedIntelligence()->GetClosestVehicleInRange()))
        return true;
    return false;
}

bool CTaskComplexWander::ScanForBlockedNode(const CVector &vTarget, const CEntity *pBlockEntity) const
{
    if (!pBlockEntity)
        return false;
    const float fBoundRadius = CModelInfo::GetColModel(pBlockEntity->GetModelIndex()).GetBoundRadius() + 1.0f;
    CVector vDiff;
    vDiff.FromSubtract(vTarget, pBlockEntity->GetPosition());
    vDiff.z = 0.0f;
    return vDiff.MagnitudeSqr() < fBoundRadius * fBoundRadius;
}

float CTaskComplexWander::ComputeTargetHeading(const CPed *pPed) const
{
    CVector vTargetPos;
    ComputeTargetPos(pPed, vTargetPos, m_NextNode);
    CVector w;
    w.FromSubtract(vTargetPos, pPed->GetPosition());
    float fTargetHeading = CGeneral::GetRadianAngleBetweenPoints(w.x, w.y, 0.0f, 0.0f);
    fTargetHeading = CGeneral::LimitRadianAngle(fTargetHeading);
    return fTargetHeading;
}

void CTaskComplexWander::UpdateDir(const CPed *pPed)
{
    uint8 iDir = m_iDir;
    if (!m_NextNode.IsEmpty() && ThePaths.IsRegionLoaded(m_NextNode))
    {
        CPathNode *pNextNode = ThePaths.FindNodePointer(m_NextNode);
        if (pNextNode && pNextNode->NumberAdjNodes >= 3 && CTimer::m_FrameCounter != m_lastUpdateDirFrameCount &&
            m_bWanderSensibly)
        {
            m_lastUpdateDirFrameCount = CTimer::m_FrameCounter;
            UINT8 iRand = (CTimer::m_FrameCounter * 3 + pPed->RandomSeed) % 100;
            if (iRand > 90)
            {
                iDir += 6;
                iDir %= 8;
            }
            else if (iRand > 80)
            {
                iDir += 10;
                iDir %= 8;
            }
        }
    }
    if (iDir != m_iDir)
    {
        uint8 iNewDir;
        CNodeAddress lastNode = m_LastNode;
        CNodeAddress nextNode = m_NextNode;
        UpdatePathNodes(pPed, iDir, lastNode, nextNode, iNewDir);
        const uint8 iMax = (iNewDir > m_iDir) ? iNewDir : m_iDir;
        const uint8 iMin = (iMax == m_iDir) ? iNewDir : m_iDir;
        const uint8 iDiff = (8 - iMin + iMax) % 8;
        if (iDiff <= 3)
            m_iDir = iDir;
    }
}

void CTaskComplexWander::UpdatePathNodes(const CPed *pPed, const uint8 iDir, CNodeAddress &lastNode,
                                         CNodeAddress &nextNode, uint8 &iNewDir)
{
    lastNode = nextNode;
    nextNode.SetEmpty();
    ThePaths.FindNextNodeWandering(PFGRAPH_PEDS, pPed->GetPosition(), &lastNode, &nextNode, iDir, &iNewDir);
}

bool CTaskComplexWander::ValidNodes() const
{
    return !m_NextNode.IsEmpty() && !m_LastNode.IsEmpty() && m_NextNode != m_LastNode;
}

void CTaskComplexWander::ComputeTargetPos(const CPed *pPed, CVector &vTargetPos, const CNodeAddress &nextNode) const
{
    vTargetPos = ThePaths.TakeWidthIntoAccountForWandering(nextNode, pPed->RandomSeed);
    vTargetPos.z += 1.0f;
}

CTaskComplexWanderGang::CTaskComplexWanderGang(const int iMoveState, const UINT8 iDir, int32 minWanderTime,
                                               const bool bWanderSensibly, float fTargetRadius)
    : CTaskComplexWander(iMoveState, iDir, bWanderSensibly, fTargetRadius),
      m_minWanderTime(minWanderTime)
{
    m_timer.Set(CTimer::GetTimeInMilliseconds(), m_minWanderTime);
}

bool8 CTaskComplexWanderGang::CanJoinGang()
{
    if (m_timer.IsOutOfTime())
        return true;
    return false;
}

// FromSubtract where Android has operator-: with the difference, MagnitudeSqr() sums the first block's squares z, x, y
// where the original sums z, y, x in both (docs/symptoms/2026-11-11-1511)
float CTaskComplexWanderGang::GetDistanceSqToNode(CPed *pPed)
{
    float distSqNext, distSqLast;
    if (!m_NextNode.IsEmpty() && ThePaths.IsRegionLoaded(m_NextNode))
    {
        CVector vDiff;
        vDiff.FromSubtract(ThePaths.pNodes[m_NextNode.GetRegion()][m_NextNode.GetIndex()].GetCoors(),
                           pPed->GetPosition());
        distSqNext = vDiff.MagnitudeSqr();
    }
    else
        distSqNext = 999999.0f;
    if (!m_LastNode.IsEmpty() && ThePaths.IsRegionLoaded(m_LastNode))
    {
        CVector vDiff;
        vDiff.FromSubtract(ThePaths.pNodes[m_LastNode.GetRegion()][m_LastNode.GetIndex()].GetCoors(),
                           pPed->GetPosition());
        distSqLast = vDiff.MagnitudeSqr();
    }
    else
        distSqLast = 999999.0f;
    return MIN(distSqLast, distSqNext);
}

inline float CEntity::GetBoundRadius() const
{
    return CModelInfo::GetModelInfo(m_nModelIndex)->GetColModel().GetBoundRadius();
}

// 16 is CEntityScanner::MAX_NUM_ENTITIES: CEntityScanner isn't declared yet
const float CTaskComplexAvoidOtherPedWhileWandering::ms_fPedAvoidRadius = 1.05f;
const int CTaskComplexAvoidOtherPedWhileWandering::ms_iPeriod = 200;

CTaskComplexAvoidOtherPedWhileWandering::CTaskComplexAvoidOtherPedWhileWandering(CPed *pOtherPed,
                                                                                 const CVector &vTarget,
                                                                                 const int iMoveState)
    : CTaskComplex(),
      m_pOtherPed(pOtherPed),
      m_vTarget(vTarget),
      m_vDetourTarget(vTarget),
      m_iMoveState(iMoveState)
{
    m_bDoingIK = false;
    m_bWantsToQuit = false;
    m_bMovingTarget = false;
    if (m_pOtherPed)
        m_pOtherPed->RegisterReference((CEntity **)&m_pOtherPed);
}

CTaskComplexAvoidOtherPedWhileWandering::~CTaskComplexAvoidOtherPedWhileWandering()
{
    if (m_pOtherPed)
        m_pOtherPed->CleanUpOldReference((CEntity **)&m_pOtherPed);
}

void CTaskComplexAvoidOtherPedWhileWandering::QuitIK(CPed *pPed)
{
    if (m_bDoingIK)
    {
        if (g_ikChainMan.IsLooking(pPed))
            g_ikChainMan.AbortLookAt(pPed);
    }
}

bool CTaskComplexAvoidOtherPedWhileWandering::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (m_pSubTask->MakeAbortable(pPed, iPriority, pEvent))
    {
        QuitIK(pPed);
        pPed->m_nPedFlags.bIgnoreHeightCheckOnGotoPointTask = false;
        return true;
    }
    return false;
}

CTask *CTaskComplexAvoidOtherPedWhileWandering::CreateNextSubTask(CPed *pPed)
{
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_STAND_STILL)
        return CreateFirstSubTask(pPed);
    QuitIK(pPed);
    pPed->m_nPedFlags.bIgnoreHeightCheckOnGotoPointTask = false;
    return NULL;
}

CTask *CTaskComplexAvoidOtherPedWhileWandering::CreateFirstSubTask(CPed *pPed)
{
    if (!m_pOtherPed)
    {
        pPed->m_nPedFlags.bIgnoreHeightCheckOnGotoPointTask = false;
        return NULL;
    }
    m_vStartPoint = pPed->GetPosition();
    bool must_avoid = ComputeDetourTarget(*pPed);
    if (!must_avoid)
    {
        QuitIK(pPed);
        pPed->m_nPedFlags.bIgnoreHeightCheckOnGotoPointTask = false;
        return NULL;
    }
    pPed->m_nPedFlags.bIgnoreHeightCheckOnGotoPointTask = true;
    CTask *p = new CTaskSimpleGoToPoint(m_iMoveState, m_vDetourTarget, CTaskSimpleGoTo::ms_fTargetRadius, false, false);
    m_DontQuitYetTimer.Set(CTimer::GetTimeInMilliseconds(), 2000);
    return p;
}

bool CTaskComplexAvoidOtherPedWhileWandering::NearbyPedsInSphere(const CPed &ped, const CColSphere &sphere,
                                                                 CPed **nearbyPeds, CPed **accountedPeds)
{
    int i;
    bool bNearbyPedInSphere = false;
    for (i = 0; i < 16; i++)
    {
        CPed *pPed = nearbyPeds[i];
        if (pPed)
        {
            CColSphere otherSphere;
            otherSphere.Set(ms_fPedAvoidRadius, pPed->GetPosition(), 0, 0, 255);
            if (sphere.IntersectSphere(otherSphere))
            {
                for (int j = 0; j < 16; j++)
                {
                    if (!accountedPeds[j])
                    {
                        nearbyPeds[i] = NULL;
                        bNearbyPedInSphere = true;
                        accountedPeds[j] = pPed;
                        break;
                    }
                }
            }
        }
    }
    return bNearbyPedInSphere;
}

// a sphere at the accounted peds' centre that holds them all, each with its avoid radius
void CTaskComplexAvoidOtherPedWhileWandering::ComputeSphere(CColSphere &sphere, CPed **accountedPeds)
{
    CVector vCentre(0.0f, 0.0f, 0.0f);
    int iNoOfAccountedPeds = 0;
    int i;
    for (i = 0; i < 16; i++)
    {
        if (accountedPeds[i])
        {
            iNoOfAccountedPeds++;
            vCentre += accountedPeds[i]->GetPosition();
        }
    }
    vCentre *= 1.0f / iNoOfAccountedPeds;
    float fMaxRadius2 = 0.0f;
    for (i = 0; i < 16; i++)
    {
        if (accountedPeds[i])
        {
            CVector vDiff;
            vDiff.FromSubtract(accountedPeds[i]->GetPosition(), vCentre);
            vDiff.z = 0.0f;
            const float f2 = vDiff.MagnitudeSqr();
            if (f2 > fMaxRadius2)
                fMaxRadius2 = f2;
        }
    }
    float fMaxRadius = CMaths::Sqrt(fMaxRadius2);
    sphere.Set(fMaxRadius + ms_fPedAvoidRadius, vCentre, 0, 0, 255);
}

#ifdef NONMATCHING
// (tri2, 2026-11-13) Triage, first difference by the stage that decides it: source (loop optimiser). frame log: `tv164`
// (the loop's down-counter, a C2 temporary) is the extra 4-byte slot; the original keeps i in edi as a byte offset. The
// loop strength reduction picks the pointer; no logged stage [32/132]
// The first loop's induction: the original keeps i in edi as a byte offset (lea esi, [esp + edi + 0x50] for
// &nearbyPeds[i], cmp edi, 0x40), where cl walks ppNearbyPeds with a pointer and counts down in a stack slot (4 more
// bytes of frame). Android's pPed local is 132 bytes off; the original's if/else storing each arm was 181. Also tried:
// separate loops for accountedPeds before or after, the stores in either order, the Set after the pointer, and (gc7)
// a while, a do/while and a for with no initialiser, i unsigned or declared first, a ternary (the frame comes right, 133),
// NULL stored first, nested ifs, and the arms through a reference. (gd1) The original's whole shape (accountedPeds
// cleared first with rep stosd, then each arm storing nearbyPeds[i] and ppNearbyPeds[i] read again after the call)
// comes from a clearing loop ahead of an if/else one, but cl still steps a pointer into ppNearbyPeds with a counter in
// memory (0xf6 bytes, 181 differing) with i as int, int16 or uint8, the arrays declared the other way round, i declared
// in the for, a memset, or ppNearbyPeds as CPed **. Reading GetNearbyPeds() each time steps an offset into the
// intelligence instead, and the frame comes right (0x80), but it reloads the intelligence pointer every time.
// Also tried (nslot, 2026-11-12): every block-scope local declared at the function's top (all at once and one at a
// time), each function-scope local moved into the innermost block that holds its uses or into a block of its own,
// class-type locals declared and then assigned, and chained assignments split: no change.
// (na3, 2026-11-12) What takes the register: the original leaves sphere and ped on the stack until after the first loop
// (Set's this is [esp + 0ach]) and only then loads them into esi and edi, where this holds sphere in ebp from the Set on.
// The clearing loop first with a `CPed *&` or `CPed **` to nearbyPeds[i], or the test the other way round: 181 bytes;
// GetNearbyPeds() through a CPedIntelligence * local: 206.
void CTaskComplexAvoidOtherPedWhileWandering::ComputeAvoidSphere(const CPed &ped, CColSphere &sphere)
{
    CEntity **ppNearbyPeds = ped.GetPedIntelligence()->GetNearbyPeds();
    sphere.Set(ms_fPedAvoidRadius, m_pOtherPed->GetPosition(), 0, 0, 255);
    CPed *nearbyPeds[16];
    CPed *accountedPeds[16];
    int i;
    for (i = 0; i < 16; i++)
    {
        CPed *pPed = NULL;
        if (ppNearbyPeds[i] != m_pOtherPed && !CPedGroups::AreInSameGroup(&ped, (CPed *)ppNearbyPeds[i]))
            pPed = (CPed *)ppNearbyPeds[i];
        nearbyPeds[i] = pPed;
        accountedPeds[i] = NULL;
    }
    // start with a sphere round the other ped and grow it over every nearby ped (outside the ped's own group) it
    // touches, until it takes in no more
    accountedPeds[0] = m_pOtherPed;
    while (NearbyPedsInSphere(ped, sphere, nearbyPeds, accountedPeds))
        ComputeSphere(sphere, accountedPeds);
}
#endif

bool CTaskComplexAvoidOtherPedWhileWandering::ComputeDetourTarget(const CPed &ped, CColSphere &sphere)
{
    CVector vStart = m_vStartPoint;
    CVector vTarget = m_vTarget;
    vStart.z = ped.GetPosition().z;
    vTarget.z = ped.GetPosition().z;
    sphere.m_vecCentre.z = ped.GetPosition().z;
    bool must_avoid =
        CPedGeometryAnalyser::ComputeRouteRoundSphere(ped, sphere, vStart, vTarget, m_vNewTarget, m_vDetourTarget);
    return must_avoid;
}

bool CTaskComplexAvoidOtherPedWhileWandering::ComputeDetourTarget(const CPed &ped)
{
    CColSphere sphere;
    ComputeAvoidSphere(ped, sphere);
    bool must_avoid = ComputeDetourTarget(ped, sphere);
    return must_avoid;
}

void CTaskComplexAvoidOtherPedWhileWandering::SetUpIK(CPed *pPed)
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
    CVector vecToTarget = m_vTarget - pPed->GetPosition();
    float distToTargetSqr = vecToTarget.MagnitudeSqr();
    if (distToTargetSqr > 9.0f)
    {
        vecToTarget.Normalise();
        CMatrix &mat = pPed->GetMatrix();
        float dot = DotProduct(vecToTarget, mat.GetForward());
        if (dot < g_PedIkDiffDot)
        {
            // look 2 units past the target, at the ped's head height
            CVector lookAtPos = m_vTarget;
            lookAtPos.z = pPed->GetPosition().z;
            lookAtPos += vecToTarget * 2.0f;
            lookAtPos.z += 0.61f;
            RwV3d offsetPos = lookAtPos;
            g_ikChainMan.LookAt("TaskAvoidOthPed", pPed, NULL, 5000, -1, &offsetPos, false, 0.25f, 500, 3, false);
            m_bDoingIK = true;
        }
    }
}

CTask *CTaskComplexAvoidOtherPedWhileWandering::ControlSubTask(CPed *pPed)
{
    if (!m_pOtherPed)
    {
        QuitIK(pPed);
        pPed->m_nPedFlags.bIgnoreHeightCheckOnGotoPointTask = false;
        return NULL;
    }
    if (m_bWantsToQuit && m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
    {
        pPed->m_nPedFlags.bIgnoreHeightCheckOnGotoPointTask = false;
        return NULL;
    }
    if (!m_Timer.IsSet())
        m_Timer.Set(CTimer::GetTimeInMilliseconds(), ms_iPeriod);
    SetUpIK(pPed);
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_STAND_STILL)
        return m_pSubTask;
    if (pPed->GetPedIntelligence()->GetStaticCounter() > CPedIntelligence::ms_iStaticCounterStuckCount)
    {
        QuitIK(pPed);
        return new CTaskSimpleStandStill(CGeneral::GetRandomNumberInRange(0, 2000) + 500, false, false, 8.0f);
    }
    const float zDiff = CMaths::Abs(pPed->GetPosition().z - m_pOtherPed->GetPosition().z);
    if (zDiff > 3.0f)
    {
        QuitIK(pPed);
        pPed->m_nPedFlags.bIgnoreHeightCheckOnGotoPointTask = false;
        return NULL;
    }
    CVector vDiff;
    vDiff.FromSubtract(pPed->GetPosition(), m_pOtherPed->GetPosition());
    vDiff.z = 0.0f;
    const float fDiffSqr = vDiff.MagnitudeSqr();
    const CTask *pOtherPedTaskActiveSimplest = m_pOtherPed->GetPedIntelligence()->GetTaskActiveSimplest();
    if (pOtherPedTaskActiveSimplest && m_DontQuitYetTimer.IsOutOfTime() &&
        CTask::IsGoToTask(pOtherPedTaskActiveSimplest))
    {
        const float fDot = DotProduct(pPed->GetMatrix().GetForward(), m_pOtherPed->GetMatrix().GetForward());
        if (fDot >= 0.923f)
        {
            CVector vPedVel = pPed->m_vecMoveSpeed * 50.0f;
            CVector vOtherPedVel = m_pOtherPed->m_vecMoveSpeed * 50.0f;
            vPedVel.z = 0.0f;
            vOtherPedVel.z = 0.0f;
            static const float fSmallVelAmountSqr = 0.5f * 0.5f;
            static const float fTooCloseToQuitDistSqr = 1.0f;
            const float fPedVelSqr = vPedVel.MagnitudeSqr();
            const float fOtherPedVelSqr = vOtherPedVel.MagnitudeSqr();
            if (fOtherPedVelSqr + fSmallVelAmountSqr >= fPedVelSqr && fDiffSqr > fTooCloseToQuitDistSqr)
            {
                QuitIK(pPed);
                pPed->m_nPedFlags.bIgnoreHeightCheckOnGotoPointTask = false;
                return NULL;
            }
        }
    }
    static const float fMinAvoidDistAndABit =
        CPedPotentialCollisionScanner::ms_fPedAvoidDistance * CPedPotentialCollisionScanner::ms_fPedAvoidDistance +
        1.0f;
    if (fDiffSqr > fMinAvoidDistAndABit)
    {
        QuitIK(pPed);
        pPed->m_nPedFlags.bIgnoreHeightCheckOnGotoPointTask = false;
        return NULL;
    }
    if (m_Timer.IsOutOfTime())
    {
        m_Timer.Set(CTimer::GetTimeInMilliseconds(), ms_iPeriod);
        if (m_bMovingTarget)
        {
            CTaskComplexGangFollower *pTaskGangFollower =
                (CTaskComplexGangFollower *)pPed->GetPedIntelligence()->FindTaskByType(
                    CTaskTypes::TASK_COMPLEX_GANG_FOLLOWER);
            if (pTaskGangFollower)
            {
                CPed *pLeader = pTaskGangFollower->GetLeader();
                if (pLeader)
                {
                    CVector vOffset;
                    pTaskGangFollower->CalculateOffsetPosition(vOffset);
                    m_vTarget = pLeader->GetPosition() + vOffset;
                }
            }
        }
        bool must_avoid = ComputeDetourTarget(*pPed);
        if (must_avoid)
        {
            ((CTaskSimpleGoToPoint *)m_pSubTask)->SetTarget(m_vDetourTarget, CTaskSimpleGoTo::ms_fTargetRadius, false);
            return m_pSubTask;
        }
        QuitIK(pPed);
        pPed->m_nPedFlags.bIgnoreHeightCheckOnGotoPointTask = false;
        return NULL;
    }
    return m_pSubTask;
}

const float CTaskComplexAvoidEntity::ms_fEntityAvoidRadius = 0.7f;
const int CTaskComplexAvoidEntity::ms_iPeriod = 500;

CTaskComplexAvoidEntity::CTaskComplexAvoidEntity(const int iMoveState, CEntity *pEntity, const CVector &vTarget)
    : CTaskComplex(),
      m_pEntity(pEntity),
      m_iMoveState(iMoveState),
      m_vTarget(vTarget),
      m_vDetourTarget(vTarget)
{
    m_bDoingIK = false;
    if (m_pEntity)
        m_pEntity->RegisterReference(&m_pEntity);
}

CTaskComplexAvoidEntity::~CTaskComplexAvoidEntity()
{
    if (m_pEntity)
        m_pEntity->CleanUpOldReference(&m_pEntity);
}

void CTaskComplexAvoidEntity::SetUpIK(CPed *pPed)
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
    CVector vecToTarget = m_vTarget - pPed->GetPosition();
    float distToTargetSqr = vecToTarget.MagnitudeSqr();
    if (distToTargetSqr > 9.0f)
    {
        vecToTarget.Normalise();
        CMatrix &mat = pPed->GetMatrix();
        float dot = DotProduct(vecToTarget, mat.GetForward());
        if (dot < g_PedIkDiffDot)
        {
            // look 2 units past the target, at the ped's head height
            CVector lookAtPos = m_vTarget;
            lookAtPos.z = pPed->GetPosition().z;
            lookAtPos += vecToTarget * 2.0f;
            lookAtPos.z += 0.61f;
            RwV3d offsetPos = lookAtPos;
            g_ikChainMan.LookAt("TaskAvoidEntity", pPed, NULL, 5000, -1, &offsetPos, false, 0.25f, 500, 3, false);
            m_bDoingIK = true;
        }
    }
}

void CTaskComplexAvoidEntity::QuitIK(CPed *pPed)
{
    if (m_bDoingIK && g_ikChainMan.IsLooking(pPed))
        g_ikChainMan.AbortLookAt(pPed);
}

bool CTaskComplexAvoidEntity::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    QuitIK(pPed);
    return true;
}

CTask *CTaskComplexAvoidEntity::CreateNextSubTask(CPed *pPed)
{
    QuitIK(pPed);
    return NULL;
}

CTask *CTaskComplexAvoidEntity::CreateFirstSubTask(CPed *pPed)
{
    m_vStartPoint = pPed->GetPosition();
    bool must_avoid = ComputeDetourTarget(*pPed);
    if (!must_avoid)
    {
        QuitIK(pPed);
        return NULL;
    }
    CTask *p = new CTaskSimpleGoToPoint(m_iMoveState, m_vDetourTarget, CTaskSimpleGoTo::ms_fTargetRadius, false, false);
    return p;
}

bool CTaskComplexAvoidEntity::NearbyEntitiesInSphere(const CPed &ped, const CColSphere &sphere,
                                                     CEntity **nearbyEntities, CEntity **accountedEntities)
{
    // the original's body (lines 4199-4229) leaves no code: only its result, always false
    bool bNearbyEntityInSphere = false;
    return bNearbyEntityInSphere;
}

void CTaskComplexAvoidEntity::ComputeSphere(CColSphere &sphere, CEntity **accountedEntities)
{
    CVector vCentre(0.0f, 0.0f, 0.0f);
    int iNoOfAccountedEntities = 0;
    int i;
    for (i = 0; i < 16; i++)
    {
        if (accountedEntities[i])
        {
            iNoOfAccountedEntities++;
            vCentre += accountedEntities[i]->GetPosition();
        }
    }
    vCentre *= 1.0f / iNoOfAccountedEntities;
    vCentre.z = 0.0f;
    float fMaxRadius2 = 0.0f;
    for (i = 0; i < 16; i++)
    {
        if (accountedEntities[i])
        {
            CVector vDiff;
            CVector entity_pos = accountedEntities[i]->GetPosition();
            entity_pos.z = 0.0f;
            vDiff.FromSubtract(entity_pos, vCentre);
            const float r = accountedEntities[i]->GetBoundRadius();
            const float f2 = vDiff.MagnitudeSqr() + r * r;
            if (f2 > fMaxRadius2)
                fMaxRadius2 = f2;
        }
    }
    float fMaxRadius = CMaths::Sqrt(fMaxRadius2);
    sphere.Set(fMaxRadius + ms_fEntityAvoidRadius, vCentre, 0, 0, 255);
}

void CTaskComplexAvoidEntity::ComputeAvoidSphere(const CPed &ped, CColSphere &sphere)
{
    CEntity *accountedEntities[16];
    accountedEntities[0] = m_pEntity;
    int i;
    for (i = 1; i < 16; i++)
        accountedEntities[i] = NULL;
    ComputeSphere(sphere, accountedEntities);
    sphere.m_vecCentre.z = ped.GetPosition().z;
}

bool CTaskComplexAvoidEntity::ComputeDetourTarget(const CPed &ped, const CColSphere &sphere)
{
    bool must_avoid = CPedGeometryAnalyser::ComputeRouteRoundSphere(ped, sphere, m_vStartPoint, m_vTarget, m_vNewTarget,
                                                                    m_vDetourTarget);
    return must_avoid;
}

bool CTaskComplexAvoidEntity::ComputeDetourTarget(const CPed &ped)
{
    CColSphere sphere;
    ComputeAvoidSphere(ped, sphere);
    bool must_avoid = ComputeDetourTarget(ped, sphere);
    return must_avoid;
}

CTask *CTaskComplexAvoidEntity::ControlSubTask(CPed *pPed)
{
    if (!m_pEntity)
    {
        QuitIK(pPed);
        return NULL;
    }
    SetUpIK(pPed);
    if (pPed->GetPedIntelligence()->GetStaticCounter() > CPedIntelligence::ms_iStaticCounterStuckCount)
    {
        QuitIK(pPed);
        return NULL;
    }
    CVector vDiff;
    vDiff.FromSubtract(pPed->GetPosition(), m_pEntity->GetPosition());
    if (vDiff.MagnitudeSqr() > 2.0f * CObjectPotentialCollisionScanner::ms_fObjectAvoidDistance * 2.0f *
                                   CObjectPotentialCollisionScanner::ms_fObjectAvoidDistance)
    {
        QuitIK(pPed);
        return NULL;
    }
    return m_pSubTask;
}

const int CTaskComplexWanderStandard::ms_iScanPeriod = 50;
const float CTaskComplexWanderStandard::ms_fChatRange = 10.0f;
const float CTaskComplexWanderStandard::ms_fSexyVehicleRange = 5.0f;
const int CTaskComplexWanderStandard::ms_iScanFreeTime = 100000;

void CTaskComplexWanderStandard::ScanForStuff(CPed *pPed)
{
    if (!m_timer.IsSet())
        m_timer.Set(CTimer::GetTimeInMilliseconds(), ms_iScanPeriod);
    if (CTimer::GetTimeInMilliseconds() >= (uint32)m_iMinNextScanTime && m_timer.IsOutOfTime())
    {
        m_timer.AddTime(ms_iScanPeriod);
        if (!LookForGangMembers(pPed) && !LookForChatPartners(pPed))
            LookForSexyCars(pPed);
    }
}

void CTaskComplexWanderStandard::ScanForEffects(CPed *pPed)
{
}

bool CTaskComplexWanderStandard::LookForChatPartners(CPed *pPed)
{
    if (!g_surfaceInfos.IsPavement(pPed->m_LastMaterialToHaveBeenStandingOn))
        return false;
    if (m_iMoveState > PEDMOVE_WALK)
        return false;
    CVehicle *pVehicle = CWorld::Players[CWorld::PlayerInFocus].pPed->m_pMyVehicle;
    if ((CWorld::Players[CWorld::PlayerInFocus].pPed->m_nPedFlags.bInVehicle && pVehicle &&
         pVehicle->GetMoveSpeed().MagnitudeSqr() > 0.2f * 0.2f) ||
        CStreaming::IsVeryBusy() || CGameLogic::LaRiotsActiveHere())
        return false;

    const CVector &vPedPos = pPed->GetPosition();
    CEntity **ppEntitiesInRange = pPed->GetPedIntelligence()->GetNearbyPeds();
    const int N = 16;
    int i = 0;
    while (i < N)
    {
        CEntity *pEntity = ppEntitiesInRange[i];
        i++;
        if (pEntity)
        {
            CPed *pOtherPed = (CPed *)pEntity;
            if (g_surfaceInfos.IsPavement(pOtherPed->m_LastMaterialToHaveBeenStandingOn) &&
                pOtherPed->GetPedIntelligence()->GetTaskActive() &&
                pOtherPed->GetPedIntelligence()->GetTaskActive()->GetTaskType() == GetTaskType() &&
                !pPed->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_COMPLEX_PARTNER_CHAT) &&
                !pOtherPed->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_COMPLEX_PARTNER_CHAT) &&
                !pPed->GetPedIntelligence()->GetEventOfType(CEventTypes::EVENT_CHAT_PARTNER) &&
                !pOtherPed->GetPedIntelligence()->GetEventOfType(CEventTypes::EVENT_CHAT_PARTNER) &&
                !pPed->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_COMPLEX_BE_IN_COUPLE) &&
                !pOtherPed->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_COMPLEX_BE_IN_COUPLE) &&
                WillChat(*pPed, *pOtherPed))
            {
                const CVector &vOtherPedPos = pOtherPed->GetPosition();
                CVector vDiff;
                vDiff.FromSubtract(vOtherPedPos, vPedPos);
                if (vDiff.MagnitudeSqr() < ms_fChatRange * ms_fChatRange &&
                    DotProduct(vDiff, pPed->GetMatrix().GetForward()) > 0.0f &&
                    DotProduct(vDiff, pOtherPed->GetMatrix().GetForward()) < 0.0f &&
                    CWorld::GetIsLineOfSightClear(vPedPos, vOtherPedPos, true, false, false, true, false, false, false))
                {
                    CEventChatPartner event(true, pOtherPed);
                    pPed->GetPedIntelligence()->AddEvent(event, false);
                    CEventChatPartner eventOther(false, pPed);
                    pOtherPed->GetPedIntelligence()->AddEvent(eventOther, false);
                    SetNextMinScanTime(pPed);
                    SetNextMinScanTime(pOtherPed);
                    return true;
                }
            }
        }
    }
    return false;
}

bool CTaskComplexWanderStandard::LookForGangMembers(CPed *pPed)
{
    if (CPedGroups::GetPedsGroup(pPed))
        return false;
    CVector vTargetPos;
    ComputeTargetPos(pPed, vTargetPos, m_NextNode);
    const CVector &vPedPos = pPed->GetPosition();
    CEntity **ppEntitiesInRange = pPed->GetPedIntelligence()->GetNearbyPeds();
    const int N = 16;
    int i = 0;
    while (i < N)
    {
        CEntity *pEntity = ppEntitiesInRange[i];
        i++;
        if (pEntity)
        {
            CPed *pOtherPed = (CPed *)pEntity;
            CVector v1;
            v1.FromSubtract(vPedPos, vTargetPos);
            CVector v2;
            v2.FromSubtract(pOtherPed->GetPosition(), vTargetPos);
            if (DotProduct(v1, v2) > 0.0f)
            {
                const float f2 = v2.MagnitudeSqr();
                if (f2 < 5.0f * 5.0f)
                {
                    CPedGroup *pOtherPedGroup = CPedGroups::GetPedsGroup(pOtherPed);
                    if (pOtherPedGroup && pOtherPedGroup->GetGroupMembership()->CountMembersExcludingLeader() > 0)
                    {
                        CEventAcquaintancePedDislike event(pOtherPed);
                        event.SetResponseTaskType(CTaskTypes::TASK_SMART_FLEE_ENTITY_WALKING);
                        pPed->GetPedIntelligence()->AddEvent(event, false);
                        SetNextMinScanTime(pPed);
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool CTaskComplexWanderStandard::WillChat(const CPed &ped, const CPed &otherPed) const
{
    if (ped.GetPedType() == PEDTYPE_CRIMINAL || otherPed.GetPedType() == PEDTYPE_CRIMINAL)
        return false;
    if (ped.GetPedType() == PEDTYPE_COP || otherPed.GetPedType() == PEDTYPE_COP)
        return false;

    if (ped.IsPlayer() || otherPed.IsPlayer())
        return false;
    if (CPedType::IsGangType(ped.GetPedType()) || CPedType::IsGangType(otherPed.GetPedType()))
        return false;
    return CPedIntelligence::AreFriends(ped, otherPed);
}

void CTaskComplexWanderStandard::SetNextMinScanTime(CPed *pPed)
{
    CTask *pTaskActive = pPed->GetPedIntelligence()->GetTaskActive();
    if (pTaskActive && pTaskActive->GetTaskType() == GetTaskType())
    {
        CTaskComplexWander *pTaskWander = (CTaskComplexWander *)pTaskActive;
        if (pTaskWander->GetWanderType() == GetWanderType())
        {
            CTaskComplexWanderStandard *p = (CTaskComplexWanderStandard *)pPed->GetPedIntelligence()->GetTaskActive();
            p->m_iMinNextScanTime = CTimer::GetTimeInMilliseconds() + ms_iScanFreeTime;
        }
    }
}

bool CTaskComplexWanderStandard::LookForSexyCars(CPed *pPed)
{
    const CVector &vPedPos = pPed->GetPosition();
    CEntity **ppEntitiesInRange = pPed->GetPedIntelligence()->GetNearbyVehicles();
    const int N = 16;
    int i = 0;
    while (i < N)
    {
        CEntity *pEntity = ppEntitiesInRange[i];
        i++;
        if (pEntity && pEntity != pPed->m_pMyVehicle)
        {
            CVehicle *pVehicle = (CVehicle *)pEntity;
            // an expensive car in good shape
            if (pVehicle->pHandling->nMonetaryValue > 40000 && pVehicle->m_nHealth > 500.0f)
            {
                CVector vDiff;
                const CVector &vVehiclePos = pVehicle->GetPosition();
                vDiff.FromSubtract(vVehiclePos, vPedPos);
                if (vDiff.MagnitudeSqr() < ms_fSexyVehicleRange * ms_fSexyVehicleRange &&
                    DotProduct(vDiff, pPed->GetMatrix().GetForward()) > 0.0f &&
                    CWorld::GetIsLineOfSightClear(vPedPos, vVehiclePos, true, false, false, true, false, false, false))
                {
                    CEventSexyVehicle event(pVehicle);
                    pPed->GetPedIntelligence()->AddEvent(event, false);
                    SetNextMinScanTime(pPed);
                    return true;
                }
            }
        }
    }
    return false;
}

void CTaskComplexWanderStandard::SetNextScanTime(int32 time)
{
    m_iMinNextScanTime = time;
}

const int CTaskComplexWanderCop::ms_iScanPeriod = 50;
const float CTaskComplexWanderCop::ms_fCriminalRange = 30.0f;
const float CTaskComplexWanderCop::ms_fHasslePedRange = 10.0f;
const float CTaskComplexWanderCop::ms_fCrimeDetectionRange = 20.0f;
const int CTaskComplexWanderCop::ms_iCriminalScanFreeTime = 30000;
const int CTaskComplexWanderCop::ms_iHasslePedFreeTime = 30000;

bool CTaskComplexWanderCop::ShouldPursuePlayer(CPed *pPed) const
{
    return FindPlayerWanted(-1)->m_WantedLevel > 0 &&
           !(m_pSubTask && m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_POLICE_PURSUIT) &&
           FindPlayerWanted(-1)->CanCopJoinPursuit((CCopPed *)pPed);
}

CTask *CTaskComplexWanderCop::CreateFirstSubTask(CPed *pPed)
{
    if (pPed->GetPedType() != PEDTYPE_COP)
        return CTaskComplexWander::CreateFirstSubTask(pPed);
    else if (((CCopPed *)pPed)->m_bRoadBlockCop)
        return new CTaskSimpleStandStill(100000, true, false, 8.0f);
    else if (ShouldPursuePlayer(pPed))
        return new CTaskComplexPolicePursuit;
    else if (m_pTaskToPerform)
        return m_pTaskToPerform->Clone();
    else
        return CTaskComplexWander::CreateFirstSubTask(pPed);
}

CTask *CTaskComplexWanderCop::CreateNextSubTask(CPed *pPed)
{
    if (pPed->GetPedType() != PEDTYPE_COP)
        return CTaskComplexWander::CreateNextSubTask(pPed);
    if (((CCopPed *)pPed)->m_bRoadBlockCop)
        return NULL;
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_POLICE_PURSUIT)
    {
        m_pursuitWaitTimer.Set(CTimer::GetTimeInMilliseconds(), 3000);
        if (m_pTaskToPerform)
            return m_pTaskToPerform->Clone();
        return CTaskComplexWander::CreateFirstSubTask(pPed);
    }
    if (m_pTaskToPerform && m_pSubTask->GetTaskType() == m_pTaskToPerform->GetTaskType())
        return NULL;
    if (m_pTaskToPerform)
        return m_pTaskToPerform->Clone();
    return CTaskComplexWander::CreateNextSubTask(pPed);
}

CTask *CTaskComplexWanderCop::ControlSubTask(CPed *pPed)
{
    CTask *pReturnTask = m_pSubTask;
    if (pPed->GetPedType() != PEDTYPE_COP)
        return CTaskComplexWander::ControlSubTask(pPed);
    if (ShouldPursuePlayer(pPed))
    {
        if (!m_pursuitWaitTimer.IsSet() || m_pursuitWaitTimer.IsOutOfTime())
        {
            if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                return new CTaskComplexPolicePursuit;
        }
    }
    else
    {
        if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_POLICE_PURSUIT)
            return m_pSubTask;
        if (!m_pTaskToPerform)
            return CTaskComplexWander::ControlSubTask(pPed);
    }
    return pReturnTask;
}

void CTaskComplexWanderCop::ScanForStuff(CPed *pPed)
{
    if (!m_timer.IsSet())
        m_timer.Set(CTimer::GetTimeInMilliseconds(), ms_iScanPeriod);
    if (m_pSubTask->GetTaskType() != CTaskTypes::TASK_COMPLEX_POLICE_PURSUIT && m_timer.IsOutOfTime())
    {
        m_timer.AddTime(ms_iScanPeriod);
        if (CTimer::GetTimeInMilliseconds() >= (uint32)m_iMinNextCrimeScanTime)
        {
            LookForCarAlarms(pPed);
            LookForStolenCopCars(pPed);
        }
        if (CTimer::GetTimeInMilliseconds() >= (uint32)m_iMinNextCriminalScanTime)
            LookForCriminals(pPed);
    }
}

void CTaskComplexWanderCop::LookForCarAlarms(CPed *pPed)
{
    if (FindPlayerVehicle(-1, false) && FindPlayerVehicle(-1, false)->GetBaseVehicleType() == VEHICLE_TYPE_CAR &&
        FindPlayerVehicle(-1, false)->IsAlarmActivated())
    {
        CVector vDiff;
        vDiff.FromSubtract(FindPlayerVehicle(-1, false)->GetPosition(), pPed->GetPosition());
        if (vDiff.MagnitudeSqr() < ms_fCrimeDetectionRange * ms_fCrimeDetectionRange)
            FindPlayerPed(-1)->SetWantedLevelNoDrop(1);
    }
}

void CTaskComplexWanderCop::LookForStolenCopCars(CPed *pPed)
{
    if (FindPlayerPed(-1)->GetWantedLevel() == 0 && FindPlayerPed(-1)->m_pMyVehicle &&
        FindPlayerPed(-1)->m_pMyVehicle->GetIsLawEnforcer())
        FindPlayerPed(-1)->SetWantedLevelNoDrop(1);
}

bool CTaskComplexWanderCop::LookForCriminals(CPed *pPed)
{
    const CVector &vPedPos = pPed->GetPosition();
    CEntity **ppEntitiesInRange = pPed->GetPedIntelligence()->GetNearbyPeds();
    const int N = 16;
    int i = 0;
    while (i < N)
    {
        CEntity *pEntity = ppEntitiesInRange[i];
        i++;
        if (pEntity)
        {
            CPed *pOtherPed = (CPed *)pEntity;
            // the last ped chased is skipped only if it's a criminal: a gang member can be chased again
            if ((CPedType::IsGangType(pOtherPed->GetPedType()) ||
                 (pOtherPed->GetPedType() == PEDTYPE_CRIMINAL && pOtherPed != m_pLastPed)) &&
                pOtherPed->GetPedIntelligence()->GetTaskActive() &&
                pOtherPed->GetPedIntelligence()->GetTaskActive()->GetTaskType() == GetTaskType())
            {
                CVector vDiff;
                const CVector &vOtherPedPos = pOtherPed->GetPosition();
                vDiff.FromSubtract(vOtherPedPos, vPedPos);
                if (vDiff.MagnitudeSqr() < ms_fHasslePedRange * ms_fHasslePedRange &&
                    DotProduct(vDiff, pPed->GetMatrix().GetForward()) > 0.0f &&
                    CWorld::GetIsLineOfSightClear(vPedPos, vOtherPedPos, true, false, false, true, false, false, false))
                {
                    CEventPedToChase event(pOtherPed);
                    pPed->GetPedIntelligence()->AddEvent(event, false);
                    CEventPedToFlee eventOther(pPed);
                    pOtherPed->GetPedIntelligence()->AddEvent(eventOther, false);
                    m_iMinNextCriminalScanTime = CTimer::GetTimeInMilliseconds() + ms_iHasslePedFreeTime;
                    m_pLastPed = pOtherPed;
                    return true;
                }
            }
        }
    }
    return false;
}

const int CTaskComplexWanderCriminal::ms_iScanPeriod = 50;
const int CTaskComplexWanderCriminal::ms_iStealCarScanFreeTime = 30000;

void CTaskComplexWanderCriminal::ScanForStuff(CPed *pPed)
{
    if (!m_timer.IsSet())
    {
        m_timer.Set(CTimer::GetTimeInMilliseconds(), ms_iScanPeriod);
        m_iMinNextStealCarScanTime =
            CTimer::GetTimeInMilliseconds() + CGeneral::GetRandomNumberInRange(0, ms_iStealCarScanFreeTime);
    }
    if (m_timer.IsOutOfTime())
    {
        m_timer.AddTime(ms_iScanPeriod);
        if (CTimer::GetTimeInMilliseconds() >= (uint32)m_iMinNextStealCarScanTime)
            LookForCarsToSteal(pPed);
    }
}

void CTaskComplexWanderCriminal::LookForCarsToSteal(CPed *pPed)
{
    const CVector &vPedPos = pPed->GetPosition();
    CEntity **ppEntitiesInRange = pPed->GetPedIntelligence()->GetNearbyVehicles();
    const int N = 16;
    int i = 0;
    CVehicle *pClosestVehicle = NULL;
    float fMaxDistanceSquared = FLT_MAX;
    while (i < N)
    {
        CEntity *pEntity = ppEntitiesInRange[i];
        i++;
        if (pEntity)
        {
            CVehicle *pVehicle = (CVehicle *)pEntity;
            if (CCarEnterExit::IsVehicleStealable(*pVehicle, *pPed))
            {
                CVector vDiff;
                vDiff.FromSubtract(pPed->GetPosition(), pVehicle->GetPosition());
                const float fDistanceSquared = vDiff.MagnitudeSqr();
                if (fDistanceSquared < fMaxDistanceSquared)
                {
                    fMaxDistanceSquared = fDistanceSquared;
                    pClosestVehicle = pVehicle;
                }
            }
        }
    }
    if (pClosestVehicle)
    {
        m_iMinNextStealCarScanTime = CTimer::GetTimeInMilliseconds() + ms_iStealCarScanFreeTime;
        if (CGeneral::GetRandomNumberInRange(0.0f, 1.0f) < 0.2f)
        {
            CEventVehicleToSteal event(pClosestVehicle);
            pPed->GetPedIntelligence()->AddEvent(event, false);
        }
    }
}

const uint32 CTaskComplexWanderProstitute::ms_iPunterScanFreq = 2000;

CTaskComplexWanderProstitute::CTaskComplexWanderProstitute(const int iMoveState, const UINT8 iDir,
                                                           const bool bWanderSensibly)
    : CTaskComplexWanderStandard(iMoveState, iDir, bWanderSensibly),
      m_iTimeToNextScanForPunters(0)
{
}

CTask *CTaskComplexWanderProstitute::CreateFirstSubTask(CPed *pPed)
{
    return CTaskComplexWander::CreateFirstSubTask(pPed);
}

void CTaskComplexWanderProstitute::ScanForStuff(CPed *pPed)
{
    CTaskComplexWanderStandard::ScanForStuff(pPed);
    if (CTimer::GetTimeInMilliseconds() > m_iTimeToNextScanForPunters)
    {
        m_iTimeToNextScanForPunters = CTimer::GetTimeInMilliseconds() + ms_iPunterScanFreq;
        CPedIntelligence *pPedAI = pPed->GetPedIntelligence();
        int i;
        CEntity *pEntity;
        CPed *pNearbyPed;
        // no punters while a cop is about
        for (i = 0; i < CEntityScanner::MAX_NUM_ENTITIES; i++)
        {
            pEntity = pPedAI->GetNearbyPeds()[i];
            pNearbyPed = (CPed *)pEntity;
            if (pNearbyPed && pNearbyPed->GetPedType() == PEDTYPE_COP)
                return;
        }
        for (i = 0; i < CEntityScanner::MAX_NUM_ENTITIES; i++)
        {
            pEntity = pPedAI->GetNearbyPeds()[i];
            pNearbyPed = (CPed *)pEntity;
            if (pNearbyPed && pNearbyPed->GetPlayerData() && pNearbyPed->m_pMyVehicle &&
                pNearbyPed->GetPlayerData()->m_pLastProstituteShagged != pPed)
            {
                // the dearer the punter's car, the likelier (a sure thing from 50000 up)
                int32 iRand = CGeneral::GetRandomNumberInRange(0, 50000);
                if (pNearbyPed->m_pMyVehicle->pHandling->nMonetaryValue > (uint32)iRand)
                {
                    float fVelSqr = (pNearbyPed->m_pMyVehicle->GetMoveSpeed() * 50.0f).MagnitudeSqr();
                    if (fVelSqr < CTaskComplexProstituteSolicit::ms_fMaxSolicitSpeedSqr &&
                        CTaskComplexProstituteSolicit::IsTaskValid(pPed, pNearbyPed))
                    {
                        CEventAcquaintancePedRespect event(pNearbyPed);
                        event.SetResponseTaskType(CTaskTypes::TASK_COMPLEX_PROSTITUTE_SOLICIT);
                        pPedAI->AddEvent(event, false);
                    }
                }
            }
        }
    }
}

CTaskComplexGoToAttractor::CTaskComplexGoToAttractor(CPedAttractor *pAttractor, const CVector &vAttractPos,
                                                     const float fAttractHeading, const float fAttractTime,
                                                     const int iSlot, const int iMoveState)
    : CTaskComplex(),
      m_pAttractor(pAttractor),
      m_vAttractPos(vAttractPos),
      m_fAttractHeading(fAttractHeading),
      m_fAttractTime(fAttractTime),
      m_iSlot(iSlot),
      m_iMoveState(iMoveState)
{
}

int CTaskComplexGoToAttractor::GetTaskType() const
{
    return CTaskTypes::TASK_COMPLEX_GO_TO_ATTRACTOR;
}

CTaskComplexGoToAttractor::~CTaskComplexGoToAttractor()
{
}

bool CTaskComplexGoToAttractor::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    const bool b = m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
    return b;
}

CTask *CTaskComplexGoToAttractor::CreateNextSubTask(CPed *pPed)
{
    GetPedAttractorManager()->BroadcastArrival(pPed, m_pAttractor);
    if (pPed->m_nPedFlags.bUseAttractorInstantly)
    {
        if (m_pAttractor->GetHeadOfQueue() != pPed)
            pPed->m_nPedFlags.bUseAttractorInstantly = false;
    }
    return NULL;
}

CTask *CTaskComplexGoToAttractor::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

CTask *CTaskComplexGoToAttractor::Clone() const
{
    return new CTaskComplexGoToAttractor(m_pAttractor, m_vAttractPos, m_fAttractHeading, m_fAttractTime, m_iSlot,
                                         m_iMoveState);
}

CTask *CTaskComplexGoToAttractor::CreateFirstSubTask(CPed *pPed)
{
    // peds run to a shelter (it's raining)
    eMoveState moveState = (eMoveState)m_iMoveState;
    if (m_pAttractor->GetType() == QT_SHELTER)
        moveState = PEDMOVE_RUN;
    if (pPed->m_nPedFlags.bUseAttractorInstantly)
    {
        CPedPlacement::FindZCoorForPed(&m_vAttractPos);
        pPed->SetPosition(m_vAttractPos);
        pPed->SetDesiredHeading(m_fAttractHeading);
        pPed->SetCurrentHeading(m_fAttractHeading);
        return new CTaskSimpleStandStill(0, false, false, 8.0f);
    }
    CTaskComplexSequence *pSeq = new CTaskComplexSequence;
    pSeq->AddTask(new CTaskComplexGoToPointAndStandStill(
        moveState, m_vAttractPos, CTaskComplexGoToPointAndStandStill::ms_fTargetRadius,
        CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance, false, false));
    pSeq->AddTask(new CTaskSimpleSlideToCoord(m_vAttractPos, m_fAttractHeading, 0.5f));
    return pSeq;
}

const float CTaskComplexGoToPointAnyMeans::ms_fTargetRadius = 0.5f;
const float CTaskComplexGoToPointAnyMeans::ms_fOnFootDistance = 50.0f;

CTaskComplexGoToPointAnyMeans::CTaskComplexGoToPointAnyMeans(const int iMoveState, const CVector &vTarget,
                                                             const float fTargetRadius, const int iDesiredCarModel)
    : CTaskComplex(),
      m_vTarget(vTarget),
      m_iMoveState(iMoveState),
      m_fTargetRadius(fTargetRadius),
      m_pTargetVehicle(NULL),
      m_iDesiredCarModel(iDesiredCarModel),
      m_forceMakeCarTimer()
{
}

CTaskComplexGoToPointAnyMeans::CTaskComplexGoToPointAnyMeans(const int iMoveState, const CVector &vTarget,
                                                             CVehicle *pTargetVehicle, const float fTargetRadius,
                                                             const int iDesiredCarModel)
    : CTaskComplex(),
      m_vTarget(vTarget),
      m_iMoveState(iMoveState),
      m_fTargetRadius(fTargetRadius),
      m_pTargetVehicle(pTargetVehicle),
      m_iDesiredCarModel(iDesiredCarModel),
      m_forceMakeCarTimer()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskComplexGoToPointAnyMeans::~CTaskComplexGoToPointAnyMeans()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
}

CTask *CTaskComplexGoToPointAnyMeans::CreateSubTask(const int iTaskType, CPed *pPed) const
{
    CTask *pSubTask = NULL;
    switch (iTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE:
        pSubTask = new CTaskComplexFollowNodeRoute(
            m_iMoveState, m_vTarget, m_fTargetRadius, CTaskComplexFollowNodeRoute::ms_fSlowDownDistance,
            CTaskComplexFollowNodeRoute::ms_fFollowNodeThresholdHeightChange, false, -1, true);
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER:
        pSubTask = new CTaskComplexEnterCarAsDriver(m_pTargetVehicle);
        break;
    case CTaskTypes::TASK_COMPLEX_CAR_DRIVE_TO_POINT:
        pSubTask = new CTaskComplexDriveToPoint(m_pTargetVehicle, m_vTarget, -1.0f, 0, -1, -1.0f, 0);
        break;
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        pSubTask = new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, true, false);
        break;
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        pSubTask = new CTaskComplexGoToPointAndStandStill(m_iMoveState, m_vTarget, m_fTargetRadius,
                                                          CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance,
                                                          false, false);
        break;
    case CTaskTypes::TASK_SIMPLE_CREATE_CAR_AND_GET_IN:
        pSubTask = new CTaskSimpleCreateCarAndGetIn(pPed->GetPosition(), m_iDesiredCarModel);
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexGoToPointAnyMeans::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_FINISHED:
        pNextSubTask = NULL;
        break;
    case CTaskTypes::TASK_SIMPLE_CREATE_CAR_AND_GET_IN:
        if (pPed->m_nPedFlags.bInVehicle)
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_CAR_DRIVE_TO_POINT, pPed);
        else
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER:
        if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_CAR_DRIVE_TO_POINT, pPed);
        else
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_CAR_DRIVE_TO_POINT:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR, pPed);
        break;
    }
    return pNextSubTask;
}

// a target vehicle: drive it there (getting in first); else drive the car the ped is driving, or walk
CTask *CTaskComplexGoToPointAnyMeans::CreateFirstSubTask(CPed *pPed)
{
    if (m_pTargetVehicle)
    {
        if (pPed->m_pMyVehicle && pPed->m_nPedFlags.bInVehicle)
            return CreateSubTask(CTaskTypes::TASK_COMPLEX_CAR_DRIVE_TO_POINT, pPed);
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER, pPed);
    }
    else if (pPed->m_pMyVehicle && pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle->IsDriver(pPed))
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_CAR_DRIVE_TO_POINT, pPed);
    else
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE, pPed);
}

CTask *CTaskComplexGoToPointAnyMeans::ControlSubTask(CPed *pPed)
{
    CTask *pReturnTask = m_pSubTask;
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE)
    {
        // a ped told to use a car model gets one made for it after 3 seconds on foot
        if (m_iDesiredCarModel != -1 && !m_forceMakeCarTimer.IsSet())
            m_forceMakeCarTimer.Set(CTimer::GetTimeInMilliseconds(), 3000);
        // the original tests m_bIsActive twice here (test al, al / je twice), where Android has IsOutOfTime alone
        if (m_forceMakeCarTimer.IsSet() && m_forceMakeCarTimer.IsOutOfTime())
        {
            pReturnTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CREATE_CAR_AND_GET_IN, pPed);
            m_forceMakeCarTimer.Set(CTimer::GetTimeInMilliseconds(), 3000);
        }
        else
        {
            // too far to walk: steal the nearest car
            CVector vDiff;
            vDiff.FromSubtract(pPed->GetPosition(), m_vTarget);
            const float fDistSqr = vDiff.MagnitudeSqr();
            if (fDistSqr > ms_fOnFootDistance * ms_fOnFootDistance)
            {
                CVehicle *pNearestVehicle = pPed->GetPedIntelligence()->GetClosestVehicleInRange();
                if (pNearestVehicle && pNearestVehicle != m_pTargetVehicle &&
                    CCarEnterExit::IsVehicleStealable(*pNearestVehicle, *pPed))
                {
                    m_pTargetVehicle = pNearestVehicle;
                    pReturnTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER, pPed);
                    m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
                }
            }
        }
    }
    return pReturnTask;
}

CTaskComplexTurnToFaceEntityOrCoord::CTaskComplexTurnToFaceEntityOrCoord(CEntity *pEntity,
                                                                         const float fHeadingChangeRateFrac,
                                                                         const float fHeadingTolerance)
    : CTaskComplex(),
      m_pEntity(pEntity),
      m_bFacingEntity(true)
{
    if (m_pEntity)
        m_pEntity->RegisterReference(&m_pEntity);
    m_fHeadingChangeRateFrac = fHeadingChangeRateFrac;
    m_fHeadingTolerance = fHeadingTolerance;
}

CTaskComplexTurnToFaceEntityOrCoord::CTaskComplexTurnToFaceEntityOrCoord(const CVector &vTarget,
                                                                         const float fHeadingChangeRateFrac,
                                                                         const float fHeadingTolerance)
    : CTaskComplex(),
      m_pEntity(NULL),
      m_bFacingEntity(false),
      m_vTarget(vTarget),
      m_fHeadingChangeRateFrac(fHeadingChangeRateFrac),
      m_fHeadingTolerance(fHeadingTolerance)
{
}

CTaskComplexTurnToFaceEntityOrCoord::~CTaskComplexTurnToFaceEntityOrCoord()
{
    if (m_pEntity)
        m_pEntity->CleanUpOldReference(&m_pEntity);
}

CTask *CTaskComplexTurnToFaceEntityOrCoord::CreateNextSubTask(CPed *pPed)
{
    return NULL;
}

CTask *CTaskComplexTurnToFaceEntityOrCoord::CreateFirstSubTask(CPed *pPed)
{
    if (m_bFacingEntity && !m_pEntity)
        return NULL;
    const float fTargetHeading = ComputeTargetHeading(pPed);
    return new CTaskSimpleAchieveHeading(fTargetHeading, m_fHeadingChangeRateFrac, m_fHeadingTolerance);
}

CTask *CTaskComplexTurnToFaceEntityOrCoord::ControlSubTask(CPed *pPed)
{
    if (m_bFacingEntity)
    {
        if (m_pEntity)
        {
            const float fTargetHeading = ComputeTargetHeading(pPed);
            ((CTaskSimpleAchieveHeading *)m_pSubTask)
                ->SetHeading(fTargetHeading, m_fHeadingChangeRateFrac, m_fHeadingTolerance, false);
        }
        else
        {
            // the entity is gone: stop turning
            ((CTaskSimpleAchieveHeading *)m_pSubTask)
                ->SetHeading(pPed->GetCurrentHeading(), m_fHeadingChangeRateFrac, m_fHeadingTolerance, false);
        }
    }
    return m_pSubTask;
}

float CTaskComplexTurnToFaceEntityOrCoord::ComputeTargetHeading(CPed *pPed) const
{
    CVector vTarget;
    if (m_bFacingEntity)
        vTarget = m_pEntity->GetPosition();
    else
        vTarget = m_vTarget;

    CVector vDir;
    vDir.FromSubtract(vTarget, pPed->GetPosition());
    vDir.Normalise();
    const float fTargetHeading = CGeneral::GetRadianAngleBetweenPoints(vDir.x, vDir.y, 0.0f, 0.0f);
    return fTargetHeading;
}

const float CTaskComplexFollowPatrolRoute::ms_fTargetRadius = 0.5f;
const float CTaskComplexFollowPatrolRoute::ms_fSlowDownDistance = 5.0f;
// A copy of CTaskSimpleGoTo::ms_fTargetRadius, set by its own dynamic initialiser (852860), that nothing else reads: its name
// is unknown
float unk_c18db4 = CTaskSimpleGoTo::ms_fTargetRadius;
CPatrolRoute CTaskComplexFollowPatrolRoute::ms_patrolRoute;

CTaskComplexFollowPatrolRoute::CTaskComplexFollowPatrolRoute(const int iMoveState, const CPatrolRoute &route,
                                                             const int iMode, const float fTargetRadius,
                                                             const float fSlowDownDistance)
    : m_iMode(iMode),
      m_iMoveState(iMoveState),
      m_bIsAborting(false)
{
    m_pRoute = new CPatrolRoute;
    SetRoute(route, fTargetRadius, fSlowDownDistance, true);
}

CTaskComplexFollowPatrolRoute::~CTaskComplexFollowPatrolRoute()
{
    if (m_pRoute)
        delete m_pRoute;
}

bool CTaskComplexFollowPatrolRoute::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (ABORT_PRIORITY_LEISURE == iPriority)
        m_pRoute->Clear();

    m_PedPositionWhenAborted = pPed->GetPosition();

    m_bIsAborting = m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
    return m_bIsAborting;
}

void CTaskComplexFollowPatrolRoute::SetRoute(const CPatrolRoute &route, const float fTargetRadius,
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
    }
}

int CTaskComplexFollowPatrolRoute::GetSubTaskType()
{
    int iSubTaskType = CTaskTypes::TASK_NONE;
    if (0 == m_pRoute->GetSize())
    {
        iSubTaskType = CTaskTypes::TASK_FINISHED;
    }
    else if (m_iProgress + 1 < m_pRoute->GetSize())
    {
        iSubTaskType = CTaskTypes::TASK_SIMPLE_GO_TO_POINT;
    }
    else if (m_iProgress + 1 == m_pRoute->GetSize())
    {
        iSubTaskType = CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL;
    }
    else if (m_iProgress == m_pRoute->GetSize())
    {
        m_iRouteTraversals++;
        switch (m_iMode)
        {
        case CTaskComplexFollowPointRoute::TICKET_SINGLE:
            iSubTaskType = CTaskTypes::TASK_FINISHED;
            break;
        case CTaskComplexFollowPointRoute::TICKET_RETURN:
            if (1 == m_iRouteTraversals)
            {
                m_pRoute->Reverse();
                m_iProgress = 0;
                iSubTaskType = GetSubTaskType();
            }
            else
            {
                iSubTaskType = CTaskTypes::TASK_FINISHED;
            }
            break;
        case CTaskComplexFollowPointRoute::TICKET_SEASON:
            m_pRoute->Reverse();
            m_iProgress = 0;
            iSubTaskType = GetSubTaskType();
            break;
        case CTaskComplexFollowPointRoute::TICKET_LOOP:
            m_iProgress = 0;
            iSubTaskType = GetSubTaskType();
            break;
        }
    }
    return iSubTaskType;
}

CTask *CTaskComplexFollowPatrolRoute::CreateSubTask(const int iTaskType)
{
    CTask *p = NULL;
    switch (iTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_NAMED_ANIM:
    {
        const CAnimNameDescriptor &d = m_pRoute->GetAnim(m_iProgress);
        Int32 flags = ABA_FLAG_ISFINISHAUTOREMOVE | ABA_FLAG_ISPARTIAL | ABA_FLAG_CANEXTRACTVELOCITY;
        p = new CTaskSimpleRunNamedAnim(d.GetName(), d.GetGroupName(), flags, 4.0f, -1, false, false, false, false);
        break;
    }
    case CTaskTypes::TASK_SIMPLE_GO_TO_POINT:
        p = new CTaskSimpleGoToPoint(m_iMoveState, m_pRoute->Get(m_iProgress), m_fTargetRadius, false, false);
        break;
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
    {
        // no slowing down at the last point when the route goes on from it (back, or round again)
        float fSlowDownDistance = m_fSlowDownDistance;
        switch (m_iMode)
        {
        case CTaskComplexFollowPointRoute::TICKET_SINGLE:
            break;
        case CTaskComplexFollowPointRoute::TICKET_RETURN:
            if (0 == m_iRouteTraversals)
                fSlowDownDistance = 0.0f;
            break;
        case CTaskComplexFollowPointRoute::TICKET_SEASON:
            fSlowDownDistance = 0.0f;
            break;
        case CTaskComplexFollowPointRoute::TICKET_LOOP:
            fSlowDownDistance = 0.0f;
            break;
        }
        p = new CTaskComplexGoToPointAndStandStill(m_iMoveState, m_pRoute->Get(m_iProgress), m_fTargetRadius,
                                                   fSlowDownDistance, false, false);
        break;
    }
    case CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE:
        if (m_pRoute->GetSize() == 0)
            return NULL;
        else
        {
            if (m_iProgress == m_pRoute->GetSize())
                m_iProgress--;
            CVector pos = m_pRoute->Get(m_iProgress);
            p = new CTaskComplexFollowNodeRoute(m_iMoveState, pos, CTaskComplexFollowNodeRoute::ms_fTargetRadius,
                                                CTaskComplexFollowNodeRoute::ms_fSlowDownDistance,
                                                CTaskComplexFollowNodeRoute::ms_fFollowNodeThresholdHeightChange,
                                                false, -1, true);
        }
        break;
    case CTaskTypes::TASK_NONE:
        p = new CTaskSimpleNone();
        break;
    case CTaskTypes::TASK_FINISHED:
        p = NULL;
        break;
    }
    return p;
}

// IsEmpty() as Android has it: its body tests the strcmp with the constant first (`0 == strcmp`, TaskAnims.h), which
// keeps strcmp's int (sbb eax, eax / sbb eax, -1) here as the original does, and gives its copy (667460)
CTask *CTaskComplexFollowPatrolRoute::CreateNextSubTask(CPed *pPed)
{
    if (CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE == m_pSubTask->GetTaskType())
    {
        const int iSubTaskType = GetSubTaskType();
        return CreateSubTask(iSubTaskType);
    }
    else if (CTaskTypes::TASK_NONE == m_pSubTask->GetTaskType())
    {
        return CreateSubTask(CTaskTypes::TASK_FINISHED);
    }
    else if (CTaskTypes::TASK_SIMPLE_NAMED_ANIM == m_pSubTask->GetTaskType() ||
             m_pRoute->GetAnim(m_iProgress).IsEmpty())
    {
        m_iProgress++;
        const int iSubTaskType = GetSubTaskType();
        return CreateSubTask(iSubTaskType);
    }
    else
    {
        const int iSubTaskType = CTaskTypes::TASK_SIMPLE_NAMED_ANIM;
        return CreateSubTask(iSubTaskType);
    }
}

CTask *CTaskComplexFollowPatrolRoute::CreateFirstSubTask(CPed *pPed)
{
    m_bNewRoute = false;

    if (0 == m_pRoute->GetSize())
        return CreateSubTask(CTaskTypes::TASK_NONE);
    else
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

        // reset before the test, not inside it as Android has it: cl keeps `this` in ebx from the prologue only then
        fMinDist = FLT_MAX;
        if (-1 == iBestProgress)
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

        if (m_bIsAborting)
        {
            m_bIsAborting = false;
            return CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE);
        }
        else
        {
            m_bIsAborting = false;
            const int iSubTaskType = GetSubTaskType();
            return CreateSubTask(iSubTaskType);
        }
    }
}

CTask *CTaskComplexFollowPatrolRoute::ControlSubTask(CPed *pPed)
{
    if (m_bNewRoute || m_bIsAborting)
    {
        m_iProgress = 0;
        return CreateFirstSubTask(pPed);
    }
    return m_pSubTask;
}

// Android's AnimationId value: not added to AnimManager.h's enum, as TaskInterior.cpp's journal explains
const AnimationId ANIM_STD_OPENDOOR = (AnimationId)153;

// the door offsets, in .data rather than folded into literals
float unk_8d2ee0 = 0.75f;
float unk_8d2ee4 = -0.5f;
float unk_8d2ee8 = 2.0f;

CTaskComplexGotoDoorAndOpen::CTaskComplexGotoDoorAndOpen(CObject *pDoor)
    : m_pDoor(pDoor),
      m_bDoor(true),
      m_bOpenedDoor(false),
      m_bDoorWasLocked(false),
      m_bPlayerControlDisabled(false)
{
    if (m_pDoor)
        m_pDoor->RegisterReference((CEntity **)&m_pDoor);
}

CTaskComplexGotoDoorAndOpen::CTaskComplexGotoDoorAndOpen(const CVector &target1, const CVector &target2)
    : m_pDoor(NULL),
      m_target1(target1),
      m_target2(target2),
      m_bDoor(false),
      m_bOpenedDoor(false),
      m_bPlayerControlDisabled(false)
{
}

CTaskComplexGotoDoorAndOpen::~CTaskComplexGotoDoorAndOpen()
{
    if (m_pDoor)
        m_pDoor->CleanUpOldReference((CEntity **)&m_pDoor);
    // PC gives the player's controls back here, which Android doesn't
    if (m_bPlayerControlDisabled)
        CPad::GetPad(0)->EnableControlsPedCode();
}

bool CTaskComplexGotoDoorAndOpen::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (ABORT_PRIORITY_IMMEDIATE == iPriority)
        return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
    return false;
}

CTask *CTaskComplexGotoDoorAndOpen::Clone() const
{
    if (m_bDoor)
        return new CTaskComplexGotoDoorAndOpen(m_pDoor);
    else
        return new CTaskComplexGotoDoorAndOpen(m_target1, m_target2);
}

#ifdef NONMATCHING
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: source: the original loads target1.x into
// eax before computing target2, an instruction this lacks.
// (swp, 2026-11-12) Also tried: gp3b's gen.py with every adjacent swap and every move of a statement within its block
// (up to 8 places), with its other generators: nothing closer.
// (gp3a, 2026-11-12) Also tried: every combination of posn, target1 and target2 (both arms) declared then assigned, and
// statement-level batch variants (adjacent swaps, sinks/hoists, tail-merge shapes, if/else arm swaps, call brackets per
// callee, accessor subsets, 1-7 valued-local probes): none closer.
// 11 bytes long: the original stores the first target into m_target1 only after computing the second, from the same
// stack temporary, and the two branches' stores merge; here each branch's targets get their own temporaries. Writing
// the targets straight into the members, through locals declared before the if, or as conditionals all came out
// further off. (nearmiss3) The tail as `else if (m_bDoor) return NULL;` then the !m_bDoor block takes it from 41 differing
// instructions to 14 and merges the branches' stores; left: the original loads target1.x into eax before working out
// target2, whose x then reuses target1's slot. Targets declared before the if, written straight into m_target2, or
// Android's `vec` copy were further off; the parentheses search found nothing
CTask *CTaskComplexGotoDoorAndOpen::CreateFirstSubTask(CPed *pPed)
{
    if (pPed->IsPlayer())
    {
        CPad::GetPad(0)->DisableControlsPedCode();
        m_bPlayerControlDisabled = true;
    }

    CEventAreaCodes event(pPed);
    GetEventGlobalGroup()->Add(event, false);

    m_timer.Set(CTimer::GetTimeInMilliseconds(), 1000);

    if (m_pDoor)
    {
        CVector posn = m_pDoor->GetPosition();
        CVector right = m_pDoor->GetMatrix().GetRight();
        CVector forward = m_pDoor->GetMatrix().GetForward();
        bool bGoingIn = DotProduct(forward, posn - pPed->GetPosition()) > 0.0f;
        posn += right * unk_8d2ee0;
        if (bGoingIn)
        {
            CVector target1 = posn + forward * unk_8d2ee4;
            CVector target2 = posn + forward * unk_8d2ee8;
            m_target1 = target1;
            m_target2 = target2;
        }
        else
        {
            CVector target1 = posn - forward * unk_8d2ee4;
            CVector target2 = posn - forward * unk_8d2ee8;
            m_target1 = target1;
            m_target2 = target2;
        }

        if (m_pDoor->m_nPhysicalFlags.bInfiniteMassFixed)
        {
            m_bDoorWasLocked = true;
            m_pDoor->m_nPhysicalFlags.bInfiniteMassFixed = false;
            m_pDoor->m_nPhysicalFlags.bInfiniteMass = false;
        }

        CAnimBlendAssociation *pSprint = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_RUNFAST);
        if (pSprint)
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_WALK, 1000.0f);

        CTask *p = new CTaskSimpleGoToPoint(PEDMOVE_WALK, m_target1, 0.35f, false, false);
        return p;
    }
    else if (m_bDoor)
        return NULL;
    m_bOpenedDoor = true;
    CTask *p = new CTaskSimpleGoToPoint(PEDMOVE_WALK, m_target2, 0.5f, false, false);
    return p;
}
#endif

CTask *CTaskComplexGotoDoorAndOpen::CreateNextSubTask(CPed *pPed)
{
    CTask *pTask = NULL;
    if (CTaskTypes::TASK_SIMPLE_GO_TO_POINT == m_pSubTask->GetTaskType())
    {
        if (m_bOpenedDoor)
        {
            if (pPed->IsPlayer())
                CPad::GetPad(0)->DisableControlsPedCode();
            return NULL;
        }
        if (!pPed->GetPedIntelligence()->GetTaskSecondaryPartialAnim())
            pPed->GetPedIntelligence()->AddTaskSecondaryPartialAnim(
                new CTaskSimpleRunAnim(ANIM_STD_PED, ANIM_STD_OPENDOOR, 8.0f, false));
        pTask = new CTaskSimpleGoToPoint(PEDMOVE_WALK, m_target2, 0.2f, false, false);
        m_bOpenedDoor = true;
    }
    return pTask;
}

CTask *CTaskComplexGotoDoorAndOpen::ControlSubTask(CPed *pPed)
{
    if (m_timer.IsOutOfTime() || (!m_pDoor && m_bDoor))
    {
        if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
        {
            if (pPed->IsPlayer())
                CPad::GetPad(0)->DisableControlsPedCode();
            return NULL;
        }
    }
    return m_pSubTask;
}

CTask *CTaskComplexUseEntryExit::CreateFirstSubTask(CPed *pPed)
{
    CVector eeCentre;
    m_pEE->rect.GetCentre(eeCentre.x, eeCentre.y);
    eeCentre.z = m_pEE->pz;
    CTask *p = new CTaskSimpleGoToPoint(PEDMOVE_RUN, eeCentre, 0.5f, false, false);
    return p;
}

CTask *CTaskComplexUseEntryExit::CreateNextSubTask(CPed *pPed)
{
    if (!m_bUsingEntryExit)
    {
        m_bUsingEntryExit = true;
        if (m_pEE->pLink)
            m_pSpawnEE = m_pEE->pLink;
        else
            m_pSpawnEE = m_pEE;
        CEntity *pDoor = CEntryExitManager::FindNearestDoor(*m_pEE, 10.0f);
        if (pDoor)
            return new CTaskComplexGotoDoorAndOpen((CObject *)pDoor);
        UseEntryExit(pPed);
    }
    else
    {
        UseEntryExit(pPed);
    }
    return NULL;
}

CTask *CTaskComplexUseEntryExit::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

bool CTaskComplexUseEntryExit::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (ABORT_PRIORITY_IMMEDIATE == iPriority)
        return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
    return false;
}

void CTaskComplexUseEntryExit::UseEntryExit(CPed *pPed)
{
    CVector spawn(m_pSpawnEE->spawnx, m_pSpawnEE->spawny, m_pSpawnEE->spawnz);
    pPed->SetAreaCode(m_pSpawnEE->areacode);
    pPed->m_pLastEntryExit = m_pEE;
    pPed->Teleport(spawn, false);
    pPed->m_fDesiredHeading = pPed->m_fCurrentHeading = m_pSpawnEE->spawnrot * (PI / 180.0f);
    CWorld::Remove(pPed);
    pPed->m_nFlags.bIsStaticWaitingForCollision = true;
    CWorld::Add(pPed);
}

const float CTaskSimpleSlideToCoord::ms_fPosAccuracy = 0.05f;
const float CTaskSimpleSlideToCoord::ms_fHeadingAccuracy = 0.1f;

CTaskSimpleSlideToCoord::CTaskSimpleSlideToCoord(const CVector &vPos, const float fHeading, const float fSpeed)
    : m_vPos(vPos),
      m_fHeading(fHeading),
      m_fSpeed(fSpeed),
      m_bFirstTime(true),
      m_bRunningAnim(false)
{
}

CTaskSimpleSlideToCoord::CTaskSimpleSlideToCoord(const CVector &vPos, const float fHeading, const float fSpeed,
                                                 const char *pAnimName, const char *pAnimGroupName, const int32 flags,
                                                 const float fBlendDelta, const bool bRunInSequence, const int iTime)
    : CTaskSimpleRunNamedAnim(pAnimName, pAnimGroupName, flags, fBlendDelta, iTime, false, bRunInSequence, false,
                              false),
      m_vPos(vPos),
      m_fHeading(fHeading),
      m_fSpeed(fSpeed),
      m_bFirstTime(true),
      m_bRunningAnim(true),
      m_iTimer(-1)
{
}

CTaskSimpleSlideToCoord::~CTaskSimpleSlideToCoord()
{
}

bool CTaskSimpleSlideToCoord::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    bool b = false;
    if (m_bRunningAnim)
    {
        b = CTaskSimpleAnim::MakeAbortable(pPed, iPriority, pEvent);
        return b;
    }
    return true;
}

// inline in Android's
CTask *CTaskSimpleSlideToCoord::Clone() const
{
    if (m_bRunningAnim)
        return new CTaskSimpleSlideToCoord(m_vPos, m_fHeading, m_fSpeed, m_animName, m_animGroupName, m_flags,
                                           m_fBlendDelta, m_bRunInSequence, m_iTime);
    else
        return new CTaskSimpleSlideToCoord(m_vPos, m_fHeading, m_fSpeed);
}

// inline in Android's
int CTaskSimpleSlideToCoord::GetTaskType() const
{
    return CTaskTypes::TASK_SIMPLE_SLIDE_TO_COORD;
}

bool CTaskSimpleSlideToCoord::ProcessPed(CPed *pPed)
{
    bool bFinishedAnim = true;
    if (m_bRunningAnim)
        bFinishedAnim = CTaskSimpleRunNamedAnim::ProcessPed(pPed);

    if (m_iTimer == -1)
    {
        if (!m_bRunningAnim)
            m_iTimer = CTimer::GetTimeInMilliseconds() + 2000;
        else if (bFinishedAnim)
            m_iTimer = CTimer::GetTimeInMilliseconds() + 500;
    }

    if (m_bFirstTime)
    {
        CTaskSimpleStandStill taskStandStill(CTaskSimpleStandStill::ms_iStandStillTime, false, false, 8.0f);
        taskStandStill.ProcessPed(pPed);
        if (pPed->IsPlayer())
            pPed->GetPedIntelligence()->GetTaskDefault()->MakeAbortable(pPed, ABORT_PRIORITY_IMMEDIATE, NULL);
        pPed->SetDesiredHeading(m_fHeading);
        m_bFirstTime = false;
    }

    CVector vDiff;
    vDiff.FromSubtract(pPed->GetPosition(), m_vPos);
    vDiff.z = 0.0f;
    const float f2 = vDiff.MagnitudeSqr();
    if (f2 >= ms_fPosAccuracy * ms_fPosAccuracy)
    {
        CVector w;
        w.FromSubtract(m_vPos, pPed->GetPosition());
        w *= m_fSpeed;
        const float wy = DotProduct(w, pPed->GetMatrix().GetForward());
        const float wx = DotProduct(w, pPed->GetMatrix().GetRight());
        pPed->m_extractedVelocity.x = wx;
        pPed->m_extractedVelocity.y = wy;
    }
    else
    {
        pPed->m_extractedVelocity.x = 0.0f;
        pPed->m_extractedVelocity.y = 0.0f;
    }

    if ((uint32)m_iTimer < CTimer::GetTimeInMilliseconds())
        return true;

    if (bFinishedAnim && f2 < ms_fPosAccuracy * ms_fPosAccuracy)
    {
        float fHeadingDiff = pPed->GetCurrentHeading() - pPed->GetDesireadHeading();
        fHeadingDiff = CGeneral::LimitRadianAngle(fHeadingDiff);
        if (CMaths::Abs(fHeadingDiff) < ms_fHeadingAccuracy)
            return true;
    }

    return false;
}

// CTaskComplexSeekEntity's members, from Android's TaskSeekEntity.h, as script9.cpp has them: this file's copies of
// the CEntitySeekPosCalculatorFixedPos instance (CTaskComplexInvestigateDisturbance's seek task) are the original's
// PC passes these two where Android has literals (2.0f): two constants of 2.0 that sit among this file's template
// data in .rdata (870188, 87018c), which only the instance's own statics fit
template <typename T>
const float CTaskComplexSeekEntity<T>::ms_fSlowDownDistance = 2.0f;
template <typename T>
const float CTaskComplexSeekEntity<T>::ms_fFollowNodeThresholdHeightChange = 2.0f;

template <typename T>
CTaskComplexSeekEntity<T>::CTaskComplexSeekEntity(CEntity *pEntity, const int iMaxSeekTime, const int iPeriod,
                                                  const float fTargetRadius, const float fSlowDownDistance,
                                                  const float fFollowNodeThresholdHeightChange,
                                                  const bool8 bPlayTiredAnim, const bool8 bFaceEntityWhenDone)
    : m_pEntity(pEntity),
      m_iMaxSeekTime(iMaxSeekTime),
      m_iPeriod(iPeriod),
      m_fTargetRadius(fTargetRadius),
      m_fSlowDownDistance(fSlowDownDistance),
      m_fGoToPointDistance(0.0f),
      m_fFollowNodeThresholdHeightChange(fFollowNodeThresholdHeightChange),
      m_bPlayTiredAnim(bPlayTiredAnim),
      m_bFaceEntityWhenDone(bFaceEntityWhenDone),
      m_bAchievedSeekEntity(false),
      m_bTrackingEntity(false)
{
    m_iMoveState = PEDMOVE_RUN;
    if (m_pEntity)
    {
        m_pEntity->RegisterReference(&m_pEntity);
    }
}

template <typename T>
CTaskComplexSeekEntity<T>::~CTaskComplexSeekEntity()
{
    if (m_pEntity)
    {
        m_pEntity->CleanUpOldReference(&m_pEntity);
    }
}

template <typename T>
int CTaskComplexSeekEntity<T>::GetTaskType() const
{
    return CTaskTypes::TASK_COMPLEX_SEEK_ENTITY;
}

template <typename T>
CTask *CTaskComplexSeekEntity<T>::Clone() const
{
    CTask *p = new CTaskComplexSeekEntity<T>(m_pEntity, m_iMaxSeekTime, m_iPeriod, m_fTargetRadius, m_fSlowDownDistance,
                                             m_fFollowNodeThresholdHeightChange, m_bPlayTiredAnim);
    ((CTaskComplexSeekEntity<T> *)p)->m_entitySeekPosCalculator = m_entitySeekPosCalculator;
    ((CTaskComplexSeekEntity<T> *)p)->m_iMoveState = m_iMoveState;
    ((CTaskComplexSeekEntity<T> *)p)->SetTrackingEntity(m_bTrackingEntity);
    ((CTaskComplexSeekEntity<T> *)p)->SetGoToPointDistance(m_fGoToPointDistance);
    ((CTaskComplexSeekEntity<T> *)p)->SetMaximumMoveState(m_iMoveState);
    return p;
}

template <typename T>
bool CTaskComplexSeekEntity<T>::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_LEISURE)
    {
        m_iMaxSeekTime = -1;
        m_seekTimer.Set(CTimer::GetTimeInMilliseconds(), m_iMaxSeekTime);
    }
    bool bAbort = m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
    if (bAbort)
    {
        m_scanTimer.Set(CTimer::GetTimeInMilliseconds(), 0);
    }
    return bAbort;
}

template <typename T>
CTask *CTaskComplexSeekEntity<T>::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = NULL;
    if (m_pEntity == NULL)
    {
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
    }
    else
    {
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
            if (pPed->m_nPedFlags.bInVehicle)
                pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            else
                pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED, pPed);
            break;
        case CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE:
        case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        {
            CVector vSeekPos = ComputeSeekPos(pPed);
            CVector vDiff;
            vDiff.FromSubtract(pPed->GetPosition(), vSeekPos);
            vDiff.z = 0.0f;
            const float fDistSqr = vDiff.MagnitudeSqr();
            if (fDistSqr > m_fTargetRadius * m_fTargetRadius)
            {
                if (m_fGoToPointDistance != 0.0f)
                {
                    if (fDistSqr > m_fGoToPointDistance * m_fGoToPointDistance)
                        pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE, pPed);
                    else
                        pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL, pPed);
                }
                else
                    pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE, pPed);
            }
            else
            {
                if (m_bFaceEntityWhenDone)
                {
                    m_bAchievedSeekEntity = true;
                    pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY, pPed);
                }
                else
                {
                    m_bAchievedSeekEntity = true;
                    pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
                }
            }
            break;
        }
        case CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY:
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        case CTaskTypes::TASK_COMPLEX_SEQUENCE:
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        case CTaskTypes::TASK_SIMPLE_TIRED:
        {
            {
                CTaskSimpleStandStill standStill(-1, false, false, 8.0f);
                standStill.ProcessPed(pPed);
            }
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        }
        case CTaskTypes::TASK_SIMPLE_STAND_STILL:
            if (pPed->m_pAttachToEntity)
            {
                pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_STILL, pPed);
            }
            else
            {
                pNextSubTask = CreateFirstSubTask(pPed);
            }
            break;
        case CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED:
            pNextSubTask = CreateFirstSubTask(pPed);
            break;
        }
    }
    return pNextSubTask;
}

template <typename T>
CTask *CTaskComplexSeekEntity<T>::CreateFirstSubTask(CPed *pPed)
{
    CTask *pFirstSubTask;
    m_scanTimer.Set(CTimer::GetTimeInMilliseconds(), m_iPeriod);
    if (m_iMaxSeekTime != -1)
        m_seekTimer.Set(CTimer::GetTimeInMilliseconds(), m_iMaxSeekTime);
    if (m_pEntity == NULL)
    {
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_TIRED, pPed);
    }
    else if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
    {
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR, pPed);
    }
    else
    {
        CVector vSeekPos = ComputeSeekPos(pPed);
        CVector vecDiff;
        vecDiff.FromSubtract(pPed->GetPosition(), vSeekPos);
        vecDiff.z = 0.0f;
        const float f2 = vecDiff.MagnitudeSqr();
        if (f2 < m_fTargetRadius * m_fTargetRadius)
        {
            m_bAchievedSeekEntity = true;
            pPed->SetMoveState(PEDMOVE_STILL);
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEQUENCE, pPed);
        }
        else if (m_fGoToPointDistance != 0.0f)
        {
            if (f2 > m_fGoToPointDistance * m_fGoToPointDistance)
                pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE, pPed);
            else
                pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL, pPed);
        }
        else
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE, pPed);
    }
    return pFirstSubTask;
}

// Matches with cl 13 and with VC10 against Steam's 69e480 once the in-water test sets pBoatStandingOn to NULL again
// rather than skipping the search (du4): the same in TaskGangs.cpp's copy. It's also what calls ComputeSeekPos out of
// line (673ba0). The original differs from Android's in that, in testing the bools without == true, checking
// m_pAttachToEntity before pBoatStandingOn, and creating TASK_FINISHED's (NULL) subtask where Android sets NULL
template <typename T>
CTask *CTaskComplexSeekEntity<T>::ControlSubTask(CPed *pPed)
{
    CTask *pReturnTask = m_pSubTask;
    if (m_pEntity && m_pEntity->GetIsTypePed())
    {
        CVehicle *pBoatStandingOn = NULL;
        CPed *pTargetPed = (CPed *)m_pEntity;
        if (CPedGroups::AreInSameGroup(pPed, pTargetPed))
        {
            if (pTargetPed->m_nPhysicalFlags.bIsInWater)
                pBoatStandingOn = NULL;
            else
            {
                if (pTargetPed->m_pGroundPhysical && pTargetPed->m_pGroundPhysical->GetIsTypeVehicle() &&
                    (pPed->m_pGroundPhysical == pTargetPed->m_pGroundPhysical ||
                     pPed->m_pEntityStandingOn == pTargetPed->m_pGroundPhysical))
                {
                    CVehicle *pVehicleStandingOn = (CVehicle *)pTargetPed->m_pGroundPhysical;

                    if (pVehicleStandingOn->GetBaseVehicleType() == VEHICLE_TYPE_BOAT)
                    {
                        pBoatStandingOn = pVehicleStandingOn;
                    }
                }
                else if (pTargetPed->m_pEntityStandingOn && pTargetPed->m_pEntityStandingOn->GetIsTypeVehicle() &&
                         (pPed->m_pGroundPhysical == pTargetPed->m_pEntityStandingOn ||
                          pPed->m_pEntityStandingOn == pTargetPed->m_pEntityStandingOn))
                {
                    CVehicle *pVehicleStandingOn = (CVehicle *)pTargetPed->m_pEntityStandingOn;

                    if (pVehicleStandingOn->GetBaseVehicleType() == VEHICLE_TYPE_BOAT)
                    {
                        pBoatStandingOn = pVehicleStandingOn;
                    }
                }
            }
            if (pPed->m_pAttachToEntity && pBoatStandingOn == NULL)
            {
                pPed->DettachPedFromEntity();
            }
            else if (pPed->m_pAttachToEntity == NULL && pBoatStandingOn &&
                     m_pSubTask->GetTaskType() != CTaskTypes::TASK_SIMPLE_STAND_STILL &&
                     m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            {
                CVector v1;
                v1.FromSubtract(pBoatStandingOn->GetPosition(), pPed->GetPosition());
                CVector v1Norm = v1;
                v1Norm.Normalise();
                v1 -= v1Norm * 0.25f;
                v1.FromSubtract(pBoatStandingOn->GetPosition(), v1);
                CVector v2 = v1;
                if (CPedPlacement::FindZCoorForPed(&v2))
                {
                    v1 = v2;
                }
                v1.FromSubtract(v1, pBoatStandingOn->GetPosition());
                CMatrix matInverse;
                Invert(pBoatStandingOn->GetMatrix(), matInverse);
                CVector vPos;
                vPos.FromMultiply3X3(matInverse, v1);
                float fDesiredHeading = CGeneral::GetRadianAngleBetweenPoints(v1Norm.x, v1Norm.y, 0.0f, 0.0f);
                fDesiredHeading = CGeneral::LimitRadianAngle(fDesiredHeading);
                pPed->AttachPedToEntity(pBoatStandingOn, vPos, fDesiredHeading, 0.2f,
                                        pPed->GetWeapon()->GetWeaponType());
                return CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_STILL, pPed);
            }
        }
    }

    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE ||
        m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL)
    {
        if (m_pEntity == NULL)
        {
            if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                pReturnTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        }
        else if (m_seekTimer.IsSet() && m_seekTimer.IsOutOfTime())
        {
            if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            {
                if (m_bPlayTiredAnim)
                    pReturnTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_TIRED, pPed);
                else
                    pReturnTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            }
        }
        else if (m_scanTimer.IsOutOfTime())
        {
            m_scanTimer.Set(CTimer::GetTimeInMilliseconds(), m_iPeriod);
            CVector vSeekPos = ComputeSeekPos(pPed);
            CVector vecDiff;
            vecDiff.FromSubtract(pPed->GetPosition(), vSeekPos);
            vecDiff.z = 0.0f;
            const float f2 = vecDiff.MagnitudeSqr();
            if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE)
            {
                if (m_fGoToPointDistance != 0.0f && f2 < (m_fGoToPointDistance - 1.0f) * (m_fGoToPointDistance - 1.0f))
                {
                    if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                        return CreateSubTask(CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL, pPed);
                }
                else
                {
                    CTaskComplexFollowNodeRoute *p = (CTaskComplexFollowNodeRoute *)m_pSubTask;
                    p->SetTarget(pPed, vSeekPos, m_fTargetRadius, m_fSlowDownDistance,
                                 m_fFollowNodeThresholdHeightChange, false);
                }
            }
            else if (!((CTaskComplexGoToPointAndStandStill *)m_pSubTask)->WasTaskSuccessful())
            {
                if (m_fGoToPointDistance != 0.0f && f2 > (m_fGoToPointDistance + 1.0f) * (m_fGoToPointDistance + 1.0f))
                {
                    if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                        return CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE, pPed);
                }
                else
                {
                    CTaskComplexGoToPointAndStandStill *p = (CTaskComplexGoToPointAndStandStill *)m_pSubTask;
                    p->SetTarget(vSeekPos, m_fTargetRadius, m_fSlowDownDistance);
                }
            }
            pReturnTask = m_pSubTask;
        }
    }

    if (m_pEntity && m_pEntity->GetIsTypePed() && ((CPed *)m_pEntity)->IsPlayer() &&
        CPedGroups::ms_groups[FindPlayerPed(-1)->GetPlayerData()->m_PlayerGroup].GetGroupMembership()->IsMember(
            pPed) &&
        (pPed->GetMoveState() == PEDMOVE_JOG || pPed->GetMoveState() == PEDMOVE_RUN ||
         pPed->GetMoveState() == PEDMOVE_SPRINT) &&
        ((CTimer::m_FrameCounter + pPed->RandomSeed) & 0x3FFF) == 0)
    {
        pPed->Say(CONTEXT_GLOBAL_FOLLOW_CONSTANT, 0, 1.0f, false, false, false);
    }
    return pReturnTask;
}

template <typename T>
CTask *CTaskComplexSeekEntity<T>::CreateSubTask(const int iSubTaskType, CPed *pPed) const
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        pSubTask = new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, true, false);
        break;
    case CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE:
        pSubTask =
            new CTaskComplexFollowNodeRoute(m_iMoveState, ComputeSeekPos(pPed), m_fTargetRadius, m_fSlowDownDistance,
                                            m_fFollowNodeThresholdHeightChange, false, -1, true);
        break;
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        pSubTask = new CTaskComplexGoToPointAndStandStill(m_iMoveState, ComputeSeekPos(pPed), m_fTargetRadius,
                                                          m_fSlowDownDistance, false, false);
        ((CTaskComplexGoToPointAndStandStill *)pSubTask)->SetTrackingEntity(m_bTrackingEntity);
        break;
    case CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY:
        pSubTask =
            new CTaskComplexTurnToFaceEntityOrCoord(m_pEntity, CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                    CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        pSubTask = new CTaskSimpleStandStill(2000, false, false, 8.0f);
        break;
    case CTaskTypes::TASK_COMPLEX_SEQUENCE:
        pSubTask = new CTaskComplexSequence();
        if (m_bFaceEntityWhenDone)
        {
            ((CTaskComplexSequence *)pSubTask)
                ->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(m_pEntity,
                                                                  CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                                  CTaskSimpleAchieveHeading::ms_fHeadingTolerance));
        }
        ((CTaskComplexSequence *)pSubTask)->AddTask(new CTaskSimpleStandStill(100, false, false, 8.0f));
        break;
    case CTaskTypes::TASK_SIMPLE_TIRED:
        pSubTask = new CTaskSimpleTired(1000);
        break;
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED:
        pSubTask = new CTaskSimpleCarDriveTimed(pPed->m_pMyVehicle, 2000);
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

template <typename T>
CVector CTaskComplexSeekEntity<T>::ComputeSeekPos(const CPed *pPed) const
{
    CVector vSeekPos;
    m_entitySeekPosCalculator.ComputeEntitySeekPos(*pPed, *m_pEntity, vSeekPos);
    return vSeekPos;
}

CTaskComplexInvestigateDisturbance::CTaskComplexInvestigateDisturbance(const CVector &vTargetPos,
                                                                       CEntity *pSourceEntity)
    : m_vTargetPos(vTargetPos),
      m_pSourceEntity(pSourceEntity)
{
    if (m_pSourceEntity)
        m_pSourceEntity->RegisterReference(&m_pSourceEntity);
}

// inline in Android's
int CTaskComplexInvestigateDisturbance::GetTaskType() const
{
    return CTaskTypes::TASK_COMPLEX_INVESTIGATE_DISTURBANCE;
}

CTaskComplexInvestigateDisturbance::~CTaskComplexInvestigateDisturbance()
{
    if (m_pSourceEntity)
        m_pSourceEntity->CleanUpOldReference(&m_pSourceEntity);
}

bool CTaskComplexInvestigateDisturbance::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (m_pSubTask)
        return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
    return true;
}

CTask *CTaskComplexInvestigateDisturbance::CreateNextSubTask(CPed *pPed)
{
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        return new CTaskSimpleRunAnim(pPed->m_motionAnimGroup, ANIM_STD_ROADCROSS, 4.0f, false);
    case CTaskTypes::TASK_SIMPLE_ANIM:
        pPed->Say(CONTEXT_GLOBAL_STEALTH_NOTHING_THERE, 0, 1.0f, false, false, false);
        return new CTaskSimpleScratchHead();
    // PC has a case for the scratch, which ends the task like the default
    case CTaskTypes::TASK_SIMPLE_SCRATCH_HEAD:
        return NULL;
    case CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY:
        if (m_pSourceEntity)
        {
            CTask *p = new CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>(
                m_pSourceEntity, 50000, 1000, 0.5f,
                CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>::ms_fSlowDownDistance,
                CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>::ms_fFollowNodeThresholdHeightChange, true,
                true);
            CEntitySeekPosCalculatorFixedPos seekPosCalculator(m_vTargetPos);
            ((CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos> *)p)
                ->SetEntitySeekPosCalculator(seekPosCalculator);
            return p;
        }
        else
        {
            return new CTaskComplexGoToPointAndStandStill(PEDMOVE_WALK, m_vTargetPos,
                                                          CTaskComplexGoToPointAndStandStill::ms_fTargetRadius,
                                                          CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance,
                                                          false, false);
        }
    }
    return NULL;
}

CTask *CTaskComplexInvestigateDisturbance::CreateFirstSubTask(CPed *pPed)
{
    CEvent *pCurrentEvent = pPed->GetPedIntelligence()->GetCurrentEvent();
    if (pCurrentEvent)
    {
        if (pCurrentEvent->GetEventType() == CEventTypes::EVENT_SOUND_QUIET)
        {
            if (CGeneral::GetRandomNumberInRange(0.0f, 1.0f) < 0.2f)
                pPed->Say(CONTEXT_GLOBAL_STEALTH_ALERT_GENERIC, 0, 1.0f, false, false, false);
            else
                pPed->Say(CONTEXT_GLOBAL_STEALTH_ALERT_SOUND, 0, 1.0f, false, false, false);
        }
        else if (pCurrentEvent->GetEventType() == CEventTypes::EVENT_ACQUAINTANCE_PED_HATE_BADLY_LIT)
        {
            if (CGeneral::GetRandomNumberInRange(0.0f, 1.0f) < 0.2f)
                pPed->Say(CONTEXT_GLOBAL_STEALTH_ALERT_GENERIC, 0, 1.0f, false, false, false);
            else
                pPed->Say(CONTEXT_GLOBAL_STEALTH_ALERT_SIGHT, 0, 1.0f, false, false, false);
        }
    }

    CVector vecToTarget = m_vTargetPos - pPed->GetPosition();
    vecToTarget.Normalise();
    if (DotProduct(vecToTarget, pPed->GetMatrix().GetForward()) < 0.707f)
        g_ikChainMan.LookAt("TaskInvDisturb", pPed, NULL, 5000, -1, (RwV3d *)&m_vTargetPos, false, 0.25f, 500, 3,
                            false);
    else
        pPed->GetPedIntelligence()->SetTaskDuckSecondary(5000);

    CTask *pSubTask;
    if (m_pSourceEntity)
        pSubTask = new CTaskComplexTurnToFaceEntityOrCoord(m_pSourceEntity, 3.0f,
                                                           CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
    else
        pSubTask = new CTaskComplexTurnToFaceEntityOrCoord(m_vTargetPos, 3.0f,
                                                           CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
    return pSubTask;
}

CTask *CTaskComplexInvestigateDisturbance::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

// inline in Android's
CTask *CTaskComplexInvestigateDisturbance::Clone() const
{
    return new CTaskComplexInvestigateDisturbance(m_vTargetPos, m_pSourceEntity);
}

int CTaskComplexFollowNodeRouteShooting::ms_iShootTime = 6000;
int CTaskComplexFollowNodeRouteShooting::ms_iShootRecoverTime = 1500;

CTask *CTaskComplexFollowNodeRouteShooting::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = CTaskComplexFollowNodeRoute::CreateNextSubTask(pPed);
    if (!pNextSubTask)
    {
        CTask *p = pPed->GetPedIntelligence()->GetTaskSecondaryAttack();
        if (p && p->GetTaskType() == CTaskTypes::TASK_SIMPLE_USE_GUN)
        {
            CTaskSimpleUseGun *pTaskUseGun = (CTaskSimpleUseGun *)p;
            pTaskUseGun->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
        }
    }
    return pNextSubTask;
}

CTask *CTaskComplexFollowNodeRouteShooting::CreateFirstSubTask(CPed *pPed)
{
    m_gunTimer.Set(CTimer::GetTimeInMilliseconds(), -1);
    return CTaskComplexFollowNodeRoute::CreateFirstSubTask(pPed);
}

CTask *CTaskComplexFollowNodeRouteShooting::ControlSubTask(CPed *pPed)
{
    if (m_pTargetPed)
    {
        CTask *p = pPed->GetPedIntelligence()->GetTaskSecondaryAttack();
        if (!p)
        {
            if (m_gunTimer.IsOutOfTime())
            {
                CWeaponInfo *pWeaponInfo =
                    CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
                if (pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_AIMWITHARM))
                {
                    m_gunTimer.Set(CTimer::GetTimeInMilliseconds(), ms_iShootTime);
                    pPed->GetPedIntelligence()->AddTaskSecondaryAttack(
                        new CTaskSimpleUseGun(m_pTargetPed, CVector(0.0f, 0.0f, 0.0f), GCOMMAND_FIREBURST, 3, false));
                }
            }
        }
        else if (p->GetTaskType() == CTaskTypes::TASK_SIMPLE_USE_GUN)
        {
            CTaskSimpleUseGun *pTaskUseGun = (CTaskSimpleUseGun *)p;
            if (m_gunTimer.IsOutOfTime())
            {
                if (pTaskUseGun->GetCurrentCommand() == GCOMMAND_FIREBURST)
                {
                    m_gunTimer.Set(CTimer::GetTimeInMilliseconds(), ms_iShootRecoverTime);
                    pTaskUseGun->ControlGun(pPed, m_pTargetPed, GCOMMAND_END_LEISURE);
                }
            }
            else
                pTaskUseGun->ControlGun(pPed, m_pTargetPed, GCOMMAND_FIREBURST);
        }
    }
    return CTaskComplexFollowNodeRoute::ControlSubTask(pPed);
}
