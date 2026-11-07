// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEBasicDefinitions.h"

class CAudioEngine
{
public:
    void DisplayRadioStationName();
    void Restart();
    void Service();
    void ReportFrontendAudioEvent(tAudioEvent AudioEvent, float fVolumeOffsetdB, float fFrequencyScaling);
};

extern "C" CAudioEngine AudioEngine;
