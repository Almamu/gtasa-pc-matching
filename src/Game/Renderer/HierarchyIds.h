// Partial: declarations are added as decompiled units need them.
#pragma once

// car frame ids (anonymous in the DWARF, HierarchyIds.h line 22)
enum
{
    CAR_NULL,
    CAR_CHASSIS,
    CAR_WHEEL_RF,
    CAR_WHEEL_RM,
    CAR_WHEEL_RR,
    CAR_WHEEL_LF,
    CAR_WHEEL_LM,
    CAR_WHEEL_LR,
    CAR_DOOR_RF,
    CAR_DOOR_RR,
    CAR_DOOR_LF,
    CAR_DOOR_LR,
    CAR_BUMPFRONT,
    CAR_BUMPREAR,
    CAR_WING_RF,
    CAR_WING_LF,
    CAR_BONNET,
    CAR_BOOT,
    CAR_WINDSCREEN,
    CAR_EXHAUST,
    CAR_MISC_A,
    CAR_MISC_B,
    CAR_MISC_C,
    CAR_MISC_D,
    CAR_MISC_E,
    MAX_CAR_NODES,
};

// the planes' frames, after the car's first 11 (one enum with the car's in Android's HierarchyIds.h)
enum
{
    PLANE_NULL = 11,
    PLANE_STATIC_PROP,
    PLANE_MOVING_PROP,
    PLANE_STATIC_PROP2,
    PLANE_MOVING_PROP2,
    PLANE_RUDDER,
    PLANE_ELEVATOR_L,
    PLANE_ELEVATOR_R,
    PLANE_AILERON_L,
    PLANE_AILERON_R,
    PLANE_GEAR_L,
    PLANE_GEAR_R,
    PLANE_MISC_A,
    PLANE_MISC_B,
    MAX_PLANE_NODES,
};

// the peds' frames (CPed::m_aPedFrames' indices), from Android's HierarchyIds.h
enum
{
    PED_NULL = 0,
    PED_TORSO,
    PED_HEAD,
    PED_UPPERARML,
    PED_UPPERARMR,
    PED_HANDL,
    PED_HANDR,
    PED_UPPERLEGL,
    PED_UPPERLEGR,
    PED_FOOTL,
    PED_FOOTR,
    PED_KNEER,
    PED_KNEEL,
    PED_LOWERARML,
    PED_LOWERARMR,
    PED_UPPERCLAVICLEL,
    PED_UPPERCLAVICLER,
    PED_NECK,
    PED_JAW,
    MAX_PED_NODES,
};
