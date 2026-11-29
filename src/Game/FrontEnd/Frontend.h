// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Renderer/color.h"
#include "../Core/Timer.h"

// ahead of controllerconfig.h, which brings in windows.h's IsEqualGUID, CControllerConfig's constructor and its `??_H`
// (definition order fitted to the original's layout, untagged: maintainer's ruling 2026-11-28 12:43Z, #3750). The
// original's copy (574340) comes out among Frontend.obj's held functions, after SmallMessageScreen, so in Frontend.cpp
// its body sat below the precompiled CTimer::GetCurrentTimeInPauseMode (`.pch` 0xc02,
// docs/symptoms/2026-11-25-1428-*). After controllerconfig.h it was at 0x1214, in place. Frontend_PC.cpp, whose
// GETTIMEINMILLISECONDS callers the original has in place, reads Pad.h first for that (FAKEMATCH #4361; #3751 fea);
// Radar.cpp is built under the empty .pch (EMPTY_PCH_UNITS, rdx), where nothing holds them
inline UInt32 GETTIMEINMILLISECONDS()
{
    return CTimer::GetCurrentTimeInPauseMode();
}

#include "../Core/controllerconfig.h"
#include "../Renderer/sprite2d.h"
#include <rwcore.h>

class CRect;

// m_PrefsLanguage: PC's languages, Android's first five
enum LANGUAGE
{
    LANGUAGE_ENGLISH,
    LANGUAGE_FRENCH,
    LANGUAGE_GERMAN,
    LANGUAGE_ITALIAN,
    LANGUAGE_SPANISH,
};

// m_PrefsPlayMode: the user tracks' play modes (Android's)
enum
{
    AE_PLAY_MODE_RADIO,
    AE_PLAY_MODE_RANDOM,
    AE_PLAY_MODE_SEQUENTIAL,
    AE_NUM_PLAY_MODES,
};

// CurrentHelperMessage: the helper texts (Android's)
enum
{
    HELPER_NONE,
    HELPER_APPLY,
    HELPER_DEFAULTS,
    HELPER_ORIGINAL,
    HELPER_SCAN_FAILED,
    HELPER_SCAN_SUCCESS,
    HELPER_SAVED_STATS,
};

// RedefiningControls: which controls the redefine screen edits (Android's)
enum
{
    REDEFINE_FOOT,
    REDEFINE_CAR,
};

// MouseInBounds: what the mouse is over (Android's)
enum
{
    STANDARD_MENU_ITEM = 2,
    BACK_MENU_ITEM,
    GAME_SELECTION,
    GAME_CLICK_SELECTION,
    BRIGHTNESS_UP_MENU_ITEM,
    BRIGHTNESS_DN_MENU_ITEM,
    LOD_UP_MENU_ITEM,
    LOD_DN_MENU_ITEM,
    MUSVOL_UP_MENU_ITEM,
    MUSVOL_DN_MENU_ITEM,
    SFXVOL_UP_MENU_ITEM,
    SFXVOL_DN_MENU_ITEM,
    MS_SPD_UP_MENU_ITEM,
    MS_SPD_DN_MENU_ITEM,
    NO_SELECTION,
};

// libGTASA's DWARF, Frontend.h:80, as Android's Frontend.h has it (Frontend.cpp's AE_OUTPUT_MODE_STEREO)
enum eAudioOutputModes
{
    AE_OUTPUT_MODE_MONO,
    AE_OUTPUT_MODE_STEREO,
    AE_OUTPUT_MODE_PRO_LOGIC_II,
    AE_NUM_OUTPUT_MODES,
};

// DisplayWarningScreenForUnboundControls (Android's)
enum
{
    REDEFINE_ERROR_UNBOUND_OK,
    REDEFINE_ERROR_UNBOUND_FOOT,
    REDEFINE_ERROR_UNBOUND_VEHICLE,
    REDEFINE_ERROR_UNBOUND_GENERAL,
};

// DrawWindow's swirls (Android's anonymous enum, libGTASA's DWARF Frontend.h:154)
enum
{
    SWIRLS_NONE,
    SWIRLS_LEFT,
    SWIRLS_RIGHT,
    SWIRLS_BOTH,
};

// FrontEndSprites's indices (Android's): PC loads them from four TXDs, frontend1 (to SPRITEI_MENU_BACKGROUND2),
// frontend2 (to SPRITEI_MENU_BACKGROUND8_A), frontend3 (to SPRITEI_MOUSE_POINTER) and frontend_pc
enum
{
    SPRITEI_MENU_ARROW,
    SPRITEI_FE_RADIO_1,
    SPRITEI_FE_RADIO_2,
    SPRITEI_FE_RADIO_3,
    SPRITEI_FE_RADIO_4,
    SPRITEI_FE_RADIO_5,
    SPRITEI_FE_RADIO_6,
    SPRITEI_FE_RADIO_7,
    SPRITEI_FE_RADIO_8,
    SPRITEI_FE_RADIO_9,
    SPRITEI_FE_RADIO_10,
    SPRITEI_FE_RADIO_11,
    SPRITEI_FE_RADIO_MP3,
    SPRITEI_MENU_BACKGROUND2,
    SPRITEI_MENU_BACKGROUND3,
    SPRITEI_MENU_BACKGROUND4,
    SPRITEI_MENU_BACKGROUND5,
    SPRITEI_MENU_BACKGROUND6,
    SPRITEI_MENU_BACKGROUND7,
    SPRITEI_MENU_BACKGROUND8,
    SPRITEI_MAP,
    SPRITEI_MENU_BACKGROUND8_A,
    SPRITEI_MENU_BACKGROUND8_B,
    SPRITEI_MOUSE_POINTER,
    SPRITEI_MOUSE_POINTER_CROSSHAIR,
    SPRITEI_MAX_NUM,
};

// Android's members in Android's order, at the offsets PC's code uses (Frontend_PC.cpp). PC has members Android
// doesn't (m_fieldNN) and lacks some of Android's mobile ones. A gap that is only the next member's alignment
// (0x01-0x03, 0xb9-0xbb) has no _pad member; the _padNN ones are bytes nothing declares yet.
class CMenuManager
{
public:
    bool8 m_field0;  // 0x00: the stats' scroll direction (ProcessMenuOptions)
    float m_field4;  // 0x04: the stats' scroll speed: 150, 20 faster, 0 stopped
    uint8 BriefDisplay;  // 0x08: Android's name: PrintBrief and AdditionalOptionInput use it as Android's does
    // libGTASA's DWARF members between BriefDisplay and m_PrefsUseVibration, as Android's (Frontend.h; was _pad09)
    int32 CurrentGallerySelected;  // 0x0c
    int32 CurrentMaxGalleryImages;  // 0x10
    int32 CurrentMaxRealPhotos;  // 0x14
    int32 CurrentSelectedRealPhoto;  // 0x18
    UInt32 ReloadImageTime;  // 0x1c
    bool8 m_PrefsUseVibration;  // 0x20
    // libGTASA's DWARF name (0x19 there), the member after m_PrefsUseVibration as here: MENUOPT_HUD_MODE
    // toggles it and CHud::Draw tests it with CTheScripts::bDisplayHud, as Android's do (was m_field21)
    bool8 m_PrefsDisplayHud;  // 0x21: saved with the settings
    int32 m_field24;  // 0x24: saved with the settings; MENUOPT_RADAR_MODE cycles it through 0-2
    uint8 _pad28[0x2c - 0x28];  // 0x28: not declared yet
    int32 m_field2c;  // 0x2c: a blip, which DoSettingsBeforeStartingAGame clears (Android's gMobileMenu.waypoint_blip)
    Int8 m_field30;  // 0x30: a CMenuSystem menu, -99 for none (SwitchMenuOnAndOff)
    // libGTASA's DWARF name; MENUOPT_ONOFF_CONTDISPLAY toggles it and the constructor clears it, as Android's (was
    // m_field31)
    bool8 m_DisplayControllerOnFoot;  // 0x31
    bool8 m_field32;  // 0x32: MENUOPT_RESUME sets it
    bool8 m_field33;  // 0x33: CGame::InitAfterLostFocus sets it
    bool8 bPauseWhenInWidescreen;  // 0x34: lets the pause menu open while the camera is in widescreen (SwitchMenuOnAndOff)
    bool8 m_field35;  // 0x35: with m_field33, SwitchMenuOnAndOff opens the menu without its start sound
    RwInt32 m_KeyPressedCode;  // 0x38
    int32 m_field3c;  // 0x3c: the brightness, as CTimeCycle::CalcColoursForPoint reads it at ba6784; LoadSettings sets
                      // the gamma to it / 512
    float m_PrefsLOD;  // 0x40
    bool8 m_PrefsShowSubtitles;  // 0x44
    bool8 m_field45[5];  // 0x45: the legend's groups, which SetDefaultPreferences sets in a loop (one dword and one
                         // byte store): CRadar::DisplayThisBlip reads 0, 1 and 3, CRadar::DrawCoordBlip 2 (normal
                         // blips on the frontend map) and CRadar::DrawRadarGangOverlay 4
    // libGTASA's DWARF name (0x2d there, between m_PrefsShowSubtitles and m_PrefsUseWideScreen as here, after PC's
    // legend groups): MENUOPT_ONOFF_LEGEND toggles it, SetDefaultPreferences clears it after m_PrefsUseWideScreen, as
    // Android's do (was m_field4a)
    bool8 m_PrefsShowLegend;  // 0x4a: saved with the settings
    bool8 m_PrefsUseWideScreen;  // 0x4b
    bool8 m_PrefsFrameLimiter;  // 0x4c
    bool8 m_PrefsAutoRetune;  // 0x4d
    Int8 m_PrefsAudioOutputMode;  // 0x4e
    int8 m_PrefsSfxVolume;  // 0x4f
    int8 m_PrefsMusicVolume;  // 0x50
    bool8 m_PrefsUseBass;  // 0x51
    Int8 m_PrefsRadioStation;  // 0x52
    Int32 CurrentOption;  // 0x54
    bool8 ExitToOS;  // 0x58
    bool8 DisplayingMap;  // 0x59: Android's name
    bool8 m_field5a;  // 0x5a
    bool8 m_field5b;  // 0x5b: what Process passes ProcessStreaming
    bool8 m_field5c;  // 0x5c: CGame::InitAfterLostFocus reads it
    bool8 m_WantsToRestartGame;  // 0x5d
    int8 m_field5e;  // 0x5e: WinMain's game state after a restart, 1 for the menu
    bool8 m_field5f;  // 0x5f
    bool8 WantsToLoad;  // 0x60
    float NEW_MAP_SCALE;  // 0x64: Android's name, as the next two
    float MAP_OFFSET_X;  // 0x68
    float MAP_OFFSET_Y;  // 0x6c
    float m_field70;  // 0x70: the player's position, set with MAP_OFFSET_X by CRadar::SetMapCentreToPlayerCoords
    float m_field74;  // 0x74
    // libGTASA's DWARF names, the two members ahead of m_PrefsKeyboardLanguage as here (mobile drops the map members
    // between ExitToOS and them). InOptionsMenu: Initialise sets it between CurrentScreen and oldMousePosX, and
    // DrawStandardMenus tests it with SCR_MAP, the current option and the warning screens, as Android's does (was
    // m_field78). OS_Language: the OS's language code, which osw.cpp's InitialiseLanguage sets, as Android's osw.cpp
    // does (was m_field7c)
    bool8 InOptionsMenu;  // 0x78: CRadar::LimitToMap reads it
    int32 OS_Language;  // 0x7c: InitialiseLanguage's system language (a LANG_ code); the constructor sets it to 9
    int32 m_PrefsKeyboardLanguage;  // 0x80: a LANGUAGE
    int8 m_PrefsLanguage;  // 0x84: CFont::SetScaleLang reads it at ba67cc
    int8 m_previousLanguage;  // 0x85
    LANGUAGE m_SystemLanguage;  // 0x88
    bool8 LoadedLanguage;  // 0x8c
    Int32 ListSelection;  // 0x90
    // libGTASA's DWARF member after ListSelection and before gallery_image_buffer, as here (was _pad94)
    Int32 RenderScreenOnce;  // 0x94
    char *gallery_image_buffer;  // 0x98: jpeg.cpp's BufferFillInputBuffer reads it at ba67e0
    // libGTASA's DWARF members (Frontend.h:371-375) between gallery_image_buffer and m_PrefsLastUserTrackID, as here, the
    // same four bytes apart (Android's Frontend.h:177-180; was _pad9c)
    RwRaster *gpJpgTex;  // 0x9c
    bool8 m_bStartUpFrontEndRequestedForPads;  // 0xa0
    int32 ScreenXOffset;  // 0xa4
    int32 ScreenYOffset;  // 0xa8
    uint32 m_PrefsLastUserTrackID;  // 0xac
    int8 m_PrefsPlayMode;  // 0xb0
    bool m_PrefsJoyLeftXInvert;  // 0xb1
    bool m_PrefsJoyLeftYInvert;  // 0xb2
    bool m_PrefsJoyRightXInvert;  // 0xb3
    bool m_PrefsJoyRightYInvert;  // 0xb4
    bool m_PrefsJoyLeftAxisInvert;  // 0xb5
    bool m_PrefsJoyRightAxisInvert;  // 0xb6
    uint8 RedefiningControls;  // 0xb7
    bool8 DisplayTheMouse;  // 0xb8
    Int32 MousePosX;  // 0xbc
    Int32 MousePosY;  // 0xc0
    bool m_PrefsMipMap;  // 0xc4
    bool m_PrefsAutoMediaScan;  // 0xc5
    RwInt32 m_PrefsAntiAliasing;  // 0xc8
    RwInt32 m_PrefsAntiAliasingDisp;  // 0xcc
    Int8 m_ControlMethod;  // 0xd0: 0 mouse and keyboard, 1 joypad
    RwInt32 m_PrefsResolution;  // 0xd4
    RwInt32 m_PrefsResolutionDisp;  // 0xd8
    int32 m_PrefsSubSystem;  // 0xdc
    Int32 WinMousePosX;  // 0xe0
    Int32 WinMousePosY;  // 0xe4
    bool m_PrefsSavePhotosToGallery;  // 0xe8
    bool8 m_MainMenu;  // 0xe9
private:
    uint8 CurrentPadInUse;  // 0xea
    bool8 bFrontEnd_ReloadObrTxtGxt;  // 0xeb
public:
    void *m_fieldec;  // 0xec: CheckRedefineControlInput tests it with pControlEdit
private:
    RwInt32 *pControlEdit;  // 0xf0
public:
    bool8 m_fieldf4;  // 0xf4: Initialise only goes back to the first screen when it's clear
private:
    CSprite2d FrontEndSprites[SPRITEI_MAX_NUM];  // 0xf8
    bool8 TexturesLoaded;  // 0x15c
    Int8 CurrentScreen;  // 0x15d
    Int8 PreviousScreen;  // 0x15e
public:
    int8 m_field15f;  // 0x15f: the save slot chosen (Android's gMobileMenu.SelectedSlot)
private:
    uint8 CurrentSelectedMissionPack;  // 0x160

public:
    struct MissionPackStruct
    {
        uint8 id;
        char name[260];
    };

private:
    MissionPackStruct MissionPack[25];  // 0x161
public:
    bool8 m_field1ade;  // 0x1ade: LoadSettings sets it
private:
    eMouseButtons MouseButtonJustClicked;  // 0x1ae0
    eJOY_BUTTONS JoyButtonJustClicked;  // 0x1ae4
public:
    bool8 m_field1ae8;  // 0x1ae8: set when the action being defined is a button combination
private:
    bool8 MenuIsAbleToQuit;  // 0x1ae9
    int8 DisplayWarningScreenForUnboundControls;  // 0x1aea
    bool DisplayWarningScreenForUserTrackScanning;  // 0x1aeb
    Int32 DefaultsFadeCounter;  // 0x1aec
    bool8 key_pressed[5];  // 0x1af0
    Int32 oldMousePosX;  // 0x1af8
    Int32 oldMousePosY;  // 0x1afc
    Int32 MouseInBounds;  // 0x1b00
    Int32 CurrentMouseOption;  // 0x1b04
    bool m_bJustEnteredOption;  // 0x1b08
    bool8 m_EditingControlOptions;  // 0x1b09
    bool8 m_DeleteAllBoundControls;  // 0x1b0a
    bool8 m_DeleteAllNextDefine;  // 0x1b0b
    Int32 OptionToChange;  // 0x1b0c
    Int32 OptionProcessing;  // 0x1b10
    bool8 CanBeDefined;  // 0x1b14
    bool8 JustExitedRedefine;  // 0x1b15
    int CurrentHelperMessage;  // 0x1b18
    uint32 TimeToStopPadShaking;  // 0x1b1c

public:
    CMenuManager();
    ~CMenuManager();
    void Initialise();
    void LoadAllTextures();
    void SwapTexturesRound(bool8 loadMap);
    void ScrollRadioStations(Int8 direction);
    void SetFrontEndRenderStates();
    bool8 HasLanguageChanged();
    // declared only: libGTASA's DWARF (Frontend.h:319) and Android's Frontend.h:265
    void ChangeLanguage(int8 newLang);
    void ProcessStreaming(bool8 bLoadAllModels);
    void SmallMessageScreen(const char *pMsg);
    // libGTASA DWARF: Frontend.cpp:1711 (was PrintRadioIcons, the label's name)
    void PrintRadioStationList();
    void PrintStats();
    void PrintMap();
    void PrintBrief();
    Int32 DisplaySlider(float ScreenX, float ScreenY, float StartHeight, float EndHeight, float Length, float Value,
                        int seg_size);
    void JumpToGenericMessageScreen(int8 NewScreen, const char *HeadingText, const char *ErrorText);
    void SwitchMenuOnAndOff();
    void ProcessMenuOptions(int8 LeftRight, bool8 *GoBackOneMenu, bool8 EnterMenuOption);
    void ProcessFileActions();
    void DrawWindowedText(float x, float y, float width, char *Header, char *Body, uint8 align);
    void DrawStandardMenus(bool8 DrawingCurrentScreen);
    void DrawBackground();
    void CalculateMapLimits(float *pTop, float *pBottom, float *pLeft, float *pRight);
    void DrawWindow(const CRect &Rectangle, char *Header, uint8 FadedAmount, CRGBA colour, uint8 swirls,
                    bool8 background);
    void DrawFrontEnd();
    void Process();
    void UnloadTextures();
    void MessageScreen(const char *pMsg, bool bClearScreen, bool bLoadingScreen);
    bool8 CheckMissionPackValidMenu();
    void ProcessMissionPackNewGame();
    void UserInput();
    void DoSettingsBeforeStartingAGame();
    void AdditionalOptionInput(bool8 *pGoUpMenu, bool8 *pGoDownMenu);
    void ProcessUserInput(bool8 GoDownMenu, bool8 GoUpMenu, bool8 EnterMenuOption, bool8 GoBackOneMenu, Int8 LeftRight);
    float StretchX(float x);
    float StretchY(float y);
    void SwitchToNewScreen(Int8 newCurrentScreen);
    void CheckSliderMovement(int8 LeftRight);
    void InitialiseChangedLanguageSettings(bool ReInitControls);
    uint8 GetNumberOfMenuOptions();
    void SaveSettings();
    // libGTASA's DWARF declares this (Frontend.h:458); no libGTASA unit defines it: a payment (#3499)
    void DoGameResume();
    void LoadSettings();
    // libGTASA's DWARF declares this (Frontend.h:322); no libGTASA unit defines it
    void ReinitControls();
    void SetDefaultPreferences(int8 ScreenToDefault);
    // libGTASA's DWARF declares this (Frontend.h:461 private); no libGTASA unit defines it
private:
    void RenderHeadingOptionsMenu(bool8);
public:
    bool8 CheckFrontEndUpInput();
    bool8 CheckFrontEndDownInput();
    bool8 CheckFrontEndLeftInput();
    bool8 CheckFrontEndRightInput();
    bool8 CheckRedefineControlInput();
    bool8 ProcessPCMenuOptions(int8 LeftRight, bool8 EnterMenuOption);
    void DrawControllerSetupScreen();
    void DrawContollerScreenExtraText(int StartingYPos);
    void DrawControllerBound(uint16 StartingYPos, bool bOppositeScreen);
    void CheckCodesForControls(int WhereInputHasCameFrom);
    void RedefineScreenUserInput(bool8 *EnterMenuOption, bool8 *GoBackOneMenu);
    void SaveLoadFileError_SetUpErrorScreen();
    void CentreMousePointer();
    // real name unknown: named from what it does: MainWndProc's wait for the CD (PC only) (was sub_57C5E0)
    void DisplayNoCDScreen();
    void SetHelperText(int helper_type);
    void ResetHelperText();
    void DisplayHelperText(char *passedHelper);
    bool8 CheckHover(Int32 bleft, Int32 bright, Int32 btop, Int32 bbottom);
    void SaveStatsToFile();
    void DrawQuitGameScreen();
    // the copy at 52d1b0, which ControllerConfig.cpp's tests of m_field5c call; Android's menu is another and nothing
    // names it, so the name follows #3299's rule and needs no tag (#2977)
    // real name unknown: named from what it does: m_field5c is unnamed too (was sub_52D1B0)
    bool IsField5cSet() { return m_field5c ? true : false; }
};

extern CMenuManager FrontEndMenuManager;
// Frontend.cpp's
extern bool gbModelViewer;
