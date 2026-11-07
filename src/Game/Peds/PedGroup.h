// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CEvent;
class CPed;
class CPedGroup;
class CTask;
class CVehicle;

class CPedGroupMembership
{
public:
    enum
    {
        MAX_NUM_MEMBERS = 8,
    };
    enum
    {
        LEADER = 7,  // the leader's slot in m_pMembers; the followers take the slots before it
    };
private:
    CPedGroup *m_pPedGroup;
    CPed *m_pMembers[MAX_NUM_MEMBERS];
    float m_fMaxSeparation;
public:
    void Flush();
    void RemoveMember(const int iSlot);
    bool IsFollower(const CPed *pFollower) const;
    int CountMembersExcludingLeader() const;
    void SetLeader(CPed *pLeader);
    CPed *GetLeader() const;
    CPed *GetMember(const int iMember) const;
    int CountMembers() const;
    bool IsMember(const CPed *pPed) const;
    bool IsLeader(const CPed *pPed) const;
};

class CPedGroupIntelligence
{
    uint8 _pad0[0x2a0];
public:
    bool AddEvent(CEvent &rEvent);
    const CTask *GetTaskScriptCommand(CPed *pPed) const;
};

// 0x2d4 bytes, the stride of CPedGroups::ms_groups
class CPedGroup
{
    friend class CPedGroups;
public:
    CPed *m_lastPedRespondedTo;
    bool8 m_followLeader;
private:
    CPedGroupMembership m_membership;  // 0x08
    CPedGroupIntelligence m_intelligence;  // 0x30
    uint8 _pad2d0[0x4];  // 0x2d0: m_iGroupCreatedBy, not declared yet
public:
    void Process();
    void Flush();
    bool IsAnyoneUsingCar(const CVehicle &vehicle) const;
    CPedGroupMembership *GetGroupMembership() { return &m_membership; }
    CPedGroupIntelligence *GetGroupIntelligence() { return &m_intelligence; }
};

class CPedGroups
{
public:
    enum
    {
        MAX_NUM_GROUPS = 8,
    };
    static bool8 ms_activeGroups[MAX_NUM_GROUPS];
    static CPedGroup ms_groups[MAX_NUM_GROUPS];
    static bool ms_bIsPlayerOnAMission;
    static int ms_iNoOfPlayerKills;
    static int32 AddGroup();
    static void RemoveGroup(const int iGroupID);
    static void RegisterKillByPlayer();
    static void CleanUpForShutDown();
    static bool IsGroupLeader(CPed *pPed);
    static int32 GetGroupId(CPedGroup *pPedGroup);
    static bool AreInSameGroup(const CPed *pPed1, const CPed *pPed2);
    static CPedGroup *GetPedsGroup(const CPed *pPed);
    static bool IsInPlayersGroup(const CPed *pPed);
};
