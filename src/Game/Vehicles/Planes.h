// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Automobile.h"

// 0xa04 bytes: what CRemote::GivePlayerRemoteControlledCar's new CPlane asks for
class CPlane : public CAutomobile
{
public:
    uint8 _pad988[0x7c];  // 0x988: CPlane's own members, not declared yet

    CPlane(int, UInt8);
};
