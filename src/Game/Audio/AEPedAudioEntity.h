// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEBasicDefinitions.h"
#include "../Core/dma.h"

class CPhysical;

// 0x15c bytes: CPed has it at 0x138 and m_PedSpeechAudioEntity at 0x294
class CAEPedAudioEntity
{
    uint8 _pad000[0x15c];  // 0x000: not declared yet
public:
    void TurnOnJetPack();
    void TurnOffJetPack();
    void UpdateJetPack(float fThrust, float fAngle);
    static void StaticInitialise();
    void AddAudioEvent(tAudioEvent AudioEvent, float fVolumeOffsetdB, float fRelativeFrequency, CPhysical *pPhysical,
                       UInt8 SurfaceType, int ClientVariable, UInt32 Delay);
};
