// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

#include <rwcore.h>

class CCoronas
{
public:
    // The DWARF's (anonymous, in the original's Coronas.h at lines 92, 94, 95, 102 and 104)
    enum
    {
        CORONATYPE_SHINYSTAR,
        CORONATYPE_HEADLIGHT,
        CORONATYPE_MOON,
    };

    static float LightsMult;
    static bool SunBlockedByClouds;
    static UInt32 MoonSize;
};

extern "C" RwTexture *gpCoronaTexture[10];
