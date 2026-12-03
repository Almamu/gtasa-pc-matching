// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CPed;
class CSprite2d;

// hud.cpp's: the help message box's width and PRINT_HELP_FOREVER_WITH_NUMBER's help message with a number in it (an
// invented name)
extern float textBoxWidth;
void SetHelpMessageWithNumber(char *pText, Int32 Number, bool bQuick, bool bPermanent);

// CHud::Sprites' indices, from the DWARF: an anonymous enum in the original's hud.h (line 53)
enum
{
    HUD_FIST,
    HUD_STANDARD_CROSSHAIR,
    HUD_ROCKET_CROSSHAIR,
    HUD_RADAR_DISC,
    HUD_AVIATION_RADAR,
    HUD_SKIP_TRIP,
    HUD_END,
};

// a sprite's texture and mask names (the DWARF's, hud.h:10)
typedef struct sFilename
{
    char *pBitmapFileName;
    char *pMaskFileName;
} sFilename;

typedef enum
{
    DS_WANTED,
    DS_ENERGY_LOST,
    DS_DISPLAY_SCORE,
    DS_WEAPON,
} DRAW_FADE_STATE;

// CHud::m_ItemToFlash's items: names Android's, which says they're ours, not the original's (the DWARF has none)
#define HUD_FLASH_ARMOUR 3
#define HUD_FLASH_HEALTH 4
#define HUD_FLASH_RADAR 8
#define HUD_FLASH_BREATH 10

// The player info's places and sizes (HUD_PLAYERINFO_*) are in Core/dma.h's shared helpers. The wanted stars:
// how many, and how long they flash after the level changes
#define HUD_NUM_WANTED_STARS 6  // real name unknown
#define HUD_WANTED_FLASH_TIME 2000  // real name unknown: the stars flash this long (ms) after the level changes

// the health bar flashes below this much health, and the breath bar stays this long (ms) after the breath is last used
#define HUD_HEALTH_FLASH_LEVEL 10  // real name unknown
#define HUD_BREATH_LINGER_TIME 500  // real name unknown
// the ammo counts shown at most; a count at the cap is infinite ammo and isn't shown
#define HUD_MAX_AMMO_SHOWN 9999  // real name unknown

// DrawFadeState's timings, in milliseconds: an item fades in over HUD_FADE_TIME, stays HUD_SHOW_TIME, and fades out from
// HUD_FADE_OUT_START (held at full alpha until it's below HUD_FADE_TIME). Real names unknown
#define HUD_FADE_TIME 1000.0f  // real name unknown
#define HUD_SHOW_TIME 10000.0f  // real name unknown
#define HUD_FADE_OUT_START 3000  // real name unknown

class CHud
{
public:
    // libGTASA's DWARF declares this (hud.h:200); no libGTASA unit defines it
    CHud();
    // m_ZoneState's values (the DWARF's anonymous enum in the class, hud.h:136), also m_VehicleState's and the
    // fading HUD items'
    enum
    {
        ZONE_OFF,
        ZONE_ON,
        ZONE_FADEIN,
        ZONE_FADEOUT,
        ZONE_FADEOUT_NEW_WAITING,
        ZONE_FORCE_ON,
    };

    static void Shutdown();
    static void ReInitialise();
    static void SetHelpMessage(const char *pString, bool bQuick, bool bPermanent, bool bBrief);
    static void GetRidOfAllHudMessages(bool8 bIgnoreMissionTitle);
    // the label's name, not Android's (PC only)
    static bool8 HelpMessageShown();
    static float GetYPosBasedOnHealth(uint8 player, float initial_pos, int8 adjuster);
    static void SetZoneName(char *pZoneName, bool8 forced);
    static void SetHelpMessageStatUpdate(bool8 bIncrement, UInt16 nStatID, float fValue, float fMaxValue);
    static void SetVehicleName(char *pVehName);
    static void SetMessage(char *pMessage);
    static void SetBigMessage(char *pMessage, UInt16 Row);
    static void ResetWastedText();
    // the labels' names, not Android's (PC only)
    static void PrintArmourForPlayer(Int32 player, Int32 x, Int32 y);
    static void PrintBreathForPlayer(Int32 player, Int32 x, Int32 y);
    static void PrintHealthForPlayer(Int32 player, Int32 x, Int32 y);
    static void DrawWeaponAmmo(CPed *pPed, Int32 x, Int32 y, float fAlpha);
    static void Initialise();
    static void Draw();
    static float DrawFadeState(DRAW_FADE_STATE flag, RwBool change);
    static void DrawAfterFade();
    static void DrawCrossHairs();
    static void DrawAreaName();
    static void DrawVehicleName();
    static void DrawMissionTimers();
    static void DrawVitalStats();
    static void DrawRadar();
    static void DrawHelpText();
    static void DrawScriptText(Bool8 bBeforeFade);
    static void DrawSubtitles();
    static void DrawSuccessFailedMessage();
    static void DrawBustedWastedMessage();
    static void DrawOddJobMessage(Bool8 bBeforeFade);
    static void DrawMissionTitle();
    static void DrawPlayerInfo();
    static void DrawWanted();
    static void DrawWeaponIcon(CPed *pPed, Int32 x, Int32 y, float fAlpha);

    static char *m_pZoneName;  // labelled ZoneToPrint
    static char *m_pLastZoneName;
    static char *m_ZoneToPrint;
    static char m_Message[400];
    static char m_BigMessage[7][128];
    static Int32 m_ZoneNameTimer;
    static Int32 m_ZoneFadeTimer;
    static Int32 m_ZoneState;
    static bool8 bDrawingVitalStats;
    static bool m_Wants_To_Draw_Hud;
    static bool m_Wants_To_Draw_3dMarkers;
    static Int16 m_ItemToFlash;
    static char *m_pVehicleName;
    static char *m_pLastVehicleName;
    static Int32 m_VehicleNameTimer;
    static Int32 m_VehicleFadeTimer;
    static Int32 m_VehicleState;
    static char *m_pVehicleNameToPrint;
    static Int32 m_LastTimeEnergyLost;
    static Int32 m_EnergyLostTimer;
    static Int32 m_EnergyLostFadeTimer;
    static Int32 m_EnergyLostState;
    static Int32 m_LastDisplayScore;
    static Int32 m_DisplayScoreTimer;
    static Int32 m_DisplayScoreFadeTimer;
    static Int32 m_DisplayScoreState;
    static Int32 m_LastWanted;
    static Int32 m_WantedTimer;
    static Int32 m_WantedFadeTimer;
    static Int32 m_WantedState;
    static Int32 m_LastWeapon;
    static Int32 m_WeaponTimer;
    static Int32 m_WeaponFadeTimer;
    static Int32 m_WeaponState;
    static Int32 m_ClockState;  // labelled EnableClock
    static UInt32 m_LastBreathTime;
    static CSprite2d Sprites[HUD_END];
    static bool8 bScriptDontDisplayRadar;
    static bool8 bScriptForceDisplayWithCounters;
    static bool8 bScriptDontDisplayVehicleName;
    static bool8 bScriptDontDisplayAreaName;

    // PC's help messages, which Android draws with a widget: the names are the labels'
    static char m_HelpMessage[400];
    static char m_LastHelpMessage[400];
    static char m_HelpMessageToPrint[400];
    static Int32 m_HelpMessageState;
    static Int32 m_HelpMessageTimer;
    static Int32 m_HelpMessageQuick;
};
