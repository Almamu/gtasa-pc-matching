// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include "../Core/dma.h"

class CClumpModelInfo;

class CVisibilityPlugins
{
public:
    static void SetFrameHierarchyId(RwFrame *pFrame, int32 value);
    static int32 GetFrameHierarchyId(RwFrame *pFrame);
    static void SetClumpModelInfo(RpClump *pClump, CClumpModelInfo *pModelInfo);
    static void SetAtomicRenderCallback(RpAtomic *pAtomic, RpAtomicCallBackRender renderCB);
    static void SetModelInfoIndex(RpAtomic *pAtomic, int32 index);
    static void SetAtomicFlag(RpAtomic *pAtomic, uint16 flag);
    static void ClearAtomicFlag(RpAtomic *pAtomic, uint16 flag);
    static void ClearClumpForAllAtomicsFlag(RpClump *pClump, int32 flag);
    static int32 GetAtomicId(RpAtomic *pAtomic);
    static RpAtomic *RenderVehicleReallyLowDetailCB(RpAtomic *pAtomic);
    static RpAtomic *RenderVehicleHiDetailAlphaCB(RpAtomic *pAtomic);
    static RpAtomic *RenderVehicleHiDetailCB(RpAtomic *pAtomic);
    static RpAtomic *RenderHeliRotorAlphaCB(RpAtomic *pAtomic);
    static RpAtomic *RenderHeliTailRotorAlphaCB(RpAtomic *pAtomic);
    static RpAtomic *RenderVehicleReallyLowDetailCB_BigVehicle(RpAtomic *pAtomic);
    static RpAtomic *RenderVehicleHiDetailAlphaCB_BigVehicle(RpAtomic *pAtomic);
    static RpAtomic *RenderVehicleHiDetailCB_BigVehicle(RpAtomic *pAtomic);
    static RpAtomic *RenderVehicleHiDetailCB_Boat(RpAtomic *pAtomic);
    static RpAtomic *RenderVehicleLoDetailCB_Boat(RpAtomic *pAtomic);
    static RpAtomic *RenderVehicleHiDetailAlphaCB_Boat(RpAtomic *pAtomic);
    static RpAtomic *RenderTrainHiDetailAlphaCB(RpAtomic *pAtomic);
    static RpAtomic *RenderTrainHiDetailCB(RpAtomic *pAtomic);
    static RpAtomic *RenderWheelAtomicCB(RpAtomic *pAtomic);
};
