// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"

// Android has SurfaceInfos_c and IsAudioMetal, where this binary's labels have these names
class CSurfaceData
{
public:
    bool8 isAudConcrete(uint32 surfaceId);
    bool8 isAudGravel(uint32 surfaceId);
    bool8 isAudWood(uint32 surfaceId);
    bool8 isAudWater(uint32 surfaceId);
    bool8 isAudMetal(uint32 surfaceId);
    bool8 isAudTile(uint32 surfaceId);
    bool8 isGlass(uint32 surfaceId);
};

extern CSurfaceData g_surfaceInfos;
