// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Automobile.h"

// 0xa18 bytes, the vehicle pool's stride: the vehicle pool's storage is sized by CHeli (Pools.h)
class CHeli : public CAutomobile
{
public:
    uint8 _pad5b8[0x460];  // 0x5b8: the rest of CAutomobile and CHeli's own members, not declared yet
};
