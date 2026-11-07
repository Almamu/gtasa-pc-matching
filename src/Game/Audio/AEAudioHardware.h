// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CAEAudioHardware
{
public:
    uint8 _pad000[0xda8];  // 0x000: not declared yet
    UInt8 m_nDA8;  // 0xda8: tested for 1 before anything from IKsPropertySet
    Bool8 IsSoundBankLoaded(UInt16 BankID, Int16 BankSlotID);
    void LoadSoundBank(UInt16 BankID, Int16 BankSlotID);
    void StopSound(Int16 ClientHandle, UInt16 Channel);
    void SetChannelVolume(Int16 ClientHandle, UInt16 Channel, float fVolume, Bool8 bInvertPhase);
    void SetChannelFrequencyScalingFactor(Int16 ClientHandle, UInt16 Channel, float fScalingFactor);
    void PlayTrack(unsigned int TrackID, int NextTrackID, unsigned int StartOffsetMs, char TrackFlags, bool bUserTrack,
                   bool bUserNextTrack);
    void StopTrack();
    void StartTrackPlayback();
    void SetChannelFlags(Int16 ClientHandle, UInt16 Channel, Int16 flags);
    void DisableBassEq();
};

extern CAEAudioHardware AEAudioHardware;
