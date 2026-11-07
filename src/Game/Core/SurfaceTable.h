// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"

class SurfaceInfos_c
{
public:
    uint32 GetSurfaceIdFromName(char *surfaceName);
};

extern SurfaceInfos_c g_surfaceInfos;
