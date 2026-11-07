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
