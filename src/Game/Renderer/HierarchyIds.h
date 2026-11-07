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

// the peds' frames, CPed::m_aPedFrames' indices (in the same anonymous enum as the cars' in the DWARF, from PED_NULL = 0)
enum
{
    PED_NULL,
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
