// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Automobile.h"

// 0xa18 bytes, the vehicle pool's stride: the vehicle pool's storage is sized by CHeli (Pools.h)
class CHeli : public CAutomobile
{
public:
    uint8 _pad28[0x9f0];  // 0x28: CPhysical's members and those of CVehicle, CAutomobile and CHeli, not declared yet
};
