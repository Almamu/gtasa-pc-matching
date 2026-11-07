// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CPlayerInfo;

// 0x28 bytes (CPlayerInfo::Save writes it with that size)
class CPlayerInfoSaveStructure
{
    uint8 _pad00[0x28];  // 0x00: not declared yet
public:
    void Construct(CPlayerInfo *pPlayerInfo);
    void Extract(CPlayerInfo *pPlayerInfo);
};

// 0x58 bytes (CGangWars::Save writes it with that size)
class CGangWarsSaveStructure
{
    uint8 _pad00[0x58];  // 0x00: not declared yet
public:
    void Construct();
    void Extract();
};
