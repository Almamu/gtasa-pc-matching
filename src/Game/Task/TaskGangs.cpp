#include "TaskGangs.h"
#include "../Core/Entity.h"
#include "../Core/Physical.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"
#include "../Peds/Ped.h"
#include "TaskBasic.h"
#include "TaskGoTo.h"

///////////////////////////////////////////////////////////////////////////////
// CTaskSimpleGoToPointFine

void CTaskSimpleGoToPointFine::SetTargetPos(CVector targetPos)
{
    SetTarget(targetPos, CTaskSimpleGoTo::ms_fTargetRadius, false);
}

void CTaskSimpleGoToPointFine::SetMoveRatio(float moveRatio)
{
    m_moveBlendRatio = moveRatio;
}

///////////////////////////////////////////////////////////////////////////////
// CTaskComplexTrackEntity

CTaskComplexTrackEntity::CTaskComplexTrackEntity(CEntity *pEntity, CVector offsetPos, bool8 useSprint, int32 giveUpTime,
                                                 float nodeRouteDist, float giveUpDist, bool8 localOffset)
    : CTaskComplex()
{
    m_pEntity = pEntity;
    m_offsetPos = offsetPos;
    m_useSprint = useSprint;
    m_giveUpTime = giveUpTime;
    m_nodeRouteDist = nodeRouteDist;
    m_giveUpDist = giveUpDist;
    m_localOffset = localOffset;
    m_pEntity->RegisterReference(&m_pEntity);
    m_moveBlendRatio = -1.0f;
}

CTaskComplexTrackEntity::~CTaskComplexTrackEntity()
{
    if (m_pEntity)
        m_pEntity->CleanUpOldReference(&m_pEntity);
}

bool CTaskComplexTrackEntity::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent) ? true : false;
}

CTask *CTaskComplexTrackEntity::Clone() const
{
    int32 time = m_timer.IsSet() ? m_timer.GetTimeLeft() : m_giveUpTime;
    CTaskComplexTrackEntity *pTask = new CTaskComplexTrackEntity(m_pEntity, m_offsetPos, m_useSprint, time,
                                                                 m_nodeRouteDist, m_giveUpDist, m_localOffset);
    pTask->m_moveBlendRatio = m_moveBlendRatio;
    return pTask;
}

CTask *CTaskComplexTrackEntity::CreateNextSubTask(CPed *pPed)
{
    if (!m_pEntity)
        return NULL;

    if (m_pSubTask && m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_STAND_STILL)
    {
        if (m_distToTargetSq < m_nodeRouteDist * m_nodeRouteDist)
            return new CTaskSimpleGoToPointFine(m_moveBlendRatio, m_targetPos, 0.25f, NULL);
        return new CTaskComplexFollowNodeRoute(PEDMOVE_RUN, m_pEntity->GetPosition(), 0.5f, 0.2f,
                                               CTaskComplexFollowNodeRoute::ms_fFollowNodeThresholdHeightChange, false,
                                               -1, true);
    }
    return new CTaskSimpleStandStill(50, false, false, 8.0f);
}

CTask *CTaskComplexTrackEntity::CreateFirstSubTask(CPed *pPed)
{
    if (m_moveBlendRatio < 0.0f)
    {
        if (pPed->GetMoveState() == PEDMOVE_STILL)
            m_moveBlendRatio = 0.0f;
        else if (pPed->GetMoveState() == PEDMOVE_WALK)
            m_moveBlendRatio = 1.0f;
        else if (pPed->GetMoveState() == PEDMOVE_RUN)
            m_moveBlendRatio = 2.0f;
        else
            m_moveBlendRatio = 3.0f;
    }
    return CreateNextSubTask(pPed);
}

void CTaskComplexTrackEntity::SetOffsetPos(CVector offsetPos)
{
    m_offsetPos = offsetPos;
}

#ifdef NONMATCHING
// Only the epilogue differs: the original pops edi, drops one x87 value, pops esi, drops the other and pops ebx, where
// this pops edi and esi before the first fstp. A CVector2D difference, the products written out and separate x and y
// locals didn't change it
void CTaskComplexTrackEntity::CalcTargetPos(CPed *pPed)
{
    m_targetPos = m_pEntity->GetPosition();

    if (m_localOffset)
    {
        CVector right = m_pEntity->GetMatrix().GetRight();
        CVector forward = m_pEntity->GetMatrix().GetForward();
        m_targetPos += right * m_offsetPos.x;
        m_targetPos += forward * m_offsetPos.y;
    }
    else
    {
        m_targetPos.x += m_offsetPos.x;
        m_targetPos.y += m_offsetPos.y;
    }

    if (m_pEntity->GetIsTypeVehicle())
    {
        CPhysical *pVehicle = (CPhysical *)m_pEntity;
        m_targetPos += pVehicle->m_vecMoveSpeed * CTimer::GetTimeStep();
    }
    else if (m_pEntity->GetIsTypePed())
    {
        CPhysical *pTargetPed = (CPhysical *)m_pEntity;
        m_targetPos += pTargetPed->m_vecMoveSpeed * CTimer::GetTimeStep();
    }

    CVector pedToTarget = m_targetPos - pPed->GetPosition();
    pedToTarget.z = 0.0f;
    m_distToTargetSq = pedToTarget.MagnitudeSqr();
}
#endif

// The target blend ratio grows with the distance to the target: a fraction that is 0 up to IDLE_DIST, 0.5 at RUN_DIST
// and 1 from SPRINT_DIST on, square-rooted and scaled to the 0..3 move blend range (capped at running unless
// m_useSprint). The move ratio rises towards it by at most BLEND_UP_AMOUNT a call, and drops to it at once.
void CTaskComplexTrackEntity::CalcMoveRatio(CPed *pPed)
{
    static const float IDLE_DIST = 0.2f;
    static const float RUN_DIST = 1.0f;
    static const float SPRINT_DIST = 5.0f;
    static const float IDLE_DIST_SQ = IDLE_DIST * IDLE_DIST;
    static const float RUN_DIST_SQ = RUN_DIST * RUN_DIST;
    static const float SPRINT_DIST_SQ = SPRINT_DIST * SPRINT_DIST;
    static const float OO_SPRINT_TO_RUN_DIST = 1.0f / (SPRINT_DIST - RUN_DIST);
    static const float OO_RUN_TO_IDLE_DIST = 1.0f / (RUN_DIST - IDLE_DIST);
    static const float BLEND_UP_AMOUNT = 0.2f;

    if (m_distToTargetSq < IDLE_DIST_SQ)
        m_targetBlendRatio = 0.0f;
    else if (m_distToTargetSq > SPRINT_DIST_SQ)
        m_targetBlendRatio = 1.0f;
    else if (m_distToTargetSq < RUN_DIST_SQ)
        m_targetBlendRatio = (CMaths::Sqrt(m_distToTargetSq) - IDLE_DIST) * OO_RUN_TO_IDLE_DIST * 0.5f;
    else
        m_targetBlendRatio = 0.5f + ((CMaths::Sqrt(m_distToTargetSq) - RUN_DIST) * OO_SPRINT_TO_RUN_DIST * 0.5f);

    m_targetBlendRatio = CMaths::Sqrt(m_targetBlendRatio);
    m_targetBlendRatio *= 3.0f;

    if (!m_useSprint)
    {
        if (m_targetBlendRatio > 2.0f)
            m_targetBlendRatio = 2.0f;
    }

    float diff = m_targetBlendRatio - m_moveBlendRatio;
    if (diff > BLEND_UP_AMOUNT)
        m_moveBlendRatio += BLEND_UP_AMOUNT;
    else
        m_moveBlendRatio = m_targetBlendRatio;
}

float CTaskComplexTrackEntity::GetDistToTargetSq()
{
    return m_distToTargetSq;
}

CTask *CTaskComplexTrackEntity::ControlSubTask(CPed *pPed)
{
    if (!m_pEntity || (m_timer.IsSet() && m_timer.IsOutOfTime()))
    {
        if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            return NULL;
        return m_pSubTask;
    }

    CalcTargetPos(pPed);

    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_FOLLOW_NODE_ROUTE)
    {
        if (m_distToTargetSq > m_giveUpDist * m_giveUpDist)
            return NULL;
        if (m_distToTargetSq < m_nodeRouteDist * m_nodeRouteDist &&
            m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            return CreateNextSubTask(pPed);
    }
    else if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GO_TO_POINT_FINE)
    {
        if (m_distToTargetSq >= m_nodeRouteDist * m_nodeRouteDist &&
            m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            return CreateNextSubTask(pPed);
        CalcMoveRatio(pPed);
        CTaskSimpleGoToPointFine *pGoToTask = (CTaskSimpleGoToPointFine *)m_pSubTask;
        pGoToTask->SetTargetPos(m_targetPos);
        pGoToTask->SetMoveRatio(m_moveBlendRatio);
    }
    return m_pSubTask;
}
