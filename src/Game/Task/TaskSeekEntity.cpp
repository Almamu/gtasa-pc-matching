#include "TaskSeekEntity.h"
#include "../Core/General.h"
#include "../Core/World.h"
#include "../Maths/Maths.h"
#include "../Collision/ColModel.h"
#include "../ModelInfo/BaseModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGeometryAnalyser.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Control/Route.h"
#include "../Vehicles/Vehicle.h"
#include "TaskAttack.h"
#include "TaskBasic.h"
#include "TaskCar.h"
#include "TaskCollisionResponse.h"
#include "TaskGoTo.h"

inline float GetVehicleBoundRadius(CVehicle *pVehicle)
{
    return CModelInfo::GetModelInfo(pVehicle->GetModelIndex())->GetColModel().GetBoundRadius();
}

void CEntitySeekPosCalculatorXYOffset::ComputeEntitySeekPos(const CPed &ped, const CEntity &entity,
                                                            CVector &vSeekPos) const
{
    CVector vTarget;
    vTarget.FromAdd(entity.GetPosition(), m_vOffset);

    CPedGeometryAnalyser::ComputeClearTarget(ped, vTarget, vSeekPos);
}

// vDir's components are set one by one: built with the constructor, cl loads cos before m_fRadius for y
void CEntitySeekPosCalculatorRadiusAngleOffset::ComputeEntitySeekPos(const CPed &ped, const CEntity &entity,
                                                                     CVector &vSeekPos) const
{
    const CVector &vForward = entity.GetForward();
    float fEntityHeading = CGeneral::GetRadianAngleBetweenPoints(vForward.x, vForward.y, 0.0f, 0.0f);
    fEntityHeading = CGeneral::LimitRadianAngle(fEntityHeading);
    float fTargetHeading = fEntityHeading + m_fAngle;
    fTargetHeading = CGeneral::LimitRadianAngle(fTargetHeading);

    CVector vDir;
    vDir.x = -CMaths::Sin(fTargetHeading);
    vDir.y = CMaths::Cos(fTargetHeading);
    vDir.z = 0.0f;
    vDir *= m_fRadius;

    CVector vTarget;
    vTarget.FromAdd(entity.GetPosition(), vDir);

    CPedGeometryAnalyser::ComputeClearTarget(ped, vTarget, vSeekPos);
}

void CEntitySeekPosCalculatorDriving::ComputeEntitySeekPos(const CPed &ped, const CEntity &entity,
                                                           CVector &vSeekPos) const
{
    CPedGeometryAnalyser::ComputeClearTarget(ped, entity.GetPosition(), vSeekPos);
}

void CEntitySeekPosCalculatorEntitySurface::ComputeEntitySeekPos(const CPed &ped, const CEntity &entity,
                                                                 CVector &vSeekPos) const
{
    CPedGeometryAnalyser::ComputeClosestSurfacePoint(ped, (CEntity &)entity, vSeekPos);
}

void CEntitySeekPosCalculatorFixedPos::ComputeEntitySeekPos(const CPed &ped, const CEntity &entity,
                                                            CVector &vSeekPos) const
{
    CPedGeometryAnalyser::ComputeClearTarget(ped, m_vecPos, vSeekPos);
}

void CEntitySeekPosCalculatorVehicleId::ComputeEntitySeekPos(const CPed &ped, const CEntity &entity,
                                                             CVector &vSeekPos) const
{
    CVector pos = entity.GetPosition();
    CVector forward = entity.GetForward();
    CVector right = entity.GetRight();

    CColModel *colModel = &CModelInfo::GetColModel(entity.GetModelIndex());
    CVector bBoxMin = colModel->GetBoundBoxMin();
    CVector bBoxMax = colModel->GetBoundBoxMax();

    // m_posId 0 to 2: beside the left side, at its front, middle and back; 3 to 5: the same beside the right side
    CVector vTarget;
    if (m_posId < 3)
    {
        vTarget.FromAdd(pos, right * (bBoxMin.x - 0.5f));

        if (m_posId == 0)
            vTarget.FromAdd(forward * (bBoxMax.y * 0.5f), vTarget);
        else if (m_posId == 2)
            vTarget.FromAdd(forward * (bBoxMin.y * 0.5f), vTarget);
    }
    else
    {
        vTarget.FromAdd(pos, right * (bBoxMax.x + 0.5f));

        if (m_posId == 3)
            vTarget.FromAdd(forward * (bBoxMax.y * 0.5f), vTarget);
        else if (m_posId == 5)
            vTarget.FromAdd(forward * (bBoxMin.y * 0.5f), vTarget);
    }

    vSeekPos = vTarget;
}

CFollowLeaderOffSets::CFollowLeaderOffSets()
{
    m_fScale = 1.0f;
    float offset = 0.25f;

    m_offsets[0] = CVector2D(-m_fScale, m_fScale);
    m_offsets[1] = CVector2D(m_fScale, m_fScale);
    m_offsets[2] = CVector2D(0.0f, m_fScale);
    m_offsets[3] = CVector2D(-m_fScale, 0.0f);
    m_offsets[4] = CVector2D(m_fScale, 0.0f);
    m_offsets[5] = CVector2D(-m_fScale, -m_fScale);
    m_offsets[6] = CVector2D(0.0f, -m_fScale);
    m_offsets[7] = CVector2D(m_fScale, -m_fScale);

    m_movingOffsets[0] = CVector2D(-m_fScale, 0.0f);
    m_movingOffsets[1] = CVector2D(m_fScale, 0.0f);
    m_movingOffsets[2] = CVector2D(0.0f, -(m_fScale + offset));
    m_movingOffsets[3] = CVector2D(-(m_fScale + offset), -(m_fScale + offset));
    m_movingOffsets[4] = CVector2D(m_fScale + offset, -(m_fScale + offset));
    m_movingOffsets[5] = CVector2D(0.0f, -2.0f * (m_fScale + offset));
    m_movingOffsets[6] = CVector2D(-m_fScale, -2.0f * (m_fScale + offset));
    m_movingOffsets[7] = CVector2D(m_fScale, -2.0f * (m_fScale + offset));
}

const CFollowLeaderOffSets CTaskComplexFollowLeaderInFormation::ms_offsets;
const float CTaskComplexFollowLeaderInFormation::ms_fMaxDistanceToLeader = -1.0f;

CTaskComplexFollowLeaderInFormation::CTaskComplexFollowLeaderInFormation(CPedGroup *pPedGroup, CPed *pLeader,
                                                                         const int x, const int y,
                                                                         const float fMaxDistanceToLeader)
    : m_pPedGroup(pPedGroup),
      m_pLeader(pLeader),
      m_iMoveState(PEDMOVE_WALK),
      m_fMaxDistanceToLeader(fMaxDistanceToLeader)
{
    {
        const CVector2D &v = ms_offsets.GetOffSet(x, y);
        m_vOffset.x = v.x;
        m_vOffset.y = v.y;
        m_vOffset.z = 0;
    }

    if (m_pLeader)
    {
        m_pLeader->RegisterReference((CEntity **)&m_pLeader);
    }
}

CTaskComplexFollowLeaderInFormation::CTaskComplexFollowLeaderInFormation(CPedGroup *pPedGroup, CPed *pLeader,
                                                                         const CVector &vOffset,
                                                                         const float fMaxDistanceToLeader)
    : m_pPedGroup(pPedGroup),
      m_pLeader(pLeader),
      m_vOffset(vOffset),
      m_iMoveState(PEDMOVE_WALK),
      m_fMaxDistanceToLeader(fMaxDistanceToLeader)
{
    if (m_pLeader)
    {
        m_pLeader->RegisterReference((CEntity **)&m_pLeader);
    }
}

CTaskComplexFollowLeaderInFormation::~CTaskComplexFollowLeaderInFormation()
{
    if (m_pLeader)
    {
        m_pLeader->CleanUpOldReference((CEntity **)&m_pLeader);
    }
}

CTask *CTaskComplexFollowLeaderInFormation::CreateNextSubTask(CPed *pPed)
{
    const eMoveState eLeaderMoveState = m_pLeader->GetMoveState();
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        if (eLeaderMoveState == PEDMOVE_STILL || eLeaderMoveState == PEDMOVE_NONE)
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_STILL, pPed);
        else
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER:
        pNextSubTask = CreateFirstSubTask(pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_PAUSE:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        break;
    default:
        break;
    }
    return pNextSubTask;
}

CTask *CTaskComplexFollowLeaderInFormation::CreateFirstSubTask(CPed *pPed)
{
    if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
    {
        if (m_pLeader->m_nPedFlags.bInVehicle && m_pLeader->m_pMyVehicle == pPed->m_pMyVehicle)
            return CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed);
        else
            return CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR, pPed);
    }
    return CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
}

CTask *CTaskComplexFollowLeaderInFormation::ControlSubTask(CPed *pPed)
{
    CTask *pReturnTask = m_pSubTask;
    if (m_pLeader == NULL)
    {
        pReturnTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
    }
    else if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_CAR_DRIVE)
    {
    }
    else if (m_pLeader->m_nPedFlags.bInVehicle && m_pLeader->m_pMyVehicle)
    {
        if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_SEEK_ENTITY)
        {
            TTaskComplexSeekEntityXYOffset *task = (TTaskComplexSeekEntityXYOffset *)m_pSubTask;
            task->SetTargetRadius(GetVehicleBoundRadius(m_pLeader->m_pMyVehicle));
            if (m_fMaxDistanceToLeader > 0)
            {
                CVector vDiff;
                vDiff.FromSubtract(pPed->GetPosition(), m_pLeader->GetPosition());
                if (vDiff.MagnitudeSqr() > m_fMaxDistanceToLeader * m_fMaxDistanceToLeader)
                {
                    if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, NULL))
                    {
                        CTaskSimpleStandStill taskStandStill(0, false, false, 8.0f);
                        taskStandStill.ProcessPed(pPed);
                        pReturnTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
                    }
                }
            }
        }
        else if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_STAND_STILL)
        {
            if (CPedGroups::GetPedsGroup(pPed) == NULL)
            {
                const float diff2 =
                    GetVehicleBoundRadius(m_pLeader->m_pMyVehicle) * GetVehicleBoundRadius(m_pLeader->m_pMyVehicle);
                CVector vDiff;
                vDiff.FromSubtract(pPed->GetPosition(), m_pLeader->GetPosition());
                const float d2 = vDiff.MagnitudeSqr();
                if (d2 < diff2)
                {
                    if (m_pLeader->m_pMyVehicle->m_nNumPassengers < m_pLeader->m_pMyVehicle->m_nMaxPassengers)
                    {
                        if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, NULL))
                            pReturnTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER, pPed);
                    }
                }
                else if (d2 < m_fMaxDistanceToLeader * m_fMaxDistanceToLeader)
                {
                    if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, NULL))
                        pReturnTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
                }
            }
        }
    }
    else
    {
        if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER)
        {
            if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, NULL))
                pReturnTask = CreateFirstSubTask(pPed);
        }
        else if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_PAUSE ||
                 m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_STAND_STILL)
        {
            CVector vDiff;
            vDiff.FromSubtract(pPed->GetPosition(), m_pLeader->GetPosition());
            if (vDiff.MagnitudeSqr() < m_fMaxDistanceToLeader * m_fMaxDistanceToLeader)
                pReturnTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        }
    }
    return pReturnTask;
}

CTask *CTaskComplexFollowLeaderInFormation::CreateSubTask(const int iSubTaskType, const CPed *pPed)
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
    {
        pSubTask = new TTaskComplexSeekEntityXYOffset(m_pLeader, 50000, 1000, TTaskComplexSeekEntityXYOffset::ms_fTargetRadius, 2.0f,
                                                      TTaskComplexSeekEntityXYOffset::ms_fFollowNodeThresholdHeightChange,
                                                      false, true);
        CEntitySeekPosCalculatorXYOffset seekPosCalculator(m_vOffset);
        ((TTaskComplexSeekEntityXYOffset *)pSubTask)->SetEntitySeekPosCalculator(seekPosCalculator);
        ((TTaskComplexSeekEntityXYOffset *)pSubTask)->SetMaximumMoveState(PEDMOVE_SPRINT);
        break;
    }
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        pSubTask = new CTaskSimpleStandStill(500, false, false, 8.0f);
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER:
        pSubTask = new CTaskComplexEnterCarAsPassenger(m_pLeader->m_pMyVehicle, 0, false);
        break;
    case CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING:
    {
        int id = CGeneral::GetRandomNumberInRange(0, m_pPedGroup->GetGroupMembership()->CountMembers());
        CPed *pMember = m_pPedGroup->GetGroupMembership()->GetMember(id);
        if (pMember == pPed)
            pMember = m_pPedGroup->GetGroupMembership()->GetLeader();
        if (pMember && CGeneral::GetRandomNumberInRange(0, 50) == 20)
        {
            const CVector pos = pMember->GetPosition();
            CVector dir = pos - pPed->GetPosition();
            dir.Normalise();
            float heading = CGeneral::GetRadianAngleBetweenPoints(dir.x, dir.y, 0.0f, 0.0f);
            pSubTask = new CTaskSimpleAchieveHeading(CGeneral::LimitRadianAngle(heading),
                                                     CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                     CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
        }
        else
        {
            pSubTask = new CTaskSimpleAchieveHeading(pPed->GetCurrentHeading(),
                                                     CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                     CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
        }
        break;
    }
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        pSubTask = new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, true, false);
        break;
    case CTaskTypes::TASK_SIMPLE_PAUSE:
        pSubTask = new CTaskSimplePause(2000);
        break;
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE:
        pSubTask = new CTaskSimpleCarDrive(pPed->m_pMyVehicle, NULL, false);
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    default:
        break;
    }
    return pSubTask;
}

CTaskComplexFollowLeaderAnyMeans::CTaskComplexFollowLeaderAnyMeans(CPedGroup *pPedGroup, CPed *pLeader,
                                                                   const CVector &vOffset)
    : m_pPedGroup(pPedGroup),
      m_pLeader(pLeader),
      m_vOffset(vOffset)
{
    if (m_pLeader)
    {
        m_pLeader->RegisterReference((CEntity **)&m_pLeader);
    }
}

CTaskComplexFollowLeaderAnyMeans::~CTaskComplexFollowLeaderAnyMeans()
{
    if (m_pLeader)
    {
        m_pLeader->CleanUpOldReference((CEntity **)&m_pLeader);
    }
}

CTask *CTaskComplexFollowLeaderAnyMeans::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY_ANY_MEANS:
        if (pPed->m_nPedFlags.bInVehicle)
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED, pPed);
        else
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_STILL, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED:
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        if (m_pLeader->m_nPedFlags.bInVehicle)
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY_ANY_MEANS, pPed);
        else
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_LEADER_IN_FORMATION, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_FOLLOW_LEADER_IN_FORMATION:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    default:
        break;
    }
    return pNextSubTask;
}

CTask *CTaskComplexFollowLeaderAnyMeans::CreateFirstSubTask(CPed *pPed)
{
    return CreateSubTask(CTaskTypes::TASK_COMPLEX_FOLLOW_LEADER_IN_FORMATION, pPed);
}

CTask *CTaskComplexFollowLeaderAnyMeans::ControlSubTask(CPed *pPed)
{
    if (m_pLeader == NULL)
        return NULL;

    CTask *pSubTask = m_pSubTask;
    if (pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_FOLLOW_LEADER_IN_FORMATION &&
        m_pLeader->m_nPedFlags.bInVehicle)
        pSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY_ANY_MEANS, pPed);
    return pSubTask;
}

CTask *CTaskComplexFollowLeaderAnyMeans::CreateSubTask(const int iSubTaskType, const CPed *pPed) const
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY_ANY_MEANS:
    {
        pSubTask = new TTaskComplexSeekEntityAnyMeansXYOffset(m_pLeader);
        CEntitySeekPosCalculatorXYOffset entitySeekPosCalculator(m_vOffset);
        ((TTaskComplexSeekEntityAnyMeansXYOffset *)pSubTask)->SetEntitySeekPosCalculator(entitySeekPosCalculator);
        ((TTaskComplexSeekEntityXYOffset *)pSubTask)->SetMaximumMoveState(PEDMOVE_SPRINT);
        break;
    }
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED:
        pSubTask = new CTaskSimpleCarDriveTimed(pPed->m_pMyVehicle, 2000);
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        pSubTask = new CTaskSimpleStandStill(2000, false, false, 8.0f);
        break;
    case CTaskTypes::TASK_COMPLEX_FOLLOW_LEADER_IN_FORMATION:
        pSubTask = new CTaskComplexFollowLeaderInFormation(m_pPedGroup, m_pLeader, m_vOffset,
                                                           CTaskComplexFollowLeaderInFormation::ms_fMaxDistanceToLeader);
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    default:
        break;
    }
    return pSubTask;
}

CTaskComplexSeekEntityAiming::CTaskComplexSeekEntityAiming(CEntity *pTargetEntity, const float fSeekRadius,
                                                           const float fAimRadius)
    : m_pTargetEntity(pTargetEntity),
      m_fSeekRadius(fSeekRadius),
      m_fAimRadius(fAimRadius)
{
    if (m_pTargetEntity)
    {
        m_pTargetEntity->RegisterReference(&m_pTargetEntity);
    }
}

CTaskComplexSeekEntityAiming::~CTaskComplexSeekEntityAiming()
{
    if (m_pTargetEntity)
    {
        m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
    }
}

CTask *CTaskComplexSeekEntityAiming::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        pNextSubTask = m_pTargetEntity ? new CTaskSimpleStandStill(2000, false, false, 8.0f) : NULL;
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        pNextSubTask = m_pTargetEntity
                           ? new TTaskComplexSeekEntityStandard(m_pTargetEntity, 50000, 1000, m_fSeekRadius,
                                                                TTaskComplexSeekEntityStandard::ms_fSlowDownDistance,
                                                                TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange,
                                                                true, true)
                           : NULL;
        break;
    default:
        break;
    }
    return pNextSubTask;
}

CTask *CTaskComplexSeekEntityAiming::CreateFirstSubTask(CPed *pPed)
{
    if (m_pTargetEntity)
    {
        return new TTaskComplexSeekEntityStandard(m_pTargetEntity, 50000, 1000, m_fSeekRadius,
                                                  TTaskComplexSeekEntityStandard::ms_fSlowDownDistance,
                                                  TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange,
                                                  true, true);
    }
    return NULL;
}

CTask *CTaskComplexSeekEntityAiming::ControlSubTask(CPed *pPed)
{
    CVector vDiff;
    vDiff.FromSubtract(pPed->GetPosition(), m_pTargetEntity->GetPosition());
    vDiff.z = 0;
    const float fDistSqr = vDiff.MagnitudeSqr();

    CTaskSimpleUseGun *pUseGun = (CTaskSimpleUseGun *)pPed->GetPedIntelligence()->GetTaskSecondaryAttack();
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        if (fDistSqr < m_fAimRadius * m_fAimRadius)
        {
            if (pUseGun == NULL)
            {
                pPed->GetPedIntelligence()->AddTaskSecondaryAttack(
                    new CTaskSimpleUseGun(m_pTargetEntity, CVector(0.0f, 0.0f, 0.0f), GCOMMAND_AIM, 1, false));
            }
            else if (pUseGun->GetTaskType() == CTaskTypes::TASK_SIMPLE_USE_GUN)
            {
                pUseGun->ControlGun(pPed, m_pTargetEntity, GCOMMAND_AIM);
            }
        }
        else
        {
            if (pUseGun && pUseGun->GetTaskType() == CTaskTypes::TASK_SIMPLE_USE_GUN)
            {
                pUseGun->ControlGun(pPed, m_pTargetEntity, GCOMMAND_END_LEISURE);
            }
        }
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        if (pUseGun && pUseGun->GetTaskType() == CTaskTypes::TASK_SIMPLE_USE_GUN)
        {
            pUseGun->ControlGun(pPed, m_pTargetEntity, GCOMMAND_AIM);
        }
        if (fDistSqr >= m_fSeekRadius * m_fSeekRadius)
        {
            m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, NULL);
        }
        break;
    default:
        break;
    }
    return m_pSubTask;
}


const float CTaskComplexFollowPedFootsteps::ms_fKeepWithinRadius = 1.4f;
const float CTaskComplexFollowPedFootsteps::ms_fTooCloseRadius = 0.35f;
const float CTaskComplexFollowPedFootsteps::ms_fGotoPointRadius = 0.01f;
const float CTaskComplexFollowPedFootsteps::ms_fRunToKeepUpRadius = 3.5f;
const uint32 CTaskComplexFollowPedFootsteps::ms_iMsecsInterval = 166;
const uint32 CTaskComplexFollowPedFootsteps::ms_iLosFreq = 500;
const float CTaskComplexFollowPedFootsteps::ms_fSeekEntityRadius = 8.0f;

CTaskComplexFollowPedFootsteps::CTaskComplexFollowPedFootsteps(CPed *pTargetPed)
    : m_pTargetPed(pTargetPed),
      m_MoveState(PEDMOVE_WALK),
      m_LastTime(CTimer::GetTimeInMilliseconds()),
      m_LastLosTime(0),
      m_bLastLosClear(false),
      m_PointRoute(NULL)
{
    if (m_pTargetPed)
    {
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
    }

    m_PointRoute = new CPointRoute;
    if (m_PointRoute)
        m_PointRoute->Clear();
}

CTaskComplexFollowPedFootsteps::~CTaskComplexFollowPedFootsteps()
{
    if (m_pTargetPed)
    {
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
    }
    if (m_PointRoute)
    {
        delete m_PointRoute;
        m_PointRoute = NULL;
    }
}

bool CTaskComplexFollowPedFootsteps::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
}

CTask *CTaskComplexFollowPedFootsteps::CreateSubTask(const int iTaskType, const CPed *pPed)
{
    if (m_pTargetPed == NULL || m_PointRoute == NULL)
        return NULL;

    CTask *p = NULL;
    switch (iTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        p = new CTaskSimpleStandStill(10000, false, false, 8.0f);
        break;
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
    {
        const float seek_radius = m_pTargetPed->m_nPedFlags.bInVehicle
                                      ? TTaskComplexSeekEntityStandard::ms_fTargetRadius * 4.0f
                                      : TTaskComplexSeekEntityStandard::ms_fTargetRadius;
        p = new TTaskComplexSeekEntityStandard(m_pTargetPed, 50000, 1000, seek_radius,
                                               TTaskComplexSeekEntityStandard::ms_fSlowDownDistance,
                                               TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange,
                                               true, true);
        break;
    }
    case CTaskTypes::TASK_SIMPLE_GO_TO_POINT:
    {
        CVector pos = m_PointRoute->Get(0);
        m_PointRoute->Remove(0);
        p = new CTaskSimpleGoToPoint(m_MoveState, pos, ms_fGotoPointRadius, false, false);
        break;
    }
    case CTaskTypes::TASK_SIMPLE_HIT_HEAD:
        p = new CTaskSimpleHitHead();
        break;
    case CTaskTypes::TASK_FINISHED:
        p = NULL;
        break;
    default:
        break;
    }
    return p;
}

CTask *CTaskComplexFollowPedFootsteps::CreateNextSubTask(CPed *pPed)
{
    if (m_pTargetPed == NULL)
        return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);

    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_NONE:
        return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
    {
        CVector vDiff = m_pTargetPed->GetPosition() - pPed->GetPosition();
        float d2 = vDiff.MagnitudeSqr();
        if (d2 > ms_fKeepWithinRadius)
            return CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        return CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_STILL, pPed);
    }
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
    case CTaskTypes::TASK_SIMPLE_GO_TO_POINT:
        if (m_PointRoute && m_PointRoute->GetSize() != 0)
            return CreateSubTask(CTaskTypes::TASK_SIMPLE_GO_TO_POINT, pPed);
        return CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_STILL, pPed);
    case CTaskTypes::TASK_SIMPLE_HIT_HEAD:
        return CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_STILL, pPed);
    }
    return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
}

CTask *CTaskComplexFollowPedFootsteps::CreateFirstSubTask(CPed *pPed)
{
    if (m_pTargetPed == NULL)
        return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);

    CVector vDiff = m_pTargetPed->GetPosition() - pPed->GetPosition();
    float d2 = vDiff.MagnitudeSqr();
    if (d2 > ms_fKeepWithinRadius)
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
    return CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_STILL, pPed);
}

#ifdef NONMATCHING
// (steamdr, 2026-11-15) Steam's VC10 copy is 6c3810 (by hand: the only close Steam function). VC10 is 11 bytes off it,
// only two stack slots swapped (the m_pSubTask copy at [ebp-8] in Steam, [ebp-4] here, and a float the other way).
// pNewSubTask declared ahead of newTaskType, or d2d ahead of d2: no change in either compiler.
// (fresh2, 2026-11-15) libGTASA's rows and the DWARF's inlined CTimer::GetTimeInMilliseconds sites (lines 1084, 1129
// and 1138) give the two timer statements. The LOS test is `if (CTimer::GetTimeInMilliseconds() - m_LastLosTime >
// ms_iLosFreq)` with the store reading the timer again (1084: the call at column 6, the `-` at 38). newtime is set just
// before `deltatime = newtime - m_LastTime;` (1138/1139: 20 characters before the `-`). Written so now: the rows agree,
// and the code is the same as before (cl's value numbering makes one load of each pair), so those lines aren't the
// constant 1's missing 9 points (col2's reading below still holds).
// (dupetail, 2026-11-15) #2551's lever (the shared tail written out in each path) does move the 1: the MakeAbortable
// tail written into the FINISHED arm alone gives it -98 and ebx, into the STAND_STILL, SEEK_ENTITY and GO_TO_POINT
// arms -85 and ebx (single other arms +1 to +4). But cl propagates each path's newTaskType into its copy (`push 0CBh`
// where the shared tail has `push edi`), so the copies never become identical and don't merge back: 46 and 55
// masked against 23, and with the FINISHED copy the 1's range starts after the first tests (`mov ebx, 1` before
// `test bl, ch`, where the original has `test ah, 1` and `mov ebx, 1` at the top). The original's `mov edi, X; jmp`
// into one tail shows one shared MakeAbortable(..., newTaskType) in the source, so this lever doesn't apply here.
// (col2, 2026-11-14) Where the 9 points are, block by block (kit's blk hook): the 1's -107 is +4 from the two `test
// [esi+1Eh], 1` (cost 1, n=2 each) and -111 from the 47 blocks it spans unreferenced; its other uses (the `true`
// pushes and `and al, 1` in the LOS block, n=7; the loop's `i = 1`; `GetSize() > 1`; MakeAbortable's 1) cost 0. The
// split piece of pNewSubTask (-99) spans almost the same blocks (-115) but is referenced at the entry (+10: def, n=5)
// and at three `return pNewSubTask` reads (+2 each), so the two differ by their references, not their spans. By the
// formula one more use of 1 against memory in any block with n >= 4 that the 1 spans (the d2/LOS/Clear/SetTarget
// blocks have 4 to 6) gives it 2n+1 >= 9; no statement of the function has such a 1, and the loop's guard isn't the
// lever: a tiny case (a register-held 1 and `for (i = 1; i < s->n; i++)`) gives the original's `cmp [esi], ebx` guard
// by itself once the 1 has its register, with the same cost-0 `sub` entry as here. No change: `1 < GetSize()`, the
// KeepWithin test as `if (!m_bLastLosClear) return pNewSubTask;`, Android's loop body, `return CreateSubTask(...)`
// and total_length after lastpos all leave -107 against -99.
// (idareg, 2026-11-14) Why the 1 has no colour node (C2.DLL read, symptom 2026-11-14-1114): it is in the sorted
// list at prio -107 (weight 1, only ebx left to it), above the whole pNewSubTask (-140); when tv763 takes ebp,
// pNewSubTask is split, its last piece comes back at -99, takes ebx, and the 1 is dropped without a log line. Its prio
// is almost all `-n` for each block it spans from the entry block (which dominates its uses) to its last uses, as its
// uses cost 0 or 1: `i = 2` ends it before the loop (-92), MakeAbortable's 2 ends it before the join (-85), both win.
// So the draft needs the 1 nine points up (fewer ranges referenced in the blocks it spans, or a shorter span) or
// pNewSubTask's last piece nine down. Android's `return CreateSubTask(...)`, the negated MakeAbortable test,
// `return pNewSubTask` for m_pSubTask in the seek case and Android's loop body all leave it at -107 against -97..-99.
// (last3, 2026-11-14) The original's ebx is the constant 1's temporary (C2's per-constant `tv0`, docs/decompiling.md
// "Why mod 64"): `mov ebx, 1` at the top, then every 1 is ebx (the `true` pushes, `and al, bl`, both `test [esi+1Eh],
// bl`, the `GetSize() > 1` and the loop guard's `cmp [eax], ebx`, ABORT_PRIORITY_URGENT's push), and the loop's i
// shares ebx, which leaves pNewSubTask nothing but its slot. Here the logging compiler's colour section has no node for
// the 1 at all (its `constant ... key=1` line has refs=9), so it's never a candidate and ebx goes to i, then
// pNewSubTask. Taking away EITHER the loop's `i = 1` (probe `i = 2`, refs=7) OR MakeAbortable's 1 (probe `2`, refs=8)
// brings it in as a `tv0` node with weight=1 that takes ebx: with `i = 2` the whole function is the original's (ebx = 1
// from the top, pNewSubTask in memory, the original's pops and reloads) but for the loop's init and the pNewSubTask /
// total_length slots swapped (16 masked). Taking away one or both `true` pushes or the `GetSize() > 1` use changes
// nothing either way, so the count of uses isn't what decides it; it's the loop's init together with a use on the
// paths that join at the end. Also tried, no change in the colouring: `i += 1`, `i = i + 1`, `++i`, `GetSize() > i`,
// a while loop, i declared ahead of the loop, int32/Int32 (Int16 is worse), `m_bLastLosClear == true` in either test,
// `true` for the abort priority, total_length set after lastpos, the declarations of newTaskType and pNewSubTask
// swapped; Android's `return CreateSubTask(...)` (29 masked), `return m_pSubTask` in the first else (34), Android's
// loop body (65).
// (gline, 2026-11-14) Android's DWARF declares the loop's `i` at the loop's own line (1183) in a block of its own, and
// its line table has the loop's test at the `for` keyword and its step on the header line, so the loop is a `for` with
// its own `int i = 1` (Android's text): 25 masked instructions to 19 (1127 bytes to 1160 as the rest shifts) against the
// draft's `int i = 1;` at the top and `for (; ...)`. The body's rows are pos, diff, total_length at 1185-1187, as here.
// What's left is the constant 1 in ebx from the top (the `true` pushes, `and al, bl`, `test [esi+1Eh], bl` and the
// `GetSize() > 1` compare all use it in the original), which cl doesn't give a register here.
// (tri2, 2026-11-13) Triage, first difference by the stage that decides it: colour + sched. the original loads pPed
// (ebp) later and stores [esi+8] to a slot; ours loads pPed into ebp first: allocation of pPed Lead:
// statement-by-statement read (missed-techniques #1). [79/1087]
// (swp, 2026-11-12) Also tried: gp3b's gen.py with every adjacent swap and every move of a statement within its block
// (up to 8 places), with its other generators: nothing closer.
// (gp3c) statement generators (sink/hoist/tail/else/flip/swap/lone/probe 1-8, 3 greedy rounds): nothing below 62
// normalised
// the original keeps i, which starts at 1, in ebx and tests m_bLastLosClear with it, while pNewSubTask stays on the stack;
// a loop index declared here gets `mov ebx, 1`, but also a stack copy of it, and every register from there on differs
// (solo7, 2026-11-14) Three forms the asm shows, 68 differing instructions to 20 (masked; 1087 bytes to 1127, as the
// rest shifts): the loop's point goes through pos (the original copies it into pos's slot, esp+28h, which Add(pos)
// pushes, then subtracts: `operator-` on two locals scores early=11 and inlines as the original's does, where
// `Get(i) - lastpos` scores 14, one over inlS+5, and is called); Android's `GetSize() >= 2` (`cmp eax, 2; jl`); and
// the end's CreateSubTask stored in pNewSubTask (the original stores it to pNewSubTask's slot and every return path
// reads that slot). A loop-local `CVector point` instead of pos is the same code in other slots. Left: the original
// has no slot for i (ebx from the top, the 1 pushed as `true` too) and loads pPed into ebp per block (and ebp is the
// route in the loop), where cl keeps pPed in ebp throughout and i on the stack; Android's loop-local i loses the ebx 1.
CTask *CTaskComplexFollowPedFootsteps::ControlSubTask(CPed *pPed)
{
    int32 newTaskType = CTaskTypes::TASK_NONE;
    CTask *pNewSubTask = m_pSubTask;

    if (m_pTargetPed == NULL || m_PointRoute == NULL || !m_pTargetPed->IsAlive())
    {
        newTaskType = CTaskTypes::TASK_FINISHED;
    }
    else if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_SEEK_ENTITY)
    {
        return m_pSubTask;
    }
    else if (m_pTargetPed->m_nPedFlags.bInVehicle)
    {
        newTaskType = CTaskTypes::TASK_COMPLEX_SEEK_ENTITY;
    }
    else if (pPed->GetPedIntelligence()->GetStaticCounter() > CPedIntelligence::ms_iStaticCounterStuckCount)
    {
        newTaskType = CTaskTypes::TASK_SIMPLE_HIT_HEAD;
    }
    else
    {
        CVector pos, lastpos, last_but_one, diff, vec;
        float d2, d2d, total_length;
        uint32 newtime, deltatime;

        if (CTimer::GetTimeInMilliseconds() - m_LastLosTime > ms_iLosFreq)
        {
            m_LastLosTime = CTimer::GetTimeInMilliseconds();
            m_bLastLosClear = CWorld::GetIsLineOfSightClear(pPed->GetPosition(), m_pTargetPed->GetPosition(), true,
                                                            false, false, true, false, false, false);
        }

        pos = m_pTargetPed->GetPosition();
        diff = pos - pPed->GetPosition();
        d2 = diff.MagnitudeSqr();
        d2d = diff.Magnitude2D();

        if (d2 < ms_fKeepWithinRadius * ms_fKeepWithinRadius &&
            m_pSubTask->GetTaskType() != CTaskTypes::TASK_SIMPLE_STAND_STILL)
        {
            if (m_bLastLosClear)
            {
                m_PointRoute->Clear();
                newTaskType = CTaskTypes::TASK_SIMPLE_STAND_STILL;
            }
            else
                return pNewSubTask;
        }
        else if (d2 > ms_fSeekEntityRadius * ms_fSeekEntityRadius || (d2d < 1.0f && CMaths::Abs(diff.z) > 2.0f))
        {
            newTaskType = CTaskTypes::TASK_COMPLEX_SEEK_ENTITY;
        }
        else
        {
            if (m_bLastLosClear)
            {
                m_PointRoute->Clear();
                m_PointRoute->Add(m_pTargetPed->GetPosition());
                m_LastTime = CTimer::GetTimeInMilliseconds() - 2 * ms_iMsecsInterval;
                if (CTask::IsGoToTask(pPed->GetPedIntelligence()->GetTaskActiveSimplest()))
                    ((CTaskSimpleGoTo *)pPed->GetPedIntelligence()->GetTaskActiveSimplest())
                        ->SetTarget(m_pTargetPed->GetPosition(), CTaskSimpleGoTo::ms_fTargetRadius, false);
            }

            newtime = CTimer::GetTimeInMilliseconds();
            deltatime = newtime - m_LastTime;
            if (deltatime >= ms_iMsecsInterval && m_PointRoute->GetSize() < 8)
            {
                m_LastTime = CTimer::GetTimeInMilliseconds();
                if (m_PointRoute->GetSize())
                {
                    lastpos = m_PointRoute->Get(m_PointRoute->GetSize() - 1);
                    diff = pos - lastpos;
                    d2 = diff.MagnitudeSqr();
                    if (d2 > ms_fTooCloseRadius * ms_fTooCloseRadius)
                    {
                        if (m_PointRoute->GetSize() >= 2)
                        {
                            last_but_one = m_PointRoute->Get(m_PointRoute->GetSize() - 2);
                            vec.FromSubtract(lastpos, last_but_one);
                            vec.Normalise();
                            diff.Normalise();
                            if (DotProduct(vec, diff) >= 0.95f)
                                m_PointRoute->Remove(m_PointRoute->GetSize() - 1);
                        }
                        m_PointRoute->Add(pos);
                    }
                }
                else
                    m_PointRoute->Add(pos);

                total_length = 0.0f;
                lastpos = m_PointRoute->Get(0);
                for (int i = 1; i < m_PointRoute->GetSize(); i++)
                {
                    pos = m_PointRoute->Get(i);
                    diff = pos - lastpos;
                    total_length += diff.MagnitudeSqr();
                }
                total_length += (pPed->GetPosition() - m_pTargetPed->GetPosition()).MagnitudeSqr();

                if (total_length > ms_fRunToKeepUpRadius * ms_fRunToKeepUpRadius)
                    m_MoveState = PEDMOVE_RUN;
                else
                    m_MoveState = PEDMOVE_WALK;

                if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GO_TO_POINT)
                {
                    CTaskSimpleGoToPoint *task = (CTaskSimpleGoToPoint *)m_pSubTask;
                    task->SetMoveState(m_MoveState);
                }
                return pNewSubTask;
            }
            else if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_STAND_STILL && m_PointRoute->GetSize() > 1)
            {
                newTaskType = CTaskTypes::TASK_SIMPLE_GO_TO_POINT;
            }
            else
                return pNewSubTask;
        }
    }

    if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
        pNewSubTask = CreateSubTask(newTaskType, pPed);
    return pNewSubTask;
}
#endif

