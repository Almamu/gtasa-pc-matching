// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CEntity;

// 0x100 bytes: CPed has it at 0x294 and m_PedWeaponAudioEntity at 0x394 (CPed's constructor)
class CAEPedSpeechAudioEntity
{
public:
    uint8 _pad00[0x100];  // 0x00: CAEAudioEntity's members and its own, not declared yet
    void Initialise(CEntity *pPed);
};
