// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include "Placeable.h"
#include "dma.h"

struct RwCamera;
class CEntity;
class CPed;
class CVector;

// One of the cutscene camera's splines: its number of points, then each point's floats (cutscenecamera.cpp)
class CCamPathSplines
{
public:
    float *m_arr_PathData;
    CCamPathSplines() { m_arr_PathData = NULL; }
    ~CCamPathSplines() {}
};

// SetZoomValueCamStringScript's ZoomVal: the DWARF's anonymous enum (camera.h:48)
enum
{
    SCRIPT_ZOOM_ONE,
    SCRIPT_ZOOM_TWO,
    SCRIPT_ZOOM_THREE,
};

// CCamera::GetLookDirection()'s directions
enum
{
    LOOKING_BEHIND,
    LOOKING_LEFT,
    LOOKING_RIGHT,
    LOOKING_FORWARD,
};

// 0x238 bytes: Render2dStuff and RenderScene index Cams with that stride
class CCam
{
public:
    bool Using3rdPersonMouseCam();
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
    uint8 _pad0[0x7];  // 0x00: not declared yet
    bool LookingBehind;  // 0x7
    bool LookingLeft;  // 0x8
    bool LookingRight;  // 0x9
    uint8 _pada[0xc - 0xa];  // 0x0a: not declared yet
    Int16 Mode;  // 0x0c
    uint8 _pad0e[0x10 - 0xe];  // 0x0e: not declared yet
    UInt32 m_uiFinishTime;  // 0x10
    uint8 _pad14[0x14];  // 0x14: not declared yet
    Int32 DirectionWasLooking;  // 0x28
    uint8 _pad2c[0x64];  // 0x2c: not declared yet
    float m_fTimeElapsedFloat;  // 0x90
    uint8 _pad94[0x1c];  // 0x94: not declared yet
    float AlphaSpeed;  // 0xb0
    float FOV;  // 0xb4
    uint8 _padb8[0x8];  // 0xb8: not declared yet
    float BetaSpeed;  // 0xc0
    uint8 _padc4[0x84];  // 0xc4: not declared yet
    CVector m_cvecTargetCoorsForFudgeInter;  // 0x148
    uint8 _pad154[0x3c];  // 0x154: not declared yet
    CVector Front;  // 0x190
    CVector Source;  // 0x19c
    CVector SourceBeforeLookBehind;  // 0x1a8
    CVector Up;  // 0x1b4
    uint8 _pad1c0[0x21c - 0x1c0];  // 0x1c0: not declared yet
    CEntity *CamTargetEntity;  // 0x21c
    uint8 _pad220[0x238 - 0x220];  // 0x220: not declared yet (0x238 bytes: CCamera::Cams' stride in CCoronas::Update)

    void Process_FlyBy(const CVector &ThisCamsTarget, float TargetOrientation, float SpeedVar, float SpeedVarDesired);
};

class CQueuedMode
{
public:
    Int16 Mode;
    float Duration;
    Int16 MinZoom;
    Int16 MaxZoom;
};

// the mouse's horizontal speed, from Android's: PC's code loads it from memory (MIN_HORIZONTAL_ACCEL is worked out from
// it when the game starts, in Frontend.cpp)
const float MAX_HORIZ_MOUSE_ACCEL = 0.005f;

class CCamera : public CPlaceable
{
public:
    void CamShake(float Power, float xCoor, float yCoor, float zCoor);
    float FindCamFOV();
    static float m_fMouseAccelHorzntl;
    static bool m_bUseMouse3rdPerson;
    uint8 _pad18[0x5];  // 0x18: not declared yet
    bool m_bcutsceneFinished;  // 0x1d
    uint8 _pad1e[0x4];  // 0x1e: not declared yet
    bool m_bInATunnelAndABigVehicle;  // 0x22
    uint8 _pad23[0x10];  // 0x23: not declared yet
    bool8 m_bStartingSpline;  // 0x33
    uint8 _pad34[0x9];  // 0x34: not declared yet
    bool m_WideScreenOn;  // 0x3d
    uint8 _pad3e[0x13];  // 0x3e: not declared yet
    bool m_bFading;  // 0x51
    uint8 _pad52[0x55 - 0x52];  // 0x52: not declared yet
    bool8 m_FadeTargetIsSplashScreen;  // 0x55
    uint8 _pad56[0x59 - 0x56];  // 0x56: not declared yet
    UInt8 ActiveCam;  // 0x59
    uint8 _pad5a[0x90 - 0x5a];  // 0x5a: not declared yet
    int32 m_BlurType;  // 0x90
    uint8 _pad94[0xdc - 0x94];  // 0x94: not declared yet
    float CamFrontXNorm;  // 0xdc
    float CamFrontYNorm;  // 0xe0
    float DistanceToWater;  // 0xe4
    float HeightOfNearestWater;  // 0xe8
    uint8 _padec[0x4];  // 0xec: not declared yet
    float LODDistMultiplier;  // 0xf0
    // From the DWARF: an anonymous enum in the original's CCamera (Camera.h line 455), TakeControl's CamSwitchStyle
    enum
    {
        TRANS_NONE,
        TRANS_INTERPOLATION,
        TRANS_JUMP_CUT,
    };
    float GenerationDistMultiplier;  // 0xf4
    uint8 _padf8[0x48];  // 0xf8: not declared yet
    float m_fPositionAlongSpline;  // 0x140
    float m_ScreenReductionPercentage;  // 0x144
    uint8 _pad148[0x150 - 0x148];  // 0x148: not declared yet
    float Orientation;  // 0x150
    uint8 _pad154[0x174 - 0x154];  // 0x154: not declared yet
    CCam Cams[3];  // 0x174
    class CGarage *pToGarageWeAreIn;  // 0x81c
    class CGarage *pToGarageWeAreInForHackAvoidFirstPerson;  // 0x820
    uint8 _pad824[0x830 - 0x824];  // 0x824: not declared yet
    CQueuedMode PlayerWeaponMode;  // 0x830
    uint8 _pad83c[0x884 - 0x83c];  // 0x83c: not declared yet
    CVector m_vecCutSceneOffset;  // 0x884
    uint8 _pad890[0xc4];  // 0x890: not declared yet
    RwCamera *m_pRwCamera;  // 0x954
    uint8 _pad958[0x8];  // 0x958: not declared yet
    CCamPathSplines m_arrPathArray[4];  // 0x960
    bool m_bMirrorActive;  // 0x970
    bool m_bResetOldMatrix;  // 0x971
    CMatrix m_cameraMatrix;  // 0x974
    CMatrix m_cameraMatrixOld;  // 0x9bc
    CMatrix m_viewMatrix;  // 0xa04
    CMatrix m_matInverse;  // 0xa4c
    CMatrix m_matMirrorInverse;  // 0xa94
    uint8 _padadc[0xb24 - 0xadc];  // 0xadc: not declared yet
    CVector m_vecFrustumNormals[4];  // 0xb24
    CVector m_vecFrustumWorldNormals[4];  // 0xb54
    CVector m_vecFrustumWorldNormals_Mirror[4];  // 0xb84
    float m_fFrustumPlaneOffsets[4];  // 0xbb4
    float m_fFrustumPlaneOffsets_Mirror[4];  // 0xbc4
    bool GetLookingLRBFirstPerson();
    operator RwCamera *() { return m_pRwCamera; }
    // its out-of-line copy (70cdd0) comes out with Sprite.cpp's, which uses it
    const CMatrix &GetViewMatrix() const { return m_viewMatrix; }
    CVector *GetGameCamPosition();
    void Init();
    void Process();
    void ProcessFade();
    void SetRwCamera(RwCamera *pCamera);
    Bool8 Get_Just_Switched_Status();
    int GetLookDirection();
    void SetFadeColour(UInt8 RedFade, UInt8 GreenFade, UInt8 BlueFade);
    void Fade(float FadeOutTime, Int16 OutOrIn);
    void DeleteCutSceneCamDataMemory();
    void LoadPathSplines(int32 fid);
    void Restore();
    void RestoreWithJumpCut();
    Bool8 GetFading();
    void SetCamPositionForFixedMode(const CVector &CamPosToGoTo, const CVector &UpOffsets);
    void DrawBordersForWideScreen();
    Int32 GetFadeStage();
    void ProcessMusicFade();
    void RenderMotionBlur();
    void SetMotionBlurAlpha(Int32 Alpha);
    void TakeControl(CEntity *NewTarget, Int16 CamMode, Int16 CamSwitchStyle, int WhoIsTakingControl);
    void TakeControlNoEntity(const CVector &TargetCoors, Int16 CamSwitchStyle, int WhoIsTakingControl);
    bool IsSphereVisible(const CVector &Centre, float Radius, const CMatrix *pMat);
    bool IsSphereVisible(const CVector &Centre, float Radius);
    bool IsSphereVisible2d(const CVector &posn, float radius) { return IsSphereVisible(posn, radius, &m_matInverse); }
    void SetCameraUpForMirror();
    void DealWithMirrorBeforeConstructRenderList(bool bActiveMirror, CVector MirrorNormal, float MirrorV,
                                                 CMatrix *pMat);
    void RestoreCameraAfterMirror();
    bool Using1stPersonWeaponMode();
    CMatrix &GetMatrix() { return m_cameraMatrix; }
    void SetZoomValueCamStringScript(Int16 ZoomVal);
    int GetScreenFadeStatus();
    float CalculateGroundHeight(uint32 nBoundBoxPos);
    void SetNewPlayerWeaponMode(Int16 Mode, Int16 MinZoom, Int16 MaxZoom);
    void ClearPlayerWeaponMode();
    // From the DWARF: an anonymous enum in the original's CCamera (Camera.h line 457), Fade's OutOrIn
    enum
    {
        FADE_OUT,
        FADE_IN,
    };
    UInt32 GetCutSceneFinishTime();
    float GetPositionAlongSpline();
    void SetNearClipScript(float NearClipValue);
    void FinishCutscene();
    void SetWideScreenOn();
    void SetWideScreenOff();
    void SetCamCutSceneOffSet(const CVector &CamCutSceneOffset);
    void TakeControlWithSpline(Int16 CamSwitchStyle);
    bool IsExtraEntityToIgnore(CEntity *pEntity);
};

extern CCamera TheCamera;

// defined in Camera.cpp
extern "C" float gPedCylinderWidth;

// defined in Camera.cpp
float GetNearestDistanceOfPedSphereToCameraNearClip(CPed *pPed);

// defined in Camera.cpp
extern "C" float gLastRadiusUsedInCollisionPreventionOfCamera;
void CamShakeNoPos(CCamera *pCam, float Power);
