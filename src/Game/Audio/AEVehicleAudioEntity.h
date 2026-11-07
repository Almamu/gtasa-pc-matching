// Partial: declarations are added as decompiled units need them.
#pragma once

class CVehicle;
struct tVehicleAudioSettings;

class CAEVehicleAudioEntity
{
public:
    static CVehicle *s_pPlayerAttachedForRadio;
    static void DisableHelicoptors();
    static void EnableHelicoptors();
    static tVehicleAudioSettings *StaticGetPlayerVehicleAudioSettingsForRadio();
};
