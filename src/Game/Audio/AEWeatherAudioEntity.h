// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEAudioEntity.h"
#include "AEBasicDefinitions.h"
#include "../Core/dma.h"

class CAESound;

class CAEWeatherAudioEntity : public CAEAudioEntity
{
    Int8 m_nLastThunderFrequencyIndex;  // 0x7c
public:
    CAEWeatherAudioEntity() { m_nLastThunderFrequencyIndex = 0; }
    static void StaticInitialise();
    static void StaticReset();
    void Service();
    virtual void UpdateParameters(CAESound *pSound, Int16 PlayTime);
    void AddAudioEvent(tAudioEvent AudioEvent);
};
