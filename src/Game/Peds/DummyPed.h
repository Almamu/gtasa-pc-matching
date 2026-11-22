// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/Dummy.h"

class CDummyPed : public CDummy
{
public:
    CDummyPed();
    virtual ~CDummyPed();  // vtable 0
    // libGTASA's DWARF declares these (DummyPed.h:27, :28); no libGTASA unit defines them
    void SetPedOccupation(uint32);
    uint32 GetPedOccupation();
};
