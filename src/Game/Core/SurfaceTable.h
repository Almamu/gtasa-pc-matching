// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"

// This binary's labels split Android's SurfaceInfos_c in two: this name for what the rest of the game asks of it, and
// CSurfaceData, with IsAudioMetal's other names, for what the audio does
class SurfaceInfos_c
{
public:
    uint32 GetSurfaceIdFromName(char *pName);
    bool8 IsShallowWater(uint32 surfaceId);
};

class CSurfaceData : public SurfaceInfos_c
{
public:
    bool8 isAudConcrete(uint32 surfaceId);
    bool8 isAudGravel(uint32 surfaceId);
    bool8 isAudWood(uint32 surfaceId);
    bool8 isAudWater(uint32 surfaceId);
    bool8 isAudMetal(uint32 surfaceId);
    bool8 isAudTile(uint32 surfaceId);
};

extern CSurfaceData g_surfaceInfos;
