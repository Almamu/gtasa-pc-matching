// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEBasicDefinitions.h"

class CAudioEngine
{
public:
    void ResetStatistics();
    void ResetSoundEffects();
    void Restart();
    void SetMusicMasterVolume(int8 nVolume);
    void SetEffectsMasterVolume(int8 nVolume);
    void SetBassEnhanceOnOff(uint8 bOn);
    void SetRadioAutoRetuneOnOff(uint8 bOn);
    void InitialiseRadioStationID(int8 nStationID);
    void ReportFrontendAudioEvent(tAudioEvent AudioEvent, float fVolumeOffsetdB, float fFrequencyScaling);
};

extern "C" CAudioEngine AudioEngine;
