// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEBasicDefinitions.h"
#include "../Core/dma.h"
#include "../Weapons/WeaponInfo.h"

struct tVehicleAudioSettings;

class CPed;
class CPhysical;
class CVector;

class CAudioEngine
{
public:
    Bool8 IsLoadingTuneActive();
    void ResetStatistics();
    void ResetSoundEffects();
    void DisplayRadioStationName();
    void Restart();
    void Service();
    void SetMusicMasterVolume(int8 nVolume);
    void SetEffectsMasterVolume(int8 nVolume);
    void SetBassEnhanceOnOff(uint8 bOn);
    void SetRadioAutoRetuneOnOff(uint8 bOn);
    void InitialiseRadioStationID(int8 nStationID);
    void ReportFrontendAudioEvent(tAudioEvent AudioEvent, float fVolumeOffsetdB, float fFrequencyScaling);
    void ReportGlassCollisionEvent(tAudioEvent AudioEvent, CVector &vPosition);
    void StartRadio(Int8 Station, Int8 BassSetting);
    void StopRadio(tVehicleAudioSettings *pSettings, Bool8 bForceStop);
    Bool8 IsRadioOn();
    Int8 GetCurrentRadioStationID();
    Bool8 IsVehicleRadioActive();
    Bool8 IsCutsceneTrackActive();
    void PreloadMissionAudio(UInt8 Slot, tAudioEvent ScriptSlotAudioEvent);
    void AttachMissionAudioToPed(UInt8 Slot, CPed *pPed);
    void ReportWaterSplash(CPhysical *pPhysical, float fForcedVolumeOffsetdB, Bool8 bForceSplash);
    void ReportWaterSplash(CVector vPosition, float fForcedVolumeOffsetdB);
    void ReportWeaponEvent(tAudioEvent AudioEvent, eWeaponType WeaponType, CPhysical *pParentPhysical);
    void ServiceLoadingTune(float fVolume);
};

extern "C" CAudioEngine AudioEngine;
