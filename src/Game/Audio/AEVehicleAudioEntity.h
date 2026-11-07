// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEAudioEntity.h"
#include "AEBasicDefinitions.h"

class CPlayerPed;
class CVehicle;

// tVehicleAudioSettings::RadioType: from the DWARF, an anonymous enum (AEVehicleAudioEntity.h:39)
enum
{
    AE_RADIO,
    AE_RADIO_NONE,
    AE_RADIO_OFF,
    AE_RADIO_ES,
    AE_RADIO_TAXI,
};

// 0x24 bytes
struct tVehicleAudioSettings
{
    Int8 VehicleAudioType;  // 0x0
    short PlayerBank;  // 0x2
    short DummyBank;  // 0x4
    Int8 BassSetting;  // 0x6
    float BassFactor;  // 0x8
    float EnginePitch;  // 0xc
    Int8 HornType;  // 0x10
    float HornPitch;  // 0x14
    Int8 DoorType;  // 0x18
    Int8 EngineUpgrade;  // 0x19
    Int8 RadioStation;  // 0x1a
    Int8 RadioType;  // 0x1b
    Int8 VehicleAudioTypeForName;  // 0x1c
    float EngineVolumeOffset;  // 0x20
};

typedef struct
{
    Int16 BankId;
    Int16 NumberOfUsers;
} tDummyEngineSlot;

// 0x24c bytes: what's between CPhysical and pHandling in CVehicle
class CAEVehicleAudioEntity : public CAEAudioEntity
{
public:
    Int16 m_nStallCounter;  // 0x7c

private:
    uint8 _pad7e[0x86 - 0x7e];  // 0x7e: not declared yet

public:
    // m_VehicleAudioSetting's, as tVehicleAudioSettings isn't declared here yet
    UInt8 BassSetting;  // 0x86
private:
    uint8 _pad87[0x13];  // 0x87: not declared yet

public:
    UInt8 RadioStation;  // 0x9a
    UInt8 RadioType;  // 0x9b
private:
    uint8 _pad9c[0x24c - 0x9c];  // 0x9c: not declared yet

public:
    static CPlayerPed *s_pPlayerDriver;
    static CVehicle *s_pPlayerAttachedForRadio;
    static tDummyEngineSlot s_DummyEngineSlots[10];
    static tVehicleAudioSettings *s_pVehicleAudioSettingsForRadio;
    static Int16 s_NextDummyEngineSlot;
    static Bool8 s_HelicoptorsDisabled;
    static void StaticInitialise();
    static void DisableHelicoptors();
    static void EnableHelicoptors();
    void Initialise(CEntity *pVehicle);
    void AddAudioEvent(tAudioEvent AudioEvent, float fParam1);
    void AddAudioEvent(tAudioEvent AudioEvent, CEntity *pEntity);
    void Terminate();
    static tVehicleAudioSettings *StaticGetPlayerVehicleAudioSettingsForRadio();
};
