// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Templates/Store.h"

class C2dEffect;
class CBaseModelInfo;
class CColModel;

class CModelInfo
{
    static CBaseModelInfo *ms_modelInfoPtrs[20000];

public:
    static CBaseModelInfo *GetModelInfo(int32 nModelIndex) { return ms_modelInfoPtrs[nModelIndex]; }
    static CBaseModelInfo *GetModelInfo(const char *pName, int32 *pIndex);
    static CColModel &GetColModel(int32 i);  // defined after the class: needs CBaseModelInfo
    static CStore<C2dEffect, 100> &Get2dEffectStore();
    static Bool8 IsHeliModel(int32 index);
    static Bool8 IsPlaneModel(int32 index);
    static void ShutDown();
    static CColModel &GetColModel(int32 i);  // defined after the class: needs CBaseModelInfo
};

#include "BaseModelInfo.h"

inline CColModel &CModelInfo::GetColModel(int32 i)
{
    return GetModelInfo(i)->GetColModel();
}
