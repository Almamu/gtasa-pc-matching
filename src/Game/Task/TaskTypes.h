// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CTaskTypes
{
public:
    enum eTaskType
    {
        TASK_NONE = 200,
        TASK_SIMPLE_PAUSE = 202,
        TASK_SIMPLE_STAND_STILL = 203,
        TASK_COMPLEX_FALL_AND_GET_UP = 208,
        TASK_COMPLEX_BE_IN_GROUP = 243,
        TASK_SIMPLE_LOOK_AT_ENTITY_OR_COORD = 300,
        TASK_SIMPLE_ANIM = 400,
        TASK_SIMPLE_COWER = 412,
        TASK_SIMPLE_HANDS_UP = 413,
        TASK_SIMPLE_SCRATCH_HEAD = 421,
        TASK_COMPLEX_INVESTIGATE_DEAD_PED = 600,
        TASK_COMPLEX_REACT_TO_GUN_AIMED_AT = 601,
        TASK_COMPLEX_WAIT_FOR_BACKUP = 602,
        TASK_COMPLEX_EXTINGUISH_FIRES = 604,
        TASK_COMPLEX_ENTER_CAR_AS_PASSENGER = 700,
        TASK_COMPLEX_ENTER_CAR_AS_DRIVER = 701,
        TASK_COMPLEX_DRAG_PED_FROM_CAR = 703,
        TASK_COMPLEX_LEAVE_CAR = 704,
        TASK_SIMPLE_CAR_DRIVE = 709,
        TASK_COMPLEX_CAR_OPEN_DRIVER_DOOR = 722,
        TASK_COMPLEX_CAR_DRIVE_MISSION = 724,
        TASK_COMPLEX_CAR_OPEN_PASSENGER_DOOR = 728,
        TASK_SIMPLE_CAR_ALIGN = 801,
        TASK_SIMPLE_CAR_OPEN_DOOR_FROM_OUTSIDE,
        TASK_SIMPLE_CAR_OPEN_LOCKED_DOOR_FROM_OUTSIDE,
        TASK_SIMPLE_BIKE_PICK_UP,
        TASK_SIMPLE_CAR_CLOSE_DOOR_FROM_INSIDE,
        TASK_SIMPLE_CAR_GET_IN = 807,
        TASK_SIMPLE_CAR_SHUFFLE,
        TASK_SIMPLE_CAR_SET_PED_IN_AS_DRIVER = 812,
        TASK_SIMPLE_CAR_SET_PED_OUT = 816,
        TASK_SIMPLE_CAR_QUICK_DRAG_PED_OUT,
        TASK_SIMPLE_CAR_SLOW_DRAG_PED_OUT = 820,
        TASK_SIMPLE_WAIT_UNTIL_PED_OUT_CAR = 829,
        TASK_SIMPLE_GO_TO_POINT = 900,
        TASK_SIMPLE_ACHIEVE_HEADING = 902,
        TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL = 903,
        TASK_COMPLEX_SEEK_ENTITY = 907,
        TASK_COMPLEX_FLEE_ENTITY = 909,
        TASK_COMPLEX_SMART_FLEE_ENTITY = 911,
        TASK_COMPLEX_WANDER = 912,
        TASK_SIMPLE_GO_TO_POINT_FINE = 926,
        TASK_COMPLEX_KILL_PED_ON_FOOT = 1000,
        TASK_COMPLEX_DESTROY_CAR = 1003,
        TASK_SIMPLE_FIGHT_CTRL = 1019,
        TASK_SIMPLE_GUN_CTRL = 1020,
        TASK_SIMPLE_THROW_CTRL = 1021,
        TASK_SIMPLE_GANG_DRIVEBY = 1022,
        TASK_SIMPLE_STEALTH_KILL = 1027,
        TASK_COMPLEX_KILL_PED_AND_REENTER_CAR = 1030,
        TASK_SIMPLE_ARREST_PED = 1100,
        TASK_COMPLEX_ARREST_PED = 1101,
        TASK_COMPLEX_POLICE_PURSUIT = 1103,
        TASK_COMPLEX_BE_COP = 1104,
        TASK_COMPLEX_KILL_CRIMINAL = 1105,
        TASK_COMPLEX_COP_IN_CAR = 1106,
        TASK_SIMPLE_INFORM_GROUP = 1200,
        TASK_COMPLEX_SIGNAL_AT_PED = 1210,
        TASK_FINISHED = 1302,
        TASK_SIMPLE_INFORM_RESPECTED_FRIENDS = 1700,
    };
};

class CTask;

class CTaskCategories
{
public:
    static uint8 ComputeTaskCategory(const CTask *pTask);
    // the DWARF has these private; CPlayerRelationshipRecorder::RecordRelationshipWithPlayer calls them
    friend class CPlayerRelationshipRecorder;

private:
    static void IsKillPedTask(const CTask *pTask, bool &bIsKillPedTask, bool &bIsKillPlayerTask);
    static void IsFollowPedTask(const CTask *pTask, bool &bIsFollowPedTask, bool &bIsFollowPlayerTask);
    static void IsFleePedTask(const CTask *pTask, bool &bIsFleePedTask, bool &bIsFleePlayerTask);
};
