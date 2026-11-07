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

class CGame
{
public:
    static eLevelName currLevel;
    static uint8 bMissionPackGame;
    static int32 currArea;
    static RwMatrix *m_pWorkingMatrix1;
    static RwMatrix *m_pWorkingMatrix2;
    static bool InitialiseOnceBeforeRW();
    static void ShutdownRenderWare();
    static void FinalShutdown();
    static void InitAfterLostFocus();
    static bool Init1(const char *pDatFile);
    static bool Init2(const char *pDatFile);
    static bool Init3(const char *pDatFile);
    static bool Initialise(const char *pDatFile);
    static void ReInitGameObjectVariables();
    static void Process();
    static bool CanSeeOutSideFromCurrArea();
    static bool CanSeeWaterFromCurrArea();
    static void TidyUpMemory(bool bMoveTextures, bool bWait);
    static void ShutDownForRestart();
    static void InitialiseWhenRestarting();
    static void DrasticTidyUpMemory(bool bWait);
    static bool Shutdown();
};
