// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include "Placeable.h"
#include "dma.h"

struct RwCamera;
class CEntity;
class CVector;

// One of the cutscene camera's splines: its number of points, then each point's floats (cutscenecamera.cpp)
class CCamPathSplines
{
public:
    float *m_arr_PathData;
    CCamPathSplines() { m_arr_PathData = NULL; }
    ~CCamPathSplines() {}
};

enum CarZoomLevel
{
    ZOOM_ZERO,
    ZOOM_ONE,
    ZOOM_TWO,
    ZOOM_THREE,
    ZOOM_FOUR,
    ZOOM_FIVE,
};

// SetZoomValueCamStringScript's ZoomVal: the DWARF's anonymous enum (camera.h:48)
enum
{
    SCRIPT_ZOOM_ONE,
    SCRIPT_ZOOM_TWO,
    SCRIPT_ZOOM_THREE,
};

// CCamera::GetFadingDirection's results: the DWARF's anonymous enum (camera.h:52)
enum
{
    FADING_OUT,
    FADING_IN,
    NOT_FADING,
};

// CCamera::GetScreenFadeStatus's results: the DWARF's anonymous enum (camera.h:53)
enum
{
    CLEAR_SCREEN,
    IN_MIDDLE_OF_FADING,
    DARK_SCREEN,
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
    void DoCamBump(float fBumpHorz, float fBumpVert);
    bool GetWeaponFirstPersonOn();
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
    void ResetCamShakeForce() { m_fCamShakeForce = 0.0f; }
    float FindCamFOV();
    static float m_fMouseAccelHorzntl;
    static bool m_bUseMouse3rdPerson;
    uint8 _pad18[0x1a - 0x18];  // 0x18: not declared yet
    bool m_bCamDirectlyBehind;  // 0x1a
    bool m_bCamDirectlyInFront;  // 0x1b
    uint8 _pad1c[0x1d - 0x1c];  // 0x1c: not declared yet
    bool m_bcutsceneFinished;  // 0x1d
    uint8 _pad1e[0x4];  // 0x1e: not declared yet
    bool m_bInATunnelAndABigVehicle;  // 0x22
    uint8 _pad23[0x2b - 0x23];  // 0x23: not declared yet
    bool m_bLookingAtPlayer;  // 0x2b
    bool m_bLookingAtVector;  // 0x2c
    uint8 _pad2d[0x31 - 0x2d];  // 0x2d: not declared yet
    // two bytes on from Android's here: its bools from m_bUseNearClipScript on are two places later
    bool m_bUseNearClipScript;  // 0x31
    bool m_bStartInterScript;  // 0x32
    bool8 m_bStartingSpline;  // 0x33
    uint8 _pad34[0x38 - 0x34];  // 0x34: not declared yet
    bool m_bUseScriptZoomValuePed;  // 0x38
    uint8 _pad39[0x3c - 0x39];  // 0x39: not declared yet
    bool m_bWantsToSwitchWidescreenOff;  // 0x3c
    bool m_WideScreenOn;  // 0x3d
    uint8 _pad3e[0x43 - 0x3e];  // 0x3e: not declared yet
    bool m_bCooperativeCamMode;  // 0x43
    bool m_bAllowShootingWith2PlayersInCar;  // 0x44
    bool m_bDisableFirstPersonInCar;  // 0x45
    uint8 _pad46[0x4e - 0x46];  // 0x46: not declared yet
    bool m_bGarageFixedCamPositionSet;  // 0x4e
    uint8 _pad4f[0x50 - 0x4f];  // 0x4f: not declared yet
    bool m_bScriptParametersSetForInterPol;  // 0x50
    bool m_bFading;  // 0x51
    uint8 _pad52[0x55 - 0x52];  // 0x52: not declared yet
    bool8 m_FadeTargetIsSplashScreen;  // 0x55
    bool WorldViewerBeingUsed;  // 0x56
    uint8 _pad57[0x59 - 0x57];  // 0x57: not declared yet
    UInt8 ActiveCam;  // 0x59
    uint8 _pad5a[0x5c - 0x5a];  // 0x5a: not declared yet
    UInt32 m_uiCamShakeStart;  // 0x5c
    uint8 _pad60[0x84 - 0x60];  // 0x60: not declared yet
    int m_BlurBlue;  // 0x84
    int m_BlurGreen;  // 0x88
    int m_BlurRed;  // 0x8c
    int32 m_BlurType;  // 0x90
    uint8 _pad94[0xa0 - 0x94];  // 0x94: not declared yet
    int m_motionBlur;  // 0xa0
    int m_imotionBlurAddAlpha;  // 0xa4
    uint8 _pada8[0xb4 - 0xa8];  // 0xa8: not declared yet
    int32 m_nCarZoom;  // 0xb4
    uint8 _padb8[0xd8 - 0xb8];  // 0xb8: not declared yet
    float m_fPedZoomValueScript;  // 0xd8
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
    uint8 _padf8[0x120 - 0xf8];  // 0xf8: not declared yet
    float m_PedOrientForBehindOrInFront;  // 0x120
    uint8 _pad124[0x12c - 0x124];  // 0x124: not declared yet
    float m_fCamShakeForce;  // 0x12c
    uint8 _pad130[0x134 - 0x130];  // 0x130: not declared yet
    float m_fFOV_Wide_Screen;  // 0x134
    float m_fNearClipScript;  // 0x138
    uint8 _pad13c[0x140 - 0x13c];  // 0x13c: not declared yet
    float m_fPositionAlongSpline;  // 0x140
    float m_ScreenReductionPercentage;  // 0x144
    uint8 _pad148[0x150 - 0x148];  // 0x148: not declared yet
    float Orientation;  // 0x150
    uint8 _pad154[0x158 - 0x154];  // 0x154: not declared yet
    float SoundDistUp;  // 0x158
    uint8 _pad15c[0x16c - 0x15c];  // 0x15c: not declared yet
    float m_fWideScreenReductionAmount;  // 0x16c
    uint8 _pad170[0x174 - 0x170];  // 0x170: not declared yet
    CCam Cams[3];  // 0x174
    class CGarage *pToGarageWeAreIn;  // 0x81c
    class CGarage *pToGarageWeAreInForHackAvoidFirstPerson;  // 0x820
    uint8 _pad824[0x830 - 0x824];  // 0x824: not declared yet
    CQueuedMode PlayerWeaponMode;  // 0x830
    uint8 _pad83c[0x854 - 0x83c];  // 0x83c: not declared yet
    CVector m_cvecAimingTargetCoors;  // 0x854
    uint8 _pad860[0x86c - 0x860];  // 0x860: not declared yet
    CVector m_vecFixedModeSource;  // 0x86c
    CVector m_vecFixedModeUpOffSet;  // 0x878
    CVector m_vecCutSceneOffset;  // 0x884
    uint8 _pad890[0x908 - 0x890];  // 0x890: not declared yet
    CVector m_vecGameCamPos;  // 0x908
    uint8 _pad914[0x954 - 0x914];  // 0x914: not declared yet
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
    uint8 _padbd4[0xbfc - 0xbd4];  // 0xbd4: not declared yet
    float m_fFloatingFade;  // 0xbfc
    uint8 _padc00[0xc24 - 0xc00];  // 0xc00: not declared yet
    float m_fScriptPercentageInterToStopMoving;  // 0xc24
    float m_fScriptPercentageInterToCatchUp;  // 0xc28
    UInt32 m_fScriptTimeForInterPolation;  // 0xc2c
    Int16 m_iFadingDirection;  // 0xc30
    uint8 _padc32[0xc38 - 0xc32];  // 0xc32: not declared yet
    Int16 m_iModeToGoTo;  // 0xc38
    uint8 _padc3a[0xc3c - 0xc3a];  // 0xc3a: not declared yet
    Int16 m_iTypeOfSwitch;  // 0xc3c
    uint8 _padc3e[0xc5c - 0xc3e];  // 0xc3e: not declared yet
    float m_vectorTrackStartTime;  // 0xc5c
    float m_vectorTrackEndTime;  // 0xc60
    uint8 _padc64[0xc7c - 0xc64];  // 0xc64: not declared yet
    bool m_bVectorTrackSmoothEnds;  // 0xc7c
    uint8 _padc7d[0xc8c - 0xc7d];  // 0xc7d: not declared yet
    bool m_bVectorTrackScript;  // 0xc8c
    uint8 _padc8d[0xc94 - 0xc8d];  // 0xc8d: not declared yet
    float m_shakeStartTime;  // 0xc94
    float m_shakeEndTime;  // 0xc98
    uint8 _padc9c[0xca4 - 0xc9c];  // 0xc9c: not declared yet
    float m_FOVLerpStartTime;  // 0xca4
    float m_FOVLerpEndTime;  // 0xca8
    float m_FOVLerpStart;  // 0xcac
    float m_FOVLerpEnd;  // 0xcb0
    bool m_bFOVLerpSmoothEnds;  // 0xcb4
    bool m_bFOVScript;  // 0xcb5
    uint8 _padcb6[0xcbc - 0xcb6];  // 0xcb6: not declared yet
    float m_vectorMoveStartTime;  // 0xcbc
    float m_vectorMoveEndTime;  // 0xcc0
    uint8 _padcc4[0xcdc - 0xcc4];  // 0xcc4: not declared yet
    bool m_bVectorMoveSmoothEnds;  // 0xcdc
    uint8 _padcdd[0xcec - 0xcdd];  // 0xcdd: not declared yet
    bool m_bVectorMoveScript;  // 0xcec
    bool m_bPersistFOV;  // 0xced
    bool m_bPersistCamPos;  // 0xcee
    bool m_bPersistCamLookAt;  // 0xcef
    bool GetLookingLRBFirstPerson();
    operator RwCamera *() { return m_pRwCamera; }
    // its out-of-line copy (70cdd0) comes out with Sprite.cpp's, which uses it
    const CMatrix &GetViewMatrix() const { return m_viewMatrix; }
    CVector *GetGameCamPosition();
    void CalculateDerivedValues(bool bMirror, bool bUpdateOrientation);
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
    void ProcessMusicFade();
    void RenderMotionBlur();
    void SetMotionBlurAlpha(int blur);
    void InitialiseScriptableComponents();
    void SetParametersForScriptInterpolation(float PercentageInterToStopMoving, float PercentageInterToCatchUp,
                                             UInt32 TimeForInterPolation);
    void ProcessWideScreenOn();
    void ProcessVectorTrackLinear();
    void ProcessVectorTrackLinear(float t);
    void ProcessVectorMoveLinear();
    void ProcessVectorMoveLinear(float t);
    void ProcessFOVLerp();
    void ProcessFOVLerp(float t);
    void SetMotionBlur(int Red, int Green, int Blue, int blur, int Type);
    bool Using1stPersonWeaponMode();
    void SetCameraDirectlyBehindForFollowPed_CamOnAString();
    void SetCameraDirectlyInFrontForFollowPed_CamOnAString();
    void SetZoomValueFollowPedScript(Int16 ZoomVal);
    int GetFadingDirection();
    void ProcessObbeCinemaCameraPed();
    void StartCooperativeCamMode();
    void StopCooperativeCamMode();
    void AllowShootingWith2PlayersInCar(bool bArg);
    void UpdateAimingCoors(const CVector &NewAimingCoors);
    void SetPercentAlongCutScene(float Percent);
    void TakeControl(CEntity *NewTarget, Int16 CamMode, Int16 CamSwitchStyle, int WhoIsTakingControl);
    void TakeControlNoEntity(const CVector &TargetCoors, Int16 CamSwitchStyle, int WhoIsTakingControl);
    bool IsSphereVisible(const CVector &Centre, float Radius, const CMatrix *pMat);
    bool IsSphereVisible(const CVector &Centre, float Radius);
    bool IsSphereVisible2d(const CVector &posn, float radius) { return IsSphereVisible(posn, radius, &m_matInverse); }
    void SetCameraUpForMirror();
    void DealWithMirrorBeforeConstructRenderList(bool bActiveMirror, CVector MirrorNormal, float MirrorV,
                                                 CMatrix *pMat);
    void RestoreCameraAfterMirror();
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
    void TakeControlAttachToEntity(CEntity *NewTarget, CEntity *AttachEntity, CVector &vecOffset, CVector &vecLookAt,
                                   float fTilt, Int16 CamSwitchStyle, int WhoIsTakingControl);
    void TakeControlWithSpline(Int16 CamSwitchStyle);
};

extern CCamera TheCamera;

void CamShakeNoPos(CCamera *pCam, float Power);
