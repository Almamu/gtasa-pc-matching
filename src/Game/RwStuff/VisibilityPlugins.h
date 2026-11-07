// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include "../Core/dma.h"
#include "../Templates/LinkList.h"

class CClumpModelInfo;
class CEntity;

class CVisibilityPlugins
{
public:
    typedef void (*RenderFunction)(void *, float);
    struct AlphaObjectInfo
    {
        void *pObj;
        CVisibilityPlugins::RenderFunction RenderFn;
        float dist;
    };
    static CLinkList<CVisibilityPlugins::AlphaObjectInfo> m_alphaEntityList;
    static CLinkList<CVisibilityPlugins::AlphaObjectInfo> m_alphaUnderwaterEntityList;
    static void InitAlphaAtomicList();
    static void SetClumpForAllAtomicsFlag(RpClump *pClump, int32 id);
    static void InitAlphaEntityList();
    static void RenderEntity(void *pObj, float dist);
    static void RenderAlphaAtomics();
    static void RenderFadingEntities();
    static void RenderFadingUnderwaterEntities();
    static bool InsertEntityIntoSortedList(CEntity *pEntity, float dist);
    static bool InsertEntityIntoUnderwaterList(CEntity *pEntity, float dist);
    static int32 GetClumpAlpha(RpClump *pClump);
    static void SetupVehicleVariables(RpClump *pClump);
    static void SetFrameHierarchyId(RwFrame *pFrame, int32 value);
    static int32 GetFrameHierarchyId(RwFrame *pFrame);
    static void SetClumpModelInfo(RpClump *pClump, CClumpModelInfo *pModelInfo);
    static void SetAtomicRenderCallback(RpAtomic *pAtomic, RpAtomicCallBackRender renderCB);
    static void SetModelInfoIndex(RpAtomic *pAtomic, int32 index);
};
