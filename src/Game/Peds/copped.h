// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Ped.h"

// 0x7c4 bytes, the ped pool's stride: the ped pool's storage is sized by CCopPed (Pools.h)
class CCopPed : public CPed
{
public:
    uint8 _pad484[0x340];  // 0x484: the rest of CPed and CCopPed's own members, not declared yet
};
