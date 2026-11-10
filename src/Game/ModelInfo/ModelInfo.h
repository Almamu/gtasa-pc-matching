// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Templates/Store.h"

class C2dEffect;
class CAtomicModelInfo;
class CBaseModelInfo;
class CClumpModelInfo;
class CBoundingBox;
class CColModel;
class CDamageAtomicModelInfo;
class CLodAtomicModelInfo;
class CLodTimeModelInfo;
class CPedModelInfo;
class CTimeModelInfo;
class CVehicleModelInfo;
class CWeaponModelInfo;

#define NUM_MODEL_INFOS 20000

class CModelInfo
{
    static CBaseModelInfo *ms_modelInfoPtrs[NUM_MODEL_INFOS];
    static int32 ms_lastPositionSearched;

public:
    static void Initialise();
    static CBaseModelInfo *GetModelInfo(int32 nModelIndex) { return ms_modelInfoPtrs[nModelIndex]; }
    static void ResetModelInfoSearch() { ms_lastPositionSearched = 0; }
    static CBaseModelInfo *GetModelInfoUInt16(const char *pName, UInt16 *pIndex);
    static CBaseModelInfo *GetModelInfo(const char *pName, int32 *pIndex);
    static CBaseModelInfo *GetModelInfo(const char *pName, int32 start, int32 end);
    static CBaseModelInfo *GetModelInfoFromHashKey(uint32 key, int32 *pIndex);
    static CStore<C2dEffect, 100> &Get2dEffectStore();
    static CAtomicModelInfo *AddAtomicModel(int32 index);
    static CDamageAtomicModelInfo *AddDamageAtomicModel(int32 index);
    static CLodAtomicModelInfo *AddLodAtomicModel(int32 index);
    static CTimeModelInfo *AddTimeModel(int32 index);
    static CLodTimeModelInfo *AddLodTimeModel(int32 index);
    static CWeaponModelInfo *AddWeaponModel(int32 index);
    static CClumpModelInfo *AddClumpModel(int32 index);
    static CVehicleModelInfo *AddVehicleModel(int32 index);
    static CPedModelInfo *AddPedModel(int32 index);
    static void SetModelInfo(int32 index, CBaseModelInfo *pModelInfo) { ms_modelInfoPtrs[index] = pModelInfo; }
    static Bool8 IsCarModel(int32 index);
    static Bool8 IsHeliModel(int32 index);
    static Bool8 IsPlaneModel(int32 index);
    static Bool8 IsBoatModel(int32 index);
    static Bool8 IsTrainModel(int32 index);
    static Bool8 IsBikeModel(int32 index);
    static Bool8 IsFakePlaneModel(int32 index);
    static Bool8 IsMonsterTruckModel(int32 index);
    static Bool8 IsQuadBikeModel(int32 index);
    static Bool8 IsBmxModel(int32 index);
    static Bool8 IsTrailerModel(int32 index);
    static int32 IsVehicleModelType(int32 index);
    static void ShutDown();
    static CColModel &GetColModel(int32 i);  // defined after the class: needs CBaseModelInfo
    static CBoundingBox &GetBoundingBox(int32 i);  // defined after the class: needs CBaseModelInfo
};

#include "BaseModelInfo.h"

inline CColModel &CModelInfo::GetColModel(int32 i)
{
    return GetModelInfo(i)->GetColModel();
}

inline CBoundingBox &CModelInfo::GetBoundingBox(int32 i)
{
    return GetModelInfo(i)->GetBoundingBox();
}
