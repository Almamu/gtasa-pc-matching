#include "TaskGangs.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "../Animation/RpAnimBlend.h"
#include "../Collision/ColModel.h"
#include "../Core/Entity.h"
#include "../Core/General.h"
#include "../Core/ModelIndices.h"
#include "../Core/Physical.h"
#include "../Core/Timer.h"
#include "../Core/player.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Ragdoll/IKChain.h"
#include "../Renderer/HierarchyIds.h"
#include "../Renderer/Streaming.h"
#include "../Vehicles/Vehicle.h"
#include "TaskAnims.h"
#include "TaskAttack.h"
#include "TaskBasic.h"
#include "TaskCar.h"
#include "TaskFlee.h"
#include "TaskGoTo.h"
#include "TaskSecondary.h"
#include "TaskSeekEntity.h"

// defined in Entity.cpp
bool IsEntityPointerValid(CEntity *pEntity);

// Android's AssocGroupId and AnimationId values
const AssocGroupId ANIM_GANG_PED = (AssocGroupId)52;
const AnimationId ANIM_GANG_TALK_A = (AnimationId)279;
const AnimationId ANIM_GANG_DRINK = (AnimationId)299;
const AnimationId ANIM_GANG_SMOKE = (AnimationId)300;
const AnimationId ANIM_GANG_DRINK_FAT = (AnimationId)301;
const AnimationId ANIM_GANG_SMOKE_FAT = (AnimationId)302;
const AnimationId ANIM_GANG_CARLEAN_IN = (AnimationId)303;
const AnimationId ANIM_GANG_CARLEAN_LOOP = (AnimationId)304;
const AnimationId ANIM_GANG_CARLEAN_OUT = (AnimationId)305;
const AnimationId ANIM_GANG_JOIN_YES = (AnimationId)306;
const AnimationId ANIM_GANG_JOIN_NO = (AnimationId)307;

// Android's MI_GANG_DRINK and MI_GANG_SMOKE: these are the binary's names for them
#define MI_GANG_DRINK miCjBearBottle
#define MI_GANG_SMOKE miCjCiggy

// Android's speech contexts (GlobalSpeechContexts.h)
const uint16 CONTEXT_GLOBAL_EYEING_PED = 86;

///////////////////////////////////////////////////////////////////////////////
// CTaskComplexGangLeader

AnimationId CTaskComplexGangLeader::GetDrinkAnim(CPed *pPed)
{
    switch (pPed->GetModelIndex())
    {
    case 103:
    case 105:
        return ANIM_GANG_DRINK_FAT;
    }
    return ANIM_GANG_DRINK;
}

AnimationId CTaskComplexGangLeader::GetSmokeAnim(CPed *pPed)
{
    switch (pPed->GetModelIndex())
    {
    case 103:
    case 105:
        return ANIM_GANG_SMOKE_FAT;
    }
    return ANIM_GANG_SMOKE;
}

AnimationId CTaskComplexGangLeader::GetRandomGangAmbientAnim(CPed *pPed, CEntity *objectBeingHeld)
{
    if (objectBeingHeld)
    {
        if (objectBeingHeld->GetModelIndex() == MI_GANG_DRINK)
        {
            if (CGeneral::GetRandomTrueFalse())
                return GetDrinkAnim(pPed);
            else
            {
                int32 randNum = CGeneral::GetRandomNumberInRange(0, 4);
                return (AnimationId)(ANIM_GANG_TALK_A + randNum);
            }
        }
        else if (objectBeingHeld->GetModelIndex() == MI_GANG_SMOKE)
        {
            if (CGeneral::GetRandomTrueFalse())
                return GetSmokeAnim(pPed);
            else
            {
                int32 randNum = CGeneral::GetRandomNumberInRange(0, 8);
                return (AnimationId)(ANIM_GANG_TALK_A + randNum);
            }
        }
    }
    int32 randNum = CGeneral::GetRandomNumberInRange(0, 8);
    return (AnimationId)(ANIM_GANG_TALK_A + randNum);
}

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

///////////////////////////////////////////////////////////////////////////////
// CTaskGangHassleVehicle

CTaskGangHassleVehicle::CTaskGangHassleVehicle(CVehicle *pVehicle, int32 posId, bool8 beAggressive, float targetRadius,
                                               float bbOffset)
    : CTaskComplex()
{
    m_pVehicle = pVehicle;
    m_posId = -1;  // posId isn't kept: CreateFirstSubTask takes a free slot round the vehicle
    m_beAggressive = beAggressive;
    m_targetRadius = targetRadius;
    m_bbOffset = bbOffset;
    m_animsReferenced = false;
    m_pDriver = NULL;
    if (m_pVehicle)
        m_pVehicle->RegisterReference((CEntity **)&m_pVehicle);
}

CTaskGangHassleVehicle::~CTaskGangHassleVehicle()
{
    if (m_pVehicle)
    {
        if (m_posId > -1)
            m_pVehicle->SetHasslePosId(m_posId, false);
        if (m_pVehicle)
            m_pVehicle->CleanUpOldReference((CEntity **)&m_pVehicle);
    }
    if (m_pDriver)
        m_pDriver->CleanUpOldReference((CEntity **)&m_pDriver);
    if (m_animsReferenced)
    {
        int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        m_animsReferenced = false;
    }
}

CTask *CTaskGangHassleVehicle::Clone() const
{
    CTaskGangHassleVehicle *pTask =
        new CTaskGangHassleVehicle(m_pVehicle, m_posId, m_beAggressive, m_targetRadius, m_bbOffset);
    return pTask;
}

CTask *CTaskGangHassleVehicle::CreateNextSubTask(CPed *pPed)
{
    if (!m_pVehicle)
        return NULL;

    if (m_pSubTask && m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_SMART_FLEE_ENTITY)
        return NULL;
    else if (m_pVehicle->m_nHealth < 250.0f)
        return new CTaskComplexSmartFleeEntity(m_pVehicle, false, 30.0f, CTaskComplexSmartFleeEntity::ms_iFleeTime,
                                               CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod,
                                               CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
    else if (m_pSubTask && m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_GANG_HASSLE_PED)
        return NULL;
    else if (m_pSubTask && m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_TRACK_ENTITY)
        return NULL;
    else
        return new CTaskComplexTrackEntity(m_pVehicle, m_entityOffset, true, -1, 10.0f, 40.0f, true);
}

float CTaskGangHassleVehicle::GetTargetHeading(CPed *pPed)
{
    CVector forward = m_pVehicle->GetMatrix().GetForward();
    CVector right = m_pVehicle->GetMatrix().GetRight();
    CVector dir;
    if (m_posId == 0 || m_posId == 2)
        dir = right;
    else if (m_posId == 1 || m_posId == 3)
        dir = -right;
    else if (m_posId == 4)
        dir = forward;
    else if (m_posId == 5)
        dir = -forward;
    float heading = CGeneral::GetRadianAngleBetweenPoints(dir.x, dir.y, 0.0f, 0.0f);
    heading = CGeneral::LimitRadianAngle(heading);
    return heading;
}

// The hassle slots round the vehicle (m_posId): 0 left front, 1 right front, 2 left rear, 3 right rear, 4 behind,
// 5 in front, each m_bbOffset clear of the bounding box.
void CTaskGangHassleVehicle::CalcTargetOffset()
{
    m_entityOffset.x = m_entityOffset.y = m_entityOffset.z = 0.0f;
    CVector forward(0.0f, 1.0f, 0.0f);
    CVector right(1.0f, 0.0f, 0.0f);

    CColModel *colModel = &CModelInfo::GetColModel(m_pVehicle->GetModelIndex());
    CVector bBoxMin = colModel->GetBoundBox().m_vecMin;
    CVector bBoxMax = colModel->GetBoundBox().m_vecMax;

    if (m_posId == 0)
    {
        m_entityOffset.x += bBoxMin.x - m_bbOffset;
        m_entityOffset.y += bBoxMax.y * 0.5f;
    }
    else if (m_posId == 1)
    {
        m_entityOffset.x += bBoxMax.x + m_bbOffset;
        m_entityOffset.y += bBoxMax.y * 0.5f;
    }
    else if (m_posId == 2)
    {
        m_entityOffset.x += bBoxMin.x - m_bbOffset;
        m_entityOffset.y += bBoxMin.y * 0.5f;
    }
    else if (m_posId == 3)
    {
        m_entityOffset.x += bBoxMax.x + m_bbOffset;
        m_entityOffset.y += bBoxMin.y * 0.5f;
    }
    else if (m_posId == 4)
        m_entityOffset.y += bBoxMin.y - m_bbOffset;
    else if (m_posId == 5)
        m_entityOffset.y += bBoxMax.y + m_bbOffset;
}

CTask *CTaskGangHassleVehicle::CreateFirstSubTask(CPed *pPed)
{
    if (!m_pVehicle)
        return NULL;

    m_pDriver = m_pVehicle->pDriver;
    if (m_pDriver)
        m_pDriver->RegisterReference((CEntity **)&m_pDriver);

    CColModel *colModel = &CModelInfo::GetColModel(m_pVehicle->GetModelIndex());
    CVector bBoxMin = colModel->GetBoundBox().m_vecMin;
    CVector bBoxMax = colModel->GetBoundBox().m_vecMax;
    if (bBoxMax.x - bBoxMin.x > 4.0f || bBoxMax.y - bBoxMin.y > 8.0f)
        return NULL;

    m_posId = m_pVehicle->GetSpareHasslePosId();
    if (m_posId == -1)
        return NULL;
    m_pVehicle->SetHasslePosId(m_posId, true);

    CalcTargetOffset();
    m_state = HVS_TRACKING_VEHICLE;
    pPed->DropEntityThatThisPedIsHolding(true);
    m_timer.Set(CTimer::GetTimeInMilliseconds(), CGeneral::GetRandomNumberInRange(150000, 250000));

    if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
        return new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, true, false);
    return CreateNextSubTask(pPed);
}

///////////////////////////////////////////////////////////////////////////////
// CTaskGangHasslePed

// hassleType: 0 eyes the ped up, 1 and 2 abuse it. When the hassle time runs out, type 0 ends, type 1 carries on and
// type 2 attacks the ped.
CTaskGangHasslePed::CTaskGangHasslePed(CPed *pPed, int32 hassleType, int32 hassleTimeMin, int32 hassleTimeMax)
    : CTaskComplex()
{
    m_pPed = pPed;
    m_hassleType = hassleType;
    m_hassleTimeMin = hassleTimeMin;
    m_hassleTimeMax = hassleTimeMax;
    m_animsReferenced = false;
    if (m_pPed)
        m_pPed->RegisterReference((CEntity **)&m_pPed);
}

CTaskGangHasslePed::~CTaskGangHasslePed()
{
    if (m_pPed)
        m_pPed->CleanUpOldReference((CEntity **)&m_pPed);
    if (m_animsReferenced)
    {
        int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        m_animsReferenced = false;
    }
}

CTask *CTaskGangHasslePed::CreateNextSubTask(CPed *pPed)
{
    float distMult = CGeneral::GetRandomNumberInRange(3.0f, 5.0f);
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT)
        return NULL;
    // the radii are the three constants at 86fc28..86fc30, which TaskPartner.cpp's XYOffset seeks read too, not the ones
    // the Standard seeks of TaskSeekEntity.cpp and TaskPolice.cpp read
    return new TTaskComplexSeekEntityStandard(m_pPed, 999999, 1000, TTaskComplexSeekEntityXYOffset::ms_fTargetRadius * distMult,
                                              TTaskComplexSeekEntityXYOffset::ms_fSlowDownDistance,
                                              TTaskComplexSeekEntityXYOffset::ms_fFollowNodeThresholdHeightChange,
                                              false, true);
}

CTask *CTaskGangHasslePed::CreateFirstSubTask(CPed *pPed)
{
    if (!m_pPed)
        return NULL;
    float distMult = CGeneral::GetRandomNumberInRange(3.0f, 5.0f);
    m_timer.Set(CTimer::GetTimeInMilliseconds(), CGeneral::GetRandomNumberInRange(m_hassleTimeMin, m_hassleTimeMax));
    // the radii are the three constants at 86fc28..86fc30, which TaskPartner.cpp's XYOffset seeks read too, not the ones
    // the Standard seeks of TaskSeekEntity.cpp and TaskPolice.cpp read
    return new TTaskComplexSeekEntityStandard(m_pPed, 999999, 1000, TTaskComplexSeekEntityXYOffset::ms_fTargetRadius * distMult,
                                              TTaskComplexSeekEntityXYOffset::ms_fSlowDownDistance,
                                              TTaskComplexSeekEntityXYOffset::ms_fFollowNodeThresholdHeightChange,
                                              false, true);
}

CTask *CTaskGangHasslePed::ControlSubTask(CPed *pPed)
{
    if (!m_pPed)
        return NULL;

    if (m_timer.IsOutOfTime())
    {
        if (m_hassleType == 2)
        {
            if (m_pSubTask->GetTaskType() != CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT)
                return new CTaskComplexKillPedOnFoot(m_pPed, -1, 0, 0, 0, 1);
        }
        else if (m_hassleType != 1)
            return NULL;
    }

    if (!m_animsReferenced)
    {
        if (CTaskComplexGangLeader::ShouldLoadGangAnims())
        {
            int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
            CAnimBlock *pAnimBlock = &CAnimManager::ms_aAnimBlocks[blockIndex];
            if (pAnimBlock->m_loaded != true)
            {
                CStreaming::RequestAnimations(blockIndex, STRFLAG_FORCE_LOAD);
            }
            else
            {
                CAnimManager::AddAnimBlockRef(blockIndex);
                m_animsReferenced = true;
            }
        }
    }
    else if (!CTaskComplexGangLeader::ShouldLoadGangAnims())
    {
        int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        m_animsReferenced = false;
    }

    if (m_animsReferenced && !pPed->IsPlayingHandSignal() && !pPed->GetPedIntelligence()->GetTaskSecondaryPartialAnim())
    {
        int32 randNum = CGeneral::GetRandomNumberInRange(0, 200);
        if (randNum > 50 && randNum < 56)
            pPed->GetPedIntelligence()->AddTaskSecondaryPartialAnim(new CTaskSimpleRunAnim(
                ANIM_GANG_PED, CTaskComplexGangLeader::GetRandomGangAmbientAnim(pPed, NULL), 4.0f, false));
        else if (randNum == 100)
            pPed->GetPedIntelligence()->AddTaskSecondaryPartialAnim(
                new CTaskComplexPlayHandSignalAnim((AnimationId)-1, 4.0f));
    }

    if (m_hassleType == 0)
        pPed->Say(CONTEXT_GLOBAL_EYEING_PED, 0, 1.0f, false, false, false);
    else if (m_hassleType == 1 || m_hassleType == 2)
        CTaskComplexGangLeader::DoGangAbuseSpeech(pPed, m_pPed);
    return m_pSubTask;
}

///////////////////////////////////////////////////////////////////////////////
// CTaskComplexStareAtPed

CTaskComplexStareAtPed::CTaskComplexStareAtPed(CPedGroup *pPedGroup, CPed *pPed, int32 timeout)
    : CTaskComplex()
{
    m_pPedGroup = pPedGroup;
    if (IsEntityPointerValid(pPed))
    {
        m_pPed = pPed;
        m_pPed->RegisterReference((CEntity **)&m_pPed);
    }
    else
        m_pPed = NULL;
    m_lookInitialised = false;
    m_timeout = timeout;
    m_animsReferenced = false;
}

CTaskComplexStareAtPed::~CTaskComplexStareAtPed()
{
    if (m_pPed)
        m_pPed->CleanUpOldReference((CEntity **)&m_pPed);
    if (m_animsReferenced)
    {
        int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        m_animsReferenced = false;
    }
}

CTask *CTaskComplexStareAtPed::Clone() const
{
    int32 time = m_timer.IsSet() ? m_timer.GetTimeLeft() : m_timeout;
    return new CTaskComplexStareAtPed(m_pPedGroup, m_pPed, time);
}

CTask *CTaskComplexStareAtPed::CreateNextSubTask(CPed *pPed)
{
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY)
    {
        int32 time = CGeneral::GetRandomNumberInRange(500, 1500);
        return new CTaskSimpleStandStill(time, false, false, 8.0f);
    }
    return new CTaskComplexTurnToFaceEntityOrCoord(m_pPed, CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                   CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
}

CTask *CTaskComplexStareAtPed::CreateFirstSubTask(CPed *pPed)
{
    m_timer.Set(CTimer::GetTimeInMilliseconds(), m_timeout);
    int32 time = CGeneral::GetRandomNumberInRange(500, 1500);
    return new CTaskSimpleStandStill(time, false, false, 8.0f);
}

CTask *CTaskComplexStareAtPed::ControlSubTask(CPed *pPed)
{
    bool finishTask = false;
    if (m_timer.IsSet() && m_timer.IsOutOfTime())
        finishTask = true;

    if (!m_animsReferenced)
    {
        if (CTaskComplexGangLeader::ShouldLoadGangAnims())
        {
            int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
            CAnimBlock *pAnimBlock = &CAnimManager::ms_aAnimBlocks[blockIndex];
            if (pAnimBlock->m_loaded != true)
            {
                CStreaming::RequestAnimations(blockIndex, STRFLAG_FORCE_LOAD);
            }
            else
            {
                CAnimManager::AddAnimBlockRef(blockIndex);
                m_animsReferenced = true;
            }
        }
    }
    else if (!CTaskComplexGangLeader::ShouldLoadGangAnims())
    {
        int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        m_animsReferenced = false;
    }

    if (m_pPed != NULL && !finishTask)
    {
        CTaskComplexGangLeader::DoGangAbuseSpeech(pPed, m_pPed);
        if (!m_lookInitialised)
        {
            g_ikChainMan.LookAt("TaskStareAtPed", pPed, m_pPed, 9999999, BONETAG_HEAD, NULL, true, 0.15f, 500, 3,
                                false);
            m_lookInitialised = true;
        }
        else
        {
            bool8 triggerLook = false;
            if (g_ikChainMan.GetLookAtEntity(pPed) != m_pPed)
                triggerLook = true;
            if (triggerLook)
                g_ikChainMan.LookAt("TaskStareAtPed", pPed, m_pPed, 9999999, BONETAG_HEAD, NULL, true, 0.15f, 500, 3,
                                    false);
        }

        if (m_animsReferenced && m_pPed && m_pPedGroup && m_pPedGroup->GetGroupMembership()->GetLeader())
        {
            CVector vec = m_pPed->GetPosition() - m_pPedGroup->GetGroupMembership()->GetLeader()->GetPosition();
            if (vec.MagnitudeSqr() <= 64.0f)
            {
                if (!pPed->GetPedIntelligence()->GetTaskSecondaryPartialAnim())
                {
                    float randNum = CGeneral::GetRandomNumberInRange(0, 100);
                    if (randNum == 50)
                        pPed->GetPedIntelligence()->AddTaskSecondaryPartialAnim(new CTaskSimpleRunAnim(
                            ANIM_GANG_PED, CTaskComplexGangLeader::GetRandomGangAmbientAnim(pPed, NULL), 4.0f, false));
                }
                return m_pSubTask;
            }
        }
    }

    if (g_ikChainMan.IsLooking(pPed))
        g_ikChainMan.AbortLookAt(pPed, 500);
    return NULL;
}

///////////////////////////////////////////////////////////////////////////////
// CTaskSimpleDoHandSignal

CTaskSimpleDoHandSignal::CTaskSimpleDoHandSignal()
    : CTaskSimple()
{
    m_initialised = false;
}

CTaskSimpleDoHandSignal::~CTaskSimpleDoHandSignal()
{
}

CTask *CTaskSimpleDoHandSignal::Clone() const
{
    CTaskSimpleDoHandSignal *pTask = new CTaskSimpleDoHandSignal();
    pTask->m_initialised = m_initialised;
    return pTask;
}

bool CTaskSimpleDoHandSignal::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    return true;
}

#ifdef NONMATCHING
// The code is the original's, but cl gives each `return false` its own copy of the epilogue (0x117 bytes against
// 0xf0), where the original has one that the other paths jump back to. Nested ifs, an else-if chain, a result local
// and returning from inside each branch didn't change it
bool CTaskSimpleDoHandSignal::ProcessPed(CPed *pPed)
{
    if (!pPed->GetIsOnScreen())
        return true;

    CTask *pTask = pPed->GetPedIntelligence()->GetTaskSecondaryPartialAnim();
    if (!m_initialised)
    {
        if (!pTask)
        {
            pPed->GetPedIntelligence()->AddTaskSecondaryPartialAnim(
                new CTaskComplexPlayHandSignalAnim((AnimationId)-1, 4.0f));
            m_initialised = true;
        }
        else if (pTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_HANDSIGNAL_ANIM)
            return true;
        else
        {
            pTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
        }
        return false;
    }
    else
    {
        if (pTask)
        {
            if (pTask->GetTaskType() != CTaskTypes::TASK_COMPLEX_HANDSIGNAL_ANIM)
                return true;
        }
        else
            return true;
    }
    return false;
}
#endif

///////////////////////////////////////////////////////////////////////////////
// CTaskComplexSignalAtPed

CTaskComplexSignalAtPed::CTaskComplexSignalAtPed(CPed *pPed, int32 initialPause, bool8 playAnimAtEnd)
    : CTaskComplex()
{
    m_pPed = pPed;
    m_initialPause = 0;  // original bug: initialPause is dropped, so the random pause (-1) never happens
    m_playAnimAtEnd = playAnimAtEnd;
    m_animsReferenced = false;
    if (m_pPed)
        m_pPed->RegisterReference((CEntity **)&m_pPed);
}

CTaskComplexSignalAtPed::~CTaskComplexSignalAtPed()
{
    if (m_animsReferenced)
    {
        int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        m_animsReferenced = false;
    }
    if (m_pPed)
        m_pPed->CleanUpOldReference((CEntity **)&m_pPed);
}

CTask *CTaskComplexSignalAtPed::CreateNextSubTask(CPed *pPed)
{
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY)
    {
        int32 pauseTime = m_initialPause;
        if (pauseTime == -1)
            pauseTime = CGeneral::GetRandomNumberInRange(0, 2000);
        return new CTaskSimpleStandStill(pauseTime, false, false, 8.0f);
    }
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_STAND_STILL)
        return new CTaskSimpleDoHandSignal();
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_DO_HAND_SIGNAL && m_animsReferenced && m_playAnimAtEnd)
        return new CTaskSimpleRunAnim(ANIM_GANG_PED, CTaskComplexGangLeader::GetRandomGangAmbientAnim(pPed, NULL), 4.0f,
                                      false);
    return NULL;
}

CTask *CTaskComplexSignalAtPed::CreateFirstSubTask(CPed *pPed)
{
    if (!m_pPed)
        return NULL;
    if (!CTaskComplexGangLeader::ShouldLoadGangAnims())
        return NULL;

    pPed->StopPlayingHandSignal();
    g_ikChainMan.LookAt("TaskSignalAtPed", pPed, m_pPed, 5000, BONETAG_HEAD, NULL, true, 0.15f, 500, 3, false);
    return new CTaskComplexTurnToFaceEntityOrCoord(m_pPed, CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                   CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
}

CTask *CTaskComplexSignalAtPed::ControlSubTask(CPed *pPed)
{
    if (!m_animsReferenced)
    {
        if (CTaskComplexGangLeader::ShouldLoadGangAnims())
        {
            int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
            CAnimBlock *pAnimBlock = &CAnimManager::ms_aAnimBlocks[blockIndex];
            if (pAnimBlock->m_loaded != true)
            {
                CStreaming::RequestAnimations(blockIndex, STRFLAG_FORCE_LOAD);
            }
            else
            {
                CAnimManager::AddAnimBlockRef(blockIndex);
                m_animsReferenced = true;
            }
        }
    }
    else if (!CTaskComplexGangLeader::ShouldLoadGangAnims())
    {
        int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        m_animsReferenced = false;
    }

    if (m_pPed)
    {
        CVector pedToTarget = m_pPed->GetPosition() - pPed->GetPosition();
        float heading = CGeneral::GetRadianAngleBetweenPoints(pedToTarget.x, pedToTarget.y, 0.0f, 0.0f);
        heading = CGeneral::LimitRadianAngle(heading);
        pPed->SetDesiredHeading(heading);
    }
    return m_pSubTask;
}

///////////////////////////////////////////////////////////////////////////////
// CTaskGoToVehicleAndLean

CTaskGoToVehicleAndLean::CTaskGoToVehicleAndLean(CVehicle *pVehicle, int32 time)
    : CTaskComplex()
{
    m_pVehicle = pVehicle;
    m_time = time;
    m_animsReferenced = false;
    if (m_pVehicle)
        m_pVehicle->RegisterReference((CEntity **)&m_pVehicle);
}

CTaskGoToVehicleAndLean::~CTaskGoToVehicleAndLean()
{
    if (m_animsReferenced)
    {
        int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        m_animsReferenced = false;
    }
    if (m_pVehicle)
        m_pVehicle->CleanUpOldReference((CEntity **)&m_pVehicle);
}

void CTaskGoToVehicleAndLean::DoTidyUp(CPed *pPed)
{
    if (m_pVehicle)
        m_pVehicle->m_nVehicleFlags.bHasGangLeaningOn = false;
    if (m_pSubTask)
        m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_IMMEDIATE, NULL);
}

bool CTaskGoToVehicleAndLean::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
        DoTidyUp(pPed);
        return true;
    }
    else
    {
        if (m_pSubTask->MakeAbortable(pPed, iPriority, pEvent))
        {
            DoTidyUp(pPed);
            return true;
        }
        else
        {
            return false;
        }
    }
}

CTask *CTaskGoToVehicleAndLean::CreateNextSubTask(CPed *pPed)
{
    if (!m_pVehicle)
    {
        DoTidyUp(pPed);
        return NULL;
    }

    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL)
    {
        CVector dirVec = m_pVehicle->GetMatrix().GetRight();
        if (!m_onRHS)
            dirVec = -dirVec;
        float heading = CGeneral::GetRadianAngleBetweenPoints(dirVec.x, dirVec.y, 0.0f, 0.0f);
        CGeneral::LimitRadianAngle(heading);  // original bug: the limited angle is thrown away
        return new CTaskSimpleAchieveHeading(heading, CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                             CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
    }

    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING ||
        m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_STAND_STILL)
    {
        if (m_animsReferenced)
            return new CTaskLeanOnVehicle(m_pVehicle, m_time, false);
        return new CTaskSimpleStandStill(500, false, false, 8.0f);
    }

    DoTidyUp(pPed);
    return NULL;
}

CVector CTaskGoToVehicleAndLean::CalcTargetPos(CPed *pPed)
{
    CColModel *colModel = &CModelInfo::GetColModel(m_pVehicle->GetModelIndex());
    CVector bBoxMin = colModel->GetBoundBox().m_vecMin;
    CVector bBoxMax = colModel->GetBoundBox().m_vecMax;
    CVector targetPos(0.0f, 0.0f, 0.0f);
    CVector carToPed = pPed->GetPosition() - m_pVehicle->GetPosition();
    float dot = DotProduct(carToPed, m_pVehicle->GetRight());
    if (dot > 0.0f)
    {
        targetPos.x = bBoxMax.x + 0.5f;
        m_onRHS = true;
    }
    else
    {
        targetPos.x = bBoxMin.x - 0.5f;
        m_onRHS = false;
    }
    return m_pVehicle->GetMatrix() * targetPos;
}

CTask *CTaskGoToVehicleAndLean::CreateFirstSubTask(CPed *pPed)
{
    if (!m_pVehicle || m_pVehicle->m_nVehicleFlags.bHasGangLeaningOn)
    {
        DoTidyUp(pPed);
        return NULL;
    }
    m_pVehicle->m_nVehicleFlags.bHasGangLeaningOn = true;
    m_targetPos = CalcTargetPos(pPed);
    if ((m_targetPos - pPed->GetPosition()).MagnitudeSqr() < 1.0f)
        return NULL;
    return new CTaskComplexGoToPointAndStandStill(PEDMOVE_WALK, m_targetPos, 0.05f, 2.0f, false, true);
}

CTask *CTaskGoToVehicleAndLean::ControlSubTask(CPed *pPed)
{
    if (!m_pVehicle)
    {
        DoTidyUp(pPed);
        return NULL;
    }
    if (pPed->GetPedIntelligence()->GetStaticCounter() > CPedIntelligence::ms_iStaticCounterStuckCount)
    {
        DoTidyUp(pPed);
        return NULL;
    }

    float speed = m_pVehicle->GetSpeed(pPed->GetPosition() - m_pVehicle->GetPosition()).Magnitude();
    if (m_pVehicle->pDriver || speed > 0.01f)
    {
        if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
        {
            DoTidyUp(pPed);
            return NULL;
        }
    }

    CVector targetPos = CalcTargetPos(pPed);
    CVector diffVec = targetPos - m_targetPos;
    float diffLenSqr = diffVec.MagnitudeSqr();
    if (diffLenSqr > 0.1f * 0.1f && m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
    {
        DoTidyUp(pPed);
        return NULL;
    }

    if (!m_animsReferenced)
    {
        if (CTaskComplexGangLeader::ShouldLoadGangAnims())
        {
            int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
            CAnimBlock *pAnimBlock = &CAnimManager::ms_aAnimBlocks[blockIndex];
            if (pAnimBlock->m_loaded != true)
            {
                CStreaming::RequestAnimations(blockIndex, STRFLAG_FORCE_LOAD);
            }
            else
            {
                CAnimManager::AddAnimBlockRef(blockIndex);
                m_animsReferenced = true;
            }
        }
    }
    else if (!CTaskComplexGangLeader::ShouldLoadGangAnims())
    {
        int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        m_animsReferenced = false;
    }
    return m_pSubTask;
}

///////////////////////////////////////////////////////////////////////////////
// CTaskLeanOnVehicle

CTaskLeanOnVehicle::CTaskLeanOnVehicle(CEntity *pEntity, int32 duration, bool8 doInstantly)
    : CTaskSimple()
{
    m_pEntity = pEntity;
    m_duration = duration;
    m_doInstantly = doInstantly;
    m_pAnim = NULL;
    m_prevAnimId = (AnimationId)-1;
    m_taskFinished = false;
    m_taskAborting = false;
    m_taskAborted = false;
    if (m_pEntity)
        m_pEntity->RegisterReference(&m_pEntity);
}

CTaskLeanOnVehicle::~CTaskLeanOnVehicle()
{
    if (m_pEntity)
        m_pEntity->CleanUpOldReference(&m_pEntity);
    if (m_pAnim)
        m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

CTask *CTaskLeanOnVehicle::Clone() const
{
    return new CTaskLeanOnVehicle(m_pEntity, m_duration, m_doInstantly);
}

bool CTaskLeanOnVehicle::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
        {
            m_pAnim->SetBlendDelta(-1000.0f);
            m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        m_taskAborted = true;
        pPed->m_pNOCollisionVehicle = NULL;
        return true;
    }
    m_taskAborting = true;
    return false;
}

void CTaskLeanOnVehicle::FinishAnimCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskLeanOnVehicle *pTask = (CTaskLeanOnVehicle *)pData;
    pTask->m_prevAnimId = (AnimationId)pAnim->GetAnimId();
    if (pTask->m_prevAnimId == ANIM_GANG_CARLEAN_OUT)
    {
        pAnim->SetBlendDelta(-1000.0f);
        pTask->m_taskFinished = true;
    }
    if (pTask->m_taskAborting && pTask->m_prevAnimId == ANIM_GANG_CARLEAN_IN)
    {
        pAnim->SetBlendDelta(-1000.0f);
        pTask->m_taskFinished = true;
    }
    pTask->m_pAnim = NULL;
}

bool CTaskLeanOnVehicle::ProcessPed(CPed *pPed)
{
    if (!m_pEntity)
        m_taskAborted = true;
    pPed->m_pNOCollisionVehicle = m_pEntity;

    int32 currAnimId = -1;
    if (m_pAnim)
        currAnimId = m_pAnim->GetAnimId();
    if (m_taskAborted)
    {
        pPed->m_pNOCollisionVehicle = NULL;
        return true;
    }

    pPed->SetMoveState(PEDMOVE_STILL);

    if (m_taskFinished)
    {
        CAnimBlendAssociation *pAnim =
            RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_GANG_CARLEAN_OUT);
        if (!pAnim)
        {
            pPed->m_pNOCollisionVehicle = NULL;
            return true;
        }
    }

    if (m_taskAborting)
    {
        if (currAnimId == ANIM_GANG_CARLEAN_IN)
            m_pAnim->SetBlendDelta(-8.0f);
        else if (currAnimId == ANIM_GANG_CARLEAN_LOOP)
        {
            m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_GANG_PED, ANIM_GANG_CARLEAN_OUT,
                                                   1000.0f);
            m_pAnim->SetFinishCallback(FinishAnimCB, this);
            return false;
        }
        else if (currAnimId == ANIM_GANG_CARLEAN_OUT)
            m_pAnim->SetSpeed(3.0f);
    }

    if (!m_pAnim)
    {
        if (m_prevAnimId == -1)
        {
            if (m_doInstantly)
            {
                if (m_duration >= 0)
                    m_taskTimer.Set(CTimer::GetTimeInMilliseconds(), m_duration);
                m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_GANG_PED,
                                                       ANIM_GANG_CARLEAN_LOOP, 1000.0f);
                m_pAnim->SetFinishCallback(FinishAnimCB, this);
            }
            else
            {
                m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_GANG_PED,
                                                       ANIM_GANG_CARLEAN_IN, 4.0f);
                m_pAnim->SetFinishCallback(FinishAnimCB, this);
            }
        }
        else if (m_prevAnimId == ANIM_GANG_CARLEAN_IN)
        {
            if (m_duration >= 0)
                m_taskTimer.Set(CTimer::GetTimeInMilliseconds(), m_duration);
            m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_GANG_PED, ANIM_GANG_CARLEAN_LOOP,
                                                   1000.0f);
            m_pAnim->SetFinishCallback(FinishAnimCB, this);
        }
    }
    else if (m_taskTimer.IsSet() && m_taskTimer.IsOutOfTime())
    {
        if (m_pAnim->GetAnimId() != ANIM_GANG_CARLEAN_OUT)
        {
            m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_GANG_PED, ANIM_GANG_CARLEAN_OUT,
                                                   1000.0f);
            m_pAnim->SetFinishCallback(FinishAnimCB, this);
        }
    }
    return false;
}

///////////////////////////////////////////////////////////////////////////////
// CTaskComplexPassObject

CTaskComplexPassObject::CTaskComplexPassObject(CPed *pPed, bool8 isPasser)
    : CTaskComplex()
{
    m_pPed = pPed;
    m_isPasser = isPasser;
    if (m_pPed)
        m_pPed->RegisterReference((CEntity **)&m_pPed);
}

CTaskComplexPassObject::~CTaskComplexPassObject()
{
    if (m_pPed)
        m_pPed->CleanUpOldReference((CEntity **)&m_pPed);
}

bool CTaskComplexPassObject::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    AbortIK(pPed);
    return true;
}

void CTaskComplexPassObject::AbortIK(CPed *pPed)
{
    if (g_ikChainMan.IsArmPointing(0, pPed))
        g_ikChainMan.AbortPointArm(0, pPed, 500);
}

CTask *CTaskComplexPassObject::CreateNextSubTask(CPed *pPed)
{
    if (m_pPed && m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY)
    {
        g_ikChainMan.PointArm("CTaskComplexPassObject", 0, pPed, NULL, -1, (RwV3d *)&m_targetPos, 0.25f, 250, 30.0f);
        return new CTaskSimpleStandStill(999999, false, false, 8.0f);
    }
    AbortIK(pPed);
    return NULL;
}

CTask *CTaskComplexPassObject::CreateFirstSubTask(CPed *pPed)
{
    if (m_pPed)
    {
        if (pPed->IsPlayer() || m_pPed->IsPlayer())
        {
            AbortIK(pPed);
            return NULL;
        }
        if (!m_isPasser)
            m_pEntity = m_pPed->GetEntityThatThisPedIsHolding();
        else
            m_pEntity = pPed->GetEntityThatThisPedIsHolding();
        if (m_pEntity)
            m_pEntity->RegisterReference(&m_pEntity);

        CVector vec = m_pPed->GetPosition() - pPed->GetPosition();
        float dist = vec.MagnitudeSqr();
        if (dist <= 2.25f)
        {
            m_timer.Set(CTimer::GetTimeInMilliseconds(), 1000);
            m_targetPos = m_pPed->GetPosition() + vec * 0.5f;
            return new CTaskComplexTurnToFaceEntityOrCoord(m_pPed, CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                           CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
        }
    }
    AbortIK(pPed);
    return NULL;
}

CTask *CTaskComplexPassObject::ControlSubTask(CPed *pPed)
{
    if (m_pPed)
    {
        if (m_timer.IsSet() && m_timer.IsOutOfTime())
        {
            // the receiver takes the object from the passer's hand into its own right hand
            if (!m_isPasser && m_pEntity)
            {
                CTaskSimpleHoldEntity *pTask =
                    (CTaskSimpleHoldEntity *)m_pPed->GetPedIntelligence()->FindTaskActiveByType(
                        CTaskTypes::TASK_SIMPLE_HOLD_ENTITY);
                if (pTask)
                {
                    CEntity *pEntity = pTask->GetEntityBeingHeld();
                    pTask->DropEntity(m_pPed, false);
                    CVector offset(0.0f, 0.0f, 0.0f);
                    pPed->GetPedIntelligence()->AddTaskSecondaryPartialAnim(
                        new CTaskSimpleHoldEntity(pEntity, &offset, PED_HANDR, 16, ANIM_STD_NUM, ANIM_STD_PED, true));
                }
            }
            AbortIK(pPed);
            return NULL;
        }
        return m_pSubTask;
    }
    AbortIK(pPed);
    return NULL;
}

///////////////////////////////////////////////////////////////////////////////
// CTaskComplexGangJoinRespond

CTaskComplexGangJoinRespond::CTaskComplexGangJoinRespond(bool8 response)
    : CTaskComplex()
{
    m_response = response;
    m_animsReferenced = false;
}

CTaskComplexGangJoinRespond::~CTaskComplexGangJoinRespond()
{
    if (m_animsReferenced)
    {
        int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        m_animsReferenced = false;
    }
}

bool CTaskComplexGangJoinRespond::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    return true;
}

CTask *CTaskComplexGangJoinRespond::CreateNextSubTask(CPed *pPed)
{
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_ANIM)
    {
        return NULL;
    }
    else
    {
        if (m_animsReferenced)
        {
            if (m_response == true)
            {
                return new CTaskSimpleRunAnim(ANIM_GANG_PED, ANIM_GANG_JOIN_YES, 4.0f, false);
            }
            else
            {
                return new CTaskSimpleRunAnim(ANIM_GANG_PED, ANIM_GANG_JOIN_NO, 4.0f, false);
            }
        }
        else
        {
            m_attempts++;

            if (m_attempts > 10)
            {
                return NULL;
            }
            else
            {
                return new CTaskSimpleStandStill(250, false, false, 8.0f);
            }
        }
    }
}

CTask *CTaskComplexGangJoinRespond::CreateFirstSubTask(CPed *pPed)
{
    m_attempts = 0;
    return new CTaskComplexTurnToFaceEntityOrCoord(FindPlayerPed(0),
                                                   CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                   CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
}

CTask *CTaskComplexGangJoinRespond::ControlSubTask(CPed *pPed)
{
    CVector vDir;
    vDir.FromSubtract(FindPlayerPed(-1)->GetPosition(), pPed->GetPosition());
    vDir.z = 0.0f;
    vDir.Normalise();
    float fDesiredHeading = CGeneral::GetRadianAngleBetweenPoints(vDir.x, vDir.y, 0.0f, 0.0f);
    fDesiredHeading = CGeneral::LimitRadianAngle(fDesiredHeading);
    pPed->SetDesiredHeading(fDesiredHeading);

    if (!m_animsReferenced)
    {
        if (CTaskComplexGangLeader::ShouldLoadGangAnims())
        {
            int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
            CAnimBlock *pAnimBlock = &CAnimManager::ms_aAnimBlocks[blockIndex];
            if (pAnimBlock->m_loaded != true)
            {
                CStreaming::RequestAnimations(blockIndex, STRFLAG_FORCE_LOAD);
            }
            else
            {
                CAnimManager::AddAnimBlockRef(blockIndex);
                m_animsReferenced = true;
            }
        }
    }
    else if (!CTaskComplexGangLeader::ShouldLoadGangAnims())
    {
        int32 blockIndex = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        m_animsReferenced = false;
    }
    return m_pSubTask;
}
