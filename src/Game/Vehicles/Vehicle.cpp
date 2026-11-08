#include "Vehicle.h"
#include "Automobile.h"
#include "Heli.h"
#include "../Control/carctrl.h"
#include "../Control/darkel.h"
#include "../Control/gamelogic.h"
#include "../Control/garages.h"
#include "../Core/Fire.h"
#include "../Core/General.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/ropes.h"
#include "../Pipes/CarFXRenderer.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ClumpModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/population.h"
#include "../RwStuff/TxdStore.h"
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

CRideAnimData::CRideAnimData()
{
    m_animGroup = ANIM_STD_PED;
    m_fBarSteerAngle = 0.0f;
    m_fLeanAngle = 0.0f;
    m_fDesiredLeanAngle = 0.0f;
    m_fLeanFwd = 0.0f;
    m_fAnimLeanLeft = 0.0f;
    m_fAnimLeanFwd = 0.0f;
}

CRideAnimData::~CRideAnimData()
{
}

void CVehicle::Shutdown()
{
    for (int32 i = 0; i < 4; i++)
    {
        if (m_aSpecialColModel[i].m_pColData)
            m_aSpecialColModel[i].RemoveCollisionVolumes();
    }
}

int32 CVehicle::GetRemapIndex()
{
    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());

    for (int32 i = 0; i < pModelInfo->GetNumRemaps(); i++)
    {
        if (pModelInfo->GetRemapTxdIndex(i) == m_remapTxd)
            return i;
    }

    return -1;
}

void CVehicle::SetRemapTexDictionary(int32 index)
{
    if (index != m_remapTxd)
    {
        if (index == -1)
        {
            m_pRemapTexture = NULL;
            CTxdStore::RemoveRef(m_remapTxd);
            m_remapTxd = index;
        }
        m_newRemapTxd = index;
    }
}

void CVehicle::SetRemap(int32 index)
{
    if (index == -1)
        SetRemapTexDictionary(-1);
    else
    {
        CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());
        SetRemapTexDictionary(pModelInfo->GetRemapTxdIndex(index));
    }
}

void CVehicle::SetCollisionLighting(uint8 light)
{
    for (int32 i = 0; i < 4; i++)
        m_storedCollisionLighting[i] = light;
}

void CVehicle::ResetAfterRender()
{
    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLBACK);

    CVehicleModelInfo::ResetEditableMaterials((RpClump *)GetRwObject());

    if (GetBaseVehicleType() == VEHICLE_TYPE_CAR)
    {
        CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());
        CAutomobile *pAutomobile = (CAutomobile *)this;
        pAutomobile->CustomCarPlate_AfterRenderingStop(pModelInfo);
    }
}

void CVehicle::Render()
{
    CCarFXRenderer::RemapDirt((CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex()),
                              (UInt32)nBodyDirtLevel & 15);
    CEntity::Render();
}

void CVehicle::CustomCarPlate_TextureDestroy()
{
    if (pCustomPlateTexture)
    {
        RwTextureDestroy(pCustomPlateTexture);
        pCustomPlateTexture = NULL;
    }
}

bool CVehicle::CanBeDeleted() const
{
    if (m_nNumGettingIn != 0)
        return false;
    if (m_nGettingOutFlags != 0)
        return false;

    if (pDriver && (pDriver->GetCharCreatedBy() == MISSION_CHAR ||
                    (pDriver->GetPedState() != PED_DRIVING && pDriver->GetPedState() != PED_DEAD)))
        return false;

    for (UInt16 i = 0; i < 8; i++)
    {
        if (pPassengers[i] &&
            (pPassengers[i]->GetCharCreatedBy() == MISSION_CHAR ||
             (pPassengers[i]->GetPedState() != PED_DRIVING && pPassengers[i]->GetPedState() != PED_DEAD)))
            return false;
        if (pPassengers[i] && pPassengers[i]->GetPedState() != PED_DRIVING && pPassengers[i]->GetPedState() != PED_DEAD)
            return false;
    }

    switch (VehicleCreatedBy)
    {
    case 1:
        return true;
    case 2:
        return false;
    case 3:
        return true;
    case 4:
        return false;
    }
    return true;
}

float CVehicle::ProcessWheelRotation(tWheelState WheelState, const CVector &vecForward, const CVector &WheelSpeed,
                                     float fRadius)
{
    switch (WheelState)
    {
    case WS_SPINNING:
        return -1.1f;
    case WS_LOCKED:
        return 0.0f;
    }
    return -DotProduct(WheelSpeed, vecForward) / fRadius;
}

void CVehicle::ProcessDelayedExplosion()
{
    UInt16 OldDelayedExplosion = DelayedExplosion;
    if (OldDelayedExplosion == 0)
        return;

    UInt32 TimeExpired = CTimer::GetTimeStep() * (1000.0f / 60.0f);

    if (OldDelayedExplosion <= TimeExpired)
    {
        DelayedExplosion = 0;
    }
    else
    {
        DelayedExplosion = OldDelayedExplosion - TimeExpired;
    }

    if (DelayedExplosion <= 0)
    {
        BlowUpCar(pDelayedExplosionInflictor, false);
    }
}

CPed *CVehicle::SetUpDriver(Int32 CarRating, bool bMustBeMale, bool bCriminal)
{
    if (pDriver)
        return pDriver;
    if (VehicleCreatedBy == RANDOM_VEHICLE)
    {
        CPopulation::AddPedInCar(this, true, CarRating, 0, bMustBeMale, bCriminal);
        return pDriver;
    }
    return NULL;
}

bool CVehicle::IsPassenger(const CPed *pPed) const
{
    if (pPed == NULL)
        return false;

    for (int i = 0; i < 8; i++)
    {
        if (pPassengers[i] == pPed)
            return true;
    }
    return false;
}

bool CVehicle::IsPassenger(int iModelIndex) const
{
    for (int i = 0; i < 8; i++)
    {
        if (pPassengers[i] && pPassengers[i]->GetModelIndex() == iModelIndex)
            return true;
    }
    return false;
}

bool CVehicle::IsDriver(int iModelIndex) const
{
    if (pDriver && pDriver->GetModelIndex() == iModelIndex)
        return true;
    return false;
}

Bool8 CVehicle::CanPedOpenLocks(const CPed *pEnteringPed) const
{
    if (m_eDoorLockState == CARLOCK_LOCKED || m_eDoorLockState == CARLOCK_LOCKED_INITIALLY ||
        m_eDoorLockState == CARLOCK_LOCKED_PLAYER_INSIDE || m_eDoorLockState == CARLOCK_LOCKED_BUT_CAN_BE_DAMAGED)
        return false;
    if (pEnteringPed->IsPlayer() && m_eDoorLockState == CARLOCK_LOCKOUT_PLAYER_ONLY)
        return false;
    return true;
}

Bool8 CVehicle::CanDoorsBeDamaged() const
{
    if (m_eDoorLockState == CARLOCK_NONE || m_eDoorLockState == CARLOCK_UNLOCKED ||
        m_eDoorLockState == CARLOCK_LOCKED_BUT_CAN_BE_DAMAGED)
        return true;
    return false;
}

bool CVehicle::CanPedEnterCar() const
{
    CVector vecUp = GetMatrix().GetUp();
    if (GetBaseVehicleType() != VEHICLE_TYPE_BIKE && vecUp.z <= 0.1f && vecUp.z >= -0.1f)
        return false;
    if (m_vecMoveSpeed.MagnitudeSqr() > 0.2f * 0.2f)
        return false;
    if (m_vecTurnSpeed.MagnitudeSqr() > 0.2f * 0.2f)
        return false;
    return true;
}

#ifdef NONMATCHING
// Android's shape: the original shares the turn speed test between the upright and the speed check paths, and ours
// keeps two copies (0x139 bytes against 0x100)
bool CVehicle::CanPedStepOutCar(bool bIgnoreSpeedCheck) const
{
    CVector vecUp = GetMatrix().GetUp();
    if (vecUp.z <= 0.1f && vecUp.z >= -0.1f)
    {
        if (CMaths::Abs(m_vecMoveSpeed.z) > 0.05f || m_vecMoveSpeed.Magnitude2D() > 0.01f ||
            m_vecTurnSpeed.MagnitudeSqr() > 0.02f * 0.02f)
            return false;
        return true;
    }
    if (GetBaseVehicleType() == VEHICLE_TYPE_BOAT)
        return true;
    if (!bIgnoreSpeedCheck && (m_vecMoveSpeed.Magnitude2D() > 0.01f || CMaths::Abs(m_vecMoveSpeed.z) > 0.05f))
        return false;
    return m_vecTurnSpeed.MagnitudeSqr() <= 0.02f * 0.02f;
}
#endif

void CVehicle::ProcessCarAlarm()
{
    if (CarAlarmState == 0 || CarAlarmState == 0xffff)
        return;

    if (CarAlarmState < CTimer::GetTimeElapsedInMilliseconds())
    {
        CarAlarmState = 0;
        m_cHorn = 0;
    }
    else
        CarAlarmState -= CTimer::GetTimeElapsedInMilliseconds();
}

void DestroyVehicleAndDriverAndPassengers(CVehicle *pVehicle)
{
    if (pVehicle->pDriver)
    {
        if (!CGameLogic::IsCoopGameGoingOn())
            CDarkel::RegisterKillByPlayer(pVehicle->pDriver, WEAPONTYPE_UNIDENTIFIED, false, 0);
        pVehicle->pDriver->FlagToDestroyWhenNextProcessed();
    }

    for (Int32 Passenger = 0; Passenger < pVehicle->m_nMaxPassengers; Passenger++)
    {
        if (pVehicle->pPassengers[Passenger])
        {
            if (!CGameLogic::IsCoopGameGoingOn())
                CDarkel::RegisterKillByPlayer(pVehicle->pPassengers[Passenger], WEAPONTYPE_UNIDENTIFIED, false, 0);
            pVehicle->pPassengers[Passenger]->FlagToDestroyWhenNextProcessed();
        }
    }

    CWorld::Remove(pVehicle);
    delete pVehicle;
}

bool CVehicle::IsVehicleNormal() const
{
    CVehicleModelInfo *pModelInfo;
    bool bResult = false;

    if (pDriver && m_nNumPassengers == 0 && GetStatus() != STATUS_WRECKED)
    {
        pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());
        if (pModelInfo->GetVehicleList() != -1)
            bResult = true;
    }
    return bResult;
}

Bool8 CVehicle::IsLawEnforcementVehicle() const
{
    switch (GetModelIndex())
    {
    case 427:
    case 430:
    case 432:
    case 433:
    case 490:
    case 523:
    case 528:
    case 596:
    case 597:
    case 598:
    case 599:
    case 601:
        return true;
    default:
        return false;
    }
}

void CVehicle::ActivateBomb()
{
    if (BombOnBoard == 1)
    {
        BombOnBoard = 4;
        DelayedExplosion = 7000;
        pDelayedExplosionInflictor = FindPlayerPed(-1);
        CGarages::TriggerMessage("GA_12", -1, 3000, -1);
    }
    else if (BombOnBoard == 2)
    {
        BombOnBoard = 5;
        CGarages::TriggerMessage("GA_12", -1, 3000, -1);
    }
}

void CVehicle::ActivateBombWhenEntered()
{
    if (pDriver)
    {
        if (!m_nVehicleFlags.bDriverLastFrame && BombOnBoard == 5)
        {
            DelayedExplosion = 1000;
            pDelayedExplosionInflictor = pBombOwner;
            if (pDelayedExplosionInflictor)
                pDelayedExplosionInflictor->RegisterReference(&pDelayedExplosionInflictor);
        }
        m_nVehicleFlags.bDriverLastFrame = true;
    }
    else
        m_nVehicleFlags.bDriverLastFrame = false;
}

#ifdef NONMATCHING
// the code is the same, but the original puts the shared `return -1.0f` right after the RC models' first test, and
// ours puts it at the end
float CVehicle::HeightAboveCeiling(float Height, eFlightModel nType)
{
    if (nType != FLIGHTMODEL_RCPLANE && nType != FLIGHTMODEL_RCHELI)
    {
        if (Height < 800.0f)
            return -1.0f;
        return Height - 800.0f;
    }
    if (Height < 500.0f)
        return -1.0f;
    if (Height < 950.0f)
        return Height - 500.0f;
    if (Height < 1500.0f)
        return -1.0f;
    return Height - 1000.0f + 500.0f;
}
#endif

void CVehicle::UpdateClumpAlpha()
{
    int32 alpha = CVisibilityPlugins::GetClumpAlpha((RpClump *)GetRwObject());

    if (m_nVehicleFlags.bFadeOut)
    {
        alpha -= 8;
        if (alpha < 0)
            alpha = 0;
    }
    else if (alpha < 255)
    {
        alpha += 16;
        if (alpha > 255)
            alpha = 255;
    }

    CVisibilityPlugins::SetClumpAlpha((RpClump *)GetRwObject(), alpha);
}

CPed *CVehicle::GetRandomPassenger()
{
    Int32 Random = CGeneral::GetRandomNumberInRange(0, 8);
    for (Int32 C = 0; C < 8; C++)
    {
        Int32 TestPassenger = (Random + C) % 8;
        if (pPassengers[TestPassenger])
            return pPassengers[TestPassenger];
    }
    return NULL;
}

void CVehicle::SetGettingInFlags(uint8 nGettingIn)
{
    m_nGettingInFlags |= nGettingIn;
}

void CVehicle::SetGettingOutFlags(uint8 nGettingOut)
{
    m_nGettingOutFlags |= nGettingOut;
}

int32 CVehicle::GetSpareHasslePosId()
{
    int32 max = 0;
    if (GetVehicleType() == VEHICLE_TYPE_CAR)
        max = 6;
    else if (GetVehicleType() == VEHICLE_TYPE_BIKE || GetVehicleType() == VEHICLE_TYPE_BMX ||
             GetVehicleType() == VEHICLE_TYPE_QUADBIKE)
        max = 2;
    for (int32 i = 0; i < max; i++)
    {
        if (!(m_hassleStatus & (uint8)(1 << i)))
            return i;
    }
    return -1;
}

void CVehicle::SetHasslePosId(int32 posId, bool used)
{
    if (used)
        m_hassleStatus |= 1 << posId;
    else
        m_hassleStatus ^= 1 << posId;
}

void CVehicle::InitWinch(Int32 ArgWinchType)
{
    WinchType = ArgWinchType;
}

void CVehicle::RemoveWinch()
{
    // the original passes this + 29 vehicles, not the winch's rope ID
    Int32 RopeIndex = CRopes::FindRope((UInt32)(this + 29));
    if (RopeIndex >= 0)
        CRopes::aRopes[RopeIndex].Remove();
    WinchType = 0;
}

void CVehicle::ReleasePickedUpEntityWithWinch()
{
    CRopes::aRopes[CRopes::FindRope((UInt32)this + 29)].ReleasePickedUpObject();
}

CPhysical *CVehicle::QueryPickedUpEntityWithWinch()
{
    return CRopes::aRopes[CRopes::FindRope((UInt32)this + 29)].m_pWinchCarriedObject;
}

float CVehicle::GetRopeHeightForHeli()
{
    return CRopes::aRopes[CRopes::FindRope((UInt32)this + 29)].m_fWinchHeight;
}

void CVehicle::SetRopeHeightForHeli(float RopeHeight)
{
    CRopes::aRopes[CRopes::FindRope((UInt32)this + 29)].m_fWinchHeight = RopeHeight;
}

void CVehicle::RenderDriverAndPassengers()
{
    if (pDriver && pDriver->DoesRenderAndPreRenderThroughVehicle())
        pDriver->Render();

    for (int32 i = 0; i < 8; i++)
    {
        if (pPassengers[i] && pPassengers[i]->DoesRenderAndPreRenderThroughVehicle())
            pPassengers[i]->Render();
    }
}

void CVehicle::PreRenderDriverAndPassengers()
{
    if (pDriver && pDriver->DoesRenderAndPreRenderThroughVehicle())
        pDriver->PreRenderAfterTest();

    for (int32 i = 0; i < 8; i++)
    {
        if (pPassengers[i] && pPassengers[i]->DoesRenderAndPreRenderThroughVehicle())
            pPassengers[i]->PreRenderAfterTest();
    }
}
