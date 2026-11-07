// Partial: declarations are added as decompiled units need them.
#pragma once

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
    static int32 currArea;
    static bool InitialiseOnceBeforeRW();
    static void ShutdownRenderWare();
    static void FinalShutdown();
    static bool Initialise(const char *pDatFile);
    static void Process();
    static void TidyUpMemory(bool bMoveTextures, bool bWait);
    static void DrasticTidyUpMemory(bool bWait);
};
