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
#include "../Audio/AudioEngine.h"
#include "../Core/ModelIndices.h"
#include "../ModelInfo/AtomicModelInfo.h"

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

static RpClump *gpClumpToAddTo;

void CVehicle::SetWindowOpenFlag(uint8 nDoor)
{
    RwFrame *pFrame = CClumpModelInfo::GetFrameFromId((RpClump *)m_pRwObject, nDoor);
    if (pFrame)
        RwFrameForAllObjects(pFrame, CVehicleModelInfo::SetAtomicFlagCB, (void *)VEHICLE_ATOMIC_DONTRENDERALPHA);
}

void CVehicle::ClearWindowOpenFlag(uint8 nDoor)
{
    RwFrame *pFrame = CClumpModelInfo::GetFrameFromId((RpClump *)m_pRwObject, nDoor);
    if (pFrame)
        RwFrameForAllObjects(pFrame, CVehicleModelInfo::ClearAtomicFlagCB, (void *)VEHICLE_ATOMIC_DONTRENDERALPHA);
}

bool CVehicle::SetVehicleUpgradeFlags(int32 modelId, int32 upgrade, int32 &replacing)
{
    if (upgrade == VEH_UPGRADE_HYDRAULICS)
    {
        if (hFlagsLocal & HF_HYDRAULICS_INSTALLED)
            replacing = modelId;
        hFlagsLocal |= HF_HYDRAULICS_INSTALLED;
        m_nNoOfStaticFrames = 0;
        m_vecMoveSpeed.z = 0.0f;
        return true;
    }
    if (upgrade == VEH_UPGRADE_STEREO)
    {
        if (m_VehicleAudioEntity.m_VehicleAudioSetting.RadioType == 0 && !m_nVehicleFlags.bUpgradedStereo)
        {
            if (m_VehicleAudioEntity.m_VehicleAudioSetting.BassSetting == 1)
                return true;
            if (m_VehicleAudioEntity.m_VehicleAudioSetting.BassSetting == 0)
                m_VehicleAudioEntity.m_VehicleAudioSetting.BassSetting = 1;
            else if (m_VehicleAudioEntity.m_VehicleAudioSetting.BassSetting == 2)
                m_VehicleAudioEntity.m_VehicleAudioSetting.BassSetting = 0;

            AudioEngine.SetRadioBassSetting(m_VehicleAudioEntity.m_VehicleAudioSetting.BassSetting);
            m_nVehicleFlags.bUpgradedStereo = true;
        }
        else
            replacing = modelId;
        return true;
    }
    if (upgrade == VEH_UPGRADE_NITRO && GetBaseVehicleType() == VEHICLE_TYPE_CAR)
    {
        int8 nBoosts = 2;
        if (modelId == MI_NITRO_BOTTLE_LARGE)
            nBoosts = 5;
        else if (modelId == MI_NITRO_BOTTLE_DOUBLE)
            nBoosts = 10;
        if (hFlagsLocal & HF_NOS_INSTALLED)
            replacing = MI_NITRO_BOTTLE_SMALL;
        ((CAutomobile *)this)->NitrousControl(nBoosts);
        CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());
        UpgradePosnDesc *pUpgradeDesc = &pModelInfo->GetUpgradeDescriptor(VEH_UPGRADE_NITRO);
        if (pUpgradeDesc->parentCompId < 0)
            return true;
    }
    return false;
}

bool CVehicle::ClearVehicleUpgradeFlags(int32 modelId, int32 upgrade)
{
    if (upgrade == VEH_UPGRADE_HYDRAULICS)
    {
        if (hFlagsLocal & HF_HYDRAULICS_INSTALLED && m_nSpecialColModel > -1)
        {
            m_aSpecialColVehicle[m_nSpecialColModel] = NULL;
            m_nSpecialColModel = -1;
            SetupSuspensionLines();
            m_nNoOfStaticFrames = 0;
            m_vecMoveSpeed.z = 0.02f;
        }
        hFlagsLocal &= ~HF_HYDRAULICS_INSTALLED;
        return true;
    }
    if (upgrade == VEH_UPGRADE_STEREO)
    {
        if (m_VehicleAudioEntity.m_VehicleAudioSetting.RadioType == 0 && m_nVehicleFlags.bUpgradedStereo)
        {
            if (m_VehicleAudioEntity.m_VehicleAudioSetting.BassSetting == 0)
                m_VehicleAudioEntity.m_VehicleAudioSetting.BassSetting = 2;
            else if (m_VehicleAudioEntity.m_VehicleAudioSetting.BassSetting == 1)
                m_VehicleAudioEntity.m_VehicleAudioSetting.BassSetting = 0;

            AudioEngine.SetRadioBassSetting(m_VehicleAudioEntity.m_VehicleAudioSetting.BassSetting);
            m_nVehicleFlags.bUpgradedStereo = false;
        }
        return true;
    }
    if (upgrade == VEH_UPGRADE_NITRO && GetBaseVehicleType() == VEHICLE_TYPE_CAR)
    {
        ((CAutomobile *)this)->NitrousControl(-1);
        CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());
        UpgradePosnDesc *pUpgradeDesc = &pModelInfo->GetUpgradeDescriptor(VEH_UPGRADE_NITRO);
        if (pUpgradeDesc->parentCompId < 0)
            return true;
    }
    return false;
}

RpAtomic *RemoveUpgradeCB(RpAtomic *pAtomic, void *data)
{
    if (CVisibilityPlugins::GetAtomicId(pAtomic) & VEHICLE_ATOMIC_UPGRADE)
    {
        CAtomicModelInfo *pUpgradeInfo = (CAtomicModelInfo *)CVisibilityPlugins::GetModelInfo(pAtomic);
        if ((uint32)data == pUpgradeInfo->GetUpgradeId() && !pUpgradeInfo->GetIsReplacementUpgrade())
        {
            CBaseModelInfo *pModel = CVisibilityPlugins::GetModelInfo(pAtomic);
            RwFrame *pFrame = RpAtomicGetFrame(pAtomic);
            RpClumpRemoveAtomic(RpAtomicGetClump(pAtomic), pAtomic);
            RpAtomicDestroy(pAtomic);
            RwFrameDestroy(pFrame);
            if (pModel)
                pModel->RemoveRef();
        }
    }
    return pAtomic;
}

RpAtomic *FindUpgradeCB(RpAtomic *pAtomic, void *data)
{
    if (CVisibilityPlugins::GetAtomicId(pAtomic) & VEHICLE_ATOMIC_UPGRADE)
    {
        CAtomicModelInfo *pUpgradeInfo = (CAtomicModelInfo *)CVisibilityPlugins::GetModelInfo(pAtomic);
        RwObjectIdAssoc *pAssoc = (RwObjectIdAssoc *)data;
        if (pAssoc->id == pUpgradeInfo->GetUpgradeId())
        {
            pAssoc->pObject = (RwObject *)pAtomic;
            return NULL;
        }
    }
    return pAtomic;
}

RwObject *RemoveObjectsCB(RwObject *pObject, void *pData)
{
    if (RwObjectGetType(pObject) == rpATOMIC)
    {
        RpAtomic *pAtomic = (RpAtomic *)pObject;
        *(int32 *)pData = CVisibilityPlugins::GetAtomicId(pAtomic);
        if (!(*(int32 *)pData & VEHICLE_ATOMIC_UPGRADE))
        {
            CBaseModelInfo *pModel = CVisibilityPlugins::GetModelInfo(pAtomic);
            RwFrame *pFrame = RpAtomicGetFrame(pAtomic);
            RpClumpRemoveAtomic(RpAtomicGetClump(pAtomic), pAtomic);
            RpAtomicDestroy(pAtomic);
            if (CVisibilityPlugins::GetFrameHierarchyId(pFrame) == 0)
                RwFrameDestroy(pFrame);
            if (pModel)
                pModel->RemoveRef();
        }
    }
    return pObject;
}

RwFrame *RemoveObjectsCB(RwFrame *pFrame, void *pData)
{
    RwFrameForAllObjects(pFrame, RemoveObjectsCB, pData);
    RwFrameForAllChildren(pFrame, RemoveObjectsCB, pData);
    return pFrame;
}

RwObject *CopyObjectsCB(RwObject *pObject, void *pData)
{
    if (RwObjectGetType(pObject) == rpATOMIC)
    {
        RpAtomic *pAtomic = RpAtomicClone((RpAtomic *)pObject);
        RpClumpAddAtomic(gpClumpToAddTo, pAtomic);
        RpAtomicSetFrame(pAtomic, (RwFrame *)pData);
    }
    return pObject;
}

RwObject *FindReplacementUpgradeCB(RwObject *pObject, void *pData)
{
    if (RwObjectGetType(pObject) == rpATOMIC &&
        !(CVisibilityPlugins::GetAtomicId((RpAtomic *)pObject) & VEHICLE_ATOMIC_UPGRADE) &&
        CVisibilityPlugins::GetModelInfoIndex((RpAtomic *)pObject) != -1)
    {
        ((RwObject **)pData)[1] = pObject;
        return NULL;
    }
    return pObject;
}

RpAtomic *RemoveAllUpgradesCB(RpAtomic *pAtomic, void *data)
{
    CBaseModelInfo *pModel = CVisibilityPlugins::GetModelInfo(pAtomic);
    if (pModel)
    {
        RpClumpRemoveAtomic(RpAtomicGetClump(pAtomic), pAtomic);
        RpAtomicDestroy(pAtomic);
        pModel->RemoveRef();
    }
    return pAtomic;
}

RpAtomic *CVehicle::CreateUpgradeAtomic(CBaseModelInfo *pUpgradeModel, const UpgradePosnDesc *pUpgradeDesc,
                                        RwFrame *pParentFrame, bool bDamaged)
{
    if (bDamaged)
        CDamageAtomicModelInfo::SetCreateDamagedVersion(true);
    RpAtomic *pAtomic = (RpAtomic *)pUpgradeModel->CreateInstance();
    RwFrame *pFrame = RpAtomicGetFrame(pAtomic);
    RwMatrix *pMatrix = RwFrameGetMatrix(pFrame);
    pUpgradeDesc->quat.Get(pMatrix);
    pMatrix->pos = *(const RwV3d *)&pUpgradeDesc->posn;
    RwMatrixUpdate(pMatrix);
    RpClumpAddAtomic((RpClump *)m_pRwObject, pAtomic);
    RwFrameAddChild(pParentFrame, pFrame);
    pUpgradeModel->AddRef();
    if (!bDamaged)
        CVisibilityPlugins::SetAtomicId(pAtomic, VEHICLE_ATOMIC_OK);
    else
        CVisibilityPlugins::SetAtomicId(pAtomic, VEHICLE_ATOMIC_DAMAGED);
    CVisibilityPlugins::SetAtomicFlag(pAtomic, VEHICLE_ATOMIC_UPGRADE);
    CVisibilityPlugins::SetAtomicFlag(pAtomic, VEHICLE_ATOMIC_DONTCULL);
    bool hasAlpha = false;
    RpGeometryForAllMaterials(RpAtomicGetGeometry(pAtomic), CVehicleModelInfo::HasAlphaMaterialCB, &hasAlpha);
    if (hasAlpha)
    {
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleHiDetailAlphaCB);
        CVisibilityPlugins::SetAtomicFlag(pAtomic, VEHICLE_ATOMIC_ALPHA);
    }
    else
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleHiDetailCB);
    CVehicleModelInfo::SetRenderPipelinesCB(pAtomic, NULL);
    CDamageAtomicModelInfo::SetCreateDamagedVersion(false);
    return pAtomic;
}

void CVehicle::RemoveUpgrade(int32 upgrade)
{
    RpClumpForAllAtomics((RpClump *)m_pRwObject, RemoveUpgradeCB, (void *)upgrade);
}

int32 CVehicle::GetUpgrade(int32 upgrade)
{
    struct
    {
        int32 upgrade;
        RpAtomic *pAtomic;
    } upgradeAssoc;
    upgradeAssoc.upgrade = upgrade;
    upgradeAssoc.pAtomic = NULL;
    RpClumpForAllAtomics((RpClump *)m_pRwObject, FindUpgradeCB, &upgradeAssoc);
    if (upgradeAssoc.pAtomic)
        return CVisibilityPlugins::GetModelInfoIndex(upgradeAssoc.pAtomic);
    switch (upgrade)
    {
    case VEH_UPGRADE_HYDRAULICS:
        if (hFlagsLocal & HF_HYDRAULICS_INSTALLED)
            return MI_HYDRAULICS;
        break;
    case VEH_UPGRADE_STEREO:
        if (m_nVehicleFlags.bUpgradedStereo)
            return MI_STEREO_UPGRADE;
        break;
    case VEH_UPGRADE_NITRO:
        if (hFlagsLocal & HF_NOS_INSTALLED)
            return MI_NITRO_BOTTLE_SMALL;
        break;
    }
    return -1;
}

RpAtomic *CVehicle::CreateReplacementAtomic(CBaseModelInfo *pUpgradeModel, RwFrame *pParentFrame, int32 flags,
                                            bool bDamaged, bool bCreateFrame)
{
    if (bDamaged)
        CDamageAtomicModelInfo::SetCreateDamagedVersion(true);
    RpAtomic *pAtomic = (RpAtomic *)pUpgradeModel->CreateInstance();
    pUpgradeModel->AddRef();
    RwFrame *pFrame = RpAtomicGetFrame(pAtomic);
    RpClumpAddAtomic((RpClump *)m_pRwObject, pAtomic);
    if (bCreateFrame)
    {
        RwMatrix *pMatrix = RwFrameGetMatrix(pFrame);
        RwMatrixSetIdentityMacro(pMatrix);
        RwMatrixUpdate(pMatrix);
        CVisibilityPlugins::SetFrameHierarchyId(pFrame, 0);
        RwFrameAddChild(pParentFrame, pFrame);
    }
    else
    {
        RpAtomicSetFrame(pAtomic, pParentFrame);
        RwFrameDestroy(pFrame);
    }
    CVisibilityPlugins::SetAtomicId(pAtomic, flags & ~VEHICLE_ATOMIC_MASK);
    if (bDamaged)
        CVisibilityPlugins::SetAtomicFlag(pAtomic, VEHICLE_ATOMIC_DAMAGED);
    else
        CVisibilityPlugins::SetAtomicFlag(pAtomic, VEHICLE_ATOMIC_OK);
    bool hasAlpha = false;
    RpGeometryForAllMaterials(RpAtomicGetGeometry(pAtomic), CVehicleModelInfo::HasAlphaMaterialCB, &hasAlpha);
    if (hasAlpha)
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleHiDetailAlphaCB);
    else
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleHiDetailCB);
    CVehicleModelInfo::SetRenderPipelinesCB(pAtomic, NULL);
    CDamageAtomicModelInfo::SetCreateDamagedVersion(false);
    return pAtomic;
}

void CVehicle::RemoveReplacementUpgrade(int32 component)
{
    RwFrame *pParentFrame = CClumpModelInfo::GetFrameFromId((RpClump *)m_pRwObject, component);
    int32 flags = 0;
    RemoveObjectsCB(pParentFrame, &flags);
    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());
    RwFrame *pOrigFrame = CClumpModelInfo::GetFrameFromId(pModelInfo->GetClump(), component);
    gpClumpToAddTo = (RpClump *)m_pRwObject;
    RwFrameForAllObjects(pOrigFrame, CopyObjectsCB, pParentFrame);
}

int32 CVehicle::GetReplacementUpgrade(int32 component)
{
    RwFrame *pParentFrame = CClumpModelInfo::GetFrameFromId((RpClump *)m_pRwObject, component);
    struct
    {
        int32 component;
        RwObject *pObject;
    } upgradeAssoc;
    upgradeAssoc.component = component;
    upgradeAssoc.pObject = NULL;
    RwFrameForAllObjects(pParentFrame, FindReplacementUpgradeCB, &upgradeAssoc);
    if (upgradeAssoc.pObject)
        return CVisibilityPlugins::GetModelInfoIndex((RpAtomic *)upgradeAssoc.pObject);
    return -1;
}

void CVehicle::RemoveAllUpgrades()
{
    RpClumpForAllAtomics((RpClump *)m_pRwObject, RemoveAllUpgradesCB, NULL);
    for (int32 i = 0; i < 15; i++)
        m_upgrades[i] = -1;
}

int32 CVehicle::AddVehicleUpgrade(int32 modelId)
{
    CAtomicModelInfo *pUpgradeInfo = (CAtomicModelInfo *)CModelInfo::GetModelInfo(modelId);
    int32 replacing = -1;

    if (!SetVehicleUpgradeFlags(modelId, pUpgradeInfo->GetUpgradeId(), replacing))
    {
        int32 modelId2 = CVehicleModelInfo::ms_linkedUpgrades.FindOtherUpgrade(modelId);
        int32 id = pUpgradeInfo->GetUpgradeId();
        if (pUpgradeInfo->GetIsReplacementUpgrade())
        {
            replacing = GetReplacementUpgrade(id);
            AddReplacementUpgrade(modelId, id);
            if (id == 2)
            {
                CVehicleModelInfo *pVehicleModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());
                m_wheelScale = pVehicleModelInfo->m_wheelScale;
                AddReplacementUpgrade(modelId, 5);
                AddReplacementUpgrade(modelId, 4);
                AddReplacementUpgrade(modelId, 7);
                if (GetVehicleType() == VEHICLE_TYPE_CAR)
                {
                    CAutomobile *pCar = (CAutomobile *)this;
                    if (modelId == MI_OFFROAD_WHEEL)
                        pCar->hFlagsLocal |= HF_OFFROAD_ABILITIES;
                    else if (!(pCar->pHandling->hFlags & HF_OFFROAD_ABILITIES))
                        pCar->hFlagsLocal &= ~HF_OFFROAD_ABILITIES;
                }
            }
        }
        else
        {
            replacing = GetUpgrade(id);
            AddUpgrade(modelId, id);
        }
        if (modelId2 != -1)
        {
            pUpgradeInfo = (CAtomicModelInfo *)CModelInfo::GetModelInfo(modelId2);
            id = pUpgradeInfo->GetUpgradeId();
            if (pUpgradeInfo->GetIsReplacementUpgrade())
                AddReplacementUpgrade(modelId2, id);
            else
                AddUpgrade(modelId2, id);
        }
    }

    for (int32 i = 0; i < 15; i++)
    {
        if (m_upgrades[i] == replacing)
            m_upgrades[i] = -1;
        if (m_upgrades[i] == -1)
        {
            m_upgrades[i] = modelId;
            modelId = -1;
        }
    }
    return replacing;
}

void CVehicle::RemoveVehicleUpgrade(int32 modelId)
{
    CAtomicModelInfo *pUpgradeInfo = (CAtomicModelInfo *)CModelInfo::GetModelInfo(modelId);

    if (ClearVehicleUpgradeFlags(modelId, pUpgradeInfo->GetUpgradeId()))
        return;

    int32 modelId2 = CVehicleModelInfo::ms_linkedUpgrades.FindOtherUpgrade(modelId);
    int32 id = pUpgradeInfo->GetUpgradeId();
    if (pUpgradeInfo->GetIsReplacementUpgrade())
    {
        RemoveReplacementUpgrade(id);
        if (id == 2)
        {
            m_wheelScale = 1.0f;
            RemoveReplacementUpgrade(5);
            RemoveReplacementUpgrade(4);
            RemoveReplacementUpgrade(7);
        }
    }
    else
        RemoveUpgrade(id);
    if (modelId2 != -1)
    {
        pUpgradeInfo = (CAtomicModelInfo *)CModelInfo::GetModelInfo(modelId2);
        id = pUpgradeInfo->GetUpgradeId();
        if (pUpgradeInfo->GetIsReplacementUpgrade())
            RemoveReplacementUpgrade(id);
        else
            RemoveUpgrade(id);
    }

    for (int32 i = 0; i < 15; i++)
    {
        if (m_upgrades[i] == modelId)
            m_upgrades[i] = -1;
    }
}
