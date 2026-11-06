// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CBaseModelInfo;

class CModelInfo
{
    static CBaseModelInfo *ms_modelInfoPtrs[20000];

public:
    static CBaseModelInfo *GetModelInfo(int32 nModelIndex) { return ms_modelInfoPtrs[nModelIndex]; }
    static CBaseModelInfo *GetModelInfo(const char *pName, int32 *pIndex);
};
