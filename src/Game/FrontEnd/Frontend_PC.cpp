#include "Frontend.h"
#include "Menus.h"
#include "../Audio/AudioEngine.h"
#include "../Audio/PC/GameAudioEvents.h"
#include "../Core/Camera.h"
#include "../Core/controllerconfig.h"
#include "../Core/Debug.h"
#include "../Core/FileMgr.h"
#include "../Core/Game.h"
#include "../Core/Pad.h"
#include "../Core/Stats.h"
#include "../Core/Timer.h"
#include "../Effects/fx.h"
#include "../Renderer/font.h"
#include "../Renderer/PostEffects.h"
#include "../Renderer/sprite2d.h"
#include "../SaveLoad/pcsave.h"
#include "../Text/text.h"
#include "../Vehicles/Vehicle.h"
#include "../skeleton/skeleton.h"
#include "../win/win.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

// defined in Main.cpp
bool DoRWStuffStartOfFrame(Int16 TopRed, Int16 TopGreen, Int16 TopBlue, Int16 BottomRed, Int16 BottomGreen,
                           Int16 BottomBlue, Int16 alpha);
void DoRWStuffEndOfFrame();
// defined in Game.cpp
void MessageLoop();

// PC only, not in Android: the names are the asm's labels
class CGamma
{
public:
    void setGamma(float fGamma, bool bApply);
};
extern CGamma gamma;
extern "C" char **GetVideoModeStringArray_();
extern "C" void CSettings__SetCurrentVideoMode(RwInt32 Mode);

class CRenderer
{
public:
    static float ms_lodDistScale;
};

// the settings file's version (6), a const in .rdata with no name
extern "C" const int32 unk_865588;

// PcSaveHelper's error codes come in groups, each with its own error screen
void CMenuManager::SaveLoadFileError_SetUpErrorScreen()
{
    switch (PcSaveHelper.GetErrorCode())
    {
    case DELETE_NOT_SUCCESS_OPEN_ERR:
    case DELETE_NOT_SUCCESS_WRITE_ERR:
    case DELETE_NOT_SUCCESS_CLOSE_ERR:
        SwitchToNewScreen(SCR_ERRORDELETING);
        break;
    case SAVE_NOT_SUCCESS_OPEN_ERR:
    case SAVE_NOT_SUCCESS_WRITE_ERR:
    case SAVE_NOT_SUCCESS_CLOSE_ERR:
        SwitchToNewScreen(SCR_ERRORSAVE_PC);
        break;
    case LOAD_NOT_SUCCESS_OPEN_ERR:
    case LOAD_NOT_SUCCESS_READ_ERR:
    case LOAD_NOT_SUCCESS_CLOSE_ERR:
        SwitchToNewScreen(SCR_ERRORLOAD_PC);
        break;
    case LOAD_NOT_SUCCESS_FILE_CORRUPT:
        SwitchToNewScreen(SCR_ERROR_LOAD_CORRUPT);
        break;
    }
}

bool8 CMenuManager::CheckHover(Int32 bleft, Int32 bright, Int32 btop, Int32 bbottom)
{
    if (MousePosX > bleft && MousePosX < bright && MousePosY > btop && MousePosY < bbottom)
        return true;

    return false;
}

void CMenuManager::CentreMousePointer()
{
    POINT Point;
    RwV2d CenterOfScreen;

    CenterOfScreen.x = RsGlobal.screenWidth * 0.5f;
    CenterOfScreen.y = RsGlobal.screenHeight * 0.5f;

    if (CenterOfScreen.x != 0.0f && CenterOfScreen.y != 0.0f)
    {
        Point.x = RsGlobal.screenWidth / 2;
        Point.y = RsGlobal.screenHeight / 2;
        ClientToScreen((HWND)PSGLOBAL(m_field0), &Point);
        SetCursorPos(Point.x, Point.y);

        PSGLOBAL(lastMousePos).x = RsGlobal.screenWidth / 2;
        PSGLOBAL(lastMousePos).y = RsGlobal.screenHeight / 2;
    }
}

// PC only: MainWndProc calls it on FrontEndMenuManager while it waits for the CD, until Esc quits the game
void CMenuManager::sub_57C5E0()
{
    DoRWStuffStartOfFrame(0, 0, 0, 0, 0, 0, 0);

    if (!RsGlobal.quit)
    {
        MessageLoop();
        CPad::UpdatePads();
        MessageScreen("NO_PCCD", true, false);
        RenderFontBuffer();
        DoRWStuffEndOfFrame();

        if (CPad::GetPad(0)->GetEscapeJustDown())
        {
            ExitToOS = true;
            RsEventHandler(rsQUITAPP, NULL);
        }
    }
}

void CMenuManager::SaveSettings()
{
    CFileMgr::SetDirMyDocuments();

    int32 fid = CFileMgr::OpenFile("gta_sa.set", "w+b");

    // three bytes spread through the file, which LoadSettings checks
    uint8 Check1 = 0x54;
    uint8 Check2 = 0x1d;
    uint8 Check3 = 0x5f;

    if (fid)
    {
        CFileMgr::Write(fid, (char *)&unk_865588, 4);
        ControlsManager.SaveSettings(fid);
        CFileMgr::Write(fid, (char *)&CCamera::m_fMouseAccelHorzntl, 4);
        CFileMgr::Write(fid, (char *)&MousePointerStateHelper.m_bUpAndDownInverted, 1);
        CFileMgr::Write(fid, (char *)&CVehicle::m_bEnableMouseSteering, 1);
        CFileMgr::Write(fid, (char *)&CVehicle::m_bEnableMouseFlying, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsSfxVolume, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsMusicVolume, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsRadioStation, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsAutoRetune, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsUseBass, 1);
        CFileMgr::Write(fid, (char *)&m_field3c, 4);
        CFileMgr::Write(fid, (char *)&m_PrefsMipMap, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsAutoMediaScan, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsAntiAliasing, 4);

        int32 FxQuality = g_fx.GetFxQuality();

        CFileMgr::Write(fid, (char *)&FxQuality, 4);
        CFileMgr::Write(fid, (char *)&Check1, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsLOD, 4);
        CFileMgr::Write(fid, (char *)&m_PrefsShowSubtitles, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsUseWideScreen, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsFrameLimiter, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsResolution, 4);
        CFileMgr::Write(fid, (char *)&m_ControlMethod, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsLanguage, 1);
        CFileMgr::Write(fid, (char *)&m_field21, 1);
        CFileMgr::Write(fid, (char *)&m_field24, 4);
        CFileMgr::Write(fid, (char *)&m_PrefsPlayMode, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsSavePhotosToGallery, 1);
        CFileMgr::Write(fid, (char *)&Check2, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsJoyLeftXInvert, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsJoyLeftYInvert, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsJoyRightXInvert, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsJoyRightYInvert, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsJoyLeftAxisInvert, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsJoyRightAxisInvert, 1);
        CFileMgr::Write(fid, (char *)&m_field4a, 1);
        CFileMgr::Write(fid, (char *)&m_PrefsLastUserTrackID, 4);

        int32 SubSystem = RwEngineGetCurrentSubSystem();

        CFileMgr::Write(fid, (char *)&SubSystem, 4);
        CFileMgr::Write(fid, (char *)&Check3, 1);
        CFileMgr::CloseFile(fid);
    }

    CFileMgr::SetDir("");
}

void CMenuManager::LoadSettings()
{
    char FileHeader[50];
    int32 Version;
    int32 FxQuality;
    uint8 Check1;
    uint8 Check2;
    uint8 Check3;

    CFileMgr::SetDirMyDocuments();

    int32 fid = CFileMgr::OpenFile("gta_sa.set", "rb");

    if (fid)
    {
        int32 PreviousLanguage = m_PrefsLanguage;
        bool bLoaded = false;

        MousePointerStateHelper.m_bUpAndDownInverted = true;
        Version = 0;

        CFileMgr::Read(fid, FileHeader, 29);

        if (strncmp(FileHeader, TopLineEmptyFile, 26) != 0)
        {
            CFileMgr::Seek(fid, 0, 0);
            CFileMgr::Read(fid, (char *)&Version, 4);

            if (Version >= 6 && ControlsManager.LoadSettings(fid))
            {
                CFileMgr::Read(fid, (char *)&CCamera::m_fMouseAccelHorzntl, 4);
                CFileMgr::Read(fid, (char *)&MousePointerStateHelper.m_bUpAndDownInverted, 1);
                CFileMgr::Read(fid, (char *)&CVehicle::m_bEnableMouseSteering, 1);
                CFileMgr::Read(fid, (char *)&CVehicle::m_bEnableMouseFlying, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsSfxVolume, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsMusicVolume, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsRadioStation, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsAutoRetune, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsUseBass, 1);
                CFileMgr::Read(fid, (char *)&m_field3c, 4);
                CFileMgr::Read(fid, (char *)&m_PrefsMipMap, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsAutoMediaScan, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsAntiAliasingDisp, 4);
                CFileMgr::Read(fid, (char *)&FxQuality, 4);
                CFileMgr::Read(fid, (char *)&Check1, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsLOD, 4);
                CFileMgr::Read(fid, (char *)&m_PrefsShowSubtitles, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsUseWideScreen, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsFrameLimiter, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsResolutionDisp, 4);
                CFileMgr::Read(fid, (char *)&m_ControlMethod, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsLanguage, 1);
                CFileMgr::Read(fid, (char *)&m_field21, 1);
                CFileMgr::Read(fid, (char *)&m_field24, 4);
                CFileMgr::Read(fid, (char *)&m_PrefsPlayMode, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsSavePhotosToGallery, 1);
                CFileMgr::Read(fid, (char *)&Check2, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsJoyLeftXInvert, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsJoyLeftYInvert, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsJoyRightXInvert, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsJoyRightYInvert, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsJoyLeftAxisInvert, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsJoyRightAxisInvert, 1);
                CFileMgr::Read(fid, (char *)&m_field4a, 1);
                CFileMgr::Read(fid, (char *)&m_PrefsLastUserTrackID, 4);
                CFileMgr::Read(fid, (char *)&m_PrefsSubSystem, 4);
                CFileMgr::Read(fid, (char *)&Check3, 1);

                if (Check1 == 0x54 && Check2 == 0x1d && Check3 == 0x5f)
                {
                    CCamera::m_bUseMouse3rdPerson = m_ControlMethod == 0;
                    CRenderer::ms_lodDistScale = m_PrefsLOD;
                    g_fx.SetFxQuality((FxQuality_e)FxQuality);
                    gamma.setGamma(m_field3c / 512.0f, true);
                    m_PrefsAntiAliasing = m_PrefsAntiAliasingDisp;
                    m_field1ade = true;
                    AudioEngine.SetMusicMasterVolume(FrontEndMenuManager.m_PrefsMusicVolume);
                    AudioEngine.SetEffectsMasterVolume(FrontEndMenuManager.m_PrefsSfxVolume);
                    AudioEngine.SetBassEnhanceOnOff(FrontEndMenuManager.m_PrefsUseBass);
                    AudioEngine.SetRadioAutoRetuneOnOff(FrontEndMenuManager.m_PrefsAutoRetune);
                    AudioEngine.RetuneRadio(m_PrefsRadioStation);

                    if (m_PrefsLanguage != PreviousLanguage)
                    {
                        LoadedLanguage = true;
                        TheText.Load(false);
                        bFrontEnd_ReloadObrTxtGxt = true;
                        InitialiseChangedLanguageSettings(false);
                        OutputDebugString("The previously saved language is now in use");
                    }
                    else
                        LoadedLanguage = false;

                    bLoaded = true;
                }
            }
        }

        if (!bLoaded)
        {
            SetDefaultPreferences(SCR_AUDIO);
            SetDefaultPreferences(SCR_DISPLAY);
            SetDefaultPreferences(SCR_DISPLAY_ADVANCED);
            SetDefaultPreferences(SCR_CONTROLLER_CONFIG_PC);
            m_PrefsSubSystem = 0;
            m_PrefsLanguage = PreviousLanguage;
            m_PrefsRadioStation = 1;
        }

        CFileMgr::CloseFile(fid);
    }

    CFileMgr::SetDir("");
}

void CMenuManager::SetHelperText(int helper_type)
{
    CurrentHelperMessage = helper_type;
    DefaultsFadeCounter = 300;
}

void CMenuManager::ResetHelperText()
{
    CurrentHelperMessage = HELPER_NONE;
    DefaultsFadeCounter = 300;
}

bool8 CMenuManager::ProcessPCMenuOptions(int8 LeftRight, bool8 EnterMenuOption)
{
    bool8 action_done = true;

    switch (aScreens[CurrentScreen].m_aEntries[CurrentOption].m_nAction)
    {
    case MENUOPT_ONOFF_MS_Y_INVERSION:
        MousePointerStateHelper.m_bUpAndDownInverted = !MousePointerStateHelper.m_bUpAndDownInverted;
        SaveSettings();
        break;
    case MENUOPT_ONOFF_JOY_LEFT_X_INVERSION:
        m_PrefsJoyLeftXInvert = !m_PrefsJoyLeftXInvert;
        SaveSettings();
        break;
    case MENUOPT_ONOFF_JOY_LEFT_Y_INVERSION:
        m_PrefsJoyLeftYInvert = !m_PrefsJoyLeftYInvert;
        SaveSettings();
        break;
    case MENUOPT_ONOFF_JOY_RIGHT_X_INVERSION:
        m_PrefsJoyRightXInvert = !m_PrefsJoyRightXInvert;
        SaveSettings();
        break;
    case MENUOPT_ONOFF_JOY_RIGHT_Y_INVERSION:
        m_PrefsJoyRightYInvert = !m_PrefsJoyRightYInvert;
        SaveSettings();
        break;
    case MENUOPT_ONOFF_JOY_LEFT_AXIS_INVERSION:
        m_PrefsJoyLeftAxisInvert = !m_PrefsJoyLeftAxisInvert;
        SaveSettings();
        break;
    case MENUOPT_ONOFF_JOY_RIGHT_AXIS_INVERSION:
        m_PrefsJoyRightAxisInvert = !m_PrefsJoyRightAxisInvert;
        SaveSettings();
        break;
    case MENUOPT_MOUSE_STEERING:
        if (m_ControlMethod == 0)
        {
            CVehicle::m_bEnableMouseSteering = !CVehicle::m_bEnableMouseSteering;
            SaveSettings();
        }
        break;
    case MENUOPT_MOUSE_FLYING:
        if (m_ControlMethod == 0)
        {
            CVehicle::m_bEnableMouseFlying = !CVehicle::m_bEnableMouseFlying;
            SaveSettings();
        }
        break;
    case MENUOPT_ONOFF_FRAME:
        m_PrefsFrameLimiter = !m_PrefsFrameLimiter;
        SaveSettings();
        break;
    case MENUOPT_ONOFF_MIPMAP:
        if (m_MainMenu)
        {
            m_PrefsMipMap = !m_PrefsMipMap;
            RwTextureSetMipmapping(m_PrefsMipMap);
            SaveSettings();
        }
        break;
    case MENUOPT_ONOFF_MP3_MEDIA_SCAN:
        m_PrefsAutoMediaScan = !m_PrefsAutoMediaScan;
        SaveSettings();
        break;
    case MENUOPT_ONOFF_GALLERY:
        m_PrefsSavePhotosToGallery = !m_PrefsSavePhotosToGallery;
        SaveSettings();
        break;
    case MENUOPT_CONTROLMETHOD:
        if (m_ControlMethod == 1)
        {
            m_ControlMethod = 0;
            CCamera::m_bUseMouse3rdPerson = true;
        }
        else
        {
            m_ControlMethod = 1;
            CCamera::m_bUseMouse3rdPerson = false;
        }
        SaveSettings();
        break;
    case MENUOPT_RESOLUTION:
        if (!EnterMenuOption)
        {
            char **VideoModes = GetVideoModeStringArray_();

            if (LeftRight > 0)
            {
                m_PrefsResolutionDisp++;

                while (!VideoModes[m_PrefsResolutionDisp])
                    m_PrefsResolutionDisp++;

                if (m_PrefsResolutionDisp >= RwEngineGetNumVideoModes())
                {
                    m_PrefsResolutionDisp = 0;

                    while (!VideoModes[m_PrefsResolutionDisp])
                        m_PrefsResolutionDisp++;
                }
            }
            else
            {
                m_PrefsResolutionDisp--;

                while (!VideoModes[m_PrefsResolutionDisp])
                    m_PrefsResolutionDisp--;

                if (m_PrefsResolutionDisp < 0)
                {
                    m_PrefsResolutionDisp = RwEngineGetNumVideoModes() - 1;

                    while (!VideoModes[m_PrefsResolutionDisp])
                        m_PrefsResolutionDisp--;
                }
            }
        }
        else if (m_PrefsResolutionDisp != m_PrefsResolution)
        {
            m_PrefsResolution = m_PrefsResolutionDisp;
            CSettings__SetCurrentVideoMode(m_PrefsResolution);
            CentreMousePointer();
            DisplayTheMouse = true;
            CurrentOption = 5;
            SaveSettings();
            CPostEffects::DoScreenModeDependentInitializations();
        }
        break;
    case MENUOPT_ANTIALIASING:
        if (!EnterMenuOption)
        {
            if (LeftRight > 0)
            {
                m_PrefsAntiAliasingDisp++;

                if (m_PrefsAntiAliasingDisp > 4 || m_PrefsAntiAliasingDisp > RwD3D9EngineGetMaxMultiSamplingLevels())
                    m_PrefsAntiAliasingDisp = 1;
            }
            else
            {
                m_PrefsAntiAliasingDisp--;

                if (m_PrefsAntiAliasingDisp < 1)
                {
                    if (RwD3D9EngineGetMaxMultiSamplingLevels() > 4)
                        m_PrefsAntiAliasingDisp = 4;
                    else
                        m_PrefsAntiAliasingDisp = RwD3D9EngineGetMaxMultiSamplingLevels();
                }
            }
        }
        else if (m_PrefsAntiAliasingDisp != m_PrefsAntiAliasing)
        {
            m_PrefsAntiAliasing = m_PrefsAntiAliasingDisp;
            RwD3D9ChangeMultiSamplingLevels(m_PrefsAntiAliasing);
            CSettings__SetCurrentVideoMode(m_PrefsResolution);
            SaveSettings();
        }
        break;
    case MENUOPT_FX_QUALITY:
        if (g_fx.GetFxQuality() == FX_QUALITY_VERY_HIGH)
            g_fx.SetFxQuality(FX_QUALITY_LOW);
        else if (g_fx.GetFxQuality() == FX_QUALITY_HIGH)
            g_fx.SetFxQuality(FX_QUALITY_VERY_HIGH);
        else if (g_fx.GetFxQuality() == FX_QUALITY_MEDIUM)
            g_fx.SetFxQuality(FX_QUALITY_HIGH);
        else if (g_fx.GetFxQuality() == FX_QUALITY_LOW)
            g_fx.SetFxQuality(FX_QUALITY_MEDIUM);
        SaveSettings();
        break;
    case MENUOPT_PLAY_MODE:
        m_PrefsPlayMode += LeftRight;
        if (m_PrefsPlayMode < 0)
            m_PrefsPlayMode = 2;
        if (m_PrefsPlayMode > 2)
            m_PrefsPlayMode = 0;
        SaveSettings();
        break;
    case MENUOPT_RESUME:
        m_field32 = true;
        break;
    case MENUOPT_DEFAULT:
        SetDefaultPreferences(aScreens[CurrentScreen].m_aEntries[2].m_nTargetMenu);

        switch (aScreens[CurrentScreen].m_aEntries[2].m_nTargetMenu)
        {
        case SCR_DISPLAY_ADVANCED:
            RwD3D9ChangeMultiSamplingLevels(m_PrefsAntiAliasing);
            CSettings__SetCurrentVideoMode(m_PrefsResolution);
            break;
        case SCR_CONTROLLER_CONFIG_PC:
            ControlsManager.ReinitControls();
            break;
        }

        SaveSettings();
        SwitchToNewScreen(aScreens[CurrentScreen].m_aEntries[2].m_nTargetMenu);
        SetHelperText(HELPER_DEFAULTS);
        break;
    case MENUOPT_JUMP_MOUSEJOYPAD:
        if (m_ControlMethod == 1)
            SwitchToNewScreen(SCR_CONTROLLER_JOYPADSETTINGS);
        else
            SwitchToNewScreen(SCR_CONTROLLER_MOUSESETTINGS);
        break;
    case MENUOPT_JUMP_CONTROLS_FOOT:
        RedefiningControls = REDEFINE_FOOT;
        SwitchToNewScreen(SCR_CONTROLLER_REDEFINE);
        ListSelection = 0;
        break;
    case MENUOPT_JUMP_CONTROLS_CAR:
        RedefiningControls = REDEFINE_CAR;
        SwitchToNewScreen(SCR_CONTROLLER_REDEFINE);
        ListSelection = 0;
        break;
    case MENUOPT_CONTROL_CONFIGURATOR:
        OptionToChange = CurrentOption;
        CanBeDefined = true;
        m_EditingControlOptions = true;
        m_bJustEnteredOption = true;
        pControlEdit = &m_KeyPressedCode;
        break;
    case MENUOPT_QUITGAME:
        SwitchToNewScreen(SCR_QUITTING_TO_OS);
        break;
    case MENUOPT_NOSELECTED:
        SwitchToNewScreen(-2);  // back to the parent screen
        break;
    case MENUOPT_SCAN:
        DisplayWarningScreenForUserTrackScanning = true;
        break;
    case MENUOPT_RADAR_MODE:
        m_field24++;
        if (m_field24 > 2)
            m_field24 = 0;
        SaveSettings();
        break;
    case MENUOPT_LANGUAGE_FRENCH:
        if (m_PrefsLanguage != LANGUAGE_FRENCH)
        {
            m_PrefsLanguage = LANGUAGE_FRENCH;
            bFrontEnd_ReloadObrTxtGxt = true;
            InitialiseChangedLanguageSettings(false);
            SaveSettings();
        }
        break;
    case MENUOPT_LANGUAGE_GERMAN:
        if (m_PrefsLanguage != LANGUAGE_GERMAN)
        {
            m_PrefsLanguage = LANGUAGE_GERMAN;
            bFrontEnd_ReloadObrTxtGxt = true;
            InitialiseChangedLanguageSettings(false);
            SaveSettings();
        }
        break;
    case MENUOPT_LANGUAGE_ITALIAN:
        if (m_PrefsLanguage != LANGUAGE_ITALIAN)
        {
            m_PrefsLanguage = LANGUAGE_ITALIAN;
            bFrontEnd_ReloadObrTxtGxt = true;
            InitialiseChangedLanguageSettings(false);
            SaveSettings();
        }
        break;
    case MENUOPT_LANGUAGE_SPANISH:
        if (m_PrefsLanguage != LANGUAGE_SPANISH)
        {
            m_PrefsLanguage = LANGUAGE_SPANISH;
            bFrontEnd_ReloadObrTxtGxt = true;
            InitialiseChangedLanguageSettings(false);
            SaveSettings();
        }
        break;
    case MENUOPT_LANGUAGE_ENGLISH:
        if (m_PrefsLanguage != LANGUAGE_ENGLISH)
        {
            m_PrefsLanguage = LANGUAGE_ENGLISH;
            bFrontEnd_ReloadObrTxtGxt = true;
            InitialiseChangedLanguageSettings(false);
            SaveSettings();
        }
        break;
    default:
        action_done = false;
        break;
    }

    return action_done;
}

// List the mission packs (MPACK//MPACK<n>//MPACK.DAT in the user's documents, n up to 24): each file holds
// '#'-separated fields, alternately a pack's id and its name. Then the pack list screen, or a "none found" one
void CMenuManager::ProcessMissionPackNewGame()
{
    uint8 c;
    bool8 packFound = false;
    int32 fid;
    char mpname[256];

    for (c = 0; c < 25; c++)
        MissionPack[c].id = 0;

    uint8 CurrentMissionPackNum = 0;

    for (uint8 d = 0; d < 25; d++)
    {
        CFileMgr::SetDirMyDocuments();

        sprintf(gString, "MPACK//MPACK%d//MPACK.DAT", d);
        fid = CFileMgr::OpenFile(gString, "rb");

        if (fid > 0)
        {
            packFound = true;

            int32 ends = CFileMgr::GetTotalSize(fid);
            bool8 doing_id = true;
            char tempname;
            uint8 count = 0;

            // original bug: a uint8 counter, so a file over 255 bytes never ends the loop
            for (uint8 c = 0; c < ends; c++)
            {
                CFileMgr::Read(fid, &tempname, 1);

                if (tempname == '#')
                {
                    if (count > 0)
                    {
                        mpname[count] = '\0';

                        if (doing_id)
                            MissionPack[CurrentMissionPackNum].id = atoi(mpname);
                        else
                        {
                            strcpy(MissionPack[CurrentMissionPackNum].name, mpname);
                            CurrentMissionPackNum++;
                        }

                        doing_id = !doing_id;
                        count = 0;
                    }
                }
                else if (tempname != '\n' && tempname != '\r')
                {
                    mpname[count] = tempname;
                    count++;
                }
            }

            CFileMgr::CloseFile(fid);
        }
    }

    if (packFound)
        SwitchToNewScreen(SCR_MISSIONPACKLIST);
    else
    {
        SwitchToNewScreen(SCR_NEWGAME);

        if (CGame::bMissionPackGame > 0)
            strncpy(aScreens[CurrentScreen].m_aEntries[0].m_szName, "FESZ_MR", 8);
        else
            strncpy(aScreens[CurrentScreen].m_aEntries[0].m_szName, "FESZ_QR", 8);
    }
}

// A mission pack needs its script and its text: without them, show NO_PAK until the player confirms and go back to
// the main game
bool8 CMenuManager::CheckMissionPackValidMenu()
{
    int32 fid1, fid2;

    CFileMgr::SetDirMyDocuments();

    sprintf(gString, "MPACK//MPACK%d//SCR.SCM", CGame::bMissionPackGame);
    fid1 = CFileMgr::OpenFile(gString, "rb");

    sprintf(gString, "MPACK//MPACK%d//TEXT.GXT", CGame::bMissionPackGame);
    fid2 = CFileMgr::OpenFile(gString, "rb");

    CFileMgr::SetDir("");

    if (fid1 > 0 && fid2 > 0)
    {
        CFileMgr::CloseFile(fid1);
        CFileMgr::CloseFile(fid2);
        return true;
    }

    if (fid1 > 0)
        CFileMgr::CloseFile(fid1);
    if (fid2 > 0)
        CFileMgr::CloseFile(fid2);

    CTimer::StartUserPause();

    while (true)
    {
        MessageLoop();
        CPad::UpdatePads();
        FrontEndMenuManager.MessageScreen("NO_PAK", true, false);
        DoRWStuffStartOfFrame(0, 0, 0, 0, 0, 0, 0);
        DoRWStuffEndOfFrame();

        if (CPad::GetPad(0)->GetReturnJustDown() || CPad::GetPad(0)->ButtonCrossJustDown())
            break;
    }

    CTimer::EndUserPause();

    CGame::bMissionPackGame = 0;
    FrontEndMenuManager.DoSettingsBeforeStartingAGame();
    m_field33 = false;

    return false;
}

void CMenuManager::DrawQuitGameScreen()
{
    DisplayTheMouse = false;

    CSprite2d::DrawRect(CRect(0.0f, 0.0f, RsGlobal.screenWidth, RsGlobal.screenHeight), CRGBA(0, 0, 0, 255));

    SaveSettings();

    RsEventHandler(rsQUITAPP, NULL);
}

void CMenuManager::DrawContollerScreenExtraText(int StartingYPos)
{
    int x_pos;
    uint32 NumOptions = 0;
    int OptionToDisplay;
    int CurrentYPos = StartingYPos;
    char *ControllerActionText;

    uint8 NewLineSize;

    switch (RedefiningControls)
    {
    case REDEFINE_FOOT:
        if (m_ControlMethod == 0)
            NewLineSize = 15;
        else
            NewLineSize = 11;
        break;
    case REDEFINE_CAR:
        NewLineSize = 13;
        break;
    }

    switch (RedefiningControls)
    {
    case REDEFINE_FOOT:
        if (m_ControlMethod == 0)
            NumOptions = 22;
        else
            NumOptions = 28;
        break;
    case REDEFINE_CAR:
        NumOptions = 25;
        break;
    }

    for (OptionToDisplay = 0; OptionToDisplay < NumOptions; OptionToDisplay++)
    {
        x_pos = StretchX(240.0f);

        for (int8 OptionOrderToDisplay = FIRST; OptionOrderToDisplay < NUM_OR_ORDER_STATES; OptionOrderToDisplay++)
        {
            ControllerActionText = ControlsManager.GetControllerSettingTextWithOrderNumber(
                (e_ControllerAction)OptionToDisplay, (eContSetOrder)OptionOrderToDisplay);

            if (ControllerActionText)
            {
                CFont::PrintString(x_pos, StretchY(CurrentYPos), ControllerActionText);
                x_pos += StretchX(75.0f);
            }
        }

        if (OptionToDisplay == CurrentOption)
        {
            if (m_EditingControlOptions)
            {
                static bool ColourSwitch = false;
                static UInt32 LastFlash = 0;

                if (GETTIMEINMILLISECONDS() - LastFlash > 150)
                {
                    ColourSwitch = !ColourSwitch;
                    LastFlash = GETTIMEINMILLISECONDS();
                }

                if (ColourSwitch)
                {
                    CFont::SetColor(CRGBA(0, 0, 0, 255));
                    ControllerActionText = TheText.Get("FEC_QUE");
                    CFont::PrintString(x_pos, CurrentYPos, ControllerActionText);
                    CFont::SetColor(CRGBA(74, 90, 107, 255));
                }
            }
        }

        CurrentYPos += NewLineSize;
    }

    if (m_field1ae8)
    {
        ControllerActionText = ControlsManager.GetButtonComboText((e_ControllerAction)CurrentOption);

        if (ControllerActionText)
        {
            CRGBA ComboColour(200, 50, 50, 255);

            CFont::SetColor(ComboColour);
            CFont::PrintString(x_pos, StretchY(CurrentYPos + 10), ControllerActionText);
        }
    }
}

void CMenuManager::CheckCodesForControls(int WhereInputHasCameFrom)
{
    bool EscapeKeyPressed = false;
    bool RestrictedKeyPressed = false;

    int Action = OptionToChange;

    eControllerType ArrayToEnter;

    m_field1ae8 = false;

    if (WhereInputHasCameFrom == KEYBOARD)
    {
        if (*pControlEdit == rsESC)
        {
            AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_ERROR, 0.0f, 1.0f);
            EscapeKeyPressed = true;
        }
        else if (*pControlEdit == 0 || *pControlEdit == rsF1 || *pControlEdit == rsF2 || *pControlEdit == rsF3 ||
                 *pControlEdit == rsF9 || *pControlEdit == rsLEFT_WINDOW_KEY || *pControlEdit == rsNUMPAD_FIVE ||
                 *pControlEdit == rsRIGHT_WINDOW_KEY || *pControlEdit == rsRALT)
        {
            AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_ERROR, 0.0f, 1.0f);
            RestrictedKeyPressed = true;
        }
        else
        {
            AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_SELECT, 0.0f, 1.0f);
            ArrayToEnter = KEYBOARD;

            if (ControlsManager.GetControllerKeyAssociatedWithAction((e_ControllerAction)Action, KEYBOARD) != rsNULL)
            {
                if (ControlsManager.GetControllerKeyAssociatedWithAction((e_ControllerAction)Action, KEYBOARD) !=
                    *pControlEdit)
                    ArrayToEnter = OPTIONAL_EXTRA_KEY;
            }
        }
    }
    else if (WhereInputHasCameFrom == MOUSE)
    {
        AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_SELECT, 0.0f, 1.0f);
        ArrayToEnter = MOUSE;
    }
    else if (WhereInputHasCameFrom == JOY_STICK)
    {
        AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_SELECT, 0.0f, 1.0f);
        ArrayToEnter = JOY_STICK;

        if (ControlsManager.GetIsActionAButtonCombo((e_ControllerAction)Action))
            m_field1ae8 = true;
    }

    if (!m_field1ae8 && !EscapeKeyPressed && !RestrictedKeyPressed)
    {
        if (m_DeleteAllNextDefine)
        {
            for (int ArraytoClear = 0; ArraytoClear < MAX_WAYS_OF_CONTROL; ArraytoClear++)
                ControlsManager.ClearSettingsAssociatedWithAction((e_ControllerAction)OptionToChange,
                                                                  (eControllerType)ArraytoClear);

            m_DeleteAllNextDefine = false;
        }

        ControlsManager.ClearSettingsAssociatedWithAction((e_ControllerAction)Action, ArrayToEnter);

        // the deletes and the sets are two chains of tests, which cl threads into one: the registers the loads take
        // show the order it generated them in
        if (WhereInputHasCameFrom == KEYBOARD)
        {
            ControlsManager.DeleteMatchingActionInitiators((e_ControllerAction)Action, *pControlEdit, KEYBOARD);
            ControlsManager.DeleteMatchingActionInitiators((e_ControllerAction)Action, *pControlEdit,
                                                           OPTIONAL_EXTRA_KEY);
        }
        else if (WhereInputHasCameFrom == MOUSE)
            ControlsManager.DeleteMatchingActionInitiators((e_ControllerAction)Action, MouseButtonJustClicked, MOUSE);
        else if (WhereInputHasCameFrom == JOY_STICK)
            ControlsManager.DeleteMatchingActionInitiators((e_ControllerAction)Action, JoyButtonJustClicked, JOY_STICK);

        if (WhereInputHasCameFrom == KEYBOARD)
            ControlsManager.SetControllerKeyAssociatedWithAction((e_ControllerAction)Action, *pControlEdit,
                                                                 ArrayToEnter);
        else if (WhereInputHasCameFrom == MOUSE)
            ControlsManager.SetControllerKeyAssociatedWithAction((e_ControllerAction)Action, MouseButtonJustClicked,
                                                                 ArrayToEnter);
        else if (WhereInputHasCameFrom == JOY_STICK)
            ControlsManager.SetControllerKeyAssociatedWithAction((e_ControllerAction)Action, JoyButtonJustClicked,
                                                                 ArrayToEnter);

        pControlEdit = NULL;
        m_EditingControlOptions = false;
        m_KeyPressedCode = -1;
        m_bJustEnteredOption = false;

        SaveSettings();
    }
    else if (EscapeKeyPressed)
    {
        m_DeleteAllNextDefine = false;
        pControlEdit = NULL;
        m_EditingControlOptions = false;
        m_KeyPressedCode = -1;
        m_bJustEnteredOption = false;
    }
}
