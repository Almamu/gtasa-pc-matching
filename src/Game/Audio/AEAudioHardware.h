// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CAEAudioHardware
{
public:
    uint8 _pad000[0x8c];  // 0x000: not declared yet
    UInt16 m_nAvailableChannels;  // 0x08c
    UInt16 m_nNumAudioChannels;  // 0x08e
    UInt16 m_ClientChannelAllocationList[64];  // 0x090: PC has 64 channels, where Android has 30
    uint8 _pad110[0xc98];  // 0x110: not declared yet
    UInt8 m_nDA8;  // 0xda8: tested for 1 before anything from IKsPropertySet
    Bool8 Initialise();
    UInt16 GetNumAvailableChannels();
    Int16 AllocateChannels(UInt16 NumChannels);
    Bool8 IsSoundBankLoaded(UInt16 BankID, Int16 BankSlotID);
    void LoadSoundBank(UInt16 BankID, Int16 BankSlotID);
    void Service();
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
