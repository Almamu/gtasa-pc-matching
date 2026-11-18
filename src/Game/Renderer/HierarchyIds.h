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

// the trucks' extra frames, after the car's first 18 (one anonymous enum with the car's in Android's HierarchyIds.h;
// defines here, as an enum or enumerators of the car's renumber Camera.cpp's and Stats.cpp's count-fragile statics)
#define TRUCK_NULL 18
#define TRUCK_TRANSMISSION_F 19
#define TRUCK_TRANSMISSION_R 20
#define TRUCK_LOADBAY 21
#define TRUCK_MISC_A 22
#define MAX_TRUCK_NODES 23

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

// the trains' frames (CTrain::m_aTrainNodes' indices), from Android's HierarchyIds.h
enum
{
    TRAIN_NULL = 0,
    TRAIN_DOORLHS,
    TRAIN_DOORRHS,
    TRAIN_WHEEL_RF1,
    TRAIN_WHEEL_RF2,
    TRAIN_WHEEL_RF3,
    TRAIN_WHEEL_RR1,
    TRAIN_WHEEL_RR2,
    TRAIN_WHEEL_RR3,
    TRAIN_WHEEL_LF1,
    TRAIN_WHEEL_LF2,
    TRAIN_WHEEL_LF3,
    TRAIN_WHEEL_LR1,
    TRAIN_WHEEL_LR2,
    TRAIN_WHEEL_LR3,
    TRAIN_BOGIE_FRONT,
    TRAIN_BOGIE_REAR,
    MAX_TRAIN_NODES,
};

// the bikes' frames (CBike::m_aBikeNodes' indices), from Android's HierarchyIds.h
enum
{
    BIKE_NULL = 0,
    BIKE_CHASSIS,
    BIKE_FORKS,
    BIKE_SWINGARM,
    BIKE_WHEEL_F,
    BIKE_WHEEL_R,
    BIKE_MUDGUARD_F,
    BIKE_HANDLEBARS,
    BIKE_MISC_A,
    BIKE_MISC_B,
    MAX_BIKE_NODES,
};
