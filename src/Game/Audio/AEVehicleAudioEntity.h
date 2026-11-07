// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEAudioEntity.h"
#include "AEBasicDefinitions.h"

class CVehicle;

// 0x24c bytes: what's between CPhysical and pHandling in CVehicle
class CAEVehicleAudioEntity : public CAEAudioEntity
{
    uint8 _pad[0x24c - sizeof(CAEAudioEntity)];  // not declared yet

public:
    static CVehicle *s_pPlayerAttachedForRadio;
    static void DisableHelicoptors();
    static void EnableHelicoptors();
    void AddAudioEvent(tAudioEvent AudioEvent, float fParam1);
};
