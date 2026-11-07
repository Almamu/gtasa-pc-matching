// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AEBasicDefinitions.h"
#include "AECollisionAudioEntity.h"
#include "AEFrontendAudioEntity.h"
#include "AEPedSpeechAudioEntity.h"
#include "AEScriptAudioEntity.h"
#include "../Core/dma.h"
#include "../Weapons/WeaponInfo.h"

struct tVehicleAudioSettings;

class CAEGlobalWeaponAudioEntity;

class CPed;
class CPhysical;
class CVector;

class CAudioEngine
{
#ifdef NONMATCHING
    // the members' offsets are PC's (Initialise, a draft). Only the drafts see them for now: declaring these members
    // reorders two loads and the stores in CAEPoliceScannerAudioEntity::FinishedPlayingScannerDialogue, which matches
    // with the class empty (docs/symptoms/2026-11-07-0421-...)
    Bool8 m_bPlayingMissionCompleteTrack;
    Bool8 m_bStoppingMissionCompleteTrack;
    Int8 m_nActiveRadioStationBeforeCutscene;
    int m_nAudioStreamClientHandle;
    uint8 _pad008[0xac];  // 0x008: m_BeatInfo, not declared yet
    CAEFrontendAudioEntity m_FrontendAudioEntity;  // 0x0b4
    CAEScriptAudioEntity m_ScriptAudioEntity;  // 0x2a0
    CAECollisionAudioEntity m_CollisionAudioEntity;  // 0x4bc
    CAEGlobalWeaponAudioEntity *m_pGlobalWeaponAudioEntity;  // 0x1e34
    CAEPedlessSpeechAudioEntity m_PedlessSpeechAudioEntity;  // 0x1e38
#endif
public:
    Bool8 Initialise();
    void SetEffectsFaderScalingFactor(float fScalingFactor);
    Bool8 IsLoadingTuneActive();
    void ResetStatistics();
    void ResetSoundEffects();
    void Restart();
    void SetMusicMasterVolume(int8 nVolume);
    void SetEffectsMasterVolume(int8 nVolume);
    void SetBassEnhanceOnOff(uint8 bOn);
    void SetRadioAutoRetuneOnOff(uint8 bOn);
    void InitialiseRadioStationID(int8 nStationID);
    void ReportFrontendAudioEvent(tAudioEvent AudioEvent, float fVolumeOffsetdB, float fFrequencyScaling);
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
};

extern "C" CAudioEngine AudioEngine;
