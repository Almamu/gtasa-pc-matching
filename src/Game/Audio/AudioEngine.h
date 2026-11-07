// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEBasicDefinitions.h"
#include "../Core/dma.h"

struct tVehicleAudioSettings;

class CAudioEngine
{
public:
    void ReportFrontendAudioEvent(tAudioEvent AudioEvent, float fVolumeOffsetdB, float fFrequencyScaling);
    void StartRadio(Int8 Station, Int8 BassSetting);
    void StopRadio(tVehicleAudioSettings *pSettings, Bool8 bForceStop);
    Bool8 IsRadioOn();
    Int8 GetCurrentRadioStationID();
    Bool8 IsVehicleRadioActive();
    Bool8 IsCutsceneTrackActive();
};

extern "C" CAudioEngine AudioEngine;
