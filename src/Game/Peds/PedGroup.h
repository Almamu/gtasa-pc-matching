// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CPed;
class CPedGroup;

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
    void SetLeader(CPed *pLeader);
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
    uint8 _pad30[0x2a4];  // 0x30: m_intelligence and m_iGroupCreatedBy, not declared yet
public:
    void Process();
    CPedGroupMembership *GetGroupMembership() { return &m_membership; }
};

class CPedGroups
{
public:
    enum
    {
        MAX_NUM_GROUPS = 8,
    };
    static CPedGroup ms_groups[MAX_NUM_GROUPS];
};
