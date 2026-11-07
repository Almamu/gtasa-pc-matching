// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEBasicDefinitions.h"

class CVector;

class CAudioEngine
{
public:
    void ReportFrontendAudioEvent(tAudioEvent AudioEvent, float fVolumeOffsetdB, float fFrequencyScaling);
    void ReportGlassCollisionEvent(tAudioEvent AudioEvent, CVector &vPosition);
};

extern "C" CAudioEngine AudioEngine;
