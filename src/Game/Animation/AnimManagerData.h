// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AnimManager.h"

// The DWARF's anonymous bone tag enum (AnimManagerData.h:879)
enum
{
    BONETAG_ROOT = 0,
    BONETAG_PELVIS = 1,
    BONETAG_SPINE = 2,
    BONETAG_SPINE1 = 3,
    BONETAG_NECK = 4,
    BONETAG_HEAD = 5,
    BONETAG_L_BROW = 6,
    BONETAG_R_BROW = 7,
    BONETAG_JAW = 8,
    BONETAG_R_CLAVICLE = 21,
    BONETAG_R_UPPERARM = 22,
    BONETAG_R_FOREARM = 23,
    BONETAG_R_HAND = 24,
    BONETAG_R_FINGERS = 25,
    BONETAG_R_FINGER01 = 26,
    BONETAG_L_CLAVICLE = 31,
    BONETAG_L_UPPERARM = 32,
    BONETAG_L_FOREARM = 33,
    BONETAG_L_HAND = 34,
    BONETAG_L_FINGERS = 35,
    BONETAG_L_FINGER01 = 36,
    BONETAG_L_THIGH = 41,
    BONETAG_L_CALF = 42,
    BONETAG_L_FOOT = 43,
    BONETAG_L_TOE = 44,
    BONETAG_R_THIGH = 51,
    BONETAG_R_CALF = 52,
    BONETAG_R_FOOT = 53,
    BONETAG_R_TOE = 54,
    BONETAG_BELLY = 201,
    BONETAG_R_BREAST = 301,
    BONETAG_L_BREAST = 302,
};

// AnimManagerData.cpp's bone tag lookup, and AnimManagerData_overlay.cpp's animation names (C linkage, as that file
// defines them)
const char *ConvertBoneTag2BoneName(int32 boneTag);
extern "C" const char *aStdAnimations[191];

// AnimManagerData.cpp's table of the standard animations
extern CAnimManager::AnimDescriptor aStdAnimDescs[191];

// AnimManagerData.cpp's ped node to bone tag lookup
int32 ConvertPedNode2BoneTag(int32 nPedNode);
