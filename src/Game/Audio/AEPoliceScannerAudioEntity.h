// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/Crime.h"
#include "../Core/dma.h"

class CVector;

// 0x7c bytes: CWanted has it at 0x21c and m_bStoredPoliceBackOff at 0x298
class CAEPoliceScannerAudioEntity
{
public:
    uint8 _pad0[0x7c];

    void AddAudioEvent(Int32 AudioEvent, eCrimeType CrimeType, const CVector &Position);
};
