// Partial: declarations are added as decompiled units need them.
#pragma once

class CTaskTypes
{
public:
    enum
    {
        TASK_SIMPLE_STAND_STILL = 203,
        TASK_COMPLEX_BE_IN_GROUP = 243,
        TASK_SIMPLE_LOOK_AT_ENTITY_OR_COORD = 300,
        TASK_SIMPLE_ANIM = 400,
        TASK_SIMPLE_NAMED_ANIM,
        TASK_SIMPLE_TIMED_ANIM,
        TASK_SIMPLE_ANIM_LOOPED_MIDDLE = 424,
        TASK_SIMPLE_HANDSIGNAL_ANIM,
        TASK_COMPLEX_HANDSIGNAL_ANIM,
        TASK_SIMPLE_GO_TO_POINT = 900,
        TASK_SIMPLE_GO_TO_POINT_FINE = 926,
        TASK_COMPLEX_BE_COP = 1104,
        TASK_SIMPLE_INFORM_GROUP = 1200,
        TASK_SIMPLE_INFORM_RESPECTED_FRIENDS = 1700,
    };
};
