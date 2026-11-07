#include <math.h>
#include "Events.h"
#include "EventSources.h"
#include "EventTypes.h"
#include "../Core/General.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Core/player.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PedType.h"
#include "../Peds/PlayerPed.h"
#include "../Ragdoll/IKChain.h"
#include "../Task/TaskTypes.h"
#include "../Vehicles/Vehicle.h"

class CDecisionMakerTypes
{
public:
    static CDecisionMakerTypes *GetDecisionMakerTypes();
    void MakeDecision(const CPed &ped, const int iEventType, const int iEventSourceType, const bool bInVehicle,
                      const int iTaskToAvoid1, const int iTaskToAvoid2, const int iTaskToAvoid3, const int iTaskToSeek,
                      const bool bUseInGroupDecisionMaker, int16 &iTaskType, int16 &iFacialTaskType) const;
    int MakeDecision(const CPedGroup &pedGroup, const int iEventType, const int iEventSourceType, const bool bInVehicle,
                     const int iTaskToAvoid1, const int iTaskToAvoid2, const int iTaskToAvoid3,
                     const int iTaskToSeek) const;
};

CEvent::CEvent()
{
    m_iAccumulatedTime = 0;
    m_bIsPersistent = false;
}

CEvent::~CEvent()
{
}

void *CEvent::operator new(size_t nSize)
{
    return CPools::GetEventPool().New();
}

void CEvent::operator delete(void *pVoid)
{
    CPools::GetEventPool().Delete((CEvent *)pVoid);
}

bool CEvent::IsValid(CPed *pPed) const
{
    return m_bIsPersistent || m_iAccumulatedTime <= GetLifeTime();
}

float CEvent::CalcSoundLevelIncrement(float fOrig, float fAdd)
{
    if (fAdd == 0.0f)
        return 0.0f;
    if (fOrig == 0.0f)
        return fAdd;
    fOrig = powf(10.0f, fOrig * 0.1f);
    fAdd = powf(10.0f, fAdd * 0.1f);
    return 10.0f * log10f((fOrig + fAdd) / fOrig);
}

CInformFriendsEvent::CInformFriendsEvent()
{
    m_pPedToInform = NULL;
    m_pEvent = NULL;
    m_informTime = -1;
}

CInformFriendsEvent::~CInformFriendsEvent()
{
    Flush();
}

void CInformFriendsEvent::Flush()
{
    if (m_pPedToInform)
    {
        m_pPedToInform->CleanUpOldReference((CEntity **)&m_pPedToInform);
        m_pPedToInform = NULL;
    }
    if (m_pEvent)
    {
        delete m_pEvent;
        m_pEvent = NULL;
    }
    m_informTime = -1;
}

void CInformFriendsEvent::Set(CPed *pPed, CEvent *pEvent, const int iTime)
{
    m_pPedToInform = pPed;
    if (pPed)
        pPed->RegisterReference((CEntity **)&m_pPedToInform);
    m_pEvent = pEvent;
    m_informTime = CTimer::GetTimeInMilliseconds() + iTime;
}

void CInformFriendsEvent::Process()
{
    if (m_pPedToInform)
    {
        if ((uint32)m_informTime >= CTimer::GetTimeInMilliseconds())
            return;
        m_pPedToInform->GetPedIntelligence()->AddEvent(*m_pEvent, false);
    }
    Flush();
}

CInformFriendsEvent CInformFriendsEventQueue::ms_informFriendsEvents[8];

CInformFriendsEventQueue::CInformFriendsEventQueue()
{
}

CInformFriendsEventQueue::~CInformFriendsEventQueue()
{
}

void CInformFriendsEventQueue::Init()
{
    Flush();
}

bool CInformFriendsEventQueue::Add(CPed *pPedToInform, CEvent *pEvent)
{
    int iFreeSlot = -1;
    for (int i = 0; i < 8; i++)
    {
        if (ms_informFriendsEvents[i].m_pPedToInform == pPedToInform)
        {
            if (pEvent->GetEventType() == ms_informFriendsEvents[i].m_pEvent->GetEventType())
                return false;
        }
        else if (iFreeSlot == -1 && !ms_informFriendsEvents[i].m_pEvent)
            iFreeSlot = i;
    }
    if (iFreeSlot != -1)
    {
        ms_informFriendsEvents[iFreeSlot].Set(pPedToInform, pEvent, CGeneral::GetRandomNumberInRange(300, 800));
        return true;
    }
    return false;
}

void CInformFriendsEventQueue::Flush()
{
    for (int i = 0; i < 8; i++)
        ms_informFriendsEvents[i].Flush();
}

#ifdef NONMATCHING
// CInformFriendsEvent::Process is inlined on both sides, but the original walks a pointer to m_pEvent, with a second one
// to m_pPedToInform, and keeps the -1 in ebx. This walks one pointer to the element and stores an immediate.
void CInformFriendsEventQueue::Process()
{
    for (int i = 0; i < 8; i++)
        ms_informFriendsEvents[i].Process();
}
#endif

CInformGroupEvent::CInformGroupEvent()
{
    m_pPedWhoInformed = NULL;
    m_pEvent = NULL;
    m_informTime = -1;
}

CInformGroupEvent::~CInformGroupEvent()
{
    Flush();
}

void CInformGroupEvent::Flush()
{
    if (m_pPedWhoInformed)
    {
        m_pPedWhoInformed->CleanUpOldReference((CEntity **)&m_pPedWhoInformed);
        m_pPedWhoInformed = NULL;
    }
    if (m_pEvent)
    {
        delete m_pEvent;
        m_pEvent = NULL;
    }
    m_informTime = -1;
}

void CInformGroupEvent::Set(CPed *pPed, CPedGroup *pGroup, CEvent *pEvent, const int iTime)
{
    m_pPedWhoInformed = pPed;
    if (pPed)
        pPed->RegisterReference((CEntity **)&m_pPedWhoInformed);
    m_pPedWhoInformedGroup = pGroup;
    m_pEvent = pEvent;
    m_informTime = CTimer::GetTimeInMilliseconds() + iTime;
}

void CInformGroupEvent::Process()
{
    if (!m_pPedWhoInformed)
        Flush();
    else
    {
        if ((uint32)m_informTime < CTimer::GetTimeInMilliseconds())
        {
            CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(m_pPedWhoInformed);
            if (pPedGroup)
            {
                int iGroupId = CPedGroups::GetGroupId(pPedGroup);
                if (iGroupId >= 0 && CPedGroups::ms_activeGroups[iGroupId])
                {
                    CEventGroupEvent event(m_pPedWhoInformed, m_pEvent->Clone());
                    pPedGroup->GetGroupIntelligence()->AddEvent(event);
                }
            }
            Flush();
        }
    }
}

CInformGroupEvent CInformGroupEventQueue::ms_informGroupEvents[8];

CInformGroupEventQueue::CInformGroupEventQueue()
{
}

CInformGroupEventQueue::~CInformGroupEventQueue()
{
}

void CInformGroupEventQueue::Init()
{
    Flush();
}

#ifdef NONMATCHING
// The original keeps the slot in ebp, pPedWhoInformed on the stack and iTime in ebx, with `return false` left in the
// loop and the check after it jumping back there. This keeps pPedWhoInformed in ebp and the slot in ebx, with the check
// falling into `return false`. Moving iTime's declaration to the top didn't change that.
bool CInformGroupEventQueue::Add(CPed *pPedWhoInformed, CPedGroup *pPedGroup, CEvent *pEvent)
{
    int iFreeSlot = -1;
    for (int i = 0; i < 8; i++)
    {
        if (ms_informGroupEvents[i].m_pPedWhoInformed == pPedWhoInformed)
        {
            if (pEvent->GetEventType() == ms_informGroupEvents[i].m_pEvent->GetEventType())
                return false;
        }
        else if (iFreeSlot == -1 && !ms_informGroupEvents[i].m_pEvent)
            iFreeSlot = i;
    }
    if (iFreeSlot == -1)
        return false;
    int iTime = 0;
    if (pEvent->GetEventType() == CEventTypes::EVENT_ACQUAINTANCE_PED_HATE ||
        pEvent->GetEventType() == CEventTypes::EVENT_ACQUAINTANCE_PED_DISLIKE)
    {
        CEventAcquaintancePed *pAcquaintanceEvent = (CEventAcquaintancePed *)pEvent;
        pAcquaintanceEvent->ComputeResponseTaskType(pPedGroup);
        if (!CPedGroups::ms_groups[FindPlayerPed(-1)->GetPlayerData()->m_PlayerGroup].GetGroupMembership()->IsMember(
                pPedWhoInformed))
        {
            if (pPedWhoInformed->GetCharCreatedBy() != 2 &&
                pAcquaintanceEvent->GetAcquaintancePed()->m_nPedFlags.bInVehicle &&
                pAcquaintanceEvent->GetResponseTaskType() != CTaskTypes::TASK_NONE)
                iTime = 5000;
            else
                iTime = 0;
        }
    }
    ms_informGroupEvents[iFreeSlot].Set(pPedWhoInformed, pPedGroup, pEvent, iTime);
    return true;
}
#endif

void CInformGroupEventQueue::Flush()
{
    for (int i = 0; i < 8; i++)
        ms_informGroupEvents[i].Flush();
}

void CInformGroupEventQueue::Process()
{
    for (int i = 0; i < 8; i++)
        ms_informGroupEvents[i].Process();
}

CEventEditableResponse::CEventEditableResponse()
{
    m_bWitnessedFirstHand = true;
    m_iTaskType = CTaskTypes::TASK_NONE;
    m_iFacialTaskType = -1;
}

CEventEditableResponse::~CEventEditableResponse()
{
}

void CEventEditableResponse::ComputeResponseTaskType(CPed *pPed, const bool bUseInGroupDecisionMaker)
{
    if (m_iTaskType == CTaskTypes::TASK_NONE)
    {
        const int iEventType = GetEventType();
        const int iEventSourceType = CEventSource::ComputeEventSourceType(*this, *pPed);
        const bool bInVehicle = pPed->m_nPedFlags.bInVehicle;
        const int iTaskTypeToAvoid1 = CTaskTypes::TASK_SIMPLE_INFORM_RESPECTED_FRIENDS;
        const int iTaskTypeToAvoid2 = CTaskTypes::TASK_SIMPLE_INFORM_GROUP;
        const int iTaskTypeToAvoid3 = CTaskTypes::TASK_SIMPLE_LOOK_AT_ENTITY_OR_COORD;
        const int iTaskTypeToSeek = -1;
        CDecisionMakerTypes::GetDecisionMakerTypes()->MakeDecision(
            *pPed, iEventType, iEventSourceType, bInVehicle, iTaskTypeToAvoid1, iTaskTypeToAvoid2, iTaskTypeToAvoid3,
            iTaskTypeToSeek, bUseInGroupDecisionMaker, m_iTaskType, m_iFacialTaskType);
    }
}

bool CEventEditableResponse::ComputeResponseTaskOfType(CPed *pPed, const int iTaskTypeToSeek) const
{
    const int iEventType = GetEventType();
    const int iEventSourceType = CEventSource::ComputeEventSourceType(*this, *pPed);
    const bool bInVehicle = pPed->m_nPedFlags.bInVehicle;
    const int iTaskTypeToAvoid1 = -1;
    const int iTaskTypeToAvoid2 = -1;
    const int iTaskTypeToAvoid3 = -1;

    int16 iTaskType, iFacialTaskType;
    CDecisionMakerTypes::GetDecisionMakerTypes()->MakeDecision(*pPed, iEventType, iEventSourceType, bInVehicle,
                                                               iTaskTypeToAvoid1, iTaskTypeToAvoid2, iTaskTypeToAvoid3,
                                                               iTaskTypeToSeek, false, iTaskType, iFacialTaskType);
    return iTaskTypeToSeek == iTaskType;
}

void CEventEditableResponse::ComputeResponseTaskType(CPedGroup *pPedGroup)
{
    if (m_iTaskType == CTaskTypes::TASK_NONE)
    {
        int iEventType = GetEventType();
        CPedGroupMembership *pMembership = pPedGroup->GetGroupMembership();
        CPed *pPed = pMembership->GetLeader();
        if (pPed && pPed->IsPlayer())
            pPed = NULL;
        for (int i = 0; !pPed && i < 7; i++)
            pPed = pMembership->GetMember(i);
        if (pPed)
        {
            int iEventSourceType = CEventSource::ComputeEventSourceType(*this, *pPed);
            bool bInVehicle = pPed->m_nPedFlags.bInVehicle;
            const int iTaskTypeToAvoid1 = CTaskTypes::TASK_SIMPLE_INFORM_GROUP;
            const int iTaskTypeToAvoid2 = CTaskTypes::TASK_SIMPLE_INFORM_RESPECTED_FRIENDS;
            const int iTaskTypeToAvoid3 = CTaskTypes::TASK_SIMPLE_LOOK_AT_ENTITY_OR_COORD;
            const int iTaskTypeToSeek = -1;
            m_iTaskType = CDecisionMakerTypes::GetDecisionMakerTypes()->MakeDecision(
                *pPedGroup, iEventType, iEventSourceType, bInVehicle, iTaskTypeToAvoid1, iTaskTypeToAvoid2,
                iTaskTypeToAvoid3, iTaskTypeToSeek);
        }
        else
            m_iTaskType = CTaskTypes::TASK_NONE;
        if (m_iTaskType == CTaskTypes::TASK_NONE && pMembership->GetLeader() && pMembership->GetLeader()->IsPlayer())
        {
            CPed *pLeader = pMembership->GetLeader();
            int iEventSourceType = CEventSource::ComputeEventSourceType(*this, *pLeader);
            bool bInVehicle = pLeader->m_nPedFlags.bInVehicle;
            const int iTaskTypeToAvoid1 = CTaskTypes::TASK_SIMPLE_INFORM_GROUP;
            const int iTaskTypeToAvoid2 = CTaskTypes::TASK_SIMPLE_INFORM_RESPECTED_FRIENDS;
            const int iTaskTypeToAvoid3 = CTaskTypes::TASK_SIMPLE_LOOK_AT_ENTITY_OR_COORD;
            const int iTaskTypeToSeek = -1;
            m_iTaskType = CDecisionMakerTypes::GetDecisionMakerTypes()->MakeDecision(
                *pPedGroup, iEventType, iEventSourceType, bInVehicle, iTaskTypeToAvoid1, iTaskTypeToAvoid2,
                iTaskTypeToAvoid3, iTaskTypeToSeek);
        }
    }
}

bool CEventEditableResponse::WillRespond() const
{
    return m_iTaskType != CTaskTypes::TASK_NONE;
}

bool CEventEditableResponse::InformGroup(CPed *pPed) const
{
    CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(pPed);
    if (pPedGroup)
    {
        CEventEditableResponse *pClone = (CEventEditableResponse *)Clone();
        pClone->m_iTaskType = CTaskTypes::TASK_NONE;
        pClone->m_bWitnessedFirstHand = false;
        if (!CInformGroupEventQueue::Add(pPed, pPedGroup, pClone))
            delete pClone;
        return true;
    }
    return false;
}

bool CEventEditableResponse::InformRespectedFriends(CPed *pPed) const
{
    if (!m_bWitnessedFirstHand)
        return false;
    const int iMaxNumToInform = pPed->GetPedIntelligence()->GetMaxNumRespectedFriendsToInform();
    const float fMaxDist = pPed->GetPedIntelligence()->GetMaxInformRespectedFriendDistance();
    if (iMaxNumToInform == 0)
        return false;
    int iNumInformed = 0;
    const int32 nRespected = pPed->m_acquaintances.GetAcquaintances(ACQUAINTANCE_TYPE_PED_RESPECT);
    int i = 0;
    const int N = 16;
    CEntity **ppNearbyPeds = pPed->GetPedIntelligence()->GetNearbyPeds();
    while (i < N && iNumInformed < iMaxNumToInform)
    {
        CPed *pNextPed = (CPed *)ppNearbyPeds[i];
        if (pNextPed)
        {
            int32 informFriends = false;
            if (pPed->GetPedType() == PEDTYPE_COP)
            {
                if (pNextPed->GetPedType() == PEDTYPE_COP)
                {
                    if (FindPlayerPed(0)->GetWantedLevel() == 0)
                        informFriends = true;
                }
            }
            else if (pPed->IsPlayer())
            {
                const int32 nRespectedNext = pNextPed->m_acquaintances.GetAcquaintances(ACQUAINTANCE_TYPE_PED_RESPECT);
                informFriends = CPedType::GetPedFlag(pPed->GetPedType()) & nRespectedNext;
            }
            else
            {
                informFriends = CPedType::GetPedFlag(pNextPed->GetPedType()) & nRespected;
            }
            if (informFriends)
            {
                CVector vDiff;
                vDiff.FromSubtract(pPed->GetPosition(), pNextPed->GetPosition());
                if (vDiff.MagnitudeSqr() < fMaxDist * fMaxDist)
                {
                    CEventEditableResponse *pCopy = (CEventEditableResponse *)Clone();
                    pCopy->m_iTaskType = CTaskTypes::TASK_NONE;
                    pCopy->m_bWitnessedFirstHand = false;
                    if (CInformFriendsEventQueue::Add(pNextPed, pCopy))
                        iNumInformed++;
                    else
                        delete pCopy;
                }
            }
        }
        i++;
    }
    return iNumInformed;
}

bool CEventEditableResponse::InformVehicleOccupants(CPed *pPed) const
{
    if (pPed->m_nPedFlags.bInVehicle && DoInformVehicleOccupants(pPed) && m_bWitnessedFirstHand)
    {
        CVehicle *pVehicle = pPed->m_pMyVehicle;
        CPed *pDriver = pVehicle->pDriver;
        if (pDriver && pDriver != pPed)
        {
            CEventEditableResponse *pClone = (CEventEditableResponse *)Clone();
            pClone->m_iTaskType = CTaskTypes::TASK_NONE;
            pClone->m_bWitnessedFirstHand = false;
            pDriver->GetPedIntelligence()->AddEvent(*pClone, false);
            delete pClone;
        }
        for (int i = 0; i < pVehicle->m_nMaxPassengers; i++)
        {
            CPed *pPassenger = pVehicle->pPassengers[i];
            if (pPassenger && pPassenger != pPed)
            {
                CEventEditableResponse *pClone = (CEventEditableResponse *)Clone();
                pClone->m_iTaskType = CTaskTypes::TASK_NONE;
                pClone->m_bWitnessedFirstHand = false;
                pPassenger->GetPedIntelligence()->AddEvent(*pClone, false);
                delete pClone;
            }
        }
    }
    return true;
}

bool CEventEditableResponse::TriggerLookAt(CPed *pPed) const
{
    CEntity *pSource = GetSourceEntity();
    if (pSource)
    {
        if (pSource->GetIsTypePed())
            g_ikChainMan.LookAt("CEventEditableResponse", pPed, pSource, 2000, 5, NULL, true, 0.25f, 500, 3, false);
        else
            g_ikChainMan.LookAt("CEventEditableResponse", pPed, pSource, 2000, -1, NULL, true, 0.25f, 500, 3, false);
    }
    return true;
}

CEventGroupEvent::CEventGroupEvent(CPed *pDistressedPed, CEvent *pEvent)
{
    m_pDistressedPed = pDistressedPed;
    m_pEvent = pEvent;
    if (m_pDistressedPed)
        m_pDistressedPed->RegisterReference((CEntity **)&m_pDistressedPed);
}

CEventGroupEvent::~CEventGroupEvent()
{
    if (m_pDistressedPed)
        m_pDistressedPed->CleanUpOldReference((CEntity **)&m_pDistressedPed);
    delete m_pEvent;
}

bool CEventGroupEvent::AffectsPed(CPed *pPed) const
{
    return false;
}

bool CEventGroupEvent::AffectsPedGroup(CPedGroup *pPedGroup) const
{
    // FAKEMATCH (#865): the original tests al again after IsMember, here and nowhere else that calls it
    return pPedGroup->GetGroupMembership()->IsMember(m_pDistressedPed) ? true : false;
}

bool CEventGroupEvent::BaseEventTakesPriorityOverBaseEvent(const CEventGroupEvent &other) const
{
    const int iBaseEventType = m_pEvent->GetEventType();
    const bool bIsPlayerCommand = iBaseEventType == CEventTypes::EVENT_LEADER_ENTERED_CAR_AS_DRIVER ||
                                  iBaseEventType == CEventTypes::EVENT_LEADER_EXITED_CAR_AS_DRIVER ||
                                  iBaseEventType == CEventTypes::EVENT_LEADER_QUIT_ENTERING_CAR_AS_DRIVER ||
                                  iBaseEventType == CEventTypes::EVENT_PLAYER_COMMAND_TO_GROUP ||
                                  iBaseEventType == CEventTypes::EVENT_PLAYER_COMMAND_TO_GROUP_GATHER ||
                                  iBaseEventType == CEventTypes::EVENT_DRAGGED_OUT_CAR ||
                                  iBaseEventType == CEventTypes::EVENT_LEADER_ENTRY_EXIT;
    const int iOtherBaseEventType = other.m_pEvent->GetEventType();
    const bool bOtherIsPlayerCommand = iOtherBaseEventType == CEventTypes::EVENT_LEADER_ENTERED_CAR_AS_DRIVER ||
                                  iOtherBaseEventType == CEventTypes::EVENT_LEADER_EXITED_CAR_AS_DRIVER ||
                                  iOtherBaseEventType == CEventTypes::EVENT_LEADER_QUIT_ENTERING_CAR_AS_DRIVER ||
                                  iOtherBaseEventType == CEventTypes::EVENT_PLAYER_COMMAND_TO_GROUP ||
                                  iOtherBaseEventType == CEventTypes::EVENT_PLAYER_COMMAND_TO_GROUP_GATHER ||
                                  iOtherBaseEventType == CEventTypes::EVENT_DRAGGED_OUT_CAR ||
                                  iOtherBaseEventType == CEventTypes::EVENT_LEADER_ENTRY_EXIT;
    if (bIsPlayerCommand)
        return true;
    if (bOtherIsPlayerCommand)
        return false;
    return m_pEvent->TakesPriorityOver(*other.m_pEvent);
}

CEventPlayerCommandToGroup::CEventPlayerCommandToGroup(const int iType, CPed *pPed)
{
    m_iType = iType;
    m_pPed = pPed;
    if (m_pPed)
        m_pPed->RegisterReference((CEntity **)&m_pPed);
}

CEventPlayerCommandToGroup::~CEventPlayerCommandToGroup()
{
    if (m_pPed)
        m_pPed->CleanUpOldReference((CEntity **)&m_pPed);
}

bool CEventPlayerCommandToGroup::AffectsPedGroup(CPedGroup *pPedGroup) const
{
    CPed *pLeader = pPedGroup->GetGroupMembership()->GetLeader();
    if (!pLeader || !pLeader->IsPlayer())
        return false;
    for (int i = 0; i < 7; i++)
    {
        CPed *pMember = pPedGroup->GetGroupMembership()->GetMember(i);
        if (pMember && pMember->GetAreaCode() != pLeader->GetAreaCode())
            return false;
    }
    return true;
}

bool CEventPlayerCommandToGroup::TakesPriorityOver(const CEvent &otherEvent) const
{
    return true;
}

bool CEventPlayerCommandToGroupAttack::AffectsPedGroup(CPedGroup *pPedGroup) const
{
    if (!CEventPlayerCommandToGroup::AffectsPedGroup(pPedGroup))
        return false;
    CPedGroupMembership *pMembership = pPedGroup->GetGroupMembership();
    for (int i = 0; i < 7; i++)
    {
        CPed *pMember = pMembership->GetMember(i);
        if (pMember && !pMember->m_nPedFlags.bDoesntListenToPlayerGroupCommands)
            return true;
    }
    return false;
}
