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
    UInt8 GetSoundBankLoadingStatus(UInt16 BankID, Int16 BankSlotID);
    void LoadSound(UInt16 BankID, UInt16 SoundID, Int16 BankSlotID);
    Bool8 IsSoundLoaded(UInt16 BankID, UInt16 SoundID, Int16 BankSlotID);
    UInt8 GetSoundLoadingStatus(UInt16 BankID, UInt16 SoundID, Int16 BankSlotID);
};

extern CAEAudioHardware AEAudioHardware;
