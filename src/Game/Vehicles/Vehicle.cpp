#include "Vehicle.h"
#include "Automobile.h"
#include "Heli.h"
#include "../Control/carctrl.h"
#include "../Core/Fire.h"
#include "../Core/Pools.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ClumpModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Peds/Ped.h"
#include "../RwStuff/VisibilityPlugins.h"
#include "../Collision/ColModel.h"

void *CVehicle::operator new(size_t nSize)
{
    return CPools::GetVehiclePool().New();
}

void CVehicle::operator delete(void *pVoid)
{
    CPools::GetVehiclePool().Delete((CVehicle *)pVoid);
}

eVehicleAppearance CVehicle::GetVehicleAppearance() const
{
    switch (pHandling->mFlags & (MF_IS_BIKE | MF_IS_HELI | MF_IS_PLANE | MF_IS_BOAT))
    {
    case 0:
        return APR_CAR;
    case MF_IS_BIKE:
        return APR_BIKE;
    case MF_IS_HELI:
        return APR_HELI;
    case MF_IS_PLANE:
        return APR_PLANE;
    case MF_IS_BOAT:
        return APR_BOAT;
    }
    return APR_UNKNOWN;
}

void CVehicle::RemovePassenger(CPed *pPed)
{
    if (pPed == NULL)
        return;

    if (GetBaseVehicleType() == VEHICLE_TYPE_TRAIN)
    {
        for (int i = 0; i < 8; i++)
        {
            if (pPassengers[i] == pPed)
            {
                if (pPassengers[i])
                    pPassengers[i]->CleanUpOldReference((CEntity **)&pPassengers[i]);
                pPassengers[i] = NULL;
                m_nNumPassengers--;
                return;
            }
        }
    }
    else
    {
        for (int i = 0; i < m_nMaxPassengers; i++)
        {
            if (pPassengers[i] == pPed)
            {
                if (pPassengers[i])
                    pPassengers[i]->CleanUpOldReference((CEntity **)&pPassengers[i]);
                pPassengers[i] = NULL;
                m_nNumPassengers--;
                return;
            }
        }
    }
}

bool CVehicle::IsDriver(const CPed *pPed) const
{
    if (pPed == NULL)
        return false;
    return pPed == pDriver ? true : false;
}

Bool8 CVehicle::IsUpsideDown() const
{
    CVector vecUp = GetMatrix().GetUp();
    if (vecUp.z <= -0.9f)
        return true;
    return false;
}

Bool8 CVehicle::IsOnItsSide() const
{
    CVector vecRight = GetMatrix().GetRight();
    if (vecRight.z >= 0.8f || vecRight.z <= -0.8f)
        return true;
    return false;
}

void CVehicle::ChangeLawEnforcerState(Bool8 NewState)
{
    if (NewState)
    {
        if (!m_nVehicleFlags.bIsLawEnforcer)
        {
            m_nVehicleFlags.bIsLawEnforcer = true;
            CCarCtrl::NumLawEnforcerCars++;
        }
    }
    else
    {
        if (m_nVehicleFlags.bIsLawEnforcer)
        {
            m_nVehicleFlags.bIsLawEnforcer = false;
            CCarCtrl::NumLawEnforcerCars--;
        }
    }
}

bool8 CVehicle::CarHasRoof() const
{
    if (pHandling->mFlags & MF_CONVERTIBLE)
    {
        return m_comp1 == 0 || m_comp2 == 0;
    }
    return true;
}

RpMaterial *SetCompAlphaCB(RpMaterial *pMaterial, void *data)
{
    pMaterial->color.alpha = (RwUInt8)(int32)data;
    return pMaterial;
}

void CVehicle::SetComponentAtomicAlpha(RpAtomic *pAtomic, int32 nAlpha)
{
    RpGeometry *pGeometry = RpAtomicGetGeometry(pAtomic);
    RpGeometrySetFlags(pGeometry, RpGeometryGetFlags(pGeometry) | rpGEOMETRYMODULATEMATERIALCOLOR);
    RpGeometryForAllMaterials(pGeometry, SetCompAlphaCB, (void *)nAlpha);
}

void CVehicle::UpdatePassengerList()
{
    bool bHasPassenger = false;
    if (m_nNumPassengers > 0)
    {
        for (int i = 0; i < 8; i++)
        {
            if (pPassengers[i])
            {
                bHasPassenger = true;
                break;
            }
        }
    }
    if (!bHasPassenger)
        m_nNumPassengers = 0;
}

void CVehicle::ClearGettingInFlags(uint8 nGettingIn)
{
    m_nGettingInFlags &= ~nGettingIn;
}

void CVehicle::ClearGettingOutFlags(uint8 nGettingOut)
{
    m_nGettingOutFlags &= ~nGettingOut;
}

float CVehicle::FindWheelWidth(bool bRear)
{
    return 0.25f;
}

float CVehicle::GetDooorAngleOpenRatio(const eDoors doorId) const
{
    return 0.0f;
}

void CVehicle::SetVehicleCreatedBy(Int32 NewVehicleCreatedBy)
{
    if (VehicleCreatedBy != NewVehicleCreatedBy)
    {
        CCarCtrl::UpdateCarCount(this, true);
        VehicleCreatedBy = NewVehicleCreatedBy;
        CCarCtrl::UpdateCarCount(this, false);
    }
}

bool CVehicle::GetTowHitchPos(CVector &vecResult, bool bGenericPosOk, CVehicle *pVeh)
{
    if (bGenericPosOk)
    {
        vecResult.x = 0.0f;
        vecResult.y = CModelInfo::GetModelInfo(GetModelIndex())->GetColModel().GetBoundBox().m_vecMax.y + 1.0f;
        vecResult.z = 0.0f;
        vecResult = GetMatrix() * vecResult;
        return true;
    }
    return false;
}

bool CVehicle::GetTowBarPos(CVector &vecResult, bool bGenericPosOk, CVehicle *pVeh)
{
    if (bGenericPosOk)
    {
        vecResult.x = 0.0f;
        vecResult.y = CModelInfo::GetModelInfo(GetModelIndex())->GetColModel().GetBoundBox().m_vecMin.y - 1.0f;
        vecResult.z = 0.0f;
        vecResult = GetMatrix() * vecResult;
        return true;
    }
    return false;
}

void CVehicle::SetupUpgradesAfterLoad()
{
    for (int32 i = 0; i < 15; i++)
    {
        int16 upgrade = m_upgrades[i];
        if (upgrade != -1)
        {
            m_upgrades[i] = -1;
            AddVehicleUpgrade(upgrade);
        }
    }
}

bool CVehicle::UsesSiren() const
{
    switch (GetModelIndex())
    {
    case 407:  // firetruk
    case 416:  // ambulan
    case 423:  // mrwhoop
        return true;
    case 432:  // rhino
        return false;
    }
    return IsLawEnforcementVehicle();
}

bool CVehicle::ShufflePassengersToMakeSpace()
{
    return true;
}

void CVehicle::ExtinguishCarFire()
{
    if (GetStatus() != STATUS_WRECKED)
        m_nHealth = MAX(m_nHealth, 300.0f);

    if (m_pFire)
    {
        m_pFire->m_bCreatedByScript = false;
        m_pFire->Extinguish();
        m_pFire = NULL;
    }

    if (GetBaseVehicleType() == VEHICLE_TYPE_CAR)
    {
        if (((CAutomobile *)this)->Damage.GetEngineStatus() >= 225)
            ((CAutomobile *)this)->Damage.SetEngineStatus(215);
        ((CAutomobile *)this)->m_BlowUpTimer = 0.0f;
    }
}

RwObject *SetVehicleAtomicVisibilityCB(RwObject *pObject, void *data)
{
    if (CVisibilityPlugins::GetAtomicId((RpAtomic *)pObject) & 3)
    {
        if ((CVisibilityPlugins::GetAtomicId((RpAtomic *)pObject) & 3) == (int32)data)
            RpAtomicSetFlags(pObject, rpATOMICRENDER);
        else
            RpAtomicSetFlags(pObject, 0);
    }

    return pObject;
}

RwFrame *SetVehicleAtomicVisibilityCB(RwFrame *pFrame, void *data)
{
    RwFrameForAllObjects(pFrame, SetVehicleAtomicVisibilityCB, data);
    RwFrameForAllChildren(pFrame, SetVehicleAtomicVisibilityCB, data);
    return pFrame;
}

void CVehicle::SetComponentVisibility(RwFrame *pFrame, uint32 flag)
{
    if (pFrame == NULL)
        return;

    if (flag == 2)
        m_nVehicleFlags.bIsDamaged = true;

    RwFrameForAllObjects(pFrame, SetVehicleAtomicVisibilityCB, (void *)flag);
    RwFrameForAllChildren(pFrame, SetVehicleAtomicVisibilityCB, (void *)flag);
}
