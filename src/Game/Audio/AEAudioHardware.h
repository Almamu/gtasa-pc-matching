// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CAEAudioHardware
{
public:
    Bool8 IsSoundBankLoaded(UInt16 BankID, Int16 BankSlotID);
    void LoadSoundBank(UInt16 BankID, Int16 BankSlotID);
};

extern CAEAudioHardware AEAudioHardware;
