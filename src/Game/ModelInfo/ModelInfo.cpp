#include "BaseModelInfo.h"
#include "ModelInfo.h"
#include "PedModelInfo.h"
#include "TimeModelInfo.h"
#include "VehicleModelInfo.h"
#include "WeaponModelInfo.h"
#include "../Core/KeyGen.h"
#include "../Renderer/2dEffect.h"
#include "../Vehicles/Vehicle.h"

static CStore<CAtomicModelInfo, 14000> ms_atomicModelStore;
static CStore<CDamageAtomicModelInfo, 70> ms_damageAtomicModelStore;
static CStore<CLodAtomicModelInfo, 1> ms_lodModelStore;
static CStore<CTimeModelInfo, 169> ms_timeModelStore;
static CStore<CLodTimeModelInfo, 1> ms_lodTimeModelStore;
static CStore<CWeaponModelInfo, 51> ms_weaponModelStore;
static CStore<CClumpModelInfo, 92> ms_clumpModelStore;
static CStore<CVehicleModelInfo, 212> ms_vehicleModelStore;
static CStore<CPedModelInfo, 278> ms_pedModelStore;

// Android's ms_2dEffectStore; this binary's label is d2fxModels
CStore<C2dEffect, 100> d2fxModels;

CBaseModelInfo *CModelInfo::ms_modelInfoPtrs[20000];
int32 CModelInfo::ms_lastPositionSearched;

// FAKEMATCH (#1348): Android's CStore::ForAllItemsUsed and SetItemsUsed, written outside CStore, as members added to
// Store.h swap two registers in CEventHandler::ComputePotentialPedCollideResponse
template <typename T, int SIZE, typename C>
static void ForAllItemsUsed(CStore<T, SIZE> &store, void (C::*func)())
{
    for (int32 i = 0; i < store.m_nextItem; i++)
        (store[i].*func)();
}

void CModelInfo::ShutDown()
{
    ForAllItemsUsed(ms_atomicModelStore, &CAtomicModelInfo::Shutdown);
    ForAllItemsUsed(ms_damageAtomicModelStore, &CDamageAtomicModelInfo::Shutdown);
    ForAllItemsUsed(ms_lodModelStore, &CLodAtomicModelInfo::Shutdown);
    ForAllItemsUsed(ms_timeModelStore, &CTimeModelInfo::Shutdown);
    ForAllItemsUsed(ms_lodTimeModelStore, &CLodTimeModelInfo::Shutdown);
    ForAllItemsUsed(ms_weaponModelStore, &CWeaponModelInfo::Shutdown);
    ForAllItemsUsed(ms_clumpModelStore, &CClumpModelInfo::Shutdown);
    ForAllItemsUsed(ms_vehicleModelStore, &CVehicleModelInfo::Shutdown);
    ForAllItemsUsed(ms_pedModelStore, &CPedModelInfo::Shutdown);
    ForAllItemsUsed(d2fxModels, &C2dEffect::Shutdown);

    ms_atomicModelStore.m_nextItem = 0;
    ms_damageAtomicModelStore.m_nextItem = 0;
    ms_lodModelStore.m_nextItem = 0;
    ms_timeModelStore.m_nextItem = 0;
    ms_lodTimeModelStore.m_nextItem = 0;
    ms_weaponModelStore.m_nextItem = 0;
    ms_clumpModelStore.m_nextItem = 0;
    ms_vehicleModelStore.m_nextItem = 0;
    ms_pedModelStore.m_nextItem = 0;
    d2fxModels.m_nextItem = 0;
}

CBaseModelInfo *CModelInfo::GetModelInfo(const char *pName, int32 *pIndex)
{
    CBaseModelInfo *pModelInfo;
    uint32 key = CKeyGen::GetUppercaseKey(pName);
    int32 i;

    for (i = ms_lastPositionSearched; i < 20000; i++)
    {
        pModelInfo = ms_modelInfoPtrs[i];

        if (pModelInfo && pModelInfo->GetHashKey() == key)
        {
            if (pIndex)
                *pIndex = i;

            ms_lastPositionSearched = i;
            return pModelInfo;
        }
    }

    for (int32 j = ms_lastPositionSearched; j >= 0; j--)
    {
        pModelInfo = ms_modelInfoPtrs[j];

        if (pModelInfo && pModelInfo->GetHashKey() == key)
        {
            if (pIndex)
                *pIndex = j;

            ms_lastPositionSearched = j;
            return pModelInfo;
        }
    }

    return NULL;
}

CBaseModelInfo *CModelInfo::GetModelInfoFromHashKey(uint32 key, int32 *pIndex)
{
    CBaseModelInfo *pModelInfo;

    for (int32 i = 0; i < 20000; i++)
    {
        pModelInfo = ms_modelInfoPtrs[i];

        if (pModelInfo && pModelInfo->GetHashKey() == key)
        {
            if (pIndex)
                *pIndex = i;

            return pModelInfo;
        }
    }

    return NULL;
}

CBaseModelInfo *CModelInfo::GetModelInfoUInt16(const char *pName, UInt16 *pIndex)
{
    int32 index = 0;
    CBaseModelInfo *pModelInfo = GetModelInfo(pName, &index);

    if (pIndex)
        *pIndex = index;

    return pModelInfo;
}

CBaseModelInfo *CModelInfo::GetModelInfo(const char *pName, int32 start, int32 end)
{
    CBaseModelInfo *pModelInfo;
    uint32 key = CKeyGen::GetUppercaseKey(pName);

    for (int32 i = start; i <= end; i++)
    {
        pModelInfo = ms_modelInfoPtrs[i];

        if (pModelInfo && pModelInfo->GetHashKey() == key)
            return pModelInfo;
    }

    return NULL;
}

CStore<C2dEffect, 100> &CModelInfo::Get2dEffectStore()
{
    return d2fxModels;
}

Bool8 CModelInfo::IsBoatModel(int32 index)
{
    CBaseModelInfo *pModelInfo = GetModelInfo(index);

    if (pModelInfo == NULL)
        return false;

    if (pModelInfo->GetModelType() == MI_TYPE_VEHICLE)
    {
        if (((CVehicleModelInfo *)GetModelInfo(index))->GetVehicleClass() == VEHICLE_TYPE_BOAT)
            return true;
    }

    return false;
}

Bool8 CModelInfo::IsCarModel(int32 index)
{
    CBaseModelInfo *pModelInfo = GetModelInfo(index);

    if (pModelInfo == NULL)
        return false;

    if (pModelInfo->GetModelType() == MI_TYPE_VEHICLE)
    {
        if (((CVehicleModelInfo *)GetModelInfo(index))->GetVehicleClass() == VEHICLE_TYPE_CAR)
            return true;
    }

    return false;
}

Bool8 CModelInfo::IsTrainModel(int32 index)
{
    CBaseModelInfo *pModelInfo = GetModelInfo(index);

    if (pModelInfo == NULL)
        return false;

    if (pModelInfo->GetModelType() == MI_TYPE_VEHICLE)
    {
        if (((CVehicleModelInfo *)GetModelInfo(index))->GetVehicleClass() == VEHICLE_TYPE_TRAIN)
            return true;
    }

    return false;
}

Bool8 CModelInfo::IsHeliModel(int32 index)
{
    CBaseModelInfo *pModelInfo = GetModelInfo(index);

    if (pModelInfo == NULL)
        return false;

    if (pModelInfo->GetModelType() == MI_TYPE_VEHICLE)
    {
        if (((CVehicleModelInfo *)GetModelInfo(index))->GetVehicleClass() == VEHICLE_TYPE_HELI)
            return true;
    }

    return false;
}

Bool8 CModelInfo::IsPlaneModel(int32 index)
{
    CBaseModelInfo *pModelInfo = GetModelInfo(index);

    if (pModelInfo == NULL)
        return false;

    if (pModelInfo->GetModelType() == MI_TYPE_VEHICLE)
    {
        if (((CVehicleModelInfo *)GetModelInfo(index))->GetVehicleClass() == VEHICLE_TYPE_PLANE)
            return true;
    }

    return false;
}

Bool8 CModelInfo::IsBikeModel(int32 index)
{
    CBaseModelInfo *pModelInfo = GetModelInfo(index);

    if (pModelInfo == NULL)
        return false;

    if (pModelInfo->GetModelType() == MI_TYPE_VEHICLE)
    {
        if (((CVehicleModelInfo *)GetModelInfo(index))->GetVehicleClass() == VEHICLE_TYPE_BIKE)
            return true;
    }

    return false;
}

Bool8 CModelInfo::IsFakePlaneModel(int32 index)
{
    CBaseModelInfo *pModelInfo = GetModelInfo(index);

    if (pModelInfo == NULL)
        return false;

    if (pModelInfo->GetModelType() == MI_TYPE_VEHICLE)
    {
        if (((CVehicleModelInfo *)GetModelInfo(index))->GetVehicleClass() == VEHICLE_TYPE_FAKE_PLANE)
            return true;
    }

    return false;
}

Bool8 CModelInfo::IsMonsterTruckModel(int32 index)
{
    CBaseModelInfo *pModelInfo = GetModelInfo(index);

    if (pModelInfo == NULL)
        return false;

    if (pModelInfo->GetModelType() == MI_TYPE_VEHICLE)
    {
        if (((CVehicleModelInfo *)GetModelInfo(index))->GetVehicleClass() == VEHICLE_TYPE_MONSTERTRUCK)
            return true;
    }

    return false;
}

Bool8 CModelInfo::IsQuadBikeModel(int32 index)
{
    CBaseModelInfo *pModelInfo = GetModelInfo(index);

    if (pModelInfo == NULL)
        return false;

    if (pModelInfo->GetModelType() == MI_TYPE_VEHICLE)
    {
        if (((CVehicleModelInfo *)GetModelInfo(index))->GetVehicleClass() == VEHICLE_TYPE_QUADBIKE)
            return true;
    }

    return false;
}

Bool8 CModelInfo::IsBmxModel(int32 index)
{
    CBaseModelInfo *pModelInfo = GetModelInfo(index);

    if (pModelInfo == NULL)
        return false;

    if (pModelInfo->GetModelType() == MI_TYPE_VEHICLE)
    {
        if (((CVehicleModelInfo *)GetModelInfo(index))->GetVehicleClass() == VEHICLE_TYPE_BMX)
            return true;
    }

    return false;
}

Bool8 CModelInfo::IsTrailerModel(int32 index)
{
    CBaseModelInfo *pModelInfo = GetModelInfo(index);

    if (pModelInfo == NULL)
        return false;

    if (pModelInfo->GetModelType() == MI_TYPE_VEHICLE)
    {
        if (((CVehicleModelInfo *)GetModelInfo(index))->GetVehicleClass() == VEHICLE_TYPE_TRAILER)
            return true;
    }

    return false;
}

int32 CModelInfo::IsVehicleModelType(int32 index)
{
    if (index >= 20000)
        return -1;

    CBaseModelInfo *pModelInfo = GetModelInfo(index);

    if (pModelInfo == NULL)
        return -1;

    if (pModelInfo->GetModelType() == MI_TYPE_VEHICLE)
        return ((CVehicleModelInfo *)pModelInfo)->GetVehicleClass();

    return -1;
}

CAtomicModelInfo *CModelInfo::AddAtomicModel(int32 index)
{
    CAtomicModelInfo *pModel = ms_atomicModelStore.GetNextItem();

    pModel->Init();
    SetModelInfo(index, pModel);

    return pModel;
}

CDamageAtomicModelInfo *CModelInfo::AddDamageAtomicModel(int32 index)
{
    CDamageAtomicModelInfo *pModel = ms_damageAtomicModelStore.GetNextItem();

    pModel->Init();
    SetModelInfo(index, pModel);

    return pModel;
}

CLodAtomicModelInfo *CModelInfo::AddLodAtomicModel(int32 index)
{
    CLodAtomicModelInfo *pModel = ms_lodModelStore.GetNextItem();

    pModel->Init();
    SetModelInfo(index, pModel);

    return pModel;
}

CTimeModelInfo *CModelInfo::AddTimeModel(int32 index)
{
    CTimeModelInfo *pModel = ms_timeModelStore.GetNextItem();

    pModel->Init();
    SetModelInfo(index, pModel);

    return pModel;
}

CLodTimeModelInfo *CModelInfo::AddLodTimeModel(int32 index)
{
    CLodTimeModelInfo *pModel = ms_lodTimeModelStore.GetNextItem();

    pModel->Init();
    SetModelInfo(index, pModel);

    return pModel;
}

CWeaponModelInfo *CModelInfo::AddWeaponModel(int32 index)
{
    CWeaponModelInfo *pModel = ms_weaponModelStore.GetNextItem();

    pModel->Init();
    SetModelInfo(index, pModel);

    return pModel;
}

CClumpModelInfo *CModelInfo::AddClumpModel(int32 index)
{
    CClumpModelInfo *pModel = ms_clumpModelStore.GetNextItem();

    pModel->Init();
    SetModelInfo(index, pModel);

    return pModel;
}

CVehicleModelInfo *CModelInfo::AddVehicleModel(int32 index)
{
    CVehicleModelInfo *pModel = ms_vehicleModelStore.GetNextItem();

    pModel->Init();
    SetModelInfo(index, pModel);

    return pModel;
}

CPedModelInfo *CModelInfo::AddPedModel(int32 index)
{
    CPedModelInfo *pModel = ms_pedModelStore.GetNextItem();

    pModel->Init();
    SetModelInfo(index, pModel);

    return pModel;
}
