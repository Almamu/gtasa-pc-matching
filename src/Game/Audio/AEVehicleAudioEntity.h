// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEBasicDefinitions.h"
#include "../Core/dma.h"

class CPlayerPed;

typedef struct
{
    Int16 BankId;
    Int16 NumberOfUsers;
} tDummyEngineSlot;

struct tVehicleAudioSettings;

class CAEVehicleAudioEntity
{
public:
    static CPlayerPed *s_pPlayerDriver;
    static CPlayerPed *s_pPlayerAttachedForRadio;
    static tDummyEngineSlot s_DummyEngineSlots[10];
    static tVehicleAudioSettings *s_pVehicleAudioSettingsForRadio;
    static Int16 s_NextDummyEngineSlot;
    static Bool8 s_HelicoptorsDisabled;
    static void StaticInitialise();
};
