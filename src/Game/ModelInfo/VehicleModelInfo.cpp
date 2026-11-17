#include <new>
#include "VehicleModelInfo.h"
#include "ModelInfo.h"
#include "../Animation/AnimManager.h"
#include "../Control/cheat.h"
#include "../Core/General.h"
#include "../Core/Timer.h"
#include "../Core/player.h"
#include "../Pipes/CarFXRenderer.h"
#include "../Renderer/CustomCarPlateMgr.h"
#include "../Renderer/weather.h"
#include "../RwStuff/MemoryMgr.h"
#include "../RwStuff/TxdStore.h"
#include "../RwStuff/VisibilityPlugins.h"
#include "../RwStuff/handy.h"
#include "../Vehicles/Vehicle.h"
#include "../Vehicles/handlingMgr.h"
#include <rpmatfx.h>
#include <ctype.h>
#include <math.h>
#include <string.h>

// defined in NodeNamePlugin.cpp; which header declares it isn't in the DWARF
const char *GetFrameNodeName(RwFrame *pFrame);

extern "C" RpMaterialList *_rpMaterialListDeinitialize(RpMaterialList *matList);
extern "C" RwInt32 _rpMaterialListAppendMaterial(RpMaterialList *matList, RpMaterial *material);

int8 CVehicleModelInfo::ms_compsToUse[2] = {-2, -2};

CPool<CVehicleModelInfo::CVehicleStructure, CVehicleModelInfo::CVehicleStructure>
    *CVehicleModelInfo::CVehicleStructure::m_pInfoPool;

// 16 and nothing else, where Android has {5, 0, 1}
RwSurfaceProperties gLightSurfProps = {16.0f, 0.0f, 0.0f};

RwRGBA CVehicleModelInfo::ms_vehicleColourTable[128];
RwTexture *CVehicleModelInfo::ms_pLightsTexture;
RwTexture *CVehicleModelInfo::ms_pLightsOnTexture;
int8 CVehicleModelInfo::ms_compsUsed[2];
uint8 CVehicleModelInfo::ms_currentCol[4];
RwTexture *CVehicleModelInfo::ms_pRemapTexture;
CVehicleModelInfo::CLinkedUpgradeList CVehicleModelInfo::ms_linkedUpgrades;

RwTexture *gpWhiteTexture;

bool CVehicleModelInfo::ms_lightsOn[4];

// the labels of these two, and of GetNumWheelUpgrades and GetWheelUpgrade, are the wrong way round: the 120 bytes are the wheels
int16 CVehicleModelInfo::ms_numWheelUpgrades[4];
int16 CVehicleModelInfo::ms_upgradeWheels[4][15];

// holds the common vehicle textures: FileLoader's SetupCommonData sets it
RwTexDictionary *vehicleTxd;

CVehicleModelInfo::CVehicleStructure::CVehicleStructure()
{
    int32 i;

    for (i = 0; i < VEHICLE_MAX_POSNS; i++)
        m_positions[i] = CVector(0.0f, 0.0f, 0.0f);

    for (i = 0; i < VEH_UPGRADE_MAX; i++)
        m_upgrades[i].parentCompId = -1;

    for (i = 0; i < 6; i++)
        m_pXtraAtomic[i] = NULL;
    m_numXtraAtomics = 0;

    m_nFlagDamageModelsAvailable = 0;
}

CVehicleModelInfo::CVehicleStructure::~CVehicleStructure()
{
    for (int32 i = 0; i < m_numXtraAtomics; i++)
    {
        RwFrame *pFrame = RpAtomicGetFrame(m_pXtraAtomic[i]);
        RpAtomicDestroy(m_pXtraAtomic[i]);
        RwFrameDestroy(pFrame);
    }
}

void CVehicleModelInfo::ShutdownLightTexture()
{
    if (ms_pLightsTexture)
    {
        RwTextureDestroy(ms_pLightsTexture);
        ms_pLightsTexture = NULL;
    }

    if (ms_pLightsOnTexture)
    {
        RwTextureDestroy(ms_pLightsOnTexture);
        ms_pLightsOnTexture = NULL;
    }
}

void CVehicleModelInfo::CLinkedUpgradeList::AddUpgradeLink(int16 m1, int16 m2)
{
    m_model1[m_number] = m1;
    m_model2[m_number] = m2;
    m_number++;
}

int16 CVehicleModelInfo::CLinkedUpgradeList::FindOtherUpgrade(int16 modelId) const
{
    int32 i = m_number;

    while (i--)
    {
        if (m_model1[i] == modelId)
            return m_model2[i];
        if (m_model2[i] == modelId)
            return m_model1[i];
    }

    return -1;
}

static RwTextureCallBackFind gDefaultFindCB;

RwTexture *CVehicleModelInfo::FindTextureCB(const char *pTexname)
{
    RwTexture *pFound = RwTexDictionaryFindNamedTexture(vehicleTxd, pTexname);

    if (pFound == NULL)
    {
        RwTexture *pTexture = RwTexDictionaryFindNamedTexture(RwTexDictionaryGetCurrent(), pTexname);

        if (!strncmp(pTexname, "remap", 5))
        {
            if (pTexture == NULL)
            {
                char name[32];

                strcpy(name, pTexname);
                name[0] = '#';
                return RwTexDictionaryFindNamedTexture(RwTexDictionaryGetCurrent(), name);
            }

            pTexture->name[0] = '#';
        }

        return pTexture;
    }

    return pFound;
}

void CVehicleModelInfo::UseCommonVehicleTexDicationary()
{
    gDefaultFindCB = RwTextureGetFindCallBack();
    RwTextureSetFindCallBack(FindTextureCB);
}

void CVehicleModelInfo::StopUsingCommonVehicleTexDicationary()
{
    RwTextureSetFindCallBack(gDefaultFindCB);
    gDefaultFindCB = NULL;
}

CVehicleModelInfo::CVehicleModelInfo()
{
    m_pStructure = NULL;
    m_numPossibleColours = 0;
    m_animFileIndex = (char *)-1;
    m_flags = 0;

    for (int32 i = 0; i < VEH_UPGRADE_MAX; i++)
        m_upgradeModels[i] = -1;

    for (int32 i = 0; i < 4; i++)
        m_remaps[i] = -1;
}

void CVehicleModelInfo::Init()
{
    CClumpModelInfo::Init();
    m_vehicleType = -1;
    m_wheelId = -1;
    m_steerAngle = 999.99f;
}

uint8 CVehicleModelInfo::GetModelType()
{
    return MI_TYPE_VEHICLE;
}

int32 CVehicleModelInfo::GetAnimFileIndex()
{
    return (int32)m_animFileIndex;
}

void CVehicleModelInfo::SetAnimFile(const char *pName)
{
    if (!_stricmp(pName, "null"))
    {
        m_animFileIndex = (char *)-1;
        return;
    }

    m_animFileIndex = new char[strlen(pName) + 1];
    strcpy(m_animFileIndex, pName);
}

void CVehicleModelInfo::ConvertAnimFileIndex()
{
    if (m_animFileIndex == (char *)-1)
        return;

    int32 index = CAnimManager::GetAnimationBlockIndex(m_animFileIndex);

    delete[] m_animFileIndex;
    m_animFileIndex = (char *)index;
}

void CVehicleModelInfo::SetClump(RpClump *pClump)
{
    m_pStructure = new CVehicleStructure;

    CClumpModelInfo::SetClump(pClump);
    SetAtomicRenderCallbacks();
    SetFrameIds(ms_vehicleDescs[m_vehicleType].pAssocArray);
    SetRenderPipelines();

    PreprocessHierarchy();

    ReduceMaterialsInVehicle();

    FindEditableMaterialList();

    SetCarCustomPlate();
}

// Matched (ch20, 2026-11-13) from a 9-byte draft that had the original's code with pClump's and pParentFrame's stack
// slots swapped. fr1's reading with the frame log (docs/decompiling.md#the-stack-frame): pClump has 5 references and
// pParentFrame needs 5 to stay ahead of it, with only 4 in the listing, so one was in code cl merged afterwards.
// FAKEMATCH (#2238): GetFrameFromId is called from two ifs, where Android has one test (and RpClumpGetFrame in each of
// its arms, which gives the count too, but the two copies get different scratch registers and don't merge: 212
// bytes). The frame is packed before cross-jumping, so the second arm's store is the fifth reference, and the two calls
// are merged into the one at 4c96b5 (docs/symptoms/2026-11-13-0710-code-cl-merges-*). The split isn't decided: bike
// alone and then the other two, or three arms, match too; `< boat` first is 5 bytes off.
RwObject *CVehicleModelInfo::CreateInstance()
{
    RpClump *pClump = (RpClump *)CClumpModelInfo::CreateInstance();

    if (m_pStructure->m_numXtraAtomics)
    {
        RwFrame *pParentFrame = NULL;

        if (m_vehicleType == VEHICLE_TYPE_BIKE || m_vehicleType == VEHICLE_TYPE_BMX)
            pParentFrame = CClumpModelInfo::GetFrameFromId(pClump, 1);
        else if (m_vehicleType < VEHICLE_TYPE_BOAT)
            pParentFrame = CClumpModelInfo::GetFrameFromId(pClump, 1);

        if (pParentFrame == NULL)
            pParentFrame = RpClumpGetFrame(pClump);

        int32 index = ChooseComponent();
        if (index != -1 && m_pStructure->m_pXtraAtomic[index])
        {
            RpAtomic *pAtomic = RpAtomicClone(m_pStructure->m_pXtraAtomic[index]);
            RwFrame *pFrame = RwFrameCreate();

            RwFrameTransform(pFrame, RwFrameGetMatrix(RpAtomicGetFrame(m_pStructure->m_pXtraAtomic[index])),
                             rwCOMBINEREPLACE);
            RpAtomicSetFrame(pAtomic, pFrame);

            RpClumpAddAtomic(pClump, pAtomic);

            RwFrameAddChild(pParentFrame, pFrame);
        }
        ms_compsUsed[0] = index;

        index = ChooseSecondComponent();
        if (index != -1 && m_pStructure->m_pXtraAtomic[index])
        {
            RpAtomic *pAtomic = RpAtomicClone(m_pStructure->m_pXtraAtomic[index]);
            RwFrame *pFrame = RwFrameCreate();

            RwFrameTransform(pFrame, RwFrameGetMatrix(RpAtomicGetFrame(m_pStructure->m_pXtraAtomic[index])),
                             rwCOMBINEREPLACE);
            RpAtomicSetFrame(pAtomic, pFrame);

            RpClumpAddAtomic(pClump, pAtomic);

            RwFrameAddChild(pParentFrame, pFrame);
        }
        ms_compsUsed[1] = index;
    }
    else
    {
        ms_compsUsed[0] = -1;
        ms_compsUsed[1] = -1;
    }

    RpClumpForAllAtomics(pClump, SetEnvironmentMapAtomicCB, (void *)0);

    return (RwObject *)pClump;
}

void CVehicleModelInfo::DisableEnvMap()
{
    if (m_pRwObject)
        RpClumpForAllAtomics((RpClump *)m_pRwObject, SetEnvironmentMapAtomicCB, (void *)0xffff);
}

void CVehicleModelInfo::SetEnvMapCoeff(float coeff)
{
    uint32 coeff1000 = floor(coeff * 1000.0f);

    if (m_pRwObject)
        RpClumpForAllAtomics((RpClump *)m_pRwObject, SetEnvMapCoeffAtomicCB, (void *)coeff1000);
}

void CVehicleModelInfo::DeleteRwObject()
{
    if (m_pStructure)
    {
        delete m_pStructure;
        m_pStructure = NULL;
    }

    CClumpModelInfo::DeleteRwObject();
}

RwFrame *CVehicleModelInfo::CollapseFramesCB(RwFrame *pFrame, void *pData)
{
    RwFrameForAllChildren(pFrame, CollapseFramesCB, pData);
    RwFrameForAllObjects(pFrame, MoveObjectsCB, pData);
    RwFrameDestroy(pFrame);

    return pFrame;
}

RwObject *CVehicleModelInfo::MoveObjectsCB(RwObject *pObj, void *pData)
{
    RpAtomicSetFrame((RpAtomic *)pObj, (RwFrame *)pData);

    return pObj;
}

RpAtomic *CVehicleModelInfo::HideDamagedAtomicCB(RpAtomic *pAtomic, void *pData)
{
    RwFrame *pFrame = RpAtomicGetFrame(pAtomic);

    if (strstr(GetFrameNodeName(pFrame), "_dam"))
    {
        rwObjectSetFlags(pAtomic, 0);
        CVisibilityPlugins::SetAtomicFlag(pAtomic, VEHICLE_ATOMIC_DAMAGED);
    }
    else if (strstr(GetFrameNodeName(pFrame), "_ok"))
        CVisibilityPlugins::SetAtomicFlag(pAtomic, VEHICLE_ATOMIC_OK);

    return pAtomic;
}

RpAtomic *CVehicleModelInfo::HideAllComponentsAtomicCB(RpAtomic *pAtomic, void *pData)
{
    if (CVisibilityPlugins::GetAtomicId(pAtomic) & (uint32)pData)
        rwObjectSetFlags(pAtomic, 0);
    else
        rwObjectSetFlags(pAtomic, rpATOMICRENDER);

    return pAtomic;
}

RpMaterial *CVehicleModelInfo::HasAlphaMaterialCB(RpMaterial *pMaterial, void *pData)
{
    if (RpMaterialGetColor(pMaterial)->alpha != 255)
    {
        *(bool *)pData = true;
        return NULL;
    }

    return pMaterial;
}

RpAtomic *CVehicleModelInfo::SetAtomicRendererCB(RpAtomic *pAtomic, void *pData)
{
    RwFrame *pFrame = RpAtomicGetFrame(pAtomic);
    const char *pName = GetFrameNodeName(pFrame);

    if (strstr(pName, "_vlo"))
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleReallyLowDetailCB);
    else
    {
        bool bAlpha = false;

        RpGeometryForAllMaterials(RpAtomicGetGeometry(pAtomic), HasAlphaMaterialCB, &bAlpha);

        if (bAlpha)
            CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleHiDetailAlphaCB);
        else if (!strncmp(pName, "windscreen", 10))
            CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleHiDetailAlphaCB);
        else
            CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleHiDetailCB);
    }

    HideDamagedAtomicCB(pAtomic, NULL);

    return pAtomic;
}

RpAtomic *CVehicleModelInfo::SetAtomicRendererCB_RealHeli(RpAtomic *pAtomic, void *pData)
{
    RwFrame *pFrame = RpAtomicGetFrame(pAtomic);
    const char *pName = GetFrameNodeName(pFrame);

    if (!strcmp(pName, "moving_rotor"))
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderHeliRotorAlphaCB);
    else if (!strcmp(pName, "moving_rotor2"))
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderHeliTailRotorAlphaCB);
    else if (strstr(pName, "_vlo"))
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleReallyLowDetailCB);
    else
    {
        bool bAlpha = false;

        RpGeometryForAllMaterials(RpAtomicGetGeometry(pAtomic), HasAlphaMaterialCB, &bAlpha);

        if (bAlpha)
            CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleHiDetailAlphaCB);
        else if (!strncmp(pName, "windscreen", 10))
            CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleHiDetailAlphaCB);
        else
            CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleHiDetailCB);
    }

    HideDamagedAtomicCB(pAtomic, NULL);

    return pAtomic;
}

RpAtomic *CVehicleModelInfo::SetAtomicRendererCB_BigVehicle(RpAtomic *pAtomic, void *pData)
{
    RwFrame *pFrame = RpAtomicGetFrame(pAtomic);
    const char *pName = GetFrameNodeName(pFrame);

    if (strstr(pName, "_vlo"))
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic,
                                                    CVisibilityPlugins::RenderVehicleReallyLowDetailCB_BigVehicle);
    else
    {
        bool bAlpha = false;

        RpGeometryForAllMaterials(RpAtomicGetGeometry(pAtomic), HasAlphaMaterialCB, &bAlpha);

        if (bAlpha)
            CVisibilityPlugins::SetAtomicRenderCallback(pAtomic,
                                                        CVisibilityPlugins::RenderVehicleHiDetailAlphaCB_BigVehicle);
        else
            CVisibilityPlugins::SetAtomicRenderCallback(pAtomic,
                                                        CVisibilityPlugins::RenderVehicleHiDetailCB_BigVehicle);
    }

    HideDamagedAtomicCB(pAtomic, NULL);

    return pAtomic;
}

RpAtomic *CVehicleModelInfo::SetAtomicRendererCB_Boat(RpAtomic *pAtomic, void *pData)
{
    RwFrame *pFrame = RpAtomicGetFrame(pAtomic);
    const char *pName = GetFrameNodeName(pFrame);
    bool bAlpha = false;

    RpGeometryForAllMaterials(RpAtomicGetGeometry(pAtomic), HasAlphaMaterialCB, &bAlpha);

    if (!strcmp(pName, "boat_hi"))
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleHiDetailCB_Boat);
    else if (strstr(pName, "_vlo"))
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleLoDetailCB_Boat);
    else if (bAlpha)
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleHiDetailAlphaCB_Boat);
    else
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderVehicleHiDetailCB_Boat);

    HideDamagedAtomicCB(pAtomic, NULL);

    return pAtomic;
}

RpAtomic *CVehicleModelInfo::SetAtomicRendererCB_Heli(RpAtomic *pAtomic, void *pData)
{
    RwFrame *pFrame = RpAtomicGetFrame(pAtomic);
    const char *pName = GetFrameNodeName(pFrame);

    if (!strncmp(pName, "toprotor", 8))
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderHeliRotorAlphaCB);
    else if (!strncmp(pName, "rearrotor", 9))
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderHeliTailRotorAlphaCB);
    else
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, NULL);

    return pAtomic;
}

RpAtomic *CVehicleModelInfo::SetAtomicRendererCB_Train(RpAtomic *pAtomic, void *pData)
{
    RwFrame *pFrame = RpAtomicGetFrame(pAtomic);
    const char *pName = GetFrameNodeName(pFrame);

    if (strstr(pName, "_vlo"))
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic,
                                                    CVisibilityPlugins::RenderVehicleReallyLowDetailCB_BigVehicle);
    else
    {
        bool bAlpha = false;

        RpGeometryForAllMaterials(RpAtomicGetGeometry(pAtomic), HasAlphaMaterialCB, &bAlpha);

        if (bAlpha)
            CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderTrainHiDetailAlphaCB);
        else
            CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderTrainHiDetailCB);
    }

    HideDamagedAtomicCB(pAtomic, NULL);

    return pAtomic;
}

void CVehicleModelInfo::SetAtomicRenderCallbacks()
{
    if (GetVehicleClass() == VEHICLE_TYPE_TRAIN)
        RpClumpForAllAtomics((RpClump *)m_pRwObject, SetAtomicRendererCB_Train, NULL);
    else if (GetVehicleClass() == VEHICLE_TYPE_FAKE_PLANE || GetVehicleClass() == VEHICLE_TYPE_PLANE)
        RpClumpForAllAtomics((RpClump *)m_pRwObject, SetAtomicRendererCB_BigVehicle, NULL);
    else if (GetVehicleClass() == VEHICLE_TYPE_BOAT)
        RpClumpForAllAtomics((RpClump *)m_pRwObject, SetAtomicRendererCB_Boat, m_pRwObject);
    else if (GetVehicleClass() == VEHICLE_TYPE_HELI)
        RpClumpForAllAtomics((RpClump *)m_pRwObject, SetAtomicRendererCB_RealHeli, m_pRwObject);
    else
        RpClumpForAllAtomics((RpClump *)m_pRwObject, SetAtomicRendererCB, m_pRwObject);
}

RwObject *CVehicleModelInfo::SetAtomicFlagCB(RwObject *pObj, void *pData)
{
    CVisibilityPlugins::SetAtomicFlag((RpAtomic *)pObj, (uint32)pData);

    return pObj;
}

RwObject *CVehicleModelInfo::ClearAtomicFlagCB(RwObject *pObj, void *pData)
{
    CVisibilityPlugins::ClearAtomicFlag((RpAtomic *)pObj, (uint32)pData);

    return pObj;
}

RwObject *GetOkAndDamagedAtomicCB(RwObject *pObj, void *pData)
{
    if (CVisibilityPlugins::GetAtomicId((RpAtomic *)pObj) & VEHICLE_ATOMIC_OK)
        ((RpAtomic **)pData)[0] = (RpAtomic *)pObj;
    else if (CVisibilityPlugins::GetAtomicId((RpAtomic *)pObj) & VEHICLE_ATOMIC_DAMAGED)
        ((RpAtomic **)pData)[1] = (RpAtomic *)pObj;

    return pObj;
}

void CVehicleModelInfo::SetVehicleComponentFlags(RwFrame *pFrame, uint32 flags)
{
    tHandlingData *pHandling = mod_HandlingManager.GetPointer(m_handlingId);

    if (flags & 0x1000)
        RwFrameForAllObjects(pFrame, SetAtomicFlagCB, (void *)VEHICLE_ATOMIC_FLAT);

    if (flags & 0x400000)
        RwFrameForAllObjects(pFrame, SetAtomicFlagCB, (void *)VEHICLE_ATOMIC_DONTCULL);

    if (flags & 0x40000)
        RwFrameForAllObjects(pFrame, SetAtomicFlagCB, (void *)VEHICLE_ATOMIC_UNIQUE_MATERIALS);

    if (flags & 0x80)
        RwFrameForAllObjects(pFrame, SetAtomicFlagCB, (void *)VEHICLE_ATOMIC_FRONT);
    else
    {
        if ((flags & 0x100) && ((pHandling->mFlags & MF_IS_VAN) || !(flags & (0x20 | 0x40))))
            RwFrameForAllObjects(pFrame, SetAtomicFlagCB, (void *)VEHICLE_ATOMIC_REAR);
        else if (flags & 0x20)
            RwFrameForAllObjects(pFrame, SetAtomicFlagCB, (void *)VEHICLE_ATOMIC_LEFT);
        else if (flags & 0x40)
            RwFrameForAllObjects(pFrame, SetAtomicFlagCB, (void *)VEHICLE_ATOMIC_RIGHT);
    }

    if ((flags & 0x8000) && ((pHandling->mFlags & MF_IS_HATCHBACK) || (flags & (0x2000 | 0x4000))))
        RwFrameForAllObjects(pFrame, SetAtomicFlagCB, (void *)VEHICLE_ATOMIC_TOP);

    if (flags & 0x2000)
        RwFrameForAllObjects(pFrame, SetAtomicFlagCB, (void *)VEHICLE_ATOMIC_REARDOOR);
    else if (flags & 0x4000)
        RwFrameForAllObjects(pFrame, SetAtomicFlagCB, (void *)VEHICLE_ATOMIC_FRONTDOOR);

    if (flags & 0x400)
        RwFrameForAllObjects(pFrame, SetAtomicFlagCB, (void *)VEHICLE_ATOMIC_ALPHA);
}

#ifdef NONMATCHING
// (c8e, 2026-11-17) Still 40 (9 masked); the masked read finds no misplaced statement (all 9 lines are the zero).
// #3012's label form on the 0x2 block (the 0x2 test copied into both arms of the doors test, the body shared through a
// label; seven shapes, `if (flags & 0x2) goto damageable; goto flags;` in each arm too): 44-45 (13-14 masked). The
// copies never merge: the no-doors path tests the flags dword it loaded for the 0x10 test (`test cl, 2`), the doors
// path reloads it after the inc. Split log (cam6's splithook): in the pass where tv884 takes esi, the zero's
// function-wide piece (weight 1, only esi free) is dropped and cut by kill points at the end of every block from the
// assoc test to the damageable test, so the assoc test's read is that piece's last (`test eax, eax`) and the arm's
// piece (to the wheel test, weight 0, free: ebp) is one reference short. A volatile zero-store probe right after the
// assoc test puts the zero in ebp from there to the wheel test (72/12), so the requirement is that nothing cuts the
// zero between the assoc test and the 0x2 arm, as in the original (`xor ebp, ebp` before the assoc compare).
// (s2, 2026-11-17) Still 40 (9 masked). Constant-first on each of the second loop's tests: no change, or 51-53 where
// `0 != (flags & 0x10)`/`& 0x2` keeps a dword load for the original's byte test. assoc or pAtomics at function scope
// (#2896): 59 and 65, slots only (9 masked). The second loop as a guarded do-while (#2973): no change. pFrame for the
// NULL test with one to three of the nine later uses through it (100 subsets, beyond solo94's singles): none below 40/9.
// 4dfe30's lever (a join's first statement written in each arm, merged back by cross-jumping): SetVehicleComponentFlags
// in both paths of the 0x2 test (84) or of both its tests (51) isn't merged back; the clone test nested, or the wheel
// test as `if (pParentWheelAtomic == NULL) continue;`: no change.
// (dec2, 2026-11-16) Masked read (every register one token, every [esp+n] one slot, relocated fields one address):
// 16 of 404 lines differ and no statement does. The first loop is the original's but for its slots. The four hunks
// are all the second loop's zero: the original's `xor ebp, ebp; cmp eax, ebp` at the assoc test (ours `test eax, eax`
// and `xor ebp, ebp` in the damageable arm), `cmp eax, ebp` for pParentCloneAtomic (ours `test`), and pParentWheelAtomic
// loaded into ebp, which the zero has left by then on the wheel path (ours ecx, and loaded again for the collapse arm).
// The logging compiler shows the function-wide zero (tv0, 35 refs) dropped in the first colour pass at prio -2, with ebp
// going to tv830 (prio 154), so what's left is that zero's priority, not a statement. libGTASA's rows put the collapse arm
// (1514-1516) after the clone arm (1487-1509), as here, then have no rows from 1517 to 1540, ahead of the clone-atomic
// test (1541). That's 24 lines Android doesn't compile, but PC's code has nothing more there either.
// (b4c, 2026-11-16) #2892's lever (an inlined parameter is a variable for copy propagation) doesn't admit the
// zero at the assoc test: `assoc.pObject` through a pass-through inline, as the compared value or a pFrame copy, or a
// NULL-test inline, all keep `test eax, eax` (the same code).
// (asm24, 2026-11-16) A greedy search over 284 volatile-read, KeepIt and dead-read probes: volatile reads of
// pParentWheelAtomic in the clone arm's first RpAtomicClone (27 masked) and in the collapse arm's
// SetAtomicRenderCallback (25), then of pParentCloneAtomic in the clone (22), the most it gets, with the bytes doubled
// (155 -> 310). With the first, the hunks left are still the first loop's slots, the second loop's zero (`test eax,
// eax` for the original's `xor ebp, ebp; cmp eax, ebp`) and pParentWheelAtomic reloaded for the collapse arm's push: the
// probe moves the sequence diff, not the requirement, so it locates nothing here.
// (asm13, 2026-11-16) frame-model.py `whatif` also gives the original's slots with two changes, pParentCloneAtomic one
// reference fewer and tv884 one more (1:-1,4:+1), and the frame is too small to be sorted (76 bytes), so it's the list
// order alone: pParentCloneAtomic has to come after tv557 and tv884 ahead of it. No liveness change can do it, as
// pParentCloneAtomic is packed second and makes its slot then.
// (asm4, 2026-11-15) KeepIt round the second loop's `assoc.pObject` test (as void * or RwFrame *) keeps no variable
// for the zero-compare admission: no change (40 masked); a volatile read of it is 54.
// (solo65, 2026-11-14) The DWARF has no vecPos: both arms inline CVector(const RwV3d &) on the store's line (1340,
// 1371), Android's `= CVector(pMatrix->pos)`. Written so, cl forwards the members straight into the store and drops
// the copy the original makes at [esp+48h]/[esp+50h] (count 40 -> 73), so the named vecPos stays, and why the
// original's temporary got a home is open. libGTASA keeps the same dead copy in both arms (vldr/ldr from pos, then
// stores to [sp+0x50..0x58] at Vector.h:23:42 before the real store), where r15c on `s->p[i] = CVector(m->pos);`
// with any of our ctor's forms stores nothing: so the original's temporary had a memory home under both compilers. The first difference is the frame: frame-model.py `original` has
// pParentWheelAtomic at -76 (as here), then pMatrix (the upgrade arm's) sharing -72 with tv884 (the second loop's
// offset copy), tv557 (the first loop's) at -68 and pParentCloneAtomic at -64; here pParentCloneAtomic (refs=4) is at
// -72 and pMatrix, tv557/tv884 follow. `whatif` gives the original's slots only with pParentCloneAtomic one reference
// fewer and pMatrix and tv884 one more each (1:-1,2:+1,4:+1), or pMatrix +2, tv557 +1, tv884 +2: no single statement
// of these does that. The original's line table writes the second loop's test `if(assoc.pObject == NULL)` (rows at
// columns 6 and 12, the same code) and the last test flag first (& at 43, then 69), as this has it.
// (dlocals, 2026-11-14) The DWARF's locals that this lacks, pAtomic1/pAtomic2 (1379-1380), are Android's LOD pair
// (m_pXtraAtomicLOD) in the extra-atomic arm, which PC's single-atomic arm doesn't have; nothing for the zero in ebp.
// (u45, 2026-11-13) Fourth pass's U5 on the second loop: the original zeroes ebp right after the FindFrameFromIdCB
// search and compares assoc.pObject with it (`cmp eax, ebp`), then stores pAtomics' NULLs and tests pAtomics[0] and
// pParentCloneAtomic against it; this zeroes ebp only in the damageable arm and tests with `test eax, eax`. pAtomics
// declared at the loop's top (NULLs stored in the arm), its NULLs as two statements, and `NULL == assoc.pObject` don't
// move it (155 bytes); the first difference is still the first loop's slots.
// (tri2, 2026-11-13) Triage, first difference by the stage that decides it: slots + source.
// pParentCloneAtomic/pFrame/pMatrix in other slots, then a pointer stepping difference (`add eax, 40h` against `lea
// edx, [eax+40h]`) [82/598]
// (swp, 2026-11-12) Also tried: gp3b's gen.py with every adjacent swap and every move of a statement within its block
// (up to 8 places), with its other generators: SetAtomicRenderCallback before the frame collapse is 70 against 71, but
// it reorders calls.
// (gp3c) statement generators (sink/hoist/tail/else/flip/swap/lone/probe 1-8, 3 greedy rounds): nothing below 71
// normalised
// The frame's right with the two vecPos, but the registers differ from the first position on, where the original keeps the
// frame in eax and the association in esi, and the rest follows from that
// (p2f) A parentheses search over assignments, comparisons, product terms and call arguments found nothing
// (ch25, 2026-11-13) Two forms read off the original's second loop, both unlike Android's text:
// - the wheel block is `if (!(flags & 0x10000)) { clone } else { collapse }` (ch23's arm swap): the original tests the
//   bit, jumps on it set (jne 4c92cf) and falls into the clone, with the collapse behind the clone's block, where
//   Android's `if (flags & 0x10000) { collapse } else { clone }` put the collapse first;
// - the last test is `(flags & 0x200000) && pParentCloneAtomic`: the original tests the flag (4c92f9) and then loads
//   and compares the atomic, where Android has the atomic first.
// What's left there: the original has the constant 0 in ebp from ahead of `assoc.pObject == NULL` (xor ebp, ebp at
// 4c9124; cmp eax, ebp) down to the wheel block, compares pParentCloneAtomic with it too, and then keeps
// pParentWheelAtomic in ebp across the collapse arm's calls (mov ebp, [esp+14h]; ... push ebp); here the zero starts
// at pAtomics' initialiser and pParentWheelAtomic is reloaded. Going through pAtomic (`pAtomic = pParentWheelAtomic;
// if (pAtomic)`) compiles to the same code as this.
// (ch27, 2026-11-13) The first loop is the original's (masked sequence diff 55 to 30 differing instructions, 69 to 42
// unmasked) with `pFrame = (RwFrame *)nameAssoc.pObject;` at the start of each of the three arms instead of once ahead
// of them: the original never stores pFrame (it uses the call's eax in the 0x8 and 0x20000 arms and copies it into esi
// in the extra-atomic arm, `push eax; mov esi, eax`), where one assignment ahead of the chain is one live range through
// all three arms that cl spills to [esp+1Ch]. Android assigns it once, ahead. Still the second loop's zero in ebp:
// a `gProbe = 0;` store ahead of the assoc test, after it or ahead of the wheel block leaves it where it is (stored as
// an immediate), as do `!assoc.pObject`, assoc declared after the first `continue`, pAtomics zeroed member by member
// and RpAtomicSetRenderCallBack written out.
// (solo94, 2026-11-14) By the zero-compare admission (docs/symptoms/2026-11-14-2300-*), the original's `xor ebp, ebp;
// cmp eax, ebp` after the FindFrameFromIdCB search means the compared value was a variable, which assoc.pObject (its
// address goes to the call) isn't. `pFrame = (RwFrame *)assoc.pObject; if (pFrame == NULL) continue;` alone is the
// same code (pFrame folded into the load), and with pFrame for one later use of assoc.pObject (each of the nine
// tried) or for all of them it stays `test eax, eax` (40 masked at best, 128 with all), so the second loop's text
// still has something this lacks; the DWARF has no local for it.
// (asm2, 2026-11-15) A dead second def reaching the second loop's NULL test (`pFrame = assoc.pObject` then `if (bDebug)
// pFrame = NULL;` or an empty for loop, or the same dead store into assoc.pObject): no change (40 masked).
// (lexblk, 2026-11-16) libGTASA's lexical blocks are this text's (nameAssoc, the upgrade arm's id/pMatrix/pParentFrame/
// parentId, both assocs, pAtomics, pExtraFrame/pExtraMatrix), except the extra-atomic arm's own `RpAtomic *pAtomic1`
// (and an unset pAtomic2, Android's LOD atomic). The arm's atomic in a block-local pAtomic1 in place of the
// function's pAtomic: no change (155 bytes). The DWARF has no vecPos in either arm (an inlined CVector(RwV3d) only),
// and Android's `= CVector(pMatrix->pos)` in both is 891 bytes.
// (arms, 2026-11-17) Still 40 (9 masked). Every statement after an if/else chain written into each arm (4 sites,
// generated): the 0x2 block in both arms of the doors test 69/40, SetVehicleComponentFlags in both 0x2 arms 84/57, the
// first loop's second assoc block in each name arm 222/79, the frame walk's destroy in both arms 86/15. cl keeps the
// copies that hold calls, and no loop-2 join is followed by a call-free statement that uses the zero.
void CVehicleModelInfo::PreprocessHierarchy()
{
    VehicleDesc *pVehicle = &ms_vehicleDescs[m_vehicleType];
    tHandlingData *pHandling = mod_HandlingManager.GetPointer(m_handlingId);
    int32 i;
    RwFrame *pFrame;
    RwMatrix *pMatrix;
    RpAtomic *pAtomic;
    RpAtomic *pParentWheelAtomic = NULL;
    RpAtomic *pParentCloneAtomic = NULL;

    m_numDoors = 0;

    for (i = 0; pVehicle->pAssocArray[i].pName != NULL; i++)
    {
        if (pVehicle->pAssocArray[i].flags & (0x8 | 0x200 | 0x20000))
        {
            RwObjectNameAssoc nameAssoc;

            nameAssoc.pObject = NULL;
            nameAssoc.pName = pVehicle->pAssocArray[i].pName;
            RwFrameForAllChildren(RpClumpGetFrame((RpClump *)m_pRwObject), FindFrameFromNameWithoutIdCB, &nameAssoc);
            if (nameAssoc.pObject)
            {
                if (pVehicle->pAssocArray[i].flags & 0x8)
                {
                    pFrame = (RwFrame *)nameAssoc.pObject;
                    pMatrix = RwFrameGetMatrix(pFrame);

                    CVector vecPos = pMatrix->pos;
                    m_pStructure->m_positions[pVehicle->pAssocArray[i].hierId] = vecPos;

                    pFrame = RwFrameGetParent(pFrame);
                    if (pFrame)
                    {
                        while (RwFrameGetParent(pFrame))
                        {
                            pMatrix = RwFrameGetMatrix(pFrame);
                            RwV3dTransformPoints(&m_pStructure->m_positions[pVehicle->pAssocArray[i].hierId],
                                                 &m_pStructure->m_positions[pVehicle->pAssocArray[i].hierId], 1,
                                                 pMatrix);
                            pFrame = RwFrameGetParent(pFrame);
                        }
                    }

                    RwFrameDestroy((RwFrame *)nameAssoc.pObject);
                }
                else if (pVehicle->pAssocArray[i].flags & 0x20000)
                {
                    pFrame = (RwFrame *)nameAssoc.pObject;
                    const int32 id = pVehicle->pAssocArray[i].hierId;
                    RwMatrix *pMatrix = RwFrameGetMatrix(pFrame);
                    RwFrame *pParentFrame = RwFrameGetParent(pFrame);
                    const int32 parentId = CVisibilityPlugins::GetFrameHierarchyId(pParentFrame);

                    CVector vecPos = pMatrix->pos;
                    m_pStructure->m_upgrades[id].posn = vecPos;
                    m_pStructure->m_upgrades[id].quat.Set(*pMatrix);
                    m_pStructure->m_upgrades[id].parentCompId = parentId;
                }
                else
                {
                    pFrame = (RwFrame *)nameAssoc.pObject;
                    pAtomic = (RpAtomic *)GetFirstObject(pFrame);

                    RpClumpRemoveAtomic((RpClump *)m_pRwObject, pAtomic);
                    RwFrameRemoveChild(pFrame);
                    SetVehicleComponentFlags(pFrame, pVehicle->pAssocArray[i].flags);

                    m_pStructure->m_pXtraAtomic[m_pStructure->m_numXtraAtomics++] = pAtomic;
                }
            }
        }

        if (pVehicle->pAssocArray[i].flags & (0x10000 | 0x100000))
        {
            RwObjectIdAssoc assoc;

            assoc.pObject = NULL;
            assoc.id = pVehicle->pAssocArray[i].hierId;
            RwFrameForAllChildren(RpClumpGetFrame((RpClump *)m_pRwObject), FindFrameFromIdCB, &assoc);
            pFrame = (RwFrame *)assoc.pObject;

            while (pFrame)
            {
                if (GetFirstObject(pFrame))
                {
                    if (pVehicle->pAssocArray[i].flags & 0x10000)
                        pParentWheelAtomic = (RpAtomic *)GetFirstObject(pFrame);
                    else
                        pParentCloneAtomic = (RpAtomic *)GetFirstObject(pFrame);
                    break;
                }

                pFrame = GetFirstChild(pFrame);
            }
        }
    }

    for (i = 0; pVehicle->pAssocArray[i].pName != NULL; i++)
    {
        RwObjectIdAssoc assoc;

        if (pVehicle->pAssocArray[i].flags & (0x8 | 0x200 | 0x20000))
            continue;

        assoc.pObject = NULL;
        assoc.id = pVehicle->pAssocArray[i].hierId;
        RwFrameForAllChildren(RpClumpGetFrame((RpClump *)m_pRwObject), FindFrameFromIdCB, &assoc);

        if (assoc.pObject == NULL)
            continue;

        if (pVehicle->pAssocArray[i].flags & 0x10)
            m_numDoors++;

        if (pVehicle->pAssocArray[i].flags & 0x2)
        {
            RpAtomic *pAtomics[2] = {NULL, NULL};

            RwFrameForAllChildren((RwFrame *)assoc.pObject, CollapseFramesCB, assoc.pObject);
            RwFrameUpdateObjects((RwFrame *)assoc.pObject);

            RwFrameForAllObjects((RwFrame *)assoc.pObject, GetOkAndDamagedAtomicCB, pAtomics);
            if (pAtomics[0] && pAtomics[1])
            {
                RpAtomicSetRenderCallBack(pAtomics[1], RpAtomicGetRenderCallBack(pAtomics[0]));

                m_pStructure->m_nFlagDamageModelsAvailable |= (1 << pVehicle->pAssocArray[i].hierId);
            }
        }

        SetVehicleComponentFlags((RwFrame *)assoc.pObject, pVehicle->pAssocArray[i].flags);

        if (pVehicle->pAssocArray[i].flags & (0x4 | 0x10000))
        {
            if (pParentWheelAtomic)
            {
                if (!(pVehicle->pAssocArray[i].flags & 0x10000))
                {
                    pAtomic = RpAtomicClone(pParentWheelAtomic);
                    RpAtomicSetFrame(pAtomic, (RwFrame *)assoc.pObject);
                    RpClumpAddAtomic((RpClump *)m_pRwObject, pAtomic);

                    CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderWheelAtomicCB);

                    if (pVehicle->pAssocArray[i].hierId != 2 && pVehicle->pAssocArray[i].hierId != 5 &&
                        (pHandling->mFlags & MF_DOUBLE_REAR_WHEELS))
                    {
                        pAtomic = RpAtomicClone(pParentWheelAtomic);
                        RwFrame *pExtraFrame = RwFrameCreate();
                        RpAtomicSetFrame(pAtomic, pExtraFrame);
                        RwFrameAddChild((RwFrame *)assoc.pObject, pExtraFrame);
                        RwMatrix *pExtraMatrix = RwFrameGetMatrix(pExtraFrame);
                        RwMatrixSetIdentityMacro(pExtraMatrix);
                        static float DOUBLE_WHEEL_POS_MULT = 1.15f;
                        pExtraMatrix->pos.x = -0.25f * DOUBLE_WHEEL_POS_MULT;

                        RpClumpAddAtomic((RpClump *)m_pRwObject, pAtomic);

                        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderWheelAtomicCB);
                    }
                }
                else
                {
                    RwFrameForAllChildren((RwFrame *)assoc.pObject, CollapseFramesCB, assoc.pObject);
                    RwFrameUpdateObjects((RwFrame *)assoc.pObject);
                    CVisibilityPlugins::SetAtomicRenderCallback(pParentWheelAtomic,
                                                                CVisibilityPlugins::RenderWheelAtomicCB);
                }
            }
        }
        else if ((pVehicle->pAssocArray[i].flags & 0x200000) && pParentCloneAtomic)
        {
            pAtomic = RpAtomicClone(pParentCloneAtomic);
            RpAtomicSetFrame(pAtomic, (RwFrame *)assoc.pObject);
            RpClumpAddAtomic((RpClump *)m_pRwObject, pAtomic);
            CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, CVisibilityPlugins::RenderWheelAtomicCB);
        }
    }
}
#endif

static int32 wheelIds[4] = {5, 7, 2, 4};

void CVehicleModelInfo::GetWheelPosn(int32 num, CVector &posn, bool bSkipTransforms)
{
    RwFrame *pFrame = CClumpModelInfo::GetFrameFromId((RpClump *)m_pRwObject, wheelIds[num]);

    if (m_vehicleType == VEHICLE_TYPE_PLANE && !bSkipTransforms)
    {
        RwMatrix *pNodeLTM = RwMatrixCreate();
        *pNodeLTM = *RwFrameGetMatrix(pFrame);

        for (pFrame = RwFrameGetParent(pFrame); pFrame; pFrame = RwFrameGetParent(pFrame))
            RwMatrixTransform(pNodeLTM, RwFrameGetMatrix(pFrame), rwCOMBINEPOSTCONCAT);

        posn = *(CVector *)&pNodeLTM->pos;

        RwMatrixDestroy(pNodeLTM);
    }
    else
    {
        RwMatrix *pMat = RwFrameGetMatrix(pFrame);
        posn.x = pMat->pos.x;
        posn.y = pMat->pos.y;
        posn.z = pMat->pos.z;
    }
}

bool CVehicleModelInfo::GetOriginalCompPosition(CVector &posn, int32 nId)
{
    RwFrame *pFrame = CClumpModelInfo::GetFrameFromId((RpClump *)m_pRwObject, nId);

    if (pFrame)
    {
        RwMatrix *pMat = RwFrameGetMatrix(pFrame);
        posn.x = pMat->pos.x;
        posn.y = pMat->pos.y;
        posn.z = pMat->pos.z;

        return true;
    }

    return false;
}

bool IsValidCompRule(int32 rule)
{
    switch (rule)
    {
    case 2:
        if (CWeather::OldWeatherType != WEATHER_RAINY_COUNTRYSIDE && CWeather::NewWeatherType != WEATHER_RAINY_COUNTRYSIDE &&
            CWeather::OldWeatherType != WEATHER_RAINY_SF && CWeather::NewWeatherType != WEATHER_RAINY_SF)
            return false;
    }

    return true;
}

int32 GetListOfComponentsNotUsedByRules(uint32 mask, int32 numComps, int32 *pArray)
{
    int32 value;
    int32 array[6] = {0, 1, 2, 3, 4, 5};
    int32 i;
    int32 count = 0;

    // the first rule's extras (and any extra at all for rule 4, any of the first five) are taken
    if (((mask >> 12) & 0xf) && IsValidCompRule((mask >> 12) & 0xf))
    {
        if (((mask >> 12) & 0xf) == 4)
            return 0;

        for (i = 0; i < 3; i++)
        {
            value = (mask >> (4 * i)) & 0xf;
            if (value != 15)
                array[value] = 15;
        }
    }

    // and the second rule's
    if ((mask >> 28) && IsValidCompRule(mask >> 28))
    {
        for (i = 0; i < 3; i++)
        {
            value = (mask >> (4 * i + 16)) & 0xf;
            if (value != 15)
                array[value] = 15;
        }
    }

    for (i = 0; i < numComps; i++)
    {
        if (array[i] != 15)
        {
            *pArray++ = i;
            count++;
        }
    }

    return count;
}

int32 CountCompsInRule(int32 comps)
{
    int32 count = 0;

    while (comps)
    {
        if ((comps & 0xf) != 15)
            count++;
        comps >>= 4;
    }

    return count;
}

int32 ChooseComponent(int32 rule, int32 comps)
{
    int32 numComps;
    int32 rnd;

    switch (rule)
    {
    case 1:
        numComps = CountCompsInRule(comps);
        rnd = CGeneral::GetRandomNumberInRange(0, numComps);
        return (comps >> (4 * rnd)) & 0xf;
    case 2:
        numComps = CountCompsInRule(comps);
        rnd = CGeneral::GetRandomNumberInRange(0, numComps);
        return (comps >> (4 * rnd)) & 0xf;
    case 3:
        numComps = CountCompsInRule(comps);
        rnd = CGeneral::GetRandomNumberInRange(-1, numComps);
        if (rnd == -1)
            return -1;
        return (comps >> (4 * rnd)) & 0xf;
    case 4:
        return CGeneral::GetRandomNumberInRange(0, 5);
    }

    return -1;
}

int32 CVehicleModelInfo::ChooseComponent()
{
    int32 compArray[6];
    int32 number;
    int32 index = -1;

    if (ms_compsToUse[0] != -2)
    {
        index = ms_compsToUse[0];
        ms_compsToUse[0] = -2;
        return index;
    }

    if (((m_compRules >> 12) & 0xf) && IsValidCompRule((m_compRules >> 12) & 0xf))
        index = ::ChooseComponent((m_compRules >> 12) & 0xf, m_compRules & 0xfff);
    else if (CGeneral::GetRandomNumberInRange(0, 3) < 2)
    {
        number = GetListOfComponentsNotUsedByRules(m_compRules, m_pStructure->m_numXtraAtomics, compArray);
        if (number)
            index = compArray[CGeneral::GetRandomNumberInRange(0, number)];
    }

    return index;
}

int32 CVehicleModelInfo::ChooseSecondComponent()
{
    int32 compArray[6];
    int32 number;
    int32 index = -1;

    if (ms_compsToUse[1] != -2)
    {
        index = ms_compsToUse[1];
        ms_compsToUse[1] = -2;
        return index;
    }

    if ((m_compRules >> 28) && IsValidCompRule(m_compRules >> 28))
        index = ::ChooseComponent(m_compRules >> 28, (m_compRules >> 16) & 0xfff);
    else if (((m_compRules >> 12) & 0xf) && IsValidCompRule((m_compRules >> 12) & 0xf) &&
             CGeneral::GetRandomNumberInRange(0, 3) < 2)
    {
        number = GetListOfComponentsNotUsedByRules(m_compRules, m_pStructure->m_numXtraAtomics, compArray);
        if (number)
            index = compArray[CGeneral::GetRandomNumberInRange(0, number)];
    }

    return index;
}

bool CVehicleModelInfo::IsUpgradeAvailable(VehicleUpgradePosn upgrade)
{
    return m_pStructure->m_upgrades[upgrade].parentCompId >= 0;
}

RpMaterial *CVehicleModelInfo::SetEditableMaterialsCB(RpMaterial *pMat, void *pData)
{
    uint32 **ppData = (uint32 **)pData;
    int32 index;
    uint32 matCol = *(uint32 *)RpMaterialGetColor(pMat) & 0xffffff;

    if (ms_pRemapTexture && RpMaterialGetTexture(pMat) && RpMaterialGetTexture(pMat)->name[0] == '#')
    {
        *(*ppData)++ = (uint32)&pMat->texture;
        *(*ppData)++ = (uint32)pMat->texture;
        pMat->texture = ms_pRemapTexture;
    }

    if (RpMaterialGetTexture(pMat) == ms_pLightsTexture)
    {
        index = -1;

        if (matCol == 0x00afff)
            index = 0;
        else if (matCol == 0xc8ff00)
            index = 1;
        else if (matCol == 0x00ffb9)
            index = 2;
        else if (matCol == 0x003cff)
            index = 3;

        *(*ppData)++ = (uint32)RpMaterialGetColor(pMat);
        *(*ppData)++ = *(uint32 *)RpMaterialGetColor(pMat);

        *(uint32 *)RpMaterialGetColor(pMat) |= 0xffffff;

        if (index != -1 && ms_lightsOn[index])
        {
            *(*ppData)++ = (uint32)&pMat->texture;
            *(*ppData)++ = (uint32)pMat->texture;
            *(*ppData)++ = (uint32)&pMat->surfaceProps;
            *(*ppData)++ = *(uint32 *)&pMat->surfaceProps;
            pMat->texture = ms_pLightsOnTexture;
            pMat->surfaceProps = gLightSurfProps;
        }
    }
    else
    {
        if (matCol == 0x00ff3c)
            index = ms_currentCol[0];
        else if (matCol == 0xaf00ff)
            index = ms_currentCol[1];
        else if (matCol == 0xffff00)
            index = ms_currentCol[2];
        else if (matCol == 0xff00ff)
            index = ms_currentCol[3];
        else
            return pMat;

        *(*ppData)++ = (uint32)RpMaterialGetColor(pMat);
        *(*ppData)++ = *(uint32 *)RpMaterialGetColor(pMat);
        RpMaterialGetColor(pMat)->red = ms_vehicleColourTable[index].red;
        RpMaterialGetColor(pMat)->green = ms_vehicleColourTable[index].green;
        RpMaterialGetColor(pMat)->blue = ms_vehicleColourTable[index].blue;
    }

    return pMat;
}

RpMaterial *RemoveWindowAlphaCB(RpMaterial *pMat, void *pData)
{
    uint32 **ppData = (uint32 **)pData;

    if (RpMaterialGetColor(pMat)->alpha < 255)
    {
        *(*ppData)++ = (uint32)RpMaterialGetColor(pMat);
        *(*ppData)++ = *(uint32 *)RpMaterialGetColor(pMat);
        *(uint32 *)RpMaterialGetColor(pMat) = 0;
    }

    return pMat;
}

RpAtomic *CVehicleModelInfo::SetEditableMaterialsCB(RpAtomic *pAtomic, void *pData)
{
    if (RpAtomicGetFlags(pAtomic) & rpATOMICRENDER)
    {
        if (CVisibilityPlugins::GetAtomicId(pAtomic) & VEHICLE_ATOMIC_DONTRENDERALPHA)
            RpGeometryForAllMaterials(RpAtomicGetGeometry(pAtomic), RemoveWindowAlphaCB, pData);

        RpGeometryForAllMaterials(RpAtomicGetGeometry(pAtomic), SetEditableMaterialsCB, pData);
    }

    return pAtomic;
}

static uint32 gStoredMaterials[512];

void CVehicleModelInfo::SetEditableMaterials(RpClump *pClump)
{
    uint32 *pData = gStoredMaterials;
    RpClumpForAllAtomics(pClump, SetEditableMaterialsCB, &pData);
    *pData = 0;
}

void CVehicleModelInfo::ResetEditableMaterials(RpClump *pClump)
{
    uint32 *pData = gStoredMaterials;

    while (*pData)
    {
        uint32 *pDest = (uint32 *)*pData++;
        *pDest = *pData++;
    }
}

void CVehicleModelInfo::FindEditableMaterialList()
{
    m_lastCol[0] = 255;
    m_lastCol[1] = 255;
    m_lastCol[2] = 255;
    m_lastCol[3] = 255;
}

void CVehicleModelInfo::SetVehicleColour(uint8 col1, uint8 col2, uint8 col3, uint8 col4)
{
    ms_currentCol[0] = col1;
    ms_currentCol[1] = col2;
    ms_currentCol[2] = col3;
    ms_currentCol[3] = col4;
    m_lastCol[0] = col1;
    m_lastCol[1] = col2;
    m_lastCol[2] = col3;
    m_lastCol[3] = col4;
}

void CVehicleModelInfo::ChooseVehicleColour(uint8 &col1, uint8 &col2, uint8 &col3, uint8 &col4, int32 inc)
{
    if (m_numPossibleColours == 0 || CCheat::IsCheatActive(CCheat::BLACKCARS_CHEAT))
    {
        col1 = 0;
        col2 = 0;
        col3 = 0;
        col4 = 0;
        return;
    }

    if (CCheat::IsCheatActive(CCheat::PINKCARS_CHEAT))
    {
        col1 = 126;
        col2 = 126;
        col3 = 126;
        col4 = 126;
        return;
    }

    m_lastColUsed = (m_lastColUsed + inc) % m_numPossibleColours;
    col1 = m_possibleColours[0][m_lastColUsed];
    col2 = m_possibleColours[1][m_lastColUsed];
    col3 = m_possibleColours[2][m_lastColUsed];
    col4 = m_possibleColours[3][m_lastColUsed];

    if (m_numPossibleColours <= 1)
        return;

    CVehicle *pPlayerVehicle = FindPlayerVehicle(-1, false);
    if (pPlayerVehicle && CModelInfo::GetModelInfo(pPlayerVehicle->GetModelIndex()) == this)
    {
        if (pPlayerVehicle->m_colour1 == col1 && pPlayerVehicle->m_colour2 == col2 &&
            pPlayerVehicle->m_colour3 == col3 && pPlayerVehicle->m_colour4 == col4)
        {
            m_lastColUsed = (m_lastColUsed + inc) % m_numPossibleColours;
            col1 = m_possibleColours[0][m_lastColUsed];
            col2 = m_possibleColours[1][m_lastColUsed];
            col3 = m_possibleColours[2][m_lastColUsed];
            col4 = m_possibleColours[3][m_lastColUsed];
        }
    }
}

int32 CVehicleModelInfo::GetNumRemaps()
{
    int32 count = 0;

    while (m_remaps[count] != -1 && count < 4)
        count++;

    return count;
}

void CVehicleModelInfo::AddRemap(int16 txdIndex)
{
    m_remaps[GetNumRemaps()] = txdIndex;
}

void CVehicleModelInfo::AddWheelUpgrade(int32 wheelClass, int32 model)
{
    ms_upgradeWheels[wheelClass][ms_numWheelUpgrades[wheelClass]] = model;
    ms_numWheelUpgrades[wheelClass]++;
}

int32 CVehicleModelInfo::GetNumWheelUpgrades(int32 wheelClass)
{
    return ms_numWheelUpgrades[wheelClass];
}

int32 CVehicleModelInfo::GetWheelUpgrade(int32 wheelClass, int32 index)
{
    return ms_upgradeWheels[wheelClass][index];
}

void CVehicleModelInfo::DeleteVehicleColourTextures()
{
}

void CVehicleModelInfo::LoadEnvironmentMaps()
{
    int32 slot = CTxdStore::FindTxdSlot("particle");

    CTxdStore::PushCurrentTxd();
    CTxdStore::SetCurrentTxd(slot);

    if (gpWhiteTexture == NULL)
    {
        gpWhiteTexture = RwTextureRead("white", NULL);
        gpWhiteTexture->name[0] = '@';
        *(uint8 *)&gpWhiteTexture->filterAddressing = rwFILTERLINEAR;
    }

    CTxdStore::PopCurrentTxd();
}

static RwFrame *pMatFxIdentityFrame;
static float fEnvMapCoefficient = 0.25f;
static bool unk_b4e6bc;

void CVehicleModelInfo::ShutdownEnvironmentMaps()
{
    unk_b4e6bc = false;

    RwTextureDestroy(gpWhiteTexture);
    gpWhiteTexture = NULL;

    if (pMatFxIdentityFrame)
        RwFrameDestroy(pMatFxIdentityFrame);
    pMatFxIdentityFrame = NULL;
}

RpMaterial *CVehicleModelInfo::GetMatFXEffectMaterialCB(RpMaterial *pMaterial, void *pData)
{
    if (RpMatFXMaterialGetEffects(pMaterial) != rpMATFXEFFECTNULL)
    {
        *(int32 *)pData = RpMatFXMaterialGetEffects(pMaterial);
        return NULL;
    }

    return pMaterial;
}

RpMaterial *CVehicleModelInfo::SetEnvironmentMapCB(RpMaterial *pMaterial, void *pData)
{
    if ((uint32)pData == 0xffff)
    {
        RpMatFXMaterialSetEffects(pMaterial, rpMATFXEFFECTNULL);
    }
    else if (RpMatFXMaterialGetEffects(pMaterial) == rpMATFXEFFECTENVMAP)
    {
        RpMatFXMaterialSetEnvMapFrame(pMaterial, pMatFxIdentityFrame);

        if (RpMaterialGetTexture(pMaterial) == NULL)
            RpMaterialSetTexture(pMaterial, gpWhiteTexture);

        RpMatFXMaterialSetEnvMapCoefficient(pMaterial, fEnvMapCoefficient);
    }

    return pMaterial;
}

RpMaterial *CVehicleModelInfo::SetEnvMapCoeffCB(RpMaterial *pMaterial, void *pData)
{
    if (RpMatFXMaterialGetEffects(pMaterial) == rpMATFXEFFECTENVMAP)
        RpMatFXMaterialSetEnvMapCoefficient(pMaterial, (uint32)pData / 1000.0f);

    return pMaterial;
}

RpAtomic *CVehicleModelInfo::SetRenderPipelinesCB(RpAtomic *pAtomic, void *pData)
{
    return pAtomic;
}

void CVehicleModelInfo::SetRenderPipelines()
{
    CCarFXRenderer::CustomCarPipeClumpSetup((RpClump *)m_pRwObject);

    if (pMatFxIdentityFrame == NULL)
    {
        RwV3d axis = {1.0f, 0.0f, 0.0f};

        pMatFxIdentityFrame = RwFrameCreate();
        RwMatrixRotate(RwFrameGetMatrix(pMatFxIdentityFrame), &axis, 60.0f, rwCOMBINEREPLACE);

        RwFrameUpdateObjects(pMatFxIdentityFrame);
        RwFrameGetLTM(pMatFxIdentityFrame);
    }
}

char *CVehicleModelInfo::GetCustomCarPlateText()
{
    if (tabCustomPlateText[0] == 0)
        return NULL;

    return tabCustomPlateText;
}

void CVehicleModelInfo::SetCustomCarPlateText(char *pText)
{
    if (pText)
        strncpy(tabCustomPlateText, pText, 8);
    else
        tabCustomPlateText[0] = 0;
}

// The else round everything after the boat test keeps that test's return 0, which the others jump back to, and the back
// seat's own test, written the positive way, keeps its own copy at the end
int32 CVehicleModelInfo::GetMaximumNumberOfPassengersFromNumberOfDoors(int32 model_index)
{
    UInt8 num_of_doors;
    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(model_index);

    int32 nHandlingIndex = pModelInfo->GetHandlingId();
    tHandlingData *pHandling = mod_HandlingManager.GetPointer(nHandlingIndex);

    if (pModelInfo->GetVehicleClass() == VEHICLE_TYPE_BOAT)
        return 0;
    else
    {
        if (pModelInfo->GetVehicleClass() == VEHICLE_TYPE_TRAILER)
            return 0;

        if (model_index == -1)
            num_of_doors = 3;
        else if (model_index == 407 || model_index == 508)
            num_of_doors = 2;
        else if (model_index == 425)
            num_of_doors = 1;
        else
            num_of_doors = pModelInfo->GetNumberOfDoors();

        if (num_of_doors == 0)
        {
            if (pModelInfo->GetVehicleClass() == VEHICLE_TYPE_BIKE || pModelInfo->GetVehicleClass() == VEHICLE_TYPE_BMX ||
                pModelInfo->GetVehicleClass() == VEHICLE_TYPE_QUADBIKE || (pHandling->mFlags & MF_TANDEM_SEATING))
            {
                CVector vecSeatPos = pModelInfo->GetBackSeatPosn();
                if (vecSeatPos.x != 0.0f || vecSeatPos.y != 0.0f || vecSeatPos.z != 0.0f)
                    return 1;
                return 0;
            }
            else if (model_index == 441 || model_index == 564)
                return 0;

            return 1;
        }

        if (pHandling->mFlags & MF_TANDEM_SEATING)
            return MAX(0, (num_of_doors - 2) / 2);

        if (model_index == 437 || model_index == 431)
            return 8;

        return num_of_doors - 1;
    }
}

// The material comparison, out of line at 4c8b00 and inlined into AddUniqueMaterialToList's loop: whatever it found, it
// returns false, as its out-of-line copy compares the texture, colour and pipeline, loads the specular term and gives
// false either way. So the search loop is left with no body (add ecx, 4; dec eax; jne) and every material is appended,
// as Android's comment on AddUniqueMaterialToList says
static bool sub_4C8B00(RpMaterial *pMaterial1, RpMaterial *pMaterial2)
{
    // Android's if has an empty body, which cl drops, comparison and all, before inlining. The original's last
    // compare ends in a bare `fnstsw ax`: its jump went only once the cross-jumper merged this `return false` into the
    // one below (`merge sunk` in the block log, after register allocation), so the test had a body that compiles the same
    if (pMaterial1->texture == pMaterial2->texture && *(uint32 *)&pMaterial1->color == *(uint32 *)&pMaterial2->color &&
        pMaterial1->pipeline == pMaterial2->pipeline &&
        pMaterial1->surfaceProps.specular == pMaterial2->surfaceProps.specular)
        return false;

    return false;
}

// Android's, which is void there; the out-of-line copy at 4c8b30 returns 0 (xor eax, eax) after the append
static int32 AddUniqueMaterialToList(RpMaterialList *pMatList, RpMaterial *pMat)
{
    for (int32 i = 0; i < pMatList->numMaterials; i++)
    {
        if (sub_4C8B00(pMatList->materials[i], pMat))
            return i;
    }

    _rpMaterialListAppendMaterial(pMatList, pMat);

    return 0;
}

// The early return is the original's: Android's if round the loop gives two copies of the return
static RpAtomic *UseReducedMaterialListCB(RpAtomic *pAtomic, void *pData)
{
    RpMaterialList *pMatList = (RpMaterialList *)pData;
    RpGeometry *pGeom = RpAtomicGetGeometry(pAtomic);
    RpMesh *pMesh = (RpMesh *)(pGeom->mesh + 1);

    if (CVisibilityPlugins::GetAtomicId(pAtomic) & VEHICLE_ATOMIC_UNIQUE_MATERIALS)
        return pAtomic;

    for (int32 i = 0; i < pGeom->mesh->numMeshes; i++)
    {
        RpMaterial *pMat = pMesh->material;
        AddUniqueMaterialToList(pMatList, pMat);
        pMesh++;
    }

    return pAtomic;
}

void CVehicleModelInfo::ReduceMaterialsInVehicle()
{
    RpClump *pClump = GetClump();
    RpMaterialList matList;

    CMemoryMgr::LockScratchPad();
    CMemoryMgr::InitScratchPad();

    matList.space = 20;
    matList.materials = (RpMaterial **)CMemoryMgr::Malloc(20 * sizeof(RpMaterial *), 0);
    matList.numMaterials = 0;

    uint32 startTime = CTimer::GetCurrentTimeInCycles();

    RpClumpForAllAtomics(pClump, UseReducedMaterialListCB, &matList);
    for (int32 i = 0; i < m_pStructure->m_numXtraAtomics; i++)
        UseReducedMaterialListCB(m_pStructure->m_pXtraAtomic[i], &matList);

    uint32 endTime = CTimer::GetCurrentTimeInCycles();
    uint32 cyclesPerMs = CTimer::GetCyclesPerMillisecond();

    _rpMaterialListDeinitialize(&matList);

    CMemoryMgr::ReleaseScratchPad();

    CVisibilityPlugins::ClearClumpForAllAtomicsFlag(pClump, VEHICLE_ATOMIC_UNIQUE_MATERIALS);
}

void CVehicleModelInfo::SetupLightFlags(CVehicle *pVehicle)
{
    ms_lightsOn[1] = pVehicle->m_bLightOnFR;
    ms_lightsOn[0] = pVehicle->m_bLightOnFL;
    ms_lightsOn[3] = pVehicle->m_bLightOnRR;
    ms_lightsOn[2] = pVehicle->m_bLightOnRL;
}

RpAtomic *CVehicleModelInfo::SetEnvironmentMapAtomicCB(RpAtomic *pAtomic, void *pData)
{
    RpGeometryForAllMaterials(RpAtomicGetGeometry(pAtomic), SetEnvironmentMapCB, pData);

    return pAtomic;
}

RpAtomic *CVehicleModelInfo::SetEnvMapCoeffAtomicCB(RpAtomic *pAtomic, void *pData)
{
    RpGeometryForAllMaterials(RpAtomicGetGeometry(pAtomic), SetEnvMapCoeffCB, pData);

    return pAtomic;
}

// Takes a txd's name and slot: a txd named after a vehicle with digits on the end is one of its remaps. LoadCdDirectory calls it.
void sub_4c9360(const char *pName, int32 txdIndex)
{
    char modelName[24];
    int32 length = strlen(pName);

    if (isdigit(pName[length - 1]))
    {
        int32 i = length - 2;

        while (isdigit(pName[i]))
            i--;

        i++;
        strncpy(modelName, pName, i);
        modelName[i] = 0;

        CBaseModelInfo *pModelInfo = CModelInfo::GetModelInfo(modelName, 400, 630);

        if (pModelInfo && pModelInfo->GetModelType() == MI_TYPE_VEHICLE)
            ((CVehicleModelInfo *)pModelInfo)->AddRemap(txdIndex);
    }
}

void CVehicleModelInfo::SetCarCustomPlate()
{
    pCustomPlateMaterial = NULL;
    SetCustomCarPlateText(NULL);
    SetCustomCarPlateDesign(0xff);

    char plateText[9] = "DEFAULT";
    CCustomCarPlateMgr::GeneratePlateText(plateText, 8);

    RpMaterial *pMaterial =
        CCustomCarPlateMgr::SetupClump((RpClump *)m_pRwObject, plateText, GetCustomCarPlateDesign());
    if (pMaterial)
        pCustomPlateMaterial = pMaterial;
}
