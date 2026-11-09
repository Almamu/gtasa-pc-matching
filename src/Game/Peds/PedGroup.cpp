#include "PedGroup.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "PlayerPed.h"
#include "copped.h"
#include "../Core/General.h"
#include "../Core/Pools.h"
#include "../Event/EventTypes.h"
#include "../Event/Events.h"
#include "../FrontEnd/Radar.h"
#include "../Task/TaskAllocator/taskallocator.h"
#include "../Task/TaskAnims.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskCar.h"
#include "../Task/TaskCarUtils.h"
#include "../Task/TaskGangs.h"
#include "../Task/TaskGoTo.h"
#include "../Task/TaskSeekEntity.h"

extern UInt16 MI_GANG_DRINK;
extern UInt16 MI_GANG_SMOKE;

const float CPedGroupMembership::ms_fMaxSeparation = 60.0f;
const float CPedGroupMembership::ms_fPlayerGroupMaxSeparation = 120.0f;

CPedGroupMembership::CPedGroupMembership()
{
    for (int i = 0; i < MAX_NUM_MEMBERS; i++)
    {
        m_pMembers[i] = NULL;
    }
    m_fMaxSeparation = ms_fMaxSeparation;
}

CPedGroupMembership::CPedGroupMembership(const CPedGroupMembership &src)
{
    From(src);
}

CPedGroupMembership::~CPedGroupMembership()
{
    Flush();
}

void CPedGroupMembership::Flush()
{
    for (int i = 0; i < MAX_NUM_MEMBERS; i++)
    {
        if (m_pMembers[i])
            RemoveMember(i);
    }
}

void CPedGroupMembership::RemoveAllFollowers(bool bLeaveMissionPeds)
{
    for (int i = 0; i < MAX_NUM_MEMBERS; i++)
    {
        if (m_pMembers[i] && i != LEADER)
        {
            if (bLeaveMissionPeds && m_pMembers[i]->GetCharCreatedBy() == 2)
                continue;
            RemoveMember(i);
        }
    }
}

void CPedGroupMembership::RemoveNFollowers(Int32 N)
{
    for (int i = 0; i < 7; i++)
    {
        if (m_pMembers[i] && N > 0 && m_pMembers[i]->GetCharCreatedBy() != 2)
        {
            RemoveMember(i);
            N--;
        }
    }
}

void CPedGroupMembership::From(const CPedGroupMembership &src)
{
    for (int i = 0; i < MAX_NUM_MEMBERS; i++)
    {
        AddMember(src.m_pMembers[i], i);
    }
    m_pPedGroup = src.m_pPedGroup;
    m_fMaxSeparation = src.m_fMaxSeparation;
}

int32 CPedGroupMembership::GetObjectForPedToHold()
{
    int32 randomNumber = CGeneral::GetRandomNumberInRange(0, 100);

    if (randomNumber < 33)
    {
        return MI_GANG_SMOKE;
    }
    else if (randomNumber < 66)
    {
        return MI_GANG_DRINK;
    }

    return -1;
}

void CPedGroupMembership::SetLeader(CPed *pLeader)
{
    if (IsFollower(pLeader))
    {
        RemoveMember(pLeader);
    }

    if (m_pMembers[LEADER])
    {
        RemoveMember(LEADER);
    }

    AddMember(pLeader, LEADER);

    if (m_pPedGroup->GetGroupCreatedBy() == 0 && pLeader->GetWeapon()->GetWeaponType() == WEAPONTYPE_UNARMED)
    {
        int32 objectModel = GetObjectForPedToHold();
        if (objectModel != -1)
        {
            pLeader->GiveObjectToPedToHold(objectModel, true);
        }
    }
}

void CPedGroupMembership::AddFollower(CPed *pFollower)
{
    pFollower->m_nPedFlags.bHasGroupDriveTask = false;

    if (GetLeader() && GetLeader()->GetPlayerData())
    {
        pFollower->m_nPedFlags.bDrownsInWater = false;
    }

    if (!IsMember(pFollower))
    {
        int iSlot = -1;
        int i;
        for (i = 0; i < 7; i++)
        {
            if (m_pMembers[i] == NULL)
            {
                iSlot = i;
                break;
            }
        }

        if (iSlot != -1)
        {
            AddMember(pFollower, iSlot);
            if (m_pPedGroup->GetGroupCreatedBy() == 0)
            {
                CWeapon *currWeapon = pFollower->GetWeapon();
                if (currWeapon->GetWeaponType() == WEAPONTYPE_UNARMED)
                {
                    int32 modelIndex = GetObjectForPedToHold();
                    if (modelIndex != -1)
                    {
                        pFollower->GiveObjectToPedToHold(modelIndex, true);
                    }
                }
            }
        }
    }
}

void CPedGroupMembership::RemoveMember(CPed *pMember)
{
    int iSlot = -1;
    for (int i = 0; i < MAX_NUM_MEMBERS; i++)
    {
        if (pMember == m_pMembers[i])
        {
            iSlot = i;
            break;
        }
    }
    if (iSlot != -1)
        RemoveMember(iSlot);
}

CPed *CPedGroupMembership::GetLeader() const
{
    return m_pMembers[LEADER];
}

CPed *CPedGroupMembership::GetMember(const int i) const
{
    return m_pMembers[i];
}

bool CPedGroupMembership::IsLeader(const CPed *pLeader) const
{
    return pLeader && m_pMembers[LEADER] == pLeader;
}

bool CPedGroupMembership::IsFollower(const CPed *pFollower) const
{
    bool b = false;
    if (pFollower)
    {
        for (int i = 0; i < 7; i++)
        {
            if (m_pMembers[i] == pFollower)
            {
                b = true;
                break;
            }
        }
    }
    return b;
}

bool CPedGroupMembership::IsMember(const CPed *pMember) const
{
    return IsFollower(pMember) || IsLeader(pMember);
}

int CPedGroupMembership::CountMembers() const
{
    int iCountResult = 0;
    for (int i = 0; i < MAX_NUM_MEMBERS; i++)
    {
        if (m_pMembers[i])
            iCountResult++;
    }
    return iCountResult;
}

int CPedGroupMembership::CountMembersExcludingLeader() const
{
    int iCountResult = 0;
    for (int i = 0; i < 7; i++)
    {
        if (m_pMembers[i])
            iCountResult++;
    }
    return iCountResult;
}

void CPedGroupMembership::Process()
{
    for (int i = 0; i < MAX_NUM_MEMBERS; i++)
    {
        if (m_pMembers[i] && !m_pMembers[i]->IsAlive())
        {
            if (i == LEADER && m_pMembers[i]->IsPlayer())
            {
            }
            else
            {
                RemoveMember(i);
            }
        }
    }

    if (GetLeader() == NULL)
    {
        AppointNewLeader();
    }

    if (GetLeader())
    {
        for (int i = 0; i < 7; i++)
        {
            CPed *pMember = m_pMembers[i];
            if (pMember && !pMember->m_nPedFlags.bNeverLeavesGroup)
            {
                CVector vDiff = pMember->GetPosition() - GetLeader()->GetPosition();
                if (vDiff.MagnitudeSqr() > m_fMaxSeparation * m_fMaxSeparation &&
                    pMember->GetAreaCode() == GetLeader()->GetAreaCode())
                {
                    RemoveMember(i);
                }
            }
        }
    }
}

void CPedGroupMembership::AppointNewLeader()
{
    if (m_pMembers[LEADER] == NULL)
    {
        int i;
        int iSlot = -1;
        for (i = 0; i < 7; i++)
        {
            if (m_pMembers[i])
            {
                iSlot = i;
                break;
            }
        }

        if (iSlot != -1)
        {
            CPed *pNewLeader = m_pMembers[iSlot];
            RemoveMember(iSlot);
            AddMember(pNewLeader, LEADER);
        }
    }
}

void CPedGroupMembership::RemoveMember(const int iSlot)
{
    CPed *pPed = m_pMembers[iSlot];
    if (pPed)
        pPed->CleanUpOldReference((CEntity **)&m_pMembers[iSlot]);

    if (!m_pMembers[iSlot]->IsPlayer())
    {
        if (m_pMembers[iSlot]->m_nPedFlags.bClearRadarBlipOnDeath)
        {
            CRadar::ClearBlipForEntity(BLIPTYPE_CHAR, CPools::GetPedPool().GetIndex(m_pMembers[iSlot]));
            m_pMembers[iSlot]->m_nPedFlags.bClearRadarBlipOnDeath = false;
        }
        m_pMembers[iSlot]->GetPedIntelligence()->RestorePedDecisionMakerType();

        if (GetLeader() && GetLeader()->GetPlayerData())
        {
            m_pMembers[iSlot]->m_nPedFlags.bDrownsInWater = true;
        }
    }
    m_pMembers[iSlot] = NULL;
}

void CPedGroupMembership::AddMember(CPed *pPed, const int iSlot)
{
    m_pMembers[iSlot] = pPed;
    pPed->RegisterReference((CEntity **)&m_pMembers[iSlot]);

    // the original looks through the player group's followers and does nothing with the result: probably an assert
    if (this != CPedGroups::ms_groups[0].GetGroupMembership())
        CPedGroups::ms_groups[0].GetGroupMembership()->IsFollower(pPed);

    if (!m_pMembers[iSlot]->IsPlayer())
    {
        m_pMembers[iSlot]->GetPedIntelligence()->SetPedDecisionMakerType(0);
    }
}

void CPedGroupDefaultTaskAllocatorFollowAnyMeans::AllocateDefaultTasks(CPedGroup *pPedGroup, CPed *pPed) const
{
    const CPedGroupMembership &membership = *pPedGroup->GetGroupMembership();
    CPedGroupIntelligence *pGroupIntelligence = pPedGroup->GetGroupIntelligence();
    int i;
    for (i = 0; i < CPedGroupMembership::LEADER; i++)
    {
        if (pGroupIntelligence->m_defaultPedTaskPairs[i].m_pPed)
        {
            if (pPed == NULL || pGroupIntelligence->m_defaultPedTaskPairs[i].m_pPed == pPed)
            {
                const CVector2D &vOffset = CTaskComplexFollowLeaderInFormation::ms_offsets.GetOffSet(i);
                pGroupIntelligence->m_defaultPedTaskPairs[i].m_pTask = new CTaskComplexFollowLeaderAnyMeans(
                    pPedGroup, membership.GetLeader(), CVector(vOffset.x, vOffset.y, 0.0f));
            }
        }
    }

    if (pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pPed)
    {
        if (pPed == NULL || pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pPed == pPed)
            pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pTask = new CTaskComplexWanderGang(
                PEDMOVE_WALK, CGeneral::GetRandomNumberInRange(0, 8), 5000, true, CTaskComplexWander::ms_fTargetRadius);
    }
}

void CPedGroupDefaultTaskAllocatorFollowLimited::AllocateDefaultTasks(CPedGroup *pPedGroup, CPed *pPed) const
{
    const CPedGroupMembership &membership = *pPedGroup->GetGroupMembership();
    CPedGroupIntelligence *pGroupIntelligence = pPedGroup->GetGroupIntelligence();
    int i;
    for (i = 0; i < CPedGroupMembership::LEADER; i++)
    {
        if (pGroupIntelligence->m_defaultPedTaskPairs[i].m_pPed)
        {
            if (pPed == NULL || pGroupIntelligence->m_defaultPedTaskPairs[i].m_pPed == pPed)
            {
                const CVector2D &vOffset = CTaskComplexFollowLeaderInFormation::ms_offsets.GetOffSet(i);
                pGroupIntelligence->m_defaultPedTaskPairs[i].m_pTask = new CTaskComplexFollowLeaderInFormation(
                    pPedGroup, membership.GetLeader(), CVector(vOffset.x, vOffset.y, 0.0f), 10.0f);
            }
        }
    }

    if (pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pPed)
    {
        if (pPed == NULL || pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pPed == pPed)
            pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pTask = new CTaskComplexWanderGang(
                PEDMOVE_WALK, CGeneral::GetRandomNumberInRange(0, 8), 5000, true, CTaskComplexWander::ms_fTargetRadius);
    }
}

void CPedGroupDefaultTaskAllocatorStandStill::AllocateDefaultTasks(CPedGroup *pPedGroup, CPed *pPed) const
{
    const CPedGroupMembership &membership = *pPedGroup->GetGroupMembership();
    CPedGroupIntelligence *pGroupIntelligence = pPedGroup->GetGroupIntelligence();
    int i;
    for (i = 0; i < CPedGroupMembership::LEADER; i++)
    {
        if (pGroupIntelligence->m_defaultPedTaskPairs[i].m_pPed &&
            (pPed == NULL || pGroupIntelligence->m_defaultPedTaskPairs[i].m_pPed == pPed))
        {
            pGroupIntelligence->m_defaultPedTaskPairs[i].m_pTask = new CTaskComplexBeStill;
        }
    }

    if (pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pPed &&
        (pPed == NULL || pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pPed == pPed))
    {
        pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pTask = new CTaskComplexBeStill;
    }
}

void CPedGroupDefaultTaskAllocatorChat::AllocateDefaultTasks(CPedGroup *pPedGroup, CPed *pPed) const
{
    const CPedGroupMembership &membership = *pPedGroup->GetGroupMembership();
    CPedGroupIntelligence *pGroupIntelligence = pPedGroup->GetGroupIntelligence();

    int pedSlots[CPedGroupMembership::MAX_NUM_MEMBERS];
    int iNoOfPeds = 0;
    int i;
    for (i = 0; i < CPedGroupMembership::MAX_NUM_MEMBERS; i++)
    {
        if (membership.GetMember(i))
        {
            pedSlots[iNoOfPeds] = i;
            iNoOfPeds++;
        }
    }

    // each member walks back to where it stands now and faces its current heading, then the members take turns:
    // one chats while the others stand still, for as many turns as there are members (the sequence repeats)
    CTaskComplexSequence tasks[CPedGroupMembership::MAX_NUM_MEMBERS];

    for (i = 0; i < iNoOfPeds; i++)
    {
        const int iSlot = pedSlots[i];
        const CPed *pMember = membership.GetMember(iSlot);
        tasks[iSlot].AddTask(new CTaskComplexGoToPointAndStandStill(
            PEDMOVE_WALK, pMember->GetPosition(), CTaskComplexGoToPointAndStandStill::ms_fTargetRadius,
            CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance, false, false));
        tasks[iSlot].AddTask(new CTaskSimpleAchieveHeading(pMember->GetCurrentHeading(),
                                                           CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                           CTaskSimpleAchieveHeading::ms_fHeadingTolerance));
        tasks[iSlot].SetRepeatMode(CTaskComplexSequence::REPEAT_FOREVER);
    }

    for (i = 0; i < iNoOfPeds; i++)
    {
        const int iTalker = CGeneral::GetRandomNumberInRange(0, iNoOfPeds);
        const int iTime = CGeneral::GetRandomNumberInRange(3000, 6000);
        int j;
        for (j = 0; j < iNoOfPeds; j++)
        {
            const int iSlot = pedSlots[j];
            if (iTalker == j)
            {
                tasks[iSlot].AddTask(new CTaskSimpleChat(iTime));
            }
            else
            {
                tasks[iSlot].AddTask(new CTaskSimpleStandStill(iTime, false, false, 8.0f));
            }
        }
    }

    for (i = 0; i < iNoOfPeds; i++)
    {
        const int iSlot = pedSlots[i];
        if (pPed == NULL || pGroupIntelligence->m_defaultPedTaskPairs[iSlot].m_pPed == pPed)
        {
            pGroupIntelligence->m_defaultPedTaskPairs[iSlot].m_pTask = tasks[iSlot].Clone();
        }
    }
}

void CPedGroupDefaultTaskAllocatorRandom::AllocateDefaultTasks(CPedGroup *pPedGroup, CPed *pPed) const
{
    const CPedGroupMembership &membership = *pPedGroup->GetGroupMembership();
    CPedGroupIntelligence *pGroupIntelligence = pPedGroup->GetGroupIntelligence();

    int i;
    for (i = 0; i < CPedGroupMembership::LEADER; i++)
    {
        if (pGroupIntelligence->m_defaultPedTaskPairs[i].m_pPed)
        {
            if (pPed == NULL || pGroupIntelligence->m_defaultPedTaskPairs[i].m_pPed == pPed)
            {
                const CVector2D &vOffset = CTaskComplexFollowLeaderInFormation::ms_offsets.GetOffSet(i);
                pGroupIntelligence->m_defaultPedTaskPairs[i].m_pTask = new CTaskComplexGangFollower(
                    pPedGroup, membership.GetLeader(), i, CVector(vOffset.x, vOffset.y, 0.0f), 10.0f);

                CTaskComplexGangFollower *pFollowTask =
                    (CTaskComplexGangFollower *)pGroupIntelligence->m_defaultPedTaskPairs[i].m_pTask;
                if (pPedGroup->m_followLeader)
                {
                    pFollowTask->SetFollowLeader(true);
                }
                else
                {
                    pFollowTask->SetFollowLeader(false);
                }
            }
        }
    }

    if (pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pPed)
    {
        if (pPed == NULL || pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pPed == pPed)
            pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pTask =
                new CTaskComplexGangLeader(pPedGroup);
    }
}

void CPedGroupDefaultTaskAllocatorSitInLeaderCar::AllocateDefaultTasks(CPedGroup *pPedGroup, CPed *pPed) const
{
    const CPedGroupMembership &membership = *pPedGroup->GetGroupMembership();
    CPedGroupIntelligence *pGroupIntelligence = pPedGroup->GetGroupIntelligence();

    CPed *pLeader = membership.GetLeader();
    if (pLeader)
    {
        CVehicle *pVehicle = pLeader->m_pMyVehicle;
        if (pVehicle)
        {
            CTaskComplexSequence *pLeaderTask = new CTaskComplexSequence;
            pLeaderTask->AddTask(new CTaskComplexEnterCarAsDriver(pVehicle));
            pLeaderTask->AddTask(new CTaskSimpleCarDrive(pVehicle, NULL, false));
            if (pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pPed &&
                (pPed == NULL || pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pPed == pPed))
            {
                pGroupIntelligence->m_defaultPedTaskPairs[CPedGroupMembership::LEADER].m_pTask = pLeaderTask;
            }
            else
            {
                delete pLeaderTask;
            }

            const int iNoOfSeats = pVehicle->m_nMaxPassengers;
            int iSeat = 0;
            int iMember;
            for (iMember = 0; iMember < CPedGroupMembership::LEADER; iMember++)
            {
                CPed *pFollower = membership.GetMember(iMember);
                if (pFollower && iSeat < iNoOfSeats)
                {
                    const int iTargetDoor = CCarEnterExit::ComputeTargetDoorToEnterAsPassenger(*pVehicle, iSeat);
                    CTaskComplexSequence *pFollowerTask = new CTaskComplexSequence;
                    pFollowerTask->AddTask(new CTaskComplexEnterCarAsPassenger(pVehicle, iTargetDoor, false));
                    pFollowerTask->AddTask(new CTaskSimpleCarDrive(pVehicle, NULL, false));
                    if (pGroupIntelligence->m_defaultPedTaskPairs[iMember].m_pPed &&
                        (pPed == NULL || pGroupIntelligence->m_defaultPedTaskPairs[iMember].m_pPed == pPed))
                    {
                        pGroupIntelligence->m_defaultPedTaskPairs[iMember].m_pTask = pFollowerTask;
                    }
                    else
                    {
                        delete pFollowerTask;
                    }
                    iSeat++;
                }
            }
        }
    }
}

CPedGroupDefaultTaskAllocatorFollowAnyMeans CPedGroupDefaultTaskAllocators::ms_followAnyMeansAllocator;
CPedGroupDefaultTaskAllocatorFollowLimited CPedGroupDefaultTaskAllocators::ms_followLimitedAllocator;
CPedGroupDefaultTaskAllocatorStandStill CPedGroupDefaultTaskAllocators::ms_standStillAllocator;
CPedGroupDefaultTaskAllocatorChat CPedGroupDefaultTaskAllocators::ms_chatAllocator;
CPedGroupDefaultTaskAllocatorRandom CPedGroupDefaultTaskAllocators::ms_randomAllocator;
CPedGroupDefaultTaskAllocatorSitInLeaderCar CPedGroupDefaultTaskAllocators::ms_sitInLeaderCarAllocator;

const CPedGroupDefaultTaskAllocator *CPedGroupDefaultTaskAllocators::Get(const int iType)
{
    const CPedGroupDefaultTaskAllocator *p = NULL;
    switch (iType)
    {
    case 0:
        p = &ms_followAnyMeansAllocator;
        break;
    case 1:
        p = &ms_followLimitedAllocator;
        break;
    case 2:
        p = &ms_standStillAllocator;
        break;
    case 3:
        p = &ms_chatAllocator;
        break;
    case 5:
        p = &ms_randomAllocator;
        break;
    case 4:
        p = &ms_sitInLeaderCarAllocator;
        break;
    }
    return p;
}

CPedGroupIntelligence::CPedGroupIntelligence()
    : m_iDecisionMaker(-1),
      m_iSequenceTaskID(-1)
{
    for (int i = 0; i < 8; i++)
    {
        m_pedTaskPairs[i].m_pPed = NULL;
        m_pedTaskPairs[i].m_pTask = NULL;

        m_secondaryPedTaskPairs[i].m_pPed = NULL;
        m_secondaryPedTaskPairs[i].m_pTask = NULL;

        m_scriptCommandPedTaskPairs[i].m_pPed = NULL;
        m_scriptCommandPedTaskPairs[i].m_pTask = NULL;

        m_defaultPedTaskPairs[i].m_pPed = NULL;
        m_defaultPedTaskPairs[i].m_pTask = NULL;
    }
    m_pDefaultTaskAllocator = &CPedGroupDefaultTaskAllocators::ms_standStillAllocator;
    m_pPrimaryTaskAllocator = NULL;
    m_pEventResponseTaskAllocator = NULL;
}

CPedGroupIntelligence::~CPedGroupIntelligence()
{
    Flush();
}

void CPedGroupIntelligence::SetGroupDecisionMakerType(const int iDecisionMaker)
{
    m_iDecisionMaker = iDecisionMaker;
}

void CPedGroupIntelligence::Flush()
{
    for (int i = 0; i < 8; i++)
    {
        m_pedTaskPairs[i].Flush();
        m_secondaryPedTaskPairs[i].Flush();
        m_defaultPedTaskPairs[i].Flush();
        m_scriptCommandPedTaskPairs[i].Flush();
    }

    if (m_pHighestPriorityEvent == m_pCurrentEvent)
    {
        delete m_pHighestPriorityEvent;
        m_pCurrentEvent = m_pHighestPriorityEvent = NULL;
    }
    else
    {
        delete m_pCurrentEvent;
        m_pCurrentEvent = NULL;
        delete m_pHighestPriorityEvent;
        m_pHighestPriorityEvent = NULL;
    }

    delete m_pPrimaryTaskAllocator;
    m_pPrimaryTaskAllocator = NULL;
    delete m_pEventResponseTaskAllocator;
    m_pEventResponseTaskAllocator = NULL;
    m_iDecisionMaker = -1;
    m_iSequenceTaskID = -1;
}

void CPedGroupIntelligence::SetDefaultTaskAllocatorType(const int iType)
{
    SetDefaultTaskAllocator(CPedGroupDefaultTaskAllocators::Get(iType));
}

void CPedGroupIntelligence::SetDefaultTaskAllocator(const CPedGroupDefaultTaskAllocator *p)
{
    m_pDefaultTaskAllocator = p;
    ComputeDefaultTasks(NULL);
}

void CPedGroupIntelligence::SetPrimaryTaskAllocator(CTaskAllocator *p)
{
    delete m_pPrimaryTaskAllocator;
    m_pPrimaryTaskAllocator = p;
}

void CPedGroupIntelligence::SetEventResponseTaskAllocator(CTaskAllocator *p)
{
    delete m_pEventResponseTaskAllocator;
    m_pEventResponseTaskAllocator = p;
}

#ifdef NONMATCHING
// the original's first `return false` sits right after the first test, with the tests before the `push ebx` jumping back
// to it, where this keeps the last of them, after the IsMember test (#56). Android's nested form puts it at the end.
bool CPedGroupIntelligence::AddEvent(CEvent &rEvent)
{
    if (rEvent.GetEventType() != CEventTypes::EVENT_GROUP_EVENT)
        return false;

    CEventGroupEvent &rEventGroupEvent = (CEventGroupEvent &)rEvent;
    if (!rEventGroupEvent.AffectsPedGroup(m_pPedGroup))
        return false;
    if (!rEventGroupEvent.GetBaseEvent()->AffectsPedGroup(m_pPedGroup))
        return false;

    CEntity *pSourceEntity = rEventGroupEvent.GetBaseEvent()->GetSourceEntity();
    if (pSourceEntity && pSourceEntity->GetType() == ENTITY_TYPE_PED)
    {
        CPed *pSourcePed = (CPed *)pSourceEntity;
        if (m_pPedGroup->GetGroupMembership()->IsMember(pSourcePed))
            return false;
    }

    CEvent *pBaseEvent = rEventGroupEvent.GetBaseEvent();
    if (pBaseEvent->HasEditableResponse())
    {
        CEventEditableResponse *pEventEditableResponse = (CEventEditableResponse *)pBaseEvent;
        pEventEditableResponse->ComputeResponseTaskType(m_pPedGroup);
        if (!pEventEditableResponse->WillRespond())
            return false;
    }

    if (m_pHighestPriorityEvent == NULL)
    {
        m_pHighestPriorityEvent = (CEventGroupEvent *)rEvent.Clone();
        return true;
    }
    if (rEventGroupEvent.BaseEventTakesPriorityOverBaseEvent(*m_pHighestPriorityEvent))
    {
        delete m_pHighestPriorityEvent;
        m_pHighestPriorityEvent = (CEventGroupEvent *)rEvent.Clone();
        return true;
    }
    return false;
}
#endif

void CPedGroupIntelligence::SetEventResponseTask(CPed *pPed, const bool bMain, const CTask &TaskMain,
                                                 const bool bSecondary, const CTask &TaskSecondary, const int iSlot)
{
    if (bMain)
    {
        SetTask(pPed, TaskMain, m_pedTaskPairs, -1, false);
    }
    if (bSecondary)
    {
        SetTask(pPed, TaskSecondary, m_secondaryPedTaskPairs, iSlot, false);
    }
}

void CPedGroupIntelligence::SetScriptCommandTask(CPed *pPed, const CTask &Task)
{
    SetTask(pPed, Task, m_scriptCommandPedTaskPairs, -1, true);
}

void CPedGroupIntelligence::SetDefaultTask(CPed *pPed, const CTask &Task)
{
    SetTask(pPed, Task, m_defaultPedTaskPairs, -1, false);
}

void CPedGroupIntelligence::SetTask(Int32 Index, const CTask &Task, CPedTaskPair *p, const int iSlot, const bool bForce)
{
    if (p[Index].m_pTask && (bForce || p[Index].m_pTask->GetTaskType() != Task.GetTaskType()))
    {
        CTask *pTask = p[Index].m_pTask;
        p[Index].m_pTask = Task.Clone();
        p[Index].m_iSlot = iSlot;
        delete pTask;
    }
    else if (p[Index].m_pTask == NULL)
    {
        p[Index].m_pTask = Task.Clone();
        p[Index].m_iSlot = iSlot;
    }
}

void CPedGroupIntelligence::SetTask(CPed *pPed, const CTask &Task, CPedTaskPair *p, const int iSlot, const bool bForce)
{
    for (int i = 0; i < 8; i++)
    {
        if (p[i].m_pPed == pPed)
        {
            if (p[i].m_pTask && (bForce || p[i].m_pTask->GetTaskType() != Task.GetTaskType()))
            {
                CTask *pTask = p[i].m_pTask;
                p[i].m_pTask = Task.Clone();
                p[i].m_iSlot = iSlot;
                delete pTask;
            }
            else if (p[i].m_pTask == NULL)
            {
                p[i].m_pTask = Task.Clone();
                p[i].m_iSlot = iSlot;
            }
            return;
        }
    }
}

const CTask *CPedGroupIntelligence::GetTaskMain(CPed *pPed) const
{
    const CTask *pTask = GetTask(pPed, m_scriptCommandPedTaskPairs);
    if (pTask == NULL)
        pTask = GetTask(pPed, m_pedTaskPairs);
    if (pTask == NULL)
        pTask = GetTask(pPed, m_defaultPedTaskPairs);
    return pTask;
}

const CTask *CPedGroupIntelligence::GetTaskSecondary(CPed *pPed) const
{
    return GetTask(pPed, m_secondaryPedTaskPairs);
}

int CPedGroupIntelligence::GetTaskSecondarySlot(CPed *pPed) const
{
    return GetTaskSlot(pPed, m_secondaryPedTaskPairs);
}

const CTask *CPedGroupIntelligence::GetTaskScriptCommand(CPed *pPed) const
{
    return GetTask(pPed, m_scriptCommandPedTaskPairs);
}

const CTask *CPedGroupIntelligence::GetTaskDefault(CPed *pPed) const
{
    CTask *pTask = GetTask(pPed, m_defaultPedTaskPairs);
    return pTask;
}

CTask *CPedGroupIntelligence::GetTask(CPed *pPed, const CPedTaskPair *p) const
{
    CTask *pTask = NULL;
    int i;
    for (i = 0; i < 8; i++)
    {
        if (p[i].m_pPed == pPed)
        {
            pTask = p[i].m_pTask;
            break;
        }
    }
    return pTask;
}

int CPedGroupIntelligence::GetTaskSlot(CPed *pPed, const CPedTaskPair *p) const
{
    int iSlot = -1;
    int i;
    for (i = 0; i < 8; i++)
    {
        if (p[i].m_pPed == pPed)
        {
            iSlot = p[i].m_iSlot;
            break;
        }
    }
    return iSlot;
}

bool CPedGroupIntelligence::ReportFinishedTask(const CPed *pPed, const CTask &finishedTask)
{
    bool b = ReportFinishedTask(pPed, finishedTask, m_scriptCommandPedTaskPairs);
    if (!b)
    {
        b = ReportFinishedTask(pPed, finishedTask, m_pedTaskPairs);
    }
    if (!b)
    {
        ReportFinishedTask(pPed, finishedTask, m_secondaryPedTaskPairs);
        ReportFinishedTask(pPed, finishedTask, m_defaultPedTaskPairs);
    }
    return b;
}

bool CPedGroupIntelligence::ReportFinishedTask(const CPed *pPed, const CTask &finishedTask, CPedTaskPair *pPedTaskPairs)
{
    bool bFoundTask = false;
    for (int i = 0; i < 8; i++)
    {
        if (pPedTaskPairs[i].m_pPed == pPed && pPedTaskPairs[i].m_pTask &&
            finishedTask.GetTaskType() == pPedTaskPairs[i].m_pTask->GetTaskType())
        {
            delete pPedTaskPairs[i].m_pTask;
            pPedTaskPairs[i].m_pTask = NULL;
            bFoundTask = true;
            break;
        }
    }
    return bFoundTask;
}

void CPedGroupIntelligence::ReportAllTasksFinished()
{
    ReportAllTasksFinished(m_pedTaskPairs);
    ReportAllTasksFinished(m_scriptCommandPedTaskPairs);
    ReportAllTasksFinished(m_secondaryPedTaskPairs);
}

void CPedGroupIntelligence::ReportAllBarScriptTasksFinished()
{
    ReportAllTasksFinished(m_pedTaskPairs);
    ReportAllTasksFinished(m_secondaryPedTaskPairs);
}

void CPedGroupIntelligence::ReportAllTasksFinished(CPedTaskPair *pPedTaskPairs)
{
    for (int i = 0; i < 8; i++)
    {
        if (pPedTaskPairs[i].m_pTask)
        {
            delete pPedTaskPairs[i].m_pTask;
            pPedTaskPairs[i].m_pTask = NULL;
        }
    }
}

bool CPedGroupIntelligence::IsGroupResponding() const
{
    bool b = false;
    for (int i = 0; i < 8; i++)
    {
        if (m_pedTaskPairs[i].m_pPed && m_pedTaskPairs[i].m_pTask)
        {
            b = true;
            break;
        }
        if (m_secondaryPedTaskPairs[i].m_pPed && m_secondaryPedTaskPairs[i].m_pTask)
        {
            b = true;
            break;
        }
    }
    return b;
}

bool CPedGroupIntelligence::IsCurrentEventValid() const
{
    if (m_pCurrentEvent && m_pCurrentEvent->GetBaseEvent()->GetEventType() == CEventTypes::EVENT_PLAYER_COMMAND_TO_GROUP)
    {
        CEventPlayerCommandToGroupAttack *p = (CEventPlayerCommandToGroupAttack *)m_pCurrentEvent->GetBaseEvent();
        if (p->GetSourceEntity() && p->GetSourceEntity()->GetIsTypePed())
        {
            CPed *pTarget = (CPed *)p->GetSourceEntity();
            if (m_pPedGroup->GetGroupMembership()->IsMember(pTarget))
            {
                return false;
            }
        }
    }
    return true;
}

#ifdef NONMATCHING
// the original keeps the membership walk in ebx and the script pairs in edi, with a frame 4 bytes smaller, where this
// keeps a pointer on the stack (#56)
void CPedGroupIntelligence::ComputeScriptCommandTasks()
{
    const CPedGroupMembership &membership = *m_pPedGroup->GetGroupMembership();

    CPedTaskPair scriptCommandPedTaskPairs[8];
    int i;
    for (i = 0; i < 8; i++)
    {
        scriptCommandPedTaskPairs[i].m_pPed = m_scriptCommandPedTaskPairs[i].m_pPed;
        scriptCommandPedTaskPairs[i].m_pTask = m_scriptCommandPedTaskPairs[i].m_pTask;

        if (membership.GetMember(i) != scriptCommandPedTaskPairs[i].m_pPed)
        {
            scriptCommandPedTaskPairs[i].m_pPed = membership.GetMember(i);

            scriptCommandPedTaskPairs[i].m_pTask = GetTask(membership.GetMember(i), m_scriptCommandPedTaskPairs);
        }
    }

    for (i = 0; i < 8; i++)
    {
        if (m_scriptCommandPedTaskPairs[i].m_pTask)
        {
            if (GetTask(m_scriptCommandPedTaskPairs[i].m_pPed, scriptCommandPedTaskPairs) == NULL)
            {
                delete m_scriptCommandPedTaskPairs[i].m_pTask;
                m_scriptCommandPedTaskPairs[i].m_pTask = NULL;
                m_scriptCommandPedTaskPairs[i].m_pPed = NULL;
            }
        }
    }

    for (i = 0; i < 8; i++)
    {
        m_scriptCommandPedTaskPairs[i].m_pPed = scriptCommandPedTaskPairs[i].m_pPed;
        m_scriptCommandPedTaskPairs[i].m_pTask = scriptCommandPedTaskPairs[i].m_pTask;
    }
}
#endif

void CPedGroupIntelligence::ProcessIgnorePlayerGroup()
{
    if (FindPlayerWanted(-1)->m_EverybodyBackOff)
    {
        const CPedGroupMembership &membership = *m_pPedGroup->GetGroupMembership();

        bool bInvolvesPlayer = false;

        if (m_pCurrentEvent && m_pCurrentEvent->GetBaseEvent()->GetEventType() == CEventTypes::EVENT_LEADER_ENTRY_EXIT)
        {
            return;
        }
        if (m_pCurrentEvent && m_pCurrentEvent->GetBaseEvent()->GetEventType() == CEventTypes::EVENT_LEADER_ENTERED_CAR_AS_DRIVER)
        {
            return;
        }

        if (FindPlayerPed(-1) == membership.GetLeader())
        {
            bInvolvesPlayer = true;
        }
        else if (m_pCurrentEvent)
        {
            CEntity *pSource = m_pCurrentEvent->GetBaseEvent()->GetSourceEntity();
            if (pSource && pSource->GetIsTypePed())
            {
                CPed *pSourcePed = (CPed *)pSource;
                CPedGroup *pSourcePedGroup = CPedGroups::GetPedsGroup(pSourcePed);
                if (pSourcePedGroup && pSourcePedGroup->GetGroupMembership()->GetLeader() == FindPlayerPed(-1))
                {
                    bInvolvesPlayer = true;
                }
            }
        }

        if (bInvolvesPlayer && m_pCurrentEvent)
        {
            delete m_pCurrentEvent;
            m_pCurrentEvent = NULL;
            delete m_pEventResponseTaskAllocator;
            m_pEventResponseTaskAllocator = NULL;
            FlushTasks(m_pedTaskPairs, NULL);
            FlushTasks(m_secondaryPedTaskPairs, NULL);
        }
    }
}

#ifdef NONMATCHING
// all but two spots match: the unrolled resync loop's last pass jumps straight to the bResync test's true side where this
// sets al first, and the second GetEventType comparison loads the two events in another order (#56)
void CPedGroupIntelligence::Process()
{
    ProcessIgnorePlayerGroup();

    const CPedGroupMembership &membership = *m_pPedGroup->GetGroupMembership();

    if (m_pCurrentEvent && m_pPrimaryTaskAllocator == NULL && (!IsGroupResponding() || !IsCurrentEventValid()))
    {
        delete m_pCurrentEvent;
        m_pCurrentEvent = NULL;
        delete m_pEventResponseTaskAllocator;
        m_pEventResponseTaskAllocator = NULL;
    }

    bool bResync = false;
    for (int i = 0; i < 8; i++)
    {
        if (membership.GetMember(i) != m_pedTaskPairs[i].m_pPed)
        {
            m_pedTaskPairs[i].m_pPed = membership.GetMember(i);
            m_secondaryPedTaskPairs[i].m_pPed = membership.GetMember(i);
            m_defaultPedTaskPairs[i].m_pPed = membership.GetMember(i);
            bResync = true;
        }
    }

    if (bResync)
    {
        if (m_pPrimaryTaskAllocator)
        {
            m_pPrimaryTaskAllocator->AllocateTasks(this);
        }
        else
        {
            ComputeDefaultTasks(NULL);
            ComputeScriptCommandTasks();
            if (m_pCurrentEvent)
            {
                if (m_pEventResponseTaskAllocator)
                {
                    FlushTasks(m_pedTaskPairs, NULL);
                    m_pEventResponseTaskAllocator->AllocateTasks(this);
                }
                else
                {
                    m_pEventResponseTaskAllocator = ComputeEventResponseTasks();
                }
            }
        }
    }

    CEvent *pNewEvent = NULL;
    if (m_pHighestPriorityEvent)
    {
        if (m_pCurrentEvent == NULL ||
            ((m_pHighestPriorityEvent->GetBaseEvent()->GetEventType() !=
                  m_pCurrentEvent->GetBaseEvent()->GetEventType() ||
              m_pHighestPriorityEvent->GetBaseEvent()->CanBeInterruptedBySameEvent()) &&
             m_pHighestPriorityEvent->BaseEventTakesPriorityOverBaseEvent(*m_pCurrentEvent)))
        {
            delete m_pCurrentEvent;
            m_pCurrentEvent = m_pHighestPriorityEvent;
            m_pHighestPriorityEvent = NULL;
            delete m_pEventResponseTaskAllocator;
            m_pEventResponseTaskAllocator = NULL;
            m_pEventResponseTaskAllocator = ComputeEventResponseTasks();
        }
        else if (m_pHighestPriorityEvent->GetBaseEvent()->GetEventType() ==
                     m_pCurrentEvent->GetBaseEvent()->GetEventType() &&
                 m_pHighestPriorityEvent->GetBaseEvent()->CanBeInterruptedBySameEvent())
        {
            pNewEvent = m_pHighestPriorityEvent->Clone();
        }
    }

    if (m_pPrimaryTaskAllocator && m_pPrimaryTaskAllocator->ProcessGroup(this) == NULL)
    {
        delete m_pPrimaryTaskAllocator;
        m_pPrimaryTaskAllocator = NULL;
    }

    if (m_pHighestPriorityEvent && m_pCurrentEvent != m_pHighestPriorityEvent)
    {
        delete m_pHighestPriorityEvent;
        m_pHighestPriorityEvent = NULL;
    }

    if (m_pPrimaryTaskAllocator == NULL && m_pCurrentEvent && m_pEventResponseTaskAllocator)
    {
        m_pEventResponseTaskAllocator->ProcessGroup(this);
    }

    if (pNewEvent)
    {
        AddEvent(*pNewEvent);
        delete pNewEvent;
    }
}
#endif

CTaskAllocator *CPedGroupIntelligence::ComputeEventResponseTasks()
{
    FlushTasks(m_pedTaskPairs, NULL);
    FlushTasks(m_secondaryPedTaskPairs, NULL);

    return CGroupEventHandler::ComputeEventResponseTasks(*m_pCurrentEvent, m_pPedGroup);
}

void CPedGroupIntelligence::ComputeDefaultTasks(CPed *pPed)
{
    FlushTasks(m_defaultPedTaskPairs, pPed);
    m_pDefaultTaskAllocator->AllocateDefaultTasks(m_pPedGroup, pPed);
}

void CPedGroupIntelligence::FlushTasks(CPedTaskPair *a, CPed *pPed)
{
    for (int i = 0; i < 8; i++)
    {
        if (pPed == NULL || a[i].m_pPed == pPed)
        {
            if (a[i].m_pTask)
            {
                delete a[i].m_pTask;
            }
            a[i].m_pTask = NULL;
        }
    }
}

bool CGroupEventHandler::IsKillTaskAppropriate(CPedGroup *pPedGroup, CPed *pOtherPed)
{
    if (pPedGroup->GetGroupCreatedBy() == 1)
    {
        return true;
    }

    if (pOtherPed->GetWeapon()->IsTypeMelee())
    {
        return true;
    }

    int i;
    const CPedGroupMembership &membership = *pPedGroup->GetGroupMembership();
    for (i = 0; i < 8; i++)
    {
        CPed *pMember = membership.GetMember(i);
        if (pMember && !pMember->GetWeapon()->IsTypeMelee())
        {
            return true;
        }
    }
    return false;
}

CPedGroup::CPedGroup()
    : m_iGroupCreatedBy(0)
{
    m_membership.SetPedGroup(this);
    m_intelligence.SetPedGroup(this);

    m_lastPedRespondedTo = NULL;
    m_followLeader = true;
}

CPedGroup::~CPedGroup()
{
}

void CPedGroup::Process()
{
    m_membership.Process();
    m_intelligence.Process();
}

void CPedGroup::Flush()
{
    m_membership.Flush();
    m_intelligence.Flush();
    SetGroupCreatedBy(0);
}

void CPedGroup::RemoveAllFollowers()
{
    m_membership.RemoveAllFollowers(false);
}

void CPedGroup::PlayerGaveCommand_Attack(CPed *pOriginatorPed, CPed *pAttackedPed)
{
    CEventPlayerCommandToGroup *pEventCommand = new CEventPlayerCommandToGroupAttack(pAttackedPed);
    CEventGroupEvent groupEvent(pOriginatorPed, pEventCommand);
    const bool b = m_intelligence.AddEvent(groupEvent);
    if (b)
    {
        if (pAttackedPed)
        {
            if (pAttackedPed->GetPedType() != PEDTYPE_GANG2)
            {
                if (pAttackedPed->GetPedType() >= PEDTYPE_GANG1 && pAttackedPed->GetPedType() <= PEDTYPE_GANG10)
                    pOriginatorPed->Say(147, 0, 1.0f, false, false, false);
                else
                    pOriginatorPed->Say(148, 0, 1.0f, false, false, false);
            }
        }
    }
}

bool CPedGroup::IsAnyoneUsingCar(const CVehicle &vehicle) const
{
    for (int i = 0; i < 8; i++)
    {
        CPed *pMember = m_membership.GetMember(i);
        if (pMember)
        {
            if (pMember->m_pMyVehicle && pMember->m_nPedFlags.bInVehicle && pMember->m_pMyVehicle == &vehicle)
            {
                return true;
            }

            CTaskComplexEnterCarAsDriver *pDriverTask =
                (CTaskComplexEnterCarAsDriver *)pMember->GetPedIntelligence()->FindTaskByType(
                    CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER);
            if (pDriverTask && pDriverTask->GetTargetVehicle() == &vehicle)
            {
                return true;
            }

            CTaskComplexEnterCarAsPassenger *pPassengerTask =
                (CTaskComplexEnterCarAsPassenger *)pMember->GetPedIntelligence()->FindTaskByType(
                    CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER);
            if (pPassengerTask && pPassengerTask->GetTargetVehicle() == &vehicle)
            {
                return true;
            }
        }
    }
    return false;
}

float CPedGroup::FindDistanceToFurthestMember()
{
    float GreatestDistance = 0.0f;
    CPed *pLeader = m_membership.GetLeader();
    if (pLeader)
    {
        for (Int32 M = 0; M < 7; M++)
        {
            CPed *pPed = m_membership.GetMember(M);
            if (pPed)
            {
                GreatestDistance =
                    CMaths::Max(GreatestDistance, (pPed->GetPosition() - pLeader->GetPosition()).Magnitude());
            }
        }
    }
    return GreatestDistance;
}

float CPedGroup::FindDistanceToNearestMember(CPed **ppNearestPed)
{
    float SmallestDistance = 10000000000.0f;
    CPed *pLeader = m_membership.GetLeader();
    if (pLeader)
    {
        for (Int32 M = 0; M < 7; M++)
        {
            CPed *pPed = m_membership.GetMember(M);
            if (pPed)
            {
                SmallestDistance =
                    CMaths::Min(SmallestDistance, (pPed->GetPosition() - pLeader->GetPosition()).Magnitude());
                if (ppNearestPed)
                {
                    *ppNearestPed = pPed;
                }
            }
        }
    }
    return SmallestDistance;
}

int32 CPedGroups::AddGroup()
{
    int iGroupID = -1;
    int i;
    for (i = 0; i < 8; i++)
    {
        if (!ms_activeGroups[i])
        {
            iGroupID = i;
            ms_activeGroups[i] = true;
            ms_groups[i].Flush();
            break;
        }
    }
    return iGroupID;
}

void CPedGroups::RemoveAllFollowersFromGroup(const int iGroupID)
{
    if (ms_activeGroups[iGroupID])
    {
        ms_groups[iGroupID].RemoveAllFollowers();
    }
}

void CPedGroups::Init()
{
    for (int i = 0; i < 8; i++)
    {
        RemoveGroup(i);
        ScriptReferenceIndex[i] = 1;
    }
}

void CPedGroups::CleanUpForShutDown()
{
    for (UInt32 i = 0; i < 8; i++)
    {
        ms_groups[i].Flush();
    }
}

void CPedGroups::RegisterKillByPlayer()
{
    if (ms_bIsPlayerOnAMission)
    {
        ms_iNoOfPlayerKills++;
    }
}

bool CPedGroups::IsGroupLeader(CPed *pPed)
{
    for (int i = 0; i < MAX_NUM_GROUPS; i++)
    {
        if (ms_activeGroups[i])
        {
            CPedGroup &r = ms_groups[i];
            if (r.GetGroupMembership()->IsLeader(pPed))
            {
                return true;
            }
        }
    }
    return false;
}

CPedGroup *CPedGroups::GetPedsGroup(const CPed *pPed)
{
    for (int i = 0; i < MAX_NUM_GROUPS; i++)
    {
        if (ms_activeGroups[i])
        {
            CPedGroupMembership *pGroupMembership = ms_groups[i].GetGroupMembership();
            if (pGroupMembership->IsMember(pPed))
            {
                return &ms_groups[i];
            }
        }
    }
    return NULL;
}

int32 CPedGroups::GetGroupId(CPedGroup *pPedGroup)
{
    for (int i = 0; i < MAX_NUM_GROUPS; i++)
    {
        if (&ms_groups[i] == pPedGroup)
        {
            return i;
        }
    }
    return -1;
}

bool CPedGroups::IsInPlayersGroup(const CPed *pPed)
{
    if (pPed->GetPlayerData())
    {
        return false;
    }
    CPedGroupMembership *pGroupMembership = ms_groups[0].GetGroupMembership();
    if (pGroupMembership->IsMember(pPed))
    {
        return true;
    }
    return false;
}

bool CPedGroups::AreInSameGroup(const CPed *pPed1, const CPed *pPed2)
{
    if (pPed1 == NULL || pPed2 == NULL)
    {
        return false;
    }

    int i;
    for (i = 0; i < MAX_NUM_GROUPS; i++)
    {
        if (ms_activeGroups[i])
        {
            CPedGroup &r = ms_groups[i];
            if (r.GetGroupMembership()->IsMember(pPed1) && r.GetGroupMembership()->IsMember(pPed2))
            {
                return true;
            }
        }
    }
    return false;
}

void CPedGroups::RemoveGroup(const int iGroupID)
{
    if (ms_activeGroups[iGroupID])
    {
        ms_activeGroups[iGroupID] = false;
        ms_groups[iGroupID].Flush();
    }
}
