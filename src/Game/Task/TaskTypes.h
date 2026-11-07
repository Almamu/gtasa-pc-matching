// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CTaskTypes
{
public:
    enum
    {
        TASK_NONE = 200,
        TASK_SIMPLE_UNINTERRUPTABLE = 201,
        TASK_SIMPLE_PAUSE = 202,
        TASK_SIMPLE_STAND_STILL = 203,
        TASK_COMPLEX_FALL_AND_GET_UP = 208,
        TASK_COMPLEX_JUMP = 211,
        TASK_COMPLEX_BE_IN_GROUP = 243,
        TASK_SIMPLE_CLIMB = 254,
        TASK_SIMPLE_LOOK_AT_ENTITY_OR_COORD = 300,
        TASK_SIMPLE_ANIM = 400,
        TASK_SIMPLE_NAMED_ANIM,
        TASK_SIMPLE_TIMED_ANIM,
        TASK_SIMPLE_COWER = 412,
        TASK_SIMPLE_HANDS_UP = 413,
        TASK_SIMPLE_ANIM_LOOPED_MIDDLE = 424,
        TASK_SIMPLE_HANDSIGNAL_ANIM,
        TASK_COMPLEX_HANDSIGNAL_ANIM,
        TASK_SIMPLE_HIT_HEAD = 500,
        TASK_COMPLEX_INVESTIGATE_DEAD_PED = 600,
        TASK_COMPLEX_REACT_TO_GUN_AIMED_AT = 601,
        TASK_COMPLEX_WAIT_FOR_BACKUP = 602,
        TASK_COMPLEX_EXTINGUISH_FIRES = 604,
        TASK_COMPLEX_ENTER_CAR_AS_PASSENGER = 700,
        TASK_COMPLEX_LEAVE_CAR = 704,
        TASK_SIMPLE_CAR_DRIVE = 709,
        TASK_SIMPLE_CAR_DRIVE_TIMED = 719,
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
        TASK_COMPLEX_FOLLOW_LEADER_IN_FORMATION = 913,
        TASK_COMPLEX_SEEK_ENTITY_ANY_MEANS = 922,
        TASK_COMPLEX_FOLLOW_LEADER_ANY_MEANS = 923,
        TASK_SIMPLE_GO_TO_POINT_FINE = 926,
        TASK_COMPLEX_GOTO_DOOR_AND_OPEN = 932,
        TASK_COMPLEX_SEEK_ENTITY_AIMING = 933,
        TASK_COMPLEX_FOLLOW_PED_FOOTSTEPS = 936,
        TASK_SIMPLE_USE_GUN = 1017,
        TASK_SIMPLE_FIGHT_CTRL = 1019,
        TASK_SIMPLE_GUN_CTRL = 1020,
        TASK_SIMPLE_THROW_CTRL = 1021,
        TASK_SIMPLE_STEALTH_KILL = 1027,
        TASK_COMPLEX_BE_COP = 1104,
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
