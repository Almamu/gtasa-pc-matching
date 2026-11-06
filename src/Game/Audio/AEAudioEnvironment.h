// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CAEAudioEnvironment
{
public:
    static float GetDopplerRelativeFrequency(float fOldDistance, float fNewDistance, UInt32 TimeOldDistanceUpdated,
                                             UInt32 TimeNewDistanceUpdated, float fDopplerScale);
};
