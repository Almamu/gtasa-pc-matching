#include "PedGroup.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "../Core/General.h"

void CPedGroupMembership::Flush()
{
    for (int i = 0; i < MAX_NUM_MEMBERS; i++)
    {
        if (m_pMembers[i])
            RemoveMember(i);
    }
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
