// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEAudioEntity.h"
#include "AEBasicDefinitions.h"

class CVehicle;
struct tVehicleAudioSettings;

// 0x24c bytes: what's between CPhysical and pHandling in CVehicle
class CAEVehicleAudioEntity : public CAEAudioEntity
{
public:
    Int16 m_nStallCounter;  // 0x7c

private:
    uint8 _pad7e[0x80 - 0x7e];  // 0x7e: not declared yet

public:
    // m_VehicleAudioSetting's, as tVehicleAudioSettings isn't declared here yet
    Int8 VehicleAudioType;  // 0x80
private:
    uint8 _pad81[0x86 - 0x81];  // 0x81: not declared yet

public:
    UInt8 BassSetting;  // 0x86
private:
    uint8 _pad87[0x13];  // 0x87: not declared yet

public:
    UInt8 RadioStation;  // 0x9a
    UInt8 RadioType;  // 0x9b
private:
    uint8 _pad9c[0x24c - 0x9c];  // 0x9c: not declared yet

public:
    static CVehicle *s_pPlayerAttachedForRadio;
    static void DisableHelicoptors();
    static void EnableHelicoptors();
    void Initialise(CEntity *pVehicle);
    void AddAudioEvent(tAudioEvent AudioEvent, float fParam1);
    void AddAudioEvent(tAudioEvent AudioEvent, CEntity *pEntity);
    void Terminate();
    static tVehicleAudioSettings *StaticGetPlayerVehicleAudioSettingsForRadio();
};
