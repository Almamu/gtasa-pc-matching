// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEBasicDefinitions.h"

class CPed;

class CAudioEngine
{
public:
    void ReportFrontendAudioEvent(tAudioEvent AudioEvent, float fVolumeOffsetdB, float fFrequencyScaling);
    void PreloadMissionAudio(UInt8 Slot, tAudioEvent ScriptSlotAudioEvent);
    void AttachMissionAudioToPed(UInt8 Slot, CPed *pPed);
};

extern "C" CAudioEngine AudioEngine;
