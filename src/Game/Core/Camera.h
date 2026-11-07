// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Placeable.h"
#include "dma.h"

struct RwCamera;
class CEntity;
class CVector;

class CCamPathSplines
{
public:
    float *m_arr_PathData;
};

// 0x238 bytes: Render2dStuff and RenderScene index Cams with that stride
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

    uint8 _pad00[0xc];  // 0x00: not declared yet
    Int16 Mode;  // 0x0c
    uint8 _pad0e[0x190 - 0xe];  // 0x0e: not declared yet
    CVector Front;  // 0x190
    uint8 _pad19c[0x238 - 0x19c];  // 0x19c: not declared yet
};

class CCamera : public CPlaceable
{
public:
    uint8 _pad18[0x3d - 0x18];  // 0x18: not declared yet
    bool8 m_WideScreenOn;  // 0x3d
    uint8 _pad3e[0x55 - 0x3e];  // 0x3e: not declared yet
    bool8 m_FadeTargetIsSplashScreen;  // 0x55
    uint8 _pad56[0x59 - 0x56];  // 0x56: not declared yet
    UInt8 ActiveCam;  // 0x59
    uint8 _pad5a[0x90 - 0x5a];  // 0x5a: not declared yet
    int32 m_BlurType;  // 0x90
    uint8 _pad94[0xf0 - 0x94];  // 0x94: not declared yet
    float LODDistMultiplier;  // 0xf0
    uint8 _padf4[0x144 - 0xf4];  // 0xf4: not declared yet
    float m_ScreenReductionPercentage;  // 0x144
    uint8 _pad148[0x174 - 0x148];  // 0x148: not declared yet
    CCam Cams[3];  // 0x174
    uint8 _pad81c[0x884 - 0x81c];  // 0x81c: not declared yet
    CVector m_vecCutSceneOffset;  // 0x884
    uint8 _pad890[0xc4];  // 0x890: not declared yet
    RwCamera *m_pRwCamera;  // 0x954
    uint8 _pad958[0x8];  // 0x958: not declared yet
    CCamPathSplines m_arrPathArray[4];  // 0x960
    uint8 _pad970[0x974 - 0x970];  // 0x970: not declared yet
    CMatrix m_cameraMatrix;  // 0x974
    CMatrix m_cameraMatrixOld;  // 0x9bc
    CMatrix m_viewMatrix;  // 0xa04
    CMatrix &GetMatrix() { return m_cameraMatrix; }
    Bool8 Get_Just_Switched_Status();
    void DeleteCutSceneCamDataMemory();
    void LoadPathSplines(int32 fid);
    void RestoreWithJumpCut();
    void SetCamPositionForFixedMode(const CVector &CamPosToGoTo, const CVector &UpOffsets);
    void DrawBordersForWideScreen();
    void Fade(float fDuration, Int16 Direction);
    Int32 GetFadeStage();
    void Init();
    void Process();
    void ProcessFade();
    void ProcessMusicFade();
    void RenderMotionBlur();
    void SetFadeColour(UInt8 r, UInt8 g, UInt8 b);
    void SetMotionBlurAlpha(Int32 Alpha);
    void TakeControl(CEntity *NewTarget, Int16 CamMode, Int16 CamSwitchStyle, int WhoIsTakingControl);
};

extern CCamera TheCamera;
