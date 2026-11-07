#include "Camera.h"
#include "General.h"
#include "Timer.h"
#include "player.h"
#include "../Control/gamelogic.h"
#include "../Maths/Maths.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Task/TaskSecondary.h"
#include "../Renderer/Draw.h"
#include "../Renderer/mblur.h"

// without Android's taking the player out of PED_SNIPER_MODE
void CCamera::ClearPlayerWeaponMode()
{
    PlayerWeaponMode.Mode = CCam::MODE_NONE;
    PlayerWeaponMode.MaxZoom = 1;  // CCam::PED_MAX_ZOOM_OUT
    PlayerWeaponMode.MinZoom = -1;  // CCam::PED_MAX_ZOOM_IN
    PlayerWeaponMode.Duration = 0.0f;
}

float CCamera::FindCamFOV()
{
    return Cams[ActiveCam].FOV;
}

Bool8 CCamera::GetFading()
{
    return m_bFading;
}

int CCamera::GetFadingDirection()
{
    if (!m_bFading)
        return NOT_FADING;
    return m_iFadingDirection == FADE_IN ? FADING_IN : FADING_OUT;
}

int CCamera::GetScreenFadeStatus()
{
    if (m_fFloatingFade == 0.0f)
        return CLEAR_SCREEN;
    else if (m_fFloatingFade == 255.0f)
        return DARK_SCREEN;
    else
        return IN_MIDDLE_OF_FADING;
}

CVector *CCamera::GetGameCamPosition()
{
    return &m_vecGameCamPos;
}

int CCamera::GetLookDirection()
{
    if (Cams[ActiveCam].Mode == CCam::MODE_CAM_ON_A_STRING || Cams[ActiveCam].Mode == CCam::MODE_1STPERSON ||
        Cams[ActiveCam].Mode == CCam::MODE_BEHINDBOAT || Cams[ActiveCam].Mode == CCam::MODE_FOLLOWPED)
    {
        if (Cams[ActiveCam].DirectionWasLooking != LOOKING_FORWARD)
            return Cams[ActiveCam].DirectionWasLooking;
    }
    return LOOKING_FORWARD;
}

void CCamera::ProcessObbeCinemaCameraPed()
{
}

void CCamera::SetCamCutSceneOffSet(const CVector &CamCutSceneOffset)
{
    m_vecCutSceneOffset = CamCutSceneOffset;
}

void CCamera::SetMotionBlurAlpha(int blur)
{
    m_imotionBlurAddAlpha = blur;
}

void CCamera::SetNearClipScript(float NearClipValue)
{
    m_fNearClipScript = NearClipValue;
    m_bUseNearClipScript = true;
}

void CCamera::SetWideScreenOn()
{
    m_WideScreenOn = true;
    m_bWantsToSwitchWidescreenOff = false;
}

void CCamera::SetWideScreenOff()
{
    // compared with true: the original tests it with cmp 1 and sete
    m_bWantsToSwitchWidescreenOff = m_WideScreenOn == true;
}

void CCamera::StartCooperativeCamMode()
{
    m_bCooperativeCamMode = true;
    CGameLogic::n2PlayerPedInFocus = 2;
}

void CCamera::StopCooperativeCamMode()
{
    m_bCooperativeCamMode = false;
    CGameLogic::n2PlayerPedInFocus = 2;
}

void CCamera::AllowShootingWith2PlayersInCar(bool bArg)
{
    m_bAllowShootingWith2PlayersInCar = bArg;
}

void CCamera::UpdateAimingCoors(const CVector &NewAimingCoors)
{
    m_cvecAimingTargetCoors = NewAimingCoors;
}

void CCamera::FinishCutscene()
{
    SetPercentAlongCutScene(100.0f);
    m_fPositionAlongSpline = 1.0f;
    m_bcutsceneFinished = true;
}

void CCamera::SetFadeColour(UInt8 RedFade, UInt8 GreenFade, UInt8 BlueFade)
{
    m_FadeTargetIsSplashScreen = false;
    if (RedFade == 2 && GreenFade == 2 && BlueFade == 2)
        m_FadeTargetIsSplashScreen = true;

    CDraw::FadeRed = RedFade;
    CDraw::FadeGreen = GreenFade;
    CDraw::FadeBlue = BlueFade;
}

void CCamera::SetMotionBlur(int Red, int Green, int Blue, int blur, int Type)
{
    m_BlurRed = Red;
    m_BlurGreen = Green;
    m_BlurBlue = Blue;
    m_BlurType = Type;
    m_motionBlur = blur;
}

void CCamera::SetNewPlayerWeaponMode(Int16 Mode, Int16 MinZoom, Int16 MaxZoom)
{
    PlayerWeaponMode.Mode = Mode;
    PlayerWeaponMode.MaxZoom = MaxZoom;
    PlayerWeaponMode.MinZoom = MinZoom;
    PlayerWeaponMode.Duration = 0.0f;
}

// MODE_ROCKETLAUNCHER_HS is tested fourth here, where Android's tests it sixth
bool CCamera::Using1stPersonWeaponMode()
{
    if (PlayerWeaponMode.Mode == CCam::MODE_SNIPER || PlayerWeaponMode.Mode == CCam::MODE_M16_1STPERSON ||
        PlayerWeaponMode.Mode == CCam::MODE_ROCKETLAUNCHER || PlayerWeaponMode.Mode == CCam::MODE_ROCKETLAUNCHER_HS ||
        PlayerWeaponMode.Mode == CCam::MODE_HELICANNON_1STPERSON || PlayerWeaponMode.Mode == CCam::MODE_CAMERA ||
        PlayerWeaponMode.Mode == CCam::MODE_AIMWEAPON_ATTACHED)
        return true;
    return false;
}

void CCamera::SetRwCamera(RwCamera *pRwCamera)
{
    m_pRwCamera = pRwCamera;
    m_viewMatrix.Attach(&pRwCamera->viewMatrix, false);

    CMBlur::MotionBlurOpen(m_pRwCamera);
}

void CCamera::SetCamPositionForFixedMode(const CVector &CamPosToGoTo, const CVector &UpOffsets)
{
    m_vecFixedModeSource = CamPosToGoTo;
    m_vecFixedModeUpOffSet = UpOffsets;

    m_bGarageFixedCamPositionSet = false;
}

UInt32 CCamera::GetCutSceneFinishTime()
{
    if (Cams[ActiveCam].Mode == CCam::MODE_FLYBY)
        return Cams[ActiveCam].m_uiFinishTime;

    if (Cams[(ActiveCam + 1) % 2].Mode == CCam::MODE_FLYBY)
        return Cams[(ActiveCam + 1) % 2].m_uiFinishTime;

    return 0;
}

void CCamera::TakeControlWithSpline(Int16 CamSwitchStyle)
{
    m_iModeToGoTo = CCam::MODE_FLYBY;
    m_bLookingAtPlayer = false;
    m_bLookingAtVector = false;
    m_bcutsceneFinished = false;
    m_iTypeOfSwitch = CamSwitchStyle;
    m_bStartInterScript = true;
}

// sets this camera's flag, where Android's calls TheCamera.SetCamDirectlyBehind
void CCamera::SetCameraDirectlyBehindForFollowPed_CamOnAString()
{
    m_bCamDirectlyBehind = true;

    CPlayerPed *ThePlayer = FindPlayerPed(-1);
    if (ThePlayer)
    {
        m_PedOrientForBehindOrInFront =
            CGeneral::GetATanOfXY(ThePlayer->GetMatrix().GetForward().x, ThePlayer->GetMatrix().GetForward().y);
    }
}

void CCamera::SetCameraDirectlyInFrontForFollowPed_CamOnAString()
{
    m_bCamDirectlyInFront = true;

    CPlayerPed *ThePlayer = FindPlayerPed(-1);
    if (ThePlayer)
    {
        m_PedOrientForBehindOrInFront =
            CGeneral::GetATanOfXY(ThePlayer->GetMatrix().GetForward().x, ThePlayer->GetMatrix().GetForward().y);
    }
}

void CCamera::SetZoomValueFollowPedScript(Int16 ZoomVal)
{
    // an if and else ifs, where Android's has a switch
    if (ZoomVal == SCRIPT_ZOOM_ONE)
        m_fPedZoomValueScript = 0.25f;
    else if (ZoomVal == SCRIPT_ZOOM_TWO)
        m_fPedZoomValueScript = 1.5f;
    else if (ZoomVal == SCRIPT_ZOOM_THREE)
        m_fPedZoomValueScript = 2.9f;

    m_bUseScriptZoomValuePed = true;
}

void CCamera::InitialiseScriptableComponents()
{
    m_vectorTrackStartTime = -1.0f;
    m_vectorTrackEndTime = -1.0f;

    m_shakeStartTime = -1.0f;
    m_shakeEndTime = -1.0f;

    // the end before the start, where Android's sets the start first
    m_FOVLerpEndTime = -1.0f;
    m_FOVLerpStartTime = -1.0f;
    m_FOVLerpStart = 0.0f;
    m_FOVLerpEnd = 0.0f;

    m_bVectorTrackSmoothEnds = true;
    m_bFOVLerpSmoothEnds = true;
    m_bVectorMoveSmoothEnds = true;

    m_vectorMoveStartTime = -1.0f;
    m_vectorMoveEndTime = -1.0f;

    m_bPersistFOV = false;
    m_bPersistCamPos = false;
    m_bPersistCamLookAt = false;

    m_bVectorTrackScript = false;
    m_bVectorMoveScript = false;
    m_bFOVScript = false;
}

void CCamera::SetParametersForScriptInterpolation(float PercentageInterToStopMoving, float PercentageInterToCatchUp,
                                                  UInt32 TimeForInterPolation)
{
    m_fScriptPercentageInterToStopMoving = PercentageInterToStopMoving / 100.0f;
    m_fScriptPercentageInterToCatchUp = PercentageInterToCatchUp / 100.0f;
    m_fScriptTimeForInterPolation = TimeForInterPolation;
    m_bScriptParametersSetForInterPol = true;
}

void CCamera::ProcessWideScreenOn()
{
    if (!m_bWantsToSwitchWidescreenOff)
    {
        // Android's sets these the other way round, the percentage first
        m_fFOV_Wide_Screen = 0.3f * Cams[ActiveCam].FOV;
        m_fWideScreenReductionAmount = 1.0f;
        m_ScreenReductionPercentage = 30.0f;
    }
    else
    {
        m_bWantsToSwitchWidescreenOff = false;
        m_WideScreenOn = false;
        m_ScreenReductionPercentage = 0.0f;
        m_fFOV_Wide_Screen = 0.0f;
        m_fWideScreenReductionAmount = 0.0f;
    }
}

void CCamera::RenderMotionBlur()
{
    if (m_BlurType != 0)
    {
        CMBlur::MotionBlurRender(m_pRwCamera, m_BlurRed, m_BlurGreen, m_BlurBlue, m_motionBlur, m_BlurType,
                                 m_imotionBlurAddAlpha);
    }
}

void CCamera::ProcessVectorTrackLinear(float t)
{
    m_bVectorTrackScript = true;

    if (m_bVectorTrackSmoothEnds)
    {
        m_VectorTrackScript.x =
            m_vectorTrackFrom.x + ((CMaths::Sin((270.0f - t * 180.0f) * PI / 180.0f) + 1.0f) * 0.5f) *
                                      (m_vectorTrackTo.x - m_vectorTrackFrom.x);
        m_VectorTrackScript.y =
            m_vectorTrackFrom.y + ((CMaths::Sin((270.0f - t * 180.0f) * PI / 180.0f) + 1.0f) * 0.5f) *
                                      (m_vectorTrackTo.y - m_vectorTrackFrom.y);
        m_VectorTrackScript.z =
            m_vectorTrackFrom.z + ((CMaths::Sin((270.0f - t * 180.0f) * PI / 180.0f) + 1.0f) * 0.5f) *
                                      (m_vectorTrackTo.z - m_vectorTrackFrom.z);
    }
    else
    {
        m_VectorTrackScript.x = m_vectorTrackFrom.x + t * (m_vectorTrackTo.x - m_vectorTrackFrom.x);
        m_VectorTrackScript.y = m_vectorTrackFrom.y + t * (m_vectorTrackTo.y - m_vectorTrackFrom.y);
        m_VectorTrackScript.z = m_vectorTrackFrom.z + t * (m_vectorTrackTo.z - m_vectorTrackFrom.z);
    }
}

void CCamera::ProcessVectorMoveLinear(float t)
{
    m_bVectorMoveScript = true;

    if (m_bVectorMoveSmoothEnds)
    {
        m_VectorMoveScript.x = m_vectorMoveFrom.x + ((CMaths::Sin((270.0f - t * 180.0f) * PI / 180.0f) + 1.0f) * 0.5f) *
                                                        (m_vectorMoveTo.x - m_vectorMoveFrom.x);
        m_VectorMoveScript.y = m_vectorMoveFrom.y + ((CMaths::Sin((270.0f - t * 180.0f) * PI / 180.0f) + 1.0f) * 0.5f) *
                                                        (m_vectorMoveTo.y - m_vectorMoveFrom.y);
        m_VectorMoveScript.z = m_vectorMoveFrom.z + ((CMaths::Sin((270.0f - t * 180.0f) * PI / 180.0f) + 1.0f) * 0.5f) *
                                                        (m_vectorMoveTo.z - m_vectorMoveFrom.z);
    }
    else
    {
        m_VectorMoveScript.x = m_vectorMoveFrom.x + t * (m_vectorMoveTo.x - m_vectorMoveFrom.x);
        m_VectorMoveScript.y = m_vectorMoveFrom.y + t * (m_vectorMoveTo.y - m_vectorMoveFrom.y);
        m_VectorMoveScript.z = m_vectorMoveFrom.z + t * (m_vectorMoveTo.z - m_vectorMoveFrom.z);
    }
}

void CCamera::ProcessFOVLerp(float t)
{
    m_bFOVScript = true;

    if (m_bFOVLerpSmoothEnds)
        m_MyFOV = m_FOVLerpStart +
                  ((CMaths::Sin((270.0f - t * 180.0f) * PI / 180.0f) + 1.0f) * 0.5f) * (m_FOVLerpEnd - m_FOVLerpStart);
    else
        m_MyFOV = m_FOVLerpStart + t * (m_FOVLerpEnd - m_FOVLerpStart);
}

void CCamera::ProcessVectorTrackLinear()
{
    float curTime = CTimer::GetTimeInMilliseconds();
    if (curTime <= m_vectorTrackEndTime)
    {
        float t = (curTime - m_vectorTrackStartTime) / (m_vectorTrackEndTime - m_vectorTrackStartTime);
        ProcessVectorTrackLinear(t);
    }
    else if (m_bPersistCamLookAt)
    {
        m_bVectorTrackScript = true;
    }
}

void CCamera::ProcessVectorMoveLinear()
{
    float curTime = CTimer::GetTimeInMilliseconds();
    if (curTime <= m_vectorMoveEndTime)
    {
        float t = (curTime - m_vectorMoveStartTime) / (m_vectorMoveEndTime - m_vectorMoveStartTime);
        ProcessVectorMoveLinear(t);
    }
    else if (m_bPersistCamPos)
    {
        m_bVectorMoveScript = true;
    }
}

void CCamera::ProcessFOVLerp()
{
    float curTime = CTimer::GetTimeInMilliseconds();
    if (curTime <= m_FOVLerpEndTime)
    {
        float t = (curTime - m_FOVLerpStartTime) / (m_FOVLerpEndTime - m_FOVLerpStartTime);
        ProcessFOVLerp(t);
    }
    else if (m_bPersistFOV)
    {
        m_bFOVScript = true;
    }
}

void CCamera::ProcessScriptedCommands()
{
    ProcessVectorMoveLinear();
    ProcessVectorTrackLinear();
    ProcessFOVLerp();
}

float CCamera::Find3rdPersonQuickAimPitch()
{
    // FAKEMATCH (#1022): the parentheses keep cl from folding 0.5 * PI / 180 into one constant, as the original multiplies twice
    float fScreenAngle = (Cams[ActiveCam].FOV * 0.5f) * PI / 180.0f;
    float fScreenPosMult = (0.5f - m_f3rdPersonCHairMultY) * 2.0f;
    float fUpMult = fScreenPosMult * (1.0f / CDraw::GetAspectRatio()) * CMaths::Tan(fScreenAngle);

    float fPitch = Cams[ActiveCam].Alpha + CMaths::ATan(fUpMult);
    return -fPitch;
}

void CCamera::TakeControlNoEntity(const CVector &TargetCoors, Int16 CamSwitchStyle, int WhoIsTakingControl)
{
    bool SafeToTakeControl = true;

    if (WhoIsTakingControl == OBBE_CAM_CONTROL)
    {
        if (WhoIsInControlOfTheCamera == SCRIPT_CAM_CONTROL)
            SafeToTakeControl = false;
    }

    if (SafeToTakeControl)
    {
        WhoIsInControlOfTheCamera = WhoIsTakingControl;
        m_bLookingAtVector = true;
        m_iModeToGoTo = CCam::MODE_FIXED;
        m_bLookingAtPlayer = false;
        m_vecFixedModeVector = TargetCoors;
        m_iTypeOfSwitch = CamSwitchStyle;
        m_bStartInterScript = true;
    }
}

bool CCamera::ConsiderPedAsDucking(CPed *pPed)
{
    CTaskSimpleDuck *pTask = pPed->GetPedIntelligence()->GetTaskDuck(true);
    return pTask && pPed->m_nPedFlags.bIsDucking && !pTask->GetIsAborting();
}
