// Partial: declarations are added as decompiled units need them.
#pragma once

#include "IOPAudioRPC.h"
#include "../Core/dma.h"

class CVector;

class CAEAudioHardware
{
public:
    uint8 _pad000[0xda8];  // 0x000: not declared yet
    UInt8 m_nDA8;  // 0xda8: tested for 1 before anything from IKsPropertySet
    Bool8 IsSoundBankLoaded(UInt16 BankID, Int16 BankSlotID);
    void LoadSoundBank(UInt16 BankID, Int16 BankSlotID);
    void Service();
    void Terminate();
    void SetMusicMasterScalingFactor(float fScalingFactor);
    void SetEffectsMasterScalingFactor(float fScalingFactor);
    void SetMusicFaderScalingFactor(float fScalingFactor);
    void SetEffectsFaderScalingFactor(float fScalingFactor);
    void SetStreamFaderScalingFactor(float fScalingFactor);
    void SetNonStreamFaderScalingFactor(float fScalingFactor);
    float GetEffectsFaderScalingFactor();
    void DisableEffectsLoading();
    void EnableEffectsLoading();
    void GetChannelPlayTimes(Int16 ClientHandle, Int16 *pPlayTimes);
    float GetSoundHeadroom(UInt16 SoundID, Int16 BankSlotID);
    void GetVirtualChannelSoundLengths(Int16 *pSoundLengths);
    void GetVirtualChannelSoundLoopStartTimes(Int16 *pSoundLoopStartTimes);
    void RequestVirtualChannelSoundInfo(UInt16 VirtualChannel, UInt16 SoundID, UInt16 BankSlotID);
    void PlaySound(Int16 ClientHandle, UInt16 Channel, UInt16 SoundID, UInt16 BankSlotID, Int16 StartOffsetMs,
                   Int16 Flags, float SpeedScalingFactor);
    void SetChannelPosition(Int16 ClientHandle, UInt16 Channel, CVector *pPosition, UInt8 Unused);
    void GetBeatInfo(tBeatInfo *pBeatInfo);
    void PauseAllSounds();
    void ResumeAllSounds();
    long int GetTrackPlayTime();
    long int GetTrackLengthMs();
    int GetPlayingTrackID();
    void StopSound(Int16 ClientHandle, UInt16 Channel);
    void SetChannelVolume(Int16 ClientHandle, UInt16 Channel, float fVolume, Bool8 bInvertPhase);
    void SetChannelFrequencyScalingFactor(Int16 ClientHandle, UInt16 Channel, float fScalingFactor);
    void PlayTrack(unsigned int TrackID, int NextTrackID, unsigned int StartOffsetMs, char TrackFlags, bool bUserTrack,
                   bool bUserNextTrack);
    void StopTrack();
    void StartTrackPlayback();
    void SetChannelFlags(Int16 ClientHandle, UInt16 Channel, Int16 flags);
    void DisableBassEq();
    UInt8 GetSoundBankLoadingStatus(UInt16 BankID, Int16 BankSlotID);
    void LoadSound(UInt16 BankID, UInt16 SoundID, Int16 BankSlotID);
    Bool8 IsSoundLoaded(UInt16 BankID, UInt16 SoundID, Int16 BankSlotID);
    UInt8 GetSoundLoadingStatus(UInt16 BankID, UInt16 SoundID, Int16 BankSlotID);
};

extern CAEAudioHardware AEAudioHardware;
