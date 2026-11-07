// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Placeable.h"
#include "dma.h"

class CEntity;

// SetZoomValueCamStringScript's ZoomVal: the DWARF's anonymous enum (camera.h:48)
enum
{
    SCRIPT_ZOOM_ONE,
    SCRIPT_ZOOM_TWO,
    SCRIPT_ZOOM_THREE,
};

class CCam
{
public:
    // the camera modes (an anonymous enum in the DWARF, Camera.h:101)
    enum
    {
        MODE_NONE,
        MODE_TOPDOWN,
        MODE_GTACLASSIC,
        MODE_BEHINDCAR,
        MODE_FOLLOWPED,
        MODE_AIMING,
        MODE_DEBUG,
        MODE_SNIPER,
        MODE_ROCKETLAUNCHER,
        MODE_MODELVIEW,
        MODE_BILL,
        MODE_SYPHON,
        MODE_CIRCLE,
        MODE_CHEESYZOOM,
        MODE_WHEELCAM,
        MODE_FIXED,
        MODE_1STPERSON,
        MODE_FLYBY,
        MODE_CAM_ON_A_STRING,
        MODE_REACTION,
        MODE_FOLLOW_PED_WITH_BIND,
        MODE_CHRIS,
        MODE_BEHINDBOAT,
        MODE_PLAYER_FALLEN_WATER,
        MODE_CAM_ON_TRAIN_ROOF,
        MODE_CAM_RUNNING_SIDE_TRAIN,
        MODE_BLOOD_ON_THE_TRACKS,
        MODE_IM_THE_PASSENGER_WOOWOO,
        MODE_SYPHON_CRIM_IN_FRONT,
        MODE_PED_DEAD_BABY,
        MODE_PILLOWS_PAPS,
        MODE_LOOK_AT_CARS,
        MODE_ARRESTCAM_ONE,
        MODE_ARRESTCAM_TWO,
        MODE_M16_1STPERSON,
        MODE_SPECIAL_FIXED_FOR_SYPHON,
        MODE_FIGHT_CAM,
        MODE_TOP_DOWN_PED,
        MODE_LIGHTHOUSE,
        MODE_SNIPER_RUNABOUT,
        MODE_ROCKETLAUNCHER_RUNABOUT,
        MODE_1STPERSON_RUNABOUT,
        MODE_M16_1STPERSON_RUNABOUT,
        MODE_FIGHT_CAM_RUNABOUT,
        MODE_EDITOR,
        MODE_HELICANNON_1STPERSON,
        MODE_CAMERA,
        MODE_ATTACHCAM,
        MODE_TWOPLAYER,
        MODE_TWOPLAYER_IN_CAR_AND_SHOOTING,
        MODE_TWOPLAYER_SEPARATE_CARS,
        MODE_ROCKETLAUNCHER_HS,
        MODE_ROCKETLAUNCHER_RUNABOUT_HS,
        MODE_AIMWEAPON,
        MODE_TWOPLAYER_SEPARATE_CARS_TOPDOWN,
        MODE_AIMWEAPON_FROMCAR,
        MODE_DW_HELI_CHASE,
        MODE_DW_CAM_MAN,
        MODE_DW_BIRDY,
        MODE_DW_PLANE_SPOTTER,
        MODE_DW_DOG_FIGHT,
        MODE_DW_FISH,
        MODE_DW_PLANECAM1,
        MODE_DW_PLANECAM2,
        MODE_DW_PLANECAM3,
        MODE_AIMWEAPON_ATTACHED,
    };
};

class CCamera : public CPlaceable
{
public:
    uint8 _pad18[0xd8];  // 0x18: not declared yet
    float LODDistMultiplier;  // 0xf0
    // From the DWARF: an anonymous enum in the original's CCamera (Camera.h line 455), TakeControl's CamSwitchStyle
    enum
    {
        TRANS_NONE,
        TRANS_INTERPOLATION,
        TRANS_JUMP_CUT,
    };
    Bool8 Get_Just_Switched_Status();
    void TakeControl(CEntity *NewTarget, Int16 CamMode, Int16 CamSwitchStyle, int WhoIsTakingControl);
    void SetZoomValueCamStringScript(Int16 ZoomVal);
};

extern CCamera TheCamera;
