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
    static int32 currArea;
    static RwMatrix *m_pWorkingMatrix1;
    static RwMatrix *m_pWorkingMatrix2;
    static void TidyUpMemory(bool bMoveTextures, bool bWait);
    static void DrasticTidyUpMemory(bool bWait);
};
