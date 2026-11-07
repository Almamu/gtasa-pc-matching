// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include "../Core/dma.h"

class CBaseModelInfo;
class CClumpModelInfo;

class CVisibilityPlugins
{
public:
    static void SetFrameHierarchyId(RwFrame *pFrame, int32 value);
    static int32 GetFrameHierarchyId(RwFrame *pFrame);
    static void SetClumpModelInfo(RpClump *pClump, CClumpModelInfo *pModelInfo);
    static void SetAtomicRenderCallback(RpAtomic *pAtomic, RpAtomicCallBackRender renderCB);
    static void SetModelInfoIndex(RpAtomic *pAtomic, int32 index);
    static CBaseModelInfo *GetModelInfo(RpAtomic *pAtomic);
};
