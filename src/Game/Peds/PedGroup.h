// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/General.h"
#include "../Core/dma.h"
#include "PedType.h"

class CEvent;
class CEventGroupEvent;
class CPed;
class CPedGroup;
class CTask;
class CVector;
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
    void RemoveMember(CPed *pPed);
    void AddFollower(CPed *pPed);
    void SetMaxSeparation(const float f) { m_fMaxSeparation = f; }
    static const float ms_fPlayerGroupMaxSeparation;
    bool IsFollower(const CPed *pFollower) const;
    int CountMembersExcludingLeader() const;
    void SetLeader(CPed *pLeader);
    CPed *GetLeader() const;
    CPed *GetMember(const int iMember) const;
    int CountMembers() const;
    void RemoveAllFollowers(bool bCreatedByMissionOnly);
    void RemoveNFollowers(Int32 N);
    bool IsMember(const CPed *pPed) const;
    bool IsLeader(const CPed *pPed) const;
};

class CPedGroupDefaultTaskAllocatorTypes
{
public:
    // the DWARF's anonymous enum, PedGroup.h:93
    enum
    {
        DEFAULT_TASK_ALLOCATOR_FOLLOW_ANY_MEANS,
        DEFAULT_TASK_ALLOCATOR_FOLLOW_LIMITED,
        DEFAULT_TASK_ALLOCATOR_STAND_STILL,
        DEFAULT_TASK_ALLOCATOR_CHAT,
        DEFAULT_TASK_ALLOCATOR_SIT_IN_LEADER_CAR,
        DEFAULT_TASK_ALLOCATOR_RANDOM,
    };
};

// 0x14 bytes, the stride of CPedGroupIntelligence's arrays and of CPedAttractor's (Android has it in PedAttractor.h)
class CPedTaskPair
{
public:
    CPed *m_pPed;
    CTask *m_pTask;
    int m_iSlot;
    int m_matchID;
    bool m_bUsedTask;
    CPedTaskPair()
        : m_pPed(NULL),
          m_pTask(NULL),
          m_iSlot(-1),
          m_matchID(0),
          m_bUsedTask(false)
    {
    }
    CPedTaskPair(CPed *pPed, CTask *pTask, const int iSlot)
        : m_pPed(pPed),
          m_pTask(pTask),
          m_iSlot(iSlot),
          m_matchID(0),
          m_bUsedTask(false)
    {
    }
    void Flush();
};

class CPedGroupIntelligence
{
public:
    void SetGroupDecisionMakerType(const int iDecisionMaker);
    CPedGroup *m_pPedGroup;  // 0x0
    CEventGroupEvent *m_pCurrentEvent;  // 0x4
    CEventGroupEvent *m_pHighestPriorityEvent;  // 0x8
    CPedTaskPair m_pedTaskPairs[8];  // 0xc
    CPedTaskPair m_secondaryPedTaskPairs[8];  // 0xac
private:
    uint8 _pad14c[0x298 - 0x14c];
    int m_iDecisionMaker;  // 0x298
public:
    int m_iSequenceTaskID;  // 0x29c
    CPedGroup *GetPedGroup() { return m_pPedGroup; }
    void SetGroupSequenceTaskID(const int iSequenceID) { m_iSequenceTaskID = iSequenceID; }
    int GetGroupDecisionMakerType() const { return m_iDecisionMaker; }
    bool AddEvent(CEvent &rEvent);
    const CEventGroupEvent *GetCurrentEvent() const { return m_pCurrentEvent; }
    void SetEventResponseTask(CPed *pPed, const bool bMain, const CTask &TaskMain, const bool bSecondary,
                              const CTask &TaskSecondary, const int iSlot);
    void SetDefaultTaskAllocatorType(const int iType);
    void ReportAllBarScriptTasksFinished();
    const CTask *GetTaskMain(CPed *pPed) const;
    const CTask *GetTaskSecondary(CPed *pPed) const;
    int GetTaskSecondarySlot(CPed *pPed) const;
    const CTask *GetTaskScriptCommand(CPed *pPed) const;
    bool ReportFinishedTask(const CPed *pPed, const CTask &finishedTask);
    void FlushTasks(CPedTaskPair *a, CPed *pPed);
    void SetTask(CPed *pPed, const CTask &Task, CPedTaskPair *p, const int iSlot, const bool bForce);
    CTask *GetTask(CPed *pPed, const CPedTaskPair *p) const;
    void SetScriptCommandTask(CPed *pPed, const CTask &Task);
    void SetDefaultTask(CPed *pPed, const CTask &Task);
    const CTask *GetTaskDefault(CPed *pPed) const;
    void ComputeDefaultTasks(CPed *pPed);
};

// 0x2d4 bytes, the stride of CPedGroups::ms_groups
class CPedGroup
{
    friend class CPedGroups;
public:
    // GetGroupCreatedBy's values (the DWARF's anonymous enum, PedGroup.h:426)
    enum
    {
        RANDOM_GROUP,
        MISSION_GROUP,
    };
    CPed *m_lastPedRespondedTo;
    bool8 m_followLeader;
private:
    CPedGroupMembership m_membership;  // 0x08
    CPedGroupIntelligence m_intelligence;  // 0x30
    int8 m_iGroupCreatedBy;  // 0x2d0
    uint8 _pad2d1[0x3];  // 0x2d1: not declared yet
public:
    void SetGroupCreatedBy(const int iGroupCreatedBy) { m_iGroupCreatedBy = iGroupCreatedBy; }
    int GetGroupCreatedBy() const { return m_iGroupCreatedBy; }
    float FindDistanceToFurthestMember();
    void Process();
    void PlayerGaveCommand_Attack(CPed *pOriginatorPed, CPed *pAttackedPed);
    CPed *GetClosestGroupPed(CPed *pPed, float *retDistSqr);
    void Flush();
    bool IsAnyoneUsingCar(const CVehicle &vehicle) const;
    void Teleport(const CVector &vNewPos);
    float FindDistanceToNearestMember(CPed **ppNearestPed);
    CPedGroupMembership *GetGroupMembership() { return &m_membership; }
    CPedGroupIntelligence *GetGroupIntelligence() { return &m_intelligence; }
    friend class CDecisionMakerTypes;
};

class CPedGroupPlacer
{
public:
    CPedGroupPlacer() {}
    ~CPedGroupPlacer() {}
    bool PlaceGroup(const ePedType eGroupType, const int iGroupSize, const CVector &vLeaderPos,
                    const int iDefaultTaskAllocatorType) const;
    static const int ms_minGangSize;
    static const int ms_maxGangSize;
    // FAKEMATCH (#849): CGeneral's int32 overload subtracts, and the original adds
    static int RandomInRange(int min, int max)
    {
        float num = CGeneral::GetRandomNumber16() * (1.0f / 32768.0f);
        return (int32)(num * (max - min)) + min;
    }
    static int ComputeRandomisedGangSize() { return RandomInRange(ms_minGangSize, ms_maxGangSize); }
};

class CPedGroups
{
public:
    enum
    {
        MAX_NUM_GROUPS = 8,
    };
    static UInt16 ScriptReferenceIndex[MAX_NUM_GROUPS];
    static bool8 ms_activeGroups[MAX_NUM_GROUPS];
    static CPedGroup ms_groups[MAX_NUM_GROUPS];
    static bool ms_bIsPlayerOnAMission;
    static int ms_iNoOfPlayerKills;
    static void Init();
    static int32 AddGroup();
    static void RemoveGroup(const int iGroupID);
    static void RemoveAllFollowersFromGroup(const int iGroupID);
    static void RegisterKillByPlayer();
    static void CleanUpForShutDown();
    static bool IsGroupLeader(CPed *pPed);
    static int32 GetGroupId(CPedGroup *pPedGroup);
    static bool AreInSameGroup(const CPed *pPed1, const CPed *pPed2);
    static CPedGroup *GetPedsGroup(const CPed *pPed);
    static bool IsInPlayersGroup(const CPed *pPed);
    static void Process();
};
