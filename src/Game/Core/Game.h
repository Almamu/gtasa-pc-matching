// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include "dma.h"

enum eLevelName
{
    LEVEL_GENERIC,
    LEVEL_LOSANGELES,
    LEVEL_SANFRANCISCO,
    LEVEL_LASVEGAS,
    MAX_LEVELS,
};

enum eVisibleArea
{
    AREA_MAIN_MAP,
    AREA_HOTEL,
    AREA_MANSION,
    AREA_BANK,
    AREA_MALL,
    AREA_STRIP_CLUB,
    AREA_LAWYERS,
    AREA_COFFEE_SHOP,
    AREA_CONCERT_HALL,
    AREA_STUDIO,
    AREA_RIFLE_RANGE,
    AREA_BIKER_BAR,
    AREA_POLICE_STATION,
    AREA_EVERYWHERE,
    AREA_DIRT,
    AREA_BLOOD,
    AREA_OVALRING,
    AREA_MALIBU_CLUB,
    AREA_PRINT_WORKS,
    MAX_VISIBLE_AREAS,
};

class CGame
{
public:
    static eLevelName currLevel;
    static uint8 bMissionPackGame;
    static int32 currArea;
    static char aDatFile[32];
    static RwMatrix *m_pWorkingMatrix1;
    static RwMatrix *m_pWorkingMatrix2;
    static bool InitialiseOnceBeforeRW();
    static bool InitialiseRenderWare();
    static bool InitialiseEssentialsAfterRW();
    static bool InitialiseCoreDataAfterRW();
    static void ShutdownRenderWare();
    static void FinalShutdown();
    static void InitAfterLostFocus();
    static bool Init1(const char *pDatFile);
    static bool Init2(const char *pDatFile);
    static bool Init3(const char *pDatFile);
    static bool Initialise(const char *pDatFile);
    static void ReInitGameObjectVariables();
    // libGTASA's DWARF declares this (Game.h:93); no libGTASA unit defines it
    static void GameResetSpecialStuff();
    static void ReloadIPLs();
    static void Process();
    static void GenerateTempPedAtStartOfNetworkGame();
    static bool CanSeeOutSideFromCurrArea();
    static bool CanSeeWaterFromCurrArea();
    static void TidyUpMemory(bool bMoveTextures, bool bWait);
    static void ShutDownForRestart();
    static void InitialiseWhenRestarting();
    static void DrasticTidyUpMemory(bool bWait);
    static bool Shutdown();
};

// Game.cpp's (C linkage, as Game.cpp defines it): the txd slot of the game's own textures
extern "C" int32 gameTxdSlot;
