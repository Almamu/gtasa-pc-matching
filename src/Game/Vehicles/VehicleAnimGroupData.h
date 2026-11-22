// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"

#include <string.h>

class CVehicleAnimGroup
{
public:
    // m_criticalBlendTimes' indices (the DWARF's anonymous enum, VehicleAnimGroupData.h:22)
    enum
    {
        GET_IN,
        JUMP_OUT,
        GET_OUT,
        JACKED_OUT,
        FALL_OUT,
        MAX_INOUT,
    };

    // the door offsets' indices (anonymous in the DWARF, VehicleAnimGroupData.h:41)
    enum
    {
        ANIM_OFFSET_GET_IN_FRONT_DOOR,
        ANIM_OFFSET_GET_IN_REAR_DOOR,
        ANIM_OFFSET_GET_IN_WINDOW,
        ANIM_OFFSET_GET_OUT_FRONT_DOOR,
        ANIM_OFFSET_GET_OUT_REAR_DOOR,
        ANIM_OFFSET_JACKED_LHS,
        ANIM_OFFSET_JACKED_RHS,
        MAX_ANIM_OFFSETS,
    };

    // the door times' indices (anonymous in the DWARF, VehicleAnimGroupData.h:32)
    enum
    {
        DOOR_TIME_OPEN_OUTSIDE,
        DOOR_TIME_CLOSE_INSIDE,
        DOOR_TIME_OPEN_INSIDE,
        DOOR_TIME_CLOSE_OUTSIDE,
        MAX_DOOR_TIMES,
    };

private:
    int8 m_firstGroup;
    int8 m_secondGroup;
    int m_flags;
    int m_specialFlags;
    float m_criticalBlendTimes[MAX_INOUT];
    float m_processDoorStartTimes[MAX_DOOR_TIMES];
    float m_processDoorStopTimes[MAX_DOOR_TIMES];
    CVector m_offsets[MAX_ANIM_OFFSETS];

public:
    // PC's copy (5bd420) zeroes in two loops, the first of them only five door offsets, which leaves the last two alone
    CVehicleAnimGroup()
    {
        int i;
        m_firstGroup = 0;
        m_secondGroup = 0;
        m_flags = 0;
        m_specialFlags = 0;
        for (i = 0; i < 5; i++)
        {
            m_criticalBlendTimes[i] = 0.0f;
            m_offsets[i] = CVector(0.0f, 0.0f, 0.0f);
        }
        for (i = 0; i < 4; i++)
        {
            m_processDoorStartTimes[i] = 0.0f;
            m_processDoorStopTimes[i] = 0.0f;
        }
    }
    ~CVehicleAnimGroup() {}
    CVehicleAnimGroup &operator=(const CVehicleAnimGroup &other)
    {
        From(other);
        return *this;
    }
    void From(const CVehicleAnimGroup &other)
    {
        int i;
        m_firstGroup = other.m_firstGroup;
        m_secondGroup = other.m_secondGroup;
        m_flags = other.m_flags;
        m_specialFlags = other.m_specialFlags;
        for (i = 0; i < 5; i++)
            m_criticalBlendTimes[i] = other.m_criticalBlendTimes[i];
        // one loop for both door-time arrays, as Android has it: the copy (5b9e40) interleaves their stores
        for (i = 0; i < 4; i++)
        {
            m_processDoorStartTimes[i] = other.m_processDoorStartTimes[i];
            m_processDoorStopTimes[i] = other.m_processDoorStopTimes[i];
        }
    }
    int GetGroup(const int index);
    void Set(const int8 firstGroup, const int8 secondGroup, const int flags, const int specialFlags,
             const float *pCriticalBlendTimes, const float *pProcessDoorStartTimes, const float *pProcessDoorStopTimes)
    {
        int i;
        m_firstGroup = firstGroup;
        m_secondGroup = secondGroup;
        m_flags = flags;
        m_specialFlags = specialFlags;
        for (i = 0; i < 5; i++)
            m_criticalBlendTimes[i] = pCriticalBlendTimes[i];
        // one loop for both door-time arrays (Android has two): the copy (5b9eb0) interleaves their stores
        for (i = 0; i < 4; i++)
        {
            m_processDoorStartTimes[i] = pProcessDoorStartTimes[i];
            m_processDoorStopTimes[i] = pProcessDoorStopTimes[i];
        }
    }
    float ComputeCriticalBlendTime(const int index);
    CVector ComputeAnimDoorOffsets(const int offsetType);
    void ComputeProcessDoorTimes(const int iProcessType, float &fStart, float &fStop)
    {
        fStart = m_processDoorStartTimes[iProcessType];
        fStop = m_processDoorStopTimes[iProcessType];
    }
    // the flags these test are from their inlined copies (TaskCarAccessories.cpp); the polarity is unconfirmed
    bool DoCloseDoorAfterGettingOut() const { return (m_specialFlags & 0x1) == 0; }
    bool DoCloseDoorAfterGettingIn() const { return (m_specialFlags & 0x2) == 0; }
    bool DoOpenDoorBeforeGettingIn() const { return (m_specialFlags & 0x40) == 0; }
    bool RunSpecialLockedDoor() const { return (m_specialFlags & 0x20) ? true : false; }
    // from ProcessDrivingAnims's inlined copy (CVehicle)
    bool UseKartDriveAnims() const { return (m_specialFlags & 0x4) ? true : false; }
    // the body is from its inlined copy (CTaskSimpleCarDrive::ProcessArmBopping)
    bool UseTruckDriveAnims() const { return (m_specialFlags & 0x8) ? true : false; }
    // libGTASA's DWARF declares this (VehicleAnimGroupData.h:161); no libGTASA unit defines it
    bool UseHoverDriveAnims() const;
};

class CVehicleAnimGroupData
{
public:
    // libGTASA's DWARF declares this (VehicleAnimGroupData.h:194); no libGTASA unit defines it
    CVehicleAnimGroupData();
    static CVehicleAnimGroup m_vehicleAnimGroups[30];
    static void Set(const int groupIndex, const CVehicleAnimGroup &group) { m_vehicleAnimGroups[groupIndex] = group; }
    static int GetAnimGroup(const int groupIndex, const int animIndex)
    {
        return m_vehicleAnimGroups[groupIndex].GetGroup(animIndex);
    }
    static float ComputeCriticalBlendTime(const int groupIndex, const int animIndex)
    {
        // the DWARF's const int local (VehicleAnimGroupData.h:215), Android's form; nothing reads it
        const int animGroup = GetAnimGroup(groupIndex, animIndex);
        return m_vehicleAnimGroups[groupIndex].ComputeCriticalBlendTime(animIndex);
    }
    static CVector ComputeAnimDoorOffsets(const int groupIndex, const int offsetType)
    {
        return m_vehicleAnimGroups[groupIndex].ComputeAnimDoorOffsets(offsetType);
    }
    static void ComputeProcessDoorTimes(const int groupIndex, const int iProcessType, float &fStart, float &fStop)
    {
        m_vehicleAnimGroups[groupIndex].ComputeProcessDoorTimes(iProcessType, fStart, fStop);
    }
    static bool DoCloseDoorAfterGettingOut(const int groupIndex)
    {
        return m_vehicleAnimGroups[groupIndex].DoCloseDoorAfterGettingOut();
    }
    static bool DoCloseDoorAfterGettingIn(const int groupIndex)
    {
        return m_vehicleAnimGroups[groupIndex].DoCloseDoorAfterGettingIn();
    }
    static bool DoOpenDoorBeforeGettingIn(const int groupIndex)
    {
        return m_vehicleAnimGroups[groupIndex].DoOpenDoorBeforeGettingIn();
    }
    static bool RunSpecialLockedDoor(const int groupIndex)
    {
        return m_vehicleAnimGroups[groupIndex].RunSpecialLockedDoor();
    }
    static bool UseKartDriveAnims(const int groupIndex) { return m_vehicleAnimGroups[groupIndex].UseKartDriveAnims(); }
    static bool UseTruckDriveAnims(const int groupIndex)
    {
        return m_vehicleAnimGroups[groupIndex].UseTruckDriveAnims();
    }
    // libGTASA's DWARF declares this (VehicleAnimGroupData.h:268); no libGTASA unit defines it
    static bool UseHoverDriveAnims(const int);
};
