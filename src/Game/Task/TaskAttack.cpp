#include "TaskAttack.h"
#include <float.h>
#include "../Animation/AnimBlendAssocGroup.h"
#include "../Animation/AnimManager.h"
#include "../Audio/AudioEngine.h"
#include "../Audio/PC/GameAudioEvents.h"
#include "../Audio/PC/GlobalSpeechContexts.h"
#include "../Collision/ColModel.h"
#include "../Core/General.h"
#include "../Core/Timer.h"
#include "../Core/Wanted.h"
#include "../Core/player.h"
#include "../Event/Events.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PedType.h"
#include "../Peds/PlayerPed.h"
#include "../Vehicles/Vehicle.h"
#include "../Weapons/Weapon.h"
#include "TaskAnims.h"
#include "TaskBasic.h"
#include "TaskCar.h"
#include "TaskGoTo.h"
#include "TaskSecondary.h"
#include "TaskSeekEntity.h"

CTaskComplexRoadRage::CTaskComplexRoadRage(CPed *pTargetPed)
    : CTaskComplex(),
      m_pTargetPed(pTargetPed)
{
    if (m_pTargetPed)
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
}

CTaskComplexRoadRage::~CTaskComplexRoadRage()
{
    if (m_pTargetPed)
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
}

bool CTaskComplexRoadRage::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
}

CTaskComplexKillAllThreats::CTaskComplexKillAllThreats(const uint32 nDuckingConditions, const uint32 nTimeToDuck,
                                                       const uint32 nPercentageDuckChance)
    : CTaskComplex(),
      m_nDuckingConditions(nDuckingConditions),
      m_nTimeToDuck(nTimeToDuck),
      m_nPercentageDuckChance(nPercentageDuckChance)
{
}

CTaskComplexKillAllThreats::~CTaskComplexKillAllThreats()
{
}

CPed *CTaskComplexKillAllThreats::GetNextThreatPed(CPed &ped) const
{
    CPedIntelligence *pPedIntelligence = ped.GetPedIntelligence();
    CEntity **ppNearbyPeds = pPedIntelligence->GetNearbyPeds();
    const int iMaxNumPeds = 16;
    CPed *pThreatPed = NULL;
    int iThreatPedAcquaintanceType;
    CPedAcquaintanceScanner scanner(true, false, false);
    scanner.FindClosestAcquaintance(ped, ACQUAINTANCE_TYPE_PED_HATE, ppNearbyPeds, iMaxNumPeds, pThreatPed,
                                    iThreatPedAcquaintanceType);
    return pThreatPed;
}

CTask *CTaskComplexKillAllThreats::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

CTaskComplexKillPedGroupOnFoot::CTaskComplexKillPedGroupOnFoot(const int iGroupID, CPed *pCurrentPed)
    : CTaskComplex(),
      m_iGroupID(iGroupID),
      m_pCurrentPed(pCurrentPed)
{
    if (m_pCurrentPed)
        m_pCurrentPed->RegisterReference((CEntity **)&m_pCurrentPed);
}

CTaskComplexKillPedGroupOnFoot::~CTaskComplexKillPedGroupOnFoot()
{
    if (m_pCurrentPed)
        m_pCurrentPed->CleanUpOldReference((CEntity **)&m_pCurrentPed);
}

CTask *CTaskComplexKillPedGroupOnFoot::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

CTask *CTaskComplexKillPedGroupOnFoot::CreateSubTask(const int iSubTaskType, CPed *pPed) const
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        pSubTask = new CTaskComplexKillPedOnFoot(m_pCurrentPed, -1, CTaskComplexKillPedOnFoot::NO_DUCKING, 0, 0,
                                                 CTaskComplexKillPedOnFoot::COMPETENCE_AVERAGE);
        break;
    case CTaskTypes::TASK_SIMPLE_LOOK_ABOUT:
        pSubTask = new CTaskSimpleLookAbout(CGeneral::GetRandomNumberInRange(3000, 4000));
        break;
    case CTaskTypes::TASK_NONE:
        pSubTask = new CTaskSimpleNone();
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CPed *CTaskComplexKillPedGroupOnFoot::ComputeNearestLivingGroupPed(const CPed &ped, const bool bFlag) const
{
    CPedGroup &group = CPedGroups::ms_groups[m_iGroupID];
    const CPedGroupMembership &membership = *group.GetGroupMembership();
    CEntity *pLeaderTargetEntity = NULL;
    if (!bFlag)
    {
        CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(&ped);
        if (pPedGroup)
        {
            CPed *pLeader = pPedGroup->GetGroupMembership()->GetLeader();
            if (pLeader && pLeader != &ped)
            {
                pLeaderTargetEntity = pLeader->m_pEntLockOnTarget;
                if (pLeaderTargetEntity == NULL || !pLeaderTargetEntity->GetIsTypePed())
                    pLeaderTargetEntity = ComputeNearestLivingGroupPed(*pLeader, true);
            }
        }
    }
    CPed *pNearestLiving = NULL;
    float fMinDist2 = FLT_MAX;
    int i;
    for (i = 0; i < CPedGroupMembership::MAX_NUM_MEMBERS; i++)
    {
        CPed *pMember = membership.GetMember(i);
        if (pMember && pMember != pLeaderTargetEntity && pMember->IsAlive() && pMember->m_nHealth > 0.0f &&
            pMember != &ped && !CPedGroups::AreInSameGroup(pMember, &ped))
        {
            CVector vDiff;
            vDiff.FromSubtract(pMember->GetPosition(), ped.GetPosition());
            const float fDist2 = vDiff.MagnitudeSqr();
            if (fDist2 < fMinDist2)
            {
                bool bCanPursue = true;
                if (pMember->IsPlayer() && pMember->GetPlayerWanted()->m_nCopsInPursuit > 0)
                    bCanPursue = ped.GetPedType() == PEDTYPE_COP || ped.GetCharCreatedBy() != RANDOM_CHAR;
                if (bCanPursue)
                {
                    fMinDist2 = fDist2;
                    pNearestLiving = pMember;
                }
            }
        }
    }
    if (pNearestLiving)
        pLeaderTargetEntity = pNearestLiving;
    return (CPed *)pLeaderTargetEntity;
}

CTaskSimpleStealthKill::CTaskSimpleStealthKill(bool bAttacker, CPed *pOtherPed, AssocGroupId nAnimGroup)
    : CTaskSimple(),
      m_bAttacker(bAttacker),
      m_pOtherPed(pOtherPed),
      m_nAnimGroup(nAnimGroup),
      m_bIsFinished(false),
      m_bAnimAdded(false),
      m_pAnim(NULL),
      m_nWaitForAnimCounter(0)
{
    if (m_pOtherPed)
        m_pOtherPed->RegisterReference((CEntity **)&m_pOtherPed);
}

CTaskSimpleStealthKill::~CTaskSimpleStealthKill()
{
    if (m_pOtherPed)
        m_pOtherPed->CleanUpOldReference((CEntity **)&m_pOtherPed);
    if (m_pAnim)
        m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

bool CTaskSimpleStealthKill::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
        {
            m_pAnim->SetBlendDelta(-1000.0f);
            m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        m_bIsFinished = true;
        return true;
    }
    else if (iPriority == ABORT_PRIORITY_URGENT && !m_bAttacker && m_pAnim &&
             m_pAnim->GetAnimId() == ANIM_STEALTH_HIT_PART2 && pEvent &&
             pEvent->GetEventType() == CEventTypes::EVENT_DAMAGE &&
             ((CEventDamage *)pEvent)->GetInflictor() == m_pOtherPed)
    {
        m_bIsFinished = true;
        m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
        m_pAnim = NULL;
        return true;
    }
    return false;
}

void CTaskSimpleStealthKill::FinishAnimStealthKillCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleStealthKill *pTask = (CTaskSimpleStealthKill *)pData;
    if (pAnim->GetAnimId() == ANIM_STEALTH_ATTACK || pAnim->GetAnimId() == ANIM_STEALTH_HIT_PART2)
        pTask->m_bIsFinished = true;
    pTask->m_pAnim = NULL;
}

CTaskComplexKillPedFromBoat::CTaskComplexKillPedFromBoat(CPed *pTargetPed)
    : CTaskComplex(),
      m_pTargetPed(pTargetPed)
{
    if (m_pTargetPed)
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
}

CTaskComplexKillPedFromBoat::~CTaskComplexKillPedFromBoat()
{
    if (m_pTargetPed)
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
}

CTask *CTaskComplexKillPedFromBoat::CreateNextSubTask(CPed *pPed)
{
    return new CTaskSimpleStandStill(0, true, false, 8.0f);
}

CTask *CTaskComplexKillPedFromBoat::CreateFirstSubTask(CPed *pPed)
{
    pPed->m_nPedFlags.bStayInSamePlace = true;
    return new CTaskSimpleStandStill(0, true, false, 8.0f);
}

CTask *CTaskComplexKillPedFromBoat::ControlSubTask(CPed *pPed)
{
    CTask *pReturnTask = m_pSubTask;
    switch (pReturnTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        if (pPed->GetPedType() == PEDTYPE_COP && m_pTargetPed && m_pTargetPed->IsPlayer() &&
            FindPlayerWanted(-1)->m_WantedLevel != WANTED_CLEAN &&
            m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            pReturnTask = new CTaskComplexKillPedOnFoot(m_pTargetPed, -1, CTaskComplexKillPedOnFoot::NO_DUCKING, 0, 0,
                                                        CTaskComplexKillPedOnFoot::COMPETENCE_AVERAGE);
        break;
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        if (pPed->GetPedType() == PEDTYPE_COP && m_pTargetPed && m_pTargetPed->IsPlayer())
        {
            if (m_pTargetPed->m_nPedFlags.bInVehicle && m_pTargetPed->m_pMyVehicle)
            {
                if (m_pTargetPed->m_pMyVehicle->m_VehicleAudioEntity.m_VehicleAudioSetting.VehicleAudioType == AE_BOAT)
                    AudioEngine.SayPedless(AUDIO_EVENT_SPEECH_PED, CONTEXT_GLOBAL_POLICE_BOAT, pPed, 0, 1.0f, false,
                                           false, false);
            }
            else if (m_pTargetPed->m_nPhysicalFlags.bIsInWater)
                AudioEngine.SayPedless(AUDIO_EVENT_SPEECH_PED, CONTEXT_GLOBAL_POLICE_OVERBOARD, pPed, 0, 1.0f, false,
                                       false, false);
        }
        if (pPed->GetPedType() == PEDTYPE_COP && m_pTargetPed && m_pTargetPed->IsPlayer() &&
            FindPlayerWanted(-1)->m_WantedLevel == WANTED_CLEAN &&
            m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            pReturnTask = new CTaskSimpleStandStill(0, true, false, 8.0f);
        break;
    }
    return pReturnTask;
}

bool CTaskSimpleSetCharIgnoreWeaponRangeFlag::ProcessPed(CPed *pPed)
{
    pPed->m_nPedFlags.bIgnoreWeaponRange = m_bIgnoreRange;
    return true;
}

CTaskComplexSeekCoverUntilTargetDead::CTaskComplexSeekCoverUntilTargetDead(const int iGroupId)
    : CTaskComplex(),
      m_iGroupId(iGroupId),
      m_pTargetPed(NULL),
      m_pCoverPed(NULL)
{
}

CTaskComplexSeekCoverUntilTargetDead::CTaskComplexSeekCoverUntilTargetDead(CPed *pTargetPed)
    : CTaskComplex(),
      m_iGroupId(-1),
      m_pTargetPed(pTargetPed),
      m_pCoverPed(NULL)
{
    if (m_pTargetPed)
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
}

CTaskComplexSeekCoverUntilTargetDead::~CTaskComplexSeekCoverUntilTargetDead()
{
    if (m_pTargetPed)
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
    if (m_pCoverPed)
        m_pCoverPed->CleanUpOldReference((CEntity **)&m_pCoverPed);
}

CTask *CTaskComplexSeekCoverUntilTargetDead::CreateNextSubTask(CPed *pPed)
{
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_STAND_STILL)
        return NULL;
    return CreateFirstSubTask(pPed);
}

CPed *CTaskComplexSeekCoverUntilTargetDead::GetTargetPed() const
{
    // with a group: its leader if alive, else its first living follower; without one, the target ped if alive
    CPed *pTargetPed = NULL;
    if (m_iGroupId >= 0)
    {
        CPed *p = CPedGroups::ms_groups[m_iGroupId].GetGroupMembership()->GetLeader();
        if (p && p->IsAlive())
            pTargetPed = p;
        else
        {
            for (int i = 0; i < CPedGroupMembership::LEADER; i++)
            {
                CPed *pMember = CPedGroups::ms_groups[m_iGroupId].GetGroupMembership()->GetMember(i);
                if (pMember && pMember->IsAlive())
                {
                    pTargetPed = pMember;
                    break;
                }
            }
        }
    }
    else if (m_pTargetPed && m_pTargetPed->IsAlive())
        pTargetPed = m_pTargetPed;
    return pTargetPed;
}

CPed *CTaskComplexSeekCoverUntilTargetDead::GetCoverPed(CPed *pPed) const
{
    float fClosest2 = FLT_MAX;
    CPed *pCoverPed = NULL;
    CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(pPed);
    if (pPedGroup)
    {
        for (int i = 0; i < CPedGroupMembership::MAX_NUM_MEMBERS; i++)
        {
            CPed *pMember = pPedGroup->GetGroupMembership()->GetMember(i);
            if (pMember && pMember != pPed && !pMember->GetWeapon()->IsTypeMelee() && pMember->IsAlive())
            {
                CVector vDiff;
                vDiff.FromSubtract(pPed->GetPosition(), pMember->GetPosition());
                const float f2 = vDiff.MagnitudeSqr();
                if (f2 < fClosest2)
                {
                    fClosest2 = f2;
                    pCoverPed = pMember;
                }
            }
        }
    }
    return pCoverPed;
}

CTask *CTaskComplexRoadRage::CreateSubTask(const int iSubTaskType, CPed *pPed) const
{
    if (m_pTargetPed == NULL)
        return NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        return new CTaskComplexKillPedOnFoot(m_pTargetPed, -1, CTaskComplexKillPedOnFoot::NO_DUCKING, 0, 0,
                                             CTaskComplexKillPedOnFoot::COMPETENCE_AVERAGE);
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        return new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, true, false);
    case CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY:
        return new CTaskComplexTurnToFaceEntityOrCoord(m_pTargetPed, CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                       CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
    case CTaskTypes::TASK_SIMPLE_SHAKE_FIST:
        return new CTaskSimpleShakeFist();
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        if (m_pTargetPed->m_pMyVehicle)
        {
            float inflictorRadius =
                CModelInfo::GetColModel(m_pTargetPed->m_pMyVehicle->GetModelIndex()).GetBoundRadius();
            // Android passes 2.0f twice here; the original reads the template's constants
            return new TTaskComplexSeekEntityStandard(m_pTargetPed->m_pMyVehicle, 20000, 1000, inflictorRadius + 1.0f,
                                                      TTaskComplexSeekEntityStandard::ms_fSlowDownDistance,
                                                      TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange,
                                                      true, true);
        }
        return new CTaskComplexKillPedOnFoot(m_pTargetPed, -1, CTaskComplexKillPedOnFoot::NO_DUCKING, 0, 0,
                                             CTaskComplexKillPedOnFoot::COMPETENCE_AVERAGE);
    case CTaskTypes::TASK_COMPLEX_DESTROY_CAR:
        if (m_pTargetPed->m_pMyVehicle)
            return new CTaskComplexDestroyCar(m_pTargetPed->m_pMyVehicle, 0, 0, 0);
        return new CTaskComplexKillPedOnFoot(m_pTargetPed, -1, CTaskComplexKillPedOnFoot::NO_DUCKING, 0, 0,
                                             CTaskComplexKillPedOnFoot::COMPETENCE_AVERAGE);
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER:
        return new CTaskComplexEnterCarAsDriver(pPed->m_pMyVehicle);
    case CTaskTypes::TASK_FINISHED:
        return NULL;
    }
    return NULL;
}

CTask *CTaskComplexKillAllThreats::CreateNextSubTask(CPed *pPed)
{
    // the original has the stand-still case (CreateFirstSubTask's fallback) and sets NULL in each branch
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        pNextSubTask = NULL;
        break;
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
    {
        CPed *pThreatPed = GetNextThreatPed(*pPed);
        if (pThreatPed)
            pNextSubTask =
                new CTaskComplexKillPedOnFoot(pThreatPed, -1, m_nDuckingConditions, m_nTimeToDuck,
                                              m_nPercentageDuckChance, CTaskComplexKillPedOnFoot::COMPETENCE_AVERAGE);
        else
            pNextSubTask = NULL;
        break;
    }
    }
    return pNextSubTask;
}

CTask *CTaskComplexKillAllThreats::CreateFirstSubTask(CPed *pPed)
{
    CPed *pThreatPed = GetNextThreatPed(*pPed);
    if (pThreatPed)
        return new CTaskComplexKillPedOnFoot(pThreatPed, -1, m_nDuckingConditions, m_nTimeToDuck,
                                             m_nPercentageDuckChance, CTaskComplexKillPedOnFoot::COMPETENCE_AVERAGE);
    return new CTaskSimpleStandStill(0, false, false, 8.0f);
}

CTask *CTaskComplexKillPedGroupOnFoot::CreateNextSubTask(CPed *pPed)
{
    if (m_pCurrentPed)
    {
        m_pCurrentPed->CleanUpOldReference((CEntity **)&m_pCurrentPed);
        m_pCurrentPed = NULL;
    }
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_NONE:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_LOOK_ABOUT:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        // the target died: go for the group's next nearest living member, or look about when none is left
        m_pCurrentPed = ComputeNearestLivingGroupPed(*pPed, false);
        if (m_pCurrentPed == NULL)
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_LOOK_ABOUT, pPed);
        else
        {
            m_pCurrentPed->RegisterReference((CEntity **)&m_pCurrentPed);
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
        }
        break;
    }
    return pNextSubTask;
}

CTask *CTaskComplexKillPedGroupOnFoot::CreateFirstSubTask(CPed *pPed)
{
    if (m_pCurrentPed == NULL)
    {
        m_pCurrentPed = ComputeNearestLivingGroupPed(*pPed, false);
        if (m_pCurrentPed == NULL)
            return CreateSubTask(CTaskTypes::TASK_NONE, pPed);
        m_pCurrentPed->RegisterReference((CEntity **)&m_pCurrentPed);
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
    }
    if (CPedGroups::AreInSameGroup(pPed, m_pCurrentPed))
        return CreateSubTask(CTaskTypes::TASK_NONE, pPed);
    return CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
}

void CTaskSimpleStealthKill::ManageAnim(CPed *pPed)
{
    CAnimBlock *pAnimBlock = CAnimManager::GetAnimBlendAssoc(m_nAnimGroup)->GetAnimBlock();
    if (pAnimBlock == NULL || !pAnimBlock->m_loaded)
    {
        m_nWaitForAnimCounter += CTimer::GetTimeElapsedInMilliseconds();
        if (m_nWaitForAnimCounter > 10000)  // give up after 10 s without the anim block
            m_bIsFinished = true;
        return;
    }
    if (m_bAttacker)
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_nAnimGroup, ANIM_STEALTH_ATTACK, 8.0f);
    else if (!m_bAnimAdded)
        m_pAnim =
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_nAnimGroup, ANIM_STEALTH_HIT_PART1, 8.0f);
    else
    {
        m_pAnim =
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_nAnimGroup, ANIM_STEALTH_HIT_PART2, 8.0f);
        CPedDamageResponseCalculator damageResponseCalculator(
            m_pOtherPed, CPedDamageResponseCalculator::ms_fStealthKillDamage, m_pOtherPed->GetWeapon()->GetWeaponType(),
            PED_SPHERE_CHEST, false);
        CEventDamage event(m_pOtherPed, CTimer::GetTimeInMilliseconds(), m_pOtherPed->GetWeapon()->GetWeaponType(),
                           PED_SPHERE_CHEST, 0, false, pPed->m_nPedFlags.bInVehicle);
        if (event.AffectsPed(pPed))
        {
            damageResponseCalculator.ComputeDamageResponse(pPed, event.GetDamageResponseData(), true);
            event.SetAnimInfo(m_nAnimGroup, ANIM_STEALTH_HIT_PART2, 8.0f, 1.0f);
            event.SetAnimAdded();
            pPed->GetPedIntelligence()->AddEvent(event, false);
        }
    }
    m_pAnim->SetFinishCallback(FinishAnimStealthKillCB, this);
    m_bAnimAdded = true;
}

CTask *CTaskComplexRoadRage::CreateFirstSubTask(CPed *pPed)
{
    if (m_pTargetPed == NULL)
        return NULL;
    if (pPed->m_pMyVehicle && pPed->m_nPedFlags.bInVehicle && m_pTargetPed->GetPedType() != PEDTYPE_COP)
    {
        if (pPed->m_nPedType >= PEDTYPE_GANG1 && pPed->m_nPedType <= PEDTYPE_GANG10)
        {
            pPed->GiveDelayedWeapon(WEAPONTYPE_PISTOL, 2000);
            pPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
        }
        else
        {
            int32 rand = CGeneral::GetRandomNumberInRange(0, 100);
            if (rand < 50)
            {
                eWeaponType weaponType;
                rand = CGeneral::GetRandomNumberInRange(0, 100);
                if (rand <= 33)
                    weaponType = WEAPONTYPE_BASEBALLBAT;
                else if (rand <= 66)
                    weaponType = WEAPONTYPE_GOLFCLUB;
                else
                    weaponType = WEAPONTYPE_SHOVEL;
                pPed->GiveDelayedWeapon(weaponType, 1);
                pPed->SetCurrentWeapon(weaponType);
            }
        }
        g_InterestingEvents.Add(CInterestingEvents::ERoadRage, pPed);
        if (!m_pTargetPed->m_nPedFlags.bInVehicle)
            return CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR, pPed);
    }
    return NULL;
}

CTask *CTaskComplexRoadRage::CreateNextSubTask(CPed *pPed)
{
    CTask *pNewSubTask = NULL;
    if (m_pTargetPed == NULL)
        return NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_DESTROY_CAR:
        pNewSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        pNewSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_SHAKE_FIST:
        pNewSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        if (m_pTargetPed->m_nPedFlags.bInVehicle && m_pTargetPed->m_pMyVehicle &&
            pPed->GetWeapon() && pPed->GetWeapon()->m_eWeaponType != WEAPONTYPE_UNARMED)
            pNewSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_DESTROY_CAR, pPed);
        else
            pNewSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY:
        pNewSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_SHAKE_FIST, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        if (!pPed->m_nPedFlags.bInVehicle)
            pNewSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY, pPed);
        else
            pNewSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER:
        if (pPed->m_pMyVehicle)
        {
            pPed->m_pMyVehicle->AutoPilot.Mission = CAutoPilot::MISSION_CRUISE;
            pPed->m_pMyVehicle->AutoPilot.CruiseSpeed = 10;
        }
        pNewSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    }
    return pNewSubTask;
}

#ifdef NONMATCHING
// Only register allocation differs: the original keeps pNewSubTask in ebx and the ped it's looking at in edi, and
// this swaps them. Case order, inlining the distance test, a local for the target, returning from each case and an
// if/else around the switch don't change it.
CTask *CTaskComplexRoadRage::ControlSubTask(CPed *pPed)
{
    CTask *pNewSubTask = m_pSubTask;
    if (m_pTargetPed == NULL)
    {
        m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, NULL);
        return pNewSubTask;
    }
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        // too far from the target on foot: go back to the car
        if (pPed->m_pMyVehicle)
        {
            CVector targetDir = m_pTargetPed->GetPosition() - pPed->GetPosition();
            float targetDist = targetDir.MagnitudeSqr();
            if (targetDist > 20.0f * 20.0f)
                pNewSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER, pPed);
        }
        break;
    case CTaskTypes::TASK_COMPLEX_DESTROY_CAR:
        if (!m_pTargetPed->m_nPedFlags.bInVehicle)
            pNewSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
        else if (pPed->m_pMyVehicle)
        {
            CVector targetDir = m_pTargetPed->GetPosition() - pPed->GetPosition();
            float targetDist = targetDir.MagnitudeSqr();
            if (targetDist > 20.0f * 20.0f)
                pNewSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER, pPed);
        }
        break;
    }
    return pNewSubTask;
}
#endif

static const float STEALTH_KILL_RANGE_OFFSET = 1.0f;
static const float STEALTH_KILL_RANGE_ERROR = 0.02f;
static const float STEALTH_KILL_RANGE_MOVERATE = 0.05f;

#ifdef NONMATCHING
// Only `push edi` differs: the original saves edi after the two `return true` tests, which jump forward to a shared
// block at the end, and this saves it at entry. Separate `if (...) return true;` statements keep the save late but
// put the return block right after the tests; nesting the body, `else`, and moving the m_bAnimAdded test don't help.
bool CTaskSimpleStealthKill::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished || m_pOtherPed == NULL)
        return true;
    if (m_pAnim == NULL)
    {
        if (!m_bAttacker)
            pPed->SetPedState(PED_DIE_BY_STEALTH);
        ManageAnim(pPed);
    }
    if (m_pAnim == NULL && m_bAnimAdded)
        return false;
    pPed->m_ik.SetFlag(PEDIK_SLOPE_PITCH);
    CVector vecDelta = m_pOtherPed->GetPosition() - pPed->GetPosition();
    if (m_bAttacker)
    {
        // the attacker closes in to STEALTH_KILL_RANGE_OFFSET from the victim
        float fDist = vecDelta.Magnitude() - STEALTH_KILL_RANGE_OFFSET;
        if (CMaths::Abs(fDist) > STEALTH_KILL_RANGE_ERROR)
        {
            float fMove = CTimer::GetTimeStep() * STEALTH_KILL_RANGE_MOVERATE;
            if (fDist > fMove)
                fDist = fMove;
            pPed->m_extractedVelocity.x = 0.0f;
            pPed->m_extractedVelocity.y = fDist;
        }
        pPed->m_fDesiredHeading = CMaths::ATan2(-vecDelta.x, vecDelta.y);
    }
    else if (m_pAnim == NULL || m_pAnim->GetAnimId() == ANIM_STEALTH_HIT_PART1)
    {
        // the victim turns its back on the attacker
        vecDelta *= -1.0f;
        pPed->m_fDesiredHeading = CMaths::ATan2(-vecDelta.x, vecDelta.y);
    }
    return false;
}
#endif

// The condition tests m_pCoverPed first, as Android's does
CTask *CTaskComplexSeekCoverUntilTargetDead::CreateFirstSubTask(CPed *pPed)
{
    if (m_pTargetPed)
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
    if (m_pCoverPed)
        m_pCoverPed->CleanUpOldReference((CEntity **)&m_pCoverPed);
    m_pCoverPed = GetCoverPed(pPed);
    m_pTargetPed = GetTargetPed();
    if (m_pCoverPed && m_pTargetPed)
    {
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
        m_pCoverPed->RegisterReference((CEntity **)&m_pCoverPed);
        CTaskComplexSequence *pTaskSeq = new CTaskComplexSequence();
        TTaskComplexSeekEntityRadiusAngleOffset *p = new TTaskComplexSeekEntityRadiusAngleOffset(
            m_pCoverPed, 50000, 1000, 1.0f, TTaskComplexSeekEntityRadiusAngleOffset::ms_fSlowDownDistance,
            TTaskComplexSeekEntityRadiusAngleOffset::ms_fFollowNodeThresholdHeightChange, true, true);
        CEntitySeekPosCalculatorRadiusAngleOffset r(1.5f, PI);
        p->SetEntitySeekPosCalculator(r);
        pTaskSeq->AddTask(p);
        pTaskSeq->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(m_pTargetPed,
                                                                  CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                                  CTaskSimpleAchieveHeading::ms_fHeadingTolerance));
        pTaskSeq->AddTask(new CTaskSimpleStandStill(2000, false, false, 8.0f));
        return pTaskSeq;
    }
    return NULL;
}

CTask *CTaskComplexSeekCoverUntilTargetDead::ControlSubTask(CPed *pPed)
{
    if (m_pTargetPed == NULL || !m_pTargetPed->IsAlive())
    {
        if (m_pTargetPed)
            m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
        m_pTargetPed = GetTargetPed();
        if (m_pTargetPed)
            m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
        if (m_pTargetPed == NULL)
        {
            if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                return new CTaskSimpleStandStill(-1, false, false, 8.0f);
        }
    }
    if (m_pCoverPed == NULL || !m_pCoverPed->IsAlive())
    {
        if (m_pCoverPed)
            m_pCoverPed->CleanUpOldReference((CEntity **)&m_pCoverPed);
        // original bug: the new cover ped is the target (GetTargetPed), not GetCoverPed(pPed)
        m_pCoverPed = GetTargetPed();
        if (m_pCoverPed)
            m_pCoverPed->RegisterReference((CEntity **)&m_pCoverPed);
        if (m_pCoverPed == NULL)
        {
            if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                return new CTaskSimpleStandStill(-1, false, false, 8.0f);
        }
        else if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
        {
            CTaskComplexSequence *pTaskSeq = new CTaskComplexSequence();
            TTaskComplexSeekEntityRadiusAngleOffset *p = new TTaskComplexSeekEntityRadiusAngleOffset(
                m_pCoverPed, 50000, 1000, 1.0f, TTaskComplexSeekEntityRadiusAngleOffset::ms_fSlowDownDistance,
                TTaskComplexSeekEntityRadiusAngleOffset::ms_fFollowNodeThresholdHeightChange, true, true);
            CEntitySeekPosCalculatorRadiusAngleOffset r(1.5f, PI);
            p->SetEntitySeekPosCalculator(r);
            pTaskSeq->AddTask(p);
            pTaskSeq->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(
                m_pTargetPed, CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                CTaskSimpleAchieveHeading::ms_fHeadingTolerance));
            pTaskSeq->AddTask(new CTaskSimpleStandStill(2000, false, false, 8.0f));
            return pTaskSeq;
        }
    }
    return m_pSubTask;
}
