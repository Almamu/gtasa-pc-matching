// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEBasicDefinitions.h"
#include "../Core/dma.h"

class CAudioEngine
{
public:
    Bool8 IsLoadingTuneActive();
    void ReportFrontendAudioEvent(tAudioEvent AudioEvent, float fVolumeOffsetdB, float fFrequencyScaling);
};

extern "C" CAudioEngine AudioEngine;
