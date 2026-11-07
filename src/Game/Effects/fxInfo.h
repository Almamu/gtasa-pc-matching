// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

#define FX_INFO_HEATHAZE_DATA 0x4008
#define FX_INFO_FLAT_DATA 0x4020

class FxInfo_c;

class FxInfoManager_c
{
    int32 m_numFxInfos;
    FxInfo_c **m_fxInfoPtrs;
    int8 m_movementOffset;
    int8 m_renderOffset;
public:
    ~FxInfoManager_c();
    void Load(int32 fileId, int32 version);
};
