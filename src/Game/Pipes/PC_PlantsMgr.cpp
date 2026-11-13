#include "PC_PlantsMgr.h"
#include "PC_GrassRenderer.h"
#include "MBR/CustomBuildingDNPipeline.h"
#include "../Collision/ColBox.h"
#include "../Collision/ColModel.h"
#include "../Collision/ColSphere.h"
#include "../Collision/ColTriangle.h"
#include "../Collision/Collision.h"
#include "../Core/Entity.h"
#include "../Core/General.h"
#include "../Core/Placeable.h"
#include "../Core/Camera.h"
#include "../Core/PtrList.h"
#include "../Core/Sector.h"
#include "../Core/SurfaceTable.h"
#include "../Core/TimeCycle.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Effects/fx.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/AtomicModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Objects/ProcObjects.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/weather.h"
#include "../RwStuff/MemoryMgr.h"
#include "../RwStuff/TxdStore.h"
#include "../RwStuff/handy.h"
#include "../VU/CustomGrassPipe/PlantSurfPropMgr.h"
#include <stdio.h>

// Defined in Entity.cpp; which header declares it isn't in the DWARF
extern float WindTabel[16];

uint16 CPlantMgr::m_scanCode;
CRGBA CPlantMgr::m_AmbientColor(255, 255, 255, 255);
CPlantLocTri *CPlantMgr::m_UnusedLocTriListHead;
CPlantLocTri *CPlantMgr::m_CloseLocTriListHead[4];
CPlantLocTri CPlantMgr::m_LocTrisTab[256];
CPlantColEntEntry *CPlantMgr::m_UnusedColEntListHead;
CPlantColEntEntry *CPlantMgr::m_CloseColEntListHead;
CPlantColEntEntry CPlantMgr::m_ColEntCacheTab[40];
RwTexture *CPlantMgr::PC_PlantTextureTab0[4];
RwTexture *CPlantMgr::PC_PlantTextureTab1[4];
RwTexture *CPlantMgr::PC_PlantTextureTab2[4];
RwTexture *CPlantMgr::PC_PlantTextureTab3[4];
RwTexture **CPlantMgr::PC_PlantSlotTextureTab[4];
RpAtomic *CPlantMgr::PC_PlantModelsTab0[4];
RpAtomic *CPlantMgr::PC_PlantModelsTab1[4];
RpAtomic *CPlantMgr::PC_PlantModelsTab2[4];
RpAtomic *CPlantMgr::PC_PlantModelsTab3[4];
RpAtomic **CPlantMgr::PC_PlantModelSlotTab[4];

#define SAFE_DESTROY_ATOMIC(a) \
    if (a) \
    { \
        RwFrame *f = RpAtomicGetFrame(a); \
        if (f) \
        { \
            RpAtomicSetFrame(a, NULL); \
            RwFrameDestroy(f); \
        } \
        RpAtomicDestroy(a); \
        a = NULL; \
    }

#define SAFE_DESTROY_TEXTURE(t) \
    if (t) \
    { \
        RwTextureDestroy(t); \
        t = NULL; \
    }

CPlantMgr::CPlantMgr()
{
}

CPlantMgr::~CPlantMgr()
{
}

void CPlantMgr::Shutdown()
{
    UInt32 grassTxdId;

    {
        CPlantColEntEntry *pEntry = m_CloseColEntListHead;
        while (pEntry)
        {
            CPlantColEntEntry *pNextEntry = pEntry->m_pNextEntry;
            pEntry->ReleaseEntry();
            pEntry = pNextEntry;
        }
    }

    for (int32 i = 0; i < 4; i++)
    {
        SAFE_DESTROY_ATOMIC(PC_PlantModelsTab0[i]);
        SAFE_DESTROY_ATOMIC(PC_PlantModelsTab1[i]);
        SAFE_DESTROY_ATOMIC(PC_PlantModelsTab2[i]);
        SAFE_DESTROY_ATOMIC(PC_PlantModelsTab3[i]);
    }

    for (int32 i = 0; i < 4; i++)
    {
        SAFE_DESTROY_TEXTURE(PC_PlantTextureTab0[i]);
        SAFE_DESTROY_TEXTURE(PC_PlantTextureTab1[i]);
        SAFE_DESTROY_TEXTURE(PC_PlantTextureTab2[i]);
        SAFE_DESTROY_TEXTURE(PC_PlantTextureTab3[i]);
    }

    grassTxdId = CTxdStore::FindTxdSlot("grass_pc");
    if (grassTxdId != -1)
        CTxdStore::RemoveTxdSlot(grassTxdId);
}

bool8 CPlantMgr::PreUpdateOnceForNewCameraPos(const CVector &newCameraPos)
{
    float bending;

    AdvanceCurrentScanCode();
    CGrassRenderer::SetCurrentScanCode(GetCurrentScanCode());

    CGrassRenderer::SetGlobalCameraPos(newCameraPos);

    UpdateAmbientColor();

    bending = CalculateWindBending();
    CGrassRenderer::SetGlobalWindBending(bending);

    _ColEntityCache_Update(newCameraPos, false);

    _UpdateLocTris(newCameraPos, 0xFAFAFAFA);

    return true;
}

bool8 CPlantMgr::Update(const CVector &cameraPos)
{
    static uint8 nUpdateEntCache = 0;
    static uint8 nLocTriSkipCounter = 0;
    float bending;

    AdvanceCurrentScanCode();
    CGrassRenderer::SetCurrentScanCode(GetCurrentScanCode());

    CGrassRenderer::SetGlobalCameraPos(cameraPos);

    UpdateAmbientColor();

    bending = CalculateWindBending();
    CGrassRenderer::SetGlobalWindBending(bending);

    nUpdateEntCache++;
    if ((nUpdateEntCache & 31) == 0)
        _ColEntityCache_Update(cameraPos, false);
    else
        _ColEntityCache_Update(cameraPos, true);
    const int32 iTriProcessSkipMask = nLocTriSkipCounter++ & 7;
    _UpdateLocTris(cameraPos, iTriProcessSkipMask);

    return true;
}

void CPlantMgr::UpdateAmbientColor()
{
    uint16 ambientColorRed, ambientColorGreen, ambientColorBlue;
    CVector vecAmbientColor;

    vecAmbientColor.x = CTimeCycle::GetAmbientRed();
    vecAmbientColor.y = CTimeCycle::GetAmbientGreen();
    vecAmbientColor.z = CTimeCycle::GetAmbientBlue();
    vecAmbientColor *= 2.5f;

    // FAKEMATCH (#878): the original multiplies by -255.0f and subtracts that from 64, where Android adds 64 to x * 255.0f
    ambientColorRed = 64 - (uint16)(vecAmbientColor.x * -255.0f);
    ambientColorGreen = 64 - (uint16)(vecAmbientColor.y * -255.0f);
    ambientColorBlue = 64 - (uint16)(vecAmbientColor.z * -255.0f);

    if (ambientColorRed > 255)
        ambientColorRed = 255;
    if (ambientColorGreen > 255)
        ambientColorGreen = 255;
    if (ambientColorBlue > 255)
        ambientColorBlue = 255;

    m_AmbientColor.red = ambientColorRed;
    m_AmbientColor.green = ambientColorGreen;
    m_AmbientColor.blue = ambientColorBlue;
}

float CPlantMgr::CalculateWindBending()
{
    static uint32 RandomSeed = CGeneral::GetRandomNumber();

    if (CWeather::Wind < 0.5f)
    {
        if (CWeather::Wind < 0.2f)
            return CMaths::Sin((CTimer::GetTimeInMilliseconds() & 4095) * (6.28f / 4096.0f)) * 0.005f;

        return CMaths::Sin((CTimer::GetTimeInMilliseconds() & 4095) * (6.28f / 4096.0f)) * 0.008f;
    }

    uint32 TabelEntry65536 = (RandomSeed + CTimer::GetTimeInMilliseconds() * 8) & 0xFFFF;
    uint32 TabelEntry16 = (TabelEntry65536 >> 12) & 15;
    float Inter = (TabelEntry65536 & 4095) / 4096.0f;
    float WindValue = WindTabel[TabelEntry16] * (1.0f - Inter) + WindTabel[(TabelEntry16 + 1) & 15] * Inter + 1.0f;

    return WindValue * CWeather::Wind * 0.015f;
}

static bool _IsLocTriVisible(CPlantLocTri *pLocTri)
{
    float radius = pLocTri->m_SphereRadius;

    if (TheCamera.IsSphereVisible(pLocTri->m_Center, radius, &TheCamera.m_matInverse))
        return true;

    if (TheCamera.m_bMirrorActive && TheCamera.IsSphereVisible(pLocTri->m_Center, radius, &TheCamera.m_matMirrorInverse))
        return true;

    return false;
}

// The light is scaled by 255 in each term, which cl factors out: written as one product of the sum, it schedules the third
// colour's shr after the store of the second
void CPlantMgr::Render()
{
    if (g_fx.GetFxQuality() == 0)
        return;

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, (void *)0);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTION, (void *)rwALPHATESTFUNCTIONALWAYS);

    for (int32 slot = 0; slot < 4; slot++)
    {
        RwTexture **ppTextures = PC_PlantSlotTextureTab[slot];
        CPlantLocTri *pLocTri = m_CloseLocTriListHead[slot];
        int32 ePlantModelSet = 0;

        switch (slot)
        {
        case 0:
            ePlantModelSet = 0;
            break;
        case 1:
            ePlantModelSet = 1;
            break;
        case 2:
            ePlantModelSet = 2;
            break;
        case 3:
            ePlantModelSet = 3;
            break;
        }

        while (pLocTri)
        {
            if (pLocTri->m_createsPlants)
            {
                CPlantSurfProp *pSurfProp = CPlantSurfPropMgr::GetSurfProperties(pLocTri->m_nSurfaceType);

                for (int32 n = 0; n < 3; n++)
                {
                    CPlantSurfPropPlantData *pPlantData = &pSurfProp->m_PlantData[n];

                    if (_IsLocTriVisible(pLocTri) && pPlantData->m_nModelID != 0xFFFF)
                    {
                        float balance = CCustomBuildingDNPipeline::m_fDNBalanceParam;
                        PPTriPlant plant;

                        plant.V1 = pLocTri->m_V1;
                        plant.V2 = pLocTri->m_V2;
                        plant.V3 = pLocTri->m_V3;
                        plant.center = pLocTri->m_Center;
                        plant.model_id = pPlantData->m_nModelID;
                        plant.num_plants = (pLocTri->m_nMaxNumPlants[n] + 8) & 0xFFF8;
                        plant.scale.x = pPlantData->m_fScaleXY;
                        plant.scale.y = pPlantData->m_fScaleZ;
                        plant.texture_ptr = ppTextures[pPlantData->m_nTextureID];
                        plant.color = pPlantData->m_rgbaColor;

                        float lightDay = (pLocTri->m_nLighting & 0xF) / 30.0f;
                        float lightNight = (pLocTri->m_nLighting >> 4) / 30.0f;
                        uint8 light = lightDay * (1.0f - balance) * 255.0f + lightNight * balance * 255.0f;
                        plant.color.red = (uint32)plant.color.red * light >> 8;
                        plant.color.green = (uint32)plant.color.green * light >> 8;
                        plant.color.blue = (uint32)plant.color.blue * light >> 8;

                        plant.intensity = pPlantData->m_nIntensity;
                        plant.intensity_var = pPlantData->m_nIntensityVar;
                        plant.seed = pLocTri->m_Seed[n];
                        plant.scale_var_xy = pPlantData->m_fScaleVarXY;
                        plant.scale_var_z = pPlantData->m_fScaleVarZ;
                        plant.wind_bend_scale = pPlantData->m_fWindBendScale;
                        plant.wind_bend_var = pPlantData->m_fWindBendVar;

                        CGrassRenderer::AddTriPlant(&plant, ePlantModelSet);
                    }
                }
            }

            pLocTri = pLocTri->m_pNextTri;
        }

        CGrassRenderer::FlushTriPlantBuffer();
    }

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTION, (void *)rwALPHATESTFUNCTIONGREATEREQUAL);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, (void *)0);
}

static float _CalcDistanceSqrToEntity(CEntity *pEntity, const CVector &pos)
{
    CColModel *pColModel = &pEntity->GetColModel();
    CVector vecSphereCenter;

    pEntity->TransformIntoWorldSpace(vecSphereCenter, pColModel->GetBoundOffset());

    CVector distVec = pos - vecSphereCenter;

    const float colRadius = pColModel->GetBoundRadius();
    float colDist = distVec.Magnitude();

    if (colDist > colRadius)
        colDist -= colRadius;

    const float colDistSqr = colDist * colDist;

    return colDistSqr;
}

// The quick path in an if/else with the full update, rather than its own return, gives the original's four pushes
// ahead of the test of bQuickUpdate. _ColEntityCache_Add's shape decides the register the head is reloaded into after
// its inlined copy (see there).
bool8 CPlantMgr::_ColEntityCache_Update(const CVector &camPos, bool8 bQuickUpdate)
{
    if (bQuickUpdate)
    {
        CPlantColEntEntry *pEntry = m_CloseColEntListHead;
        while (pEntry)
        {
            CPlantColEntEntry *pNextEntry = pEntry->m_pNextEntry;
            if (!pEntry->m_pEntity)
                pEntry->ReleaseEntry();
            pEntry = pNextEntry;
        }
    }
    else
    {
        CPlantColEntEntry *pEntry = m_CloseColEntListHead;
        while (pEntry)
        {
            CPlantColEntEntry *pNextEntry = pEntry->m_pNextEntry;
            if (pEntry->m_pEntity)
            {
                float distSqr = _CalcDistanceSqrToEntity(pEntry->m_pEntity, camPos);
                if (distSqr > 340.0f * 340.0f || !pEntry->m_pEntity->IsInCurrentArea())
                    pEntry->ReleaseEntry();
            }
            else
            {
                pEntry->ReleaseEntry();
            }
            pEntry = pNextEntry;
        }

        if (!m_UnusedColEntListHead)
            return true;

        {
            CVector vecCentre = camPos;
            float Left = vecCentre.x - 340.0f;
            float Bottom = vecCentre.y - 340.0f;
            float Right = vecCentre.x + 340.0f;
            float Top = vecCentre.y + 340.0f;

            int32 nLeft = MAX((int32)CMaths::Floor(Left / 50.0f + 60.0f), 0);
            int32 nBottom = MAX((int32)CMaths::Floor(Bottom / 50.0f + 60.0f), 0);
            int32 nRight = MIN((int32)CMaths::Floor(Right / 50.0f + 60.0f), 119);
            int32 nTop = MIN((int32)CMaths::Floor(Top / 50.0f + 60.0f), 119);

            CWorld::AdvanceCurrentScanCode();

            for (int32 Y = nBottom; Y <= nTop; Y++)
            {
                for (int32 X = nLeft; X <= nRight; X++)
                {
                    CSector &Sector = CWorld::GetSector(X, Y);
                    CPtrList &List = Sector.GetOverlapBuildingPtrList();
                    CPtrNode *pNode = List.GetHeadPtr();

                    while (pNode)
                    {
                        CEntity *pEntity = (CEntity *)pNode->GetPtr();
                        pNode = pNode->GetNextPtr();

                        if (pEntity->m_nFlags.bIsProcObject)
                            continue;

                        if (pEntity->GetScanCode() == CWorld::GetCurrentScanCode())
                            continue;
                        pEntity->SetScanCode(CWorld::GetCurrentScanCode());

                        if (!pEntity->IsInCurrentArea())
                            continue;

                        CBaseModelInfo *pBaseModelInfo = CModelInfo::GetModelInfo(pEntity->GetModelIndex());

                        if (pBaseModelInfo->GetModelType() == MI_TYPE_ATOMIC &&
                            ((CAtomicModelInfo *)pBaseModelInfo)->GetIsPlantFriendly())
                        {
                            CPlantColEntEntry *pEntry = _ColEntityCache_FindInCache(pEntity);
                            if (!pEntry)
                            {
                                float distSqr = _CalcDistanceSqrToEntity(pEntity, camPos);
                                if (distSqr <= 340.0f * 340.0f)
                                {
                                    _ColEntityCache_Add(pEntity, false);
                                    if (!m_UnusedColEntListHead)
                                        return false;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    return true;
}

CPlantColEntEntry *CPlantMgr::_ColEntityCache_FindInCache(CEntity *pEntity)
{
    for (CPlantColEntEntry *pEntry = m_CloseColEntListHead; pEntry; pEntry = pEntry->m_pNextEntry)
    {
        if (pEntry->m_pEntity == pEntity)
            return pEntry;
    }

    return NULL;
}

CPlantColEntEntry *CPlantMgr::_ColEntityCache_Add(CEntity *pEntity, bool8 bCheckCacheFirst)
{
    CPlantColEntEntry *pEntry;

    if (bCheckCacheFirst)
    {
        pEntry = _ColEntityCache_FindInCache(pEntity);
        if (pEntry)
            return pEntry;
    }

    // the list head tested before it's taken (Android takes it first): the copy inlined into _ColEntityCache_Update
    // then reloads the head into eax afterwards, as the original does
    if (m_UnusedColEntListHead)
    {
        pEntry = m_UnusedColEntListHead;
        if (pEntry->AddEntry(pEntity))
            return pEntry;
    }

    return NULL;
}

void CPlantMgr::_ColEntityCache_Remove(CEntity *pEntity)
{
    CPlantColEntEntry *pEntry = _ColEntityCache_FindInCache(pEntity);
    if (pEntry)
        pEntry->ReleaseEntry();
}

// PC's takes the count from the entry, where Android's takes it from the collision data: the original loads
// pEntry->m_nNumTris into the register it then decrements for the calls
bool8 CPlantMgr::_ProcessEntryCollisionDataSections(CPlantColEntEntry *pEntry, const CVector &camPos,
                                                    int32 iTriProcessSkipMask)
{
    CEntity *pEntity = pEntry->m_pEntity;
    CColModel *pColModel = &pEntity->GetColModel();
    CCollisionData *pColData = pColModel->GetCollisionData();

    if (!pColData)
        return false;

    const int32 numEntryColTris = pEntry->m_nNumTris;
    if (pColData->m_nNoOfTriangles != numEntryColTris)
        return false;

    _ProcessEntryCollisionDataSections_RemoveLocTris(pEntry, camPos, iTriProcessSkipMask, 0, numEntryColTris - 1);

    if (pColData->m_useColModelSections)
    {
        const int32 numSections = pColData->GetNoOfColModelSections();
        for (int32 i = 0; i < numSections; i++)
        {
            const CColModelSection &section = pColData->GetColModelSection(i);
            CVector bb[2] = {section.bb.m_vecMin, section.bb.m_vecMax};
            CVector tBB[2];

            TransformPoints(tBB, 2, pEntity->GetMatrix(), bb);

            CSphere rangeCamSphere;
            CBox sectionBBox;
            sectionBBox.Set(tBB[0], tBB[1]);
            sectionBBox.Recalc();
            rangeCamSphere.Set(100.0f, camPos);

            if (CCollision::TestSphereBox(rangeCamSphere, sectionBBox))
                _ProcessEntryCollisionDataSections_AddLocTris(pEntry, camPos, iTriProcessSkipMask, section.startIndex,
                                                              section.endIndex);
        }
    }
    else
    {
        _ProcessEntryCollisionDataSections_AddLocTris(pEntry, camPos, iTriProcessSkipMask, 0, numEntryColTris - 1);
    }

    return true;
}

void CPlantMgr::_ProcessEntryCollisionDataSections_RemoveLocTris(CPlantColEntEntry *pEntry, const CVector &camPos,
                                                                 int32 iTriProcessSkipMask, int32 colStartIndex,
                                                                 int32 colEndIndex)
{
    CEntity *pEntity = pEntry->m_pEntity;
    CColModel *pColModel = &pEntity->GetColModel();

    for (int32 i = colStartIndex; i <= colEndIndex; i++)
    {
        {
            CPlantLocTri *pLocTri = pEntry->m_LocTriArray[i];
            if (pLocTri && pLocTri->m_createsObjects && !pLocTri->m_createdObjects)
            {
                if (g_procObjMan.ProcessTriangleAdded(pLocTri))
                    pLocTri->m_createdObjects = true;
            }
        }

        if (iTriProcessSkipMask != 0xFAFAFAFA)
        {
            if (iTriProcessSkipMask != (i & 7))
                continue;
        }

        CPlantLocTri *pLocTri = pEntry->m_LocTriArray[i];
        if (pLocTri)
        {
            const CVector colDistV1 = camPos - pLocTri->m_V1;
            const CVector colDistV2 = camPos - pLocTri->m_V2;
            const CVector colDistV3 = camPos - pLocTri->m_V3;
            const CVector colDistV4 = camPos - pLocTri->m_Center;

            const float colDistSqr1 = colDistV1.MagnitudeSqr();
            const float colDistSqr2 = colDistV2.MagnitudeSqr();
            const float colDistSqr3 = colDistV3.MagnitudeSqr();
            const float colDistSqr4 = colDistV4.MagnitudeSqr();

            const CVector colDistMV12 = (colDistV1 + colDistV2) * 0.5f;
            const CVector colDistMV23 = (colDistV2 + colDistV3) * 0.5f;
            const CVector colDistMV31 = (colDistV3 + colDistV1) * 0.5f;

            const float colDistSqr5 = colDistMV12.MagnitudeSqr();
            const float colDistSqr6 = colDistMV23.MagnitudeSqr();
            const float colDistSqr7 = colDistMV31.MagnitudeSqr();

            if (colDistSqr1 >= 100.0f * 100.0f && colDistSqr2 >= 100.0f * 100.0f && colDistSqr3 >= 100.0f * 100.0f &&
                colDistSqr4 >= 100.0f * 100.0f && colDistSqr5 >= 100.0f * 100.0f && colDistSqr6 >= 100.0f * 100.0f &&
                colDistSqr7 >= 100.0f * 100.0f)
            {
                pLocTri->Release();
                pEntry->m_LocTriArray[i] = NULL;
            }
        }
    }
}

void CPlantMgr::_ProcessEntryCollisionDataSections_AddLocTris(CPlantColEntEntry *pEntry, const CVector &camPos,
                                                              int32 iTriProcessSkipMask, int32 colStartIndex,
                                                              int32 colEndIndex)
{
    CEntity *pEntity = pEntry->m_pEntity;
    CColModel *pColModel = &pEntity->GetColModel();
    CCollisionData *pColData = pColModel->GetCollisionData();

    if (!pColData)
        return;

    for (int32 i = colStartIndex; i <= colEndIndex; i++)
    {
        if (iTriProcessSkipMask != 0xFAFAFAFA)
        {
            if (iTriProcessSkipMask != (i & 7))
                continue;
        }

        if (pEntry->m_LocTriArray[i])
            continue;

        if (!m_UnusedLocTriListHead)
            continue;

        CVector v[3];
        CVector tv[3];
        CColTriangle *pColTri = &pColData->m_pTriangleArray[i];

        pColData->GetTrianglePoint(v[0], pColTri->m_nIndex1);
        pColData->GetTrianglePoint(v[1], pColTri->m_nIndex2);
        pColData->GetTrianglePoint(v[2], pColTri->m_nIndex3);

        TransformPoints(tv, 3, pEntity->GetMatrix(), v);

        CVector colCenter = (tv[0] + tv[1] + tv[2]) * (1.0f / 3.0f);

        CVector colDistV1 = camPos - tv[0];
        CVector colDistV2 = camPos - tv[1];
        CVector colDistV3 = camPos - tv[2];
        CVector colDistV4 = camPos - colCenter;

        const float colDistSqr1 = colDistV1.MagnitudeSqr();
        const float colDistSqr2 = colDistV2.MagnitudeSqr();
        const float colDistSqr3 = colDistV3.MagnitudeSqr();
        const float colDistSqr4 = colDistV4.MagnitudeSqr();

        const CVector colDistMV12 = (colDistV1 + colDistV2) * 0.5f;
        const CVector colDistMV23 = (colDistV2 + colDistV3) * 0.5f;
        const CVector colDistMV31 = (colDistV3 + colDistV1) * 0.5f;

        const float colDistSqr5 = colDistMV12.MagnitudeSqr();
        const float colDistSqr6 = colDistMV23.MagnitudeSqr();
        const float colDistSqr7 = colDistMV31.MagnitudeSqr();

        if (colDistSqr1 < 100.0f * 100.0f || colDistSqr2 < 100.0f * 100.0f || colDistSqr3 < 100.0f * 100.0f ||
            colDistSqr4 < 100.0f * 100.0f || colDistSqr5 < 100.0f * 100.0f || colDistSqr6 < 100.0f * 100.0f ||
            colDistSqr7 < 100.0f * 100.0f)
        {
            bool8 createsPlants = g_surfaceInfos.CreatesPlants(pColTri->m_nSurfaceType);
            bool8 createsObjects = g_surfaceInfos.CreatesObjects(pColTri->m_nSurfaceType);

            if (createsPlants || createsObjects)
            {
                CPlantLocTri *pLocTri = m_UnusedLocTriListHead;
                if (pLocTri->Add(tv[0], tv[1], tv[2], pColTri->m_nSurfaceType, pColTri->m_nLighting, createsPlants,
                                 createsObjects))
                {
                    pEntry->m_LocTriArray[i] = pLocTri;

                    if (pLocTri->m_createsObjects)
                    {
                        if (g_procObjMan.ProcessTriangleAdded(pLocTri))
                        {
                            pLocTri->m_createdObjects = true;
                        }
                        else if (!pLocTri->m_createsPlants)
                        {
                            pLocTri->Release();
                            pEntry->m_LocTriArray[i] = NULL;
                        }
                    }
                }
            }
        }
    }
}

bool8 CPlantMgr::_UpdateLocTris(const CVector &camPos, int32 iTriProcessSkipMask)
{
    CPlantColEntEntry *pEntry = m_CloseColEntListHead;

    while (pEntry)
    {
        _ProcessEntryCollisionDataSections(pEntry, camPos, iTriProcessSkipMask);
        pEntry = pEntry->m_pNextEntry;
    }

    return true;
}

bool8 CPlantMgr::DbgRenderLocTris()
{
    return true;
}

bool8 CPlantMgr::DbgRenderCachedEntities(uint32 *pCountAll)
{
    return true;
}

bool8 CPlantMgr::DbgCountLocTrisAndPlants(uint32 groupID, uint32 *pCountLocTris, uint32 *pCountPlants)
{
    return true;
}

bool8 CPlantMgr::DbgCountCachedEntities(uint32 *pCountAll)
{
    return true;
}

CPlantLocTri *CPlantMgr::MoveLocTriToList(CPlantLocTri **ppCurrentList, CPlantLocTri **ppNewList, CPlantLocTri *pTri)
{
    if (!pTri->m_pPrevTri)
    {
        *ppCurrentList = pTri->m_pNextTri;
        if (*ppCurrentList)
            (*ppCurrentList)->m_pPrevTri = NULL;
    }
    else if (!pTri->m_pNextTri)
    {
        pTri->m_pPrevTri->m_pNextTri = NULL;
    }
    else
    {
        pTri->m_pNextTri->m_pPrevTri = pTri->m_pPrevTri;
        pTri->m_pPrevTri->m_pNextTri = pTri->m_pNextTri;
    }

    pTri->m_pNextTri = *ppNewList;
    pTri->m_pPrevTri = NULL;
    *ppNewList = pTri;

    if (pTri->m_pNextTri)
        pTri->m_pNextTri->m_pPrevTri = pTri;

    return pTri;
}

CPlantColEntEntry *CPlantMgr::MoveColEntToList(CPlantColEntEntry **ppCurrentList, CPlantColEntEntry **ppNewList,
                                               CPlantColEntEntry *pEntry)
{
    if (!pEntry->m_pPrevEntry)
    {
        *ppCurrentList = pEntry->m_pNextEntry;
        if (*ppCurrentList)
            (*ppCurrentList)->m_pPrevEntry = NULL;
    }
    else if (!pEntry->m_pNextEntry)
    {
        pEntry->m_pPrevEntry->m_pNextEntry = NULL;
    }
    else
    {
        pEntry->m_pNextEntry->m_pPrevEntry = pEntry->m_pPrevEntry;
        pEntry->m_pPrevEntry->m_pNextEntry = pEntry->m_pNextEntry;
    }

    pEntry->m_pNextEntry = *ppNewList;
    pEntry->m_pPrevEntry = NULL;
    *ppNewList = pEntry;

    if (pEntry->m_pNextEntry)
        pEntry->m_pNextEntry->m_pPrevEntry = pEntry;

    return pEntry;
}

bool8 CPlantMgr::SetPlantFriendlyFlagInAtomicMI(CAtomicModelInfo *pModelInfo)
{
    CColModel *pColModel = &pModelInfo->GetColModel();

    pModelInfo->SetIsPlantFriendly(false);

    CCollisionData *pColData = pColModel->GetCollisionData();
    if (!pColData)
        return false;

    int16 numTris = pColData->m_nNoOfTriangles;
    if (numTris == 0)
        return false;

    const int32 count = numTris;
    for (int32 i = 0; i < count; i++)
    {
        CColTriangle *pColTri = &pColData->m_pTriangleArray[i];

        if (g_surfaceInfos.CreatesPlants(pColTri->m_nSurfaceType))
        {
            pModelInfo->SetIsPlantFriendly(true);
            return true;
        }

        if (g_surfaceInfos.CreatesObjects(pColTri->m_nSurfaceType))
        {
            pModelInfo->SetIsPlantFriendly(true);
            return true;
        }
    }

    return false;
}

static float _CalcLocTriArea(CPlantLocTri *pLocTri)
{
    CVector V1 = pLocTri->m_V2 - pLocTri->m_V1;
    CVector V2 = pLocTri->m_V3 - pLocTri->m_V1;
    CVector c = CrossProduct(V1, V2);
    float area2 = c.Magnitude();
    return area2 * 0.5f;
}

CPlantLocTri *CPlantLocTri::Add(const RwV3d &v1, const RwV3d &v2, const RwV3d &v3, uint8 nSurfaceType, uint8 nLighting,
                                bool8 createsPlants, bool8 createsObjects)
{
    m_V1 = v1;
    m_V2 = v2;
    m_V3 = v3;
    m_nSurfaceType = nSurfaceType;
    m_nLighting = nLighting;
    m_createsPlants = createsPlants;
    m_createsObjects = createsObjects;
    m_createdObjects = false;

    const float _1_3 = 1.0f / 3.0f;
    m_Center = CVector(v1) + CVector(v2) + CVector(v3);
    m_Center *= _1_3;

    CVector vecSphRadius = m_Center - m_V1;
    m_SphereRadius = vecSphRadius.Magnitude() * 1.75f;

    if (m_createsObjects && !m_createsPlants)
    {
        CPlantMgr::MoveLocTriToList(&CPlantMgr::m_UnusedLocTriListHead, &CPlantMgr::m_CloseLocTriListHead[3], this);
        return this;
    }

    CPlantSurfProp *pSurfProp = CPlantSurfPropMgr::GetSurfProperties(nSurfaceType);
    const float triArea = _CalcLocTriArea(this);

    const uint16 maxNumPlants0 = triArea * pSurfProp->m_PlantData[0].m_fDensity;
    const uint16 maxNumPlants1 = triArea * pSurfProp->m_PlantData[1].m_fDensity;
    const uint16 maxNumPlants2 = triArea * pSurfProp->m_PlantData[2].m_fDensity;

    if (maxNumPlants0 + maxNumPlants1 + maxNumPlants2 > 0)
    {
        m_Seed[0] = CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
        m_Seed[1] = CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
        m_Seed[2] = CGeneral::GetRandomNumberInRange(0.0f, 1.0f);

        m_nMaxNumPlants[0] = maxNumPlants0;
        m_nMaxNumPlants[1] = maxNumPlants1;
        m_nMaxNumPlants[2] = maxNumPlants2;

        const uint32 slotID = pSurfProp->m_nPlantSlotID;
        CPlantMgr::MoveLocTriToList(&CPlantMgr::m_UnusedLocTriListHead, &CPlantMgr::m_CloseLocTriListHead[slotID],
                                    this);
        return this;
    }

    if (m_createsObjects)
    {
        m_createsPlants = false;
        CPlantMgr::MoveLocTriToList(&CPlantMgr::m_UnusedLocTriListHead, &CPlantMgr::m_CloseLocTriListHead[3], this);
        return this;
    }

    return NULL;
}

void CPlantLocTri::Release()
{
    for (int32 n = 0; n < 3; n++)
        m_nMaxNumPlants[n] = 0;

    if (m_createdObjects)
        g_procObjMan.ProcessTriangleRemoved(this);

    if (m_createsObjects && !m_createsPlants)
    {
        CPlantMgr::MoveLocTriToList(&CPlantMgr::m_CloseLocTriListHead[3], &CPlantMgr::m_UnusedLocTriListHead, this);
        m_nSurfaceType = 0xFE;
    }
    else
    {
        CPlantSurfProp *pSurfProp = CPlantSurfPropMgr::GetSurfProperties(m_nSurfaceType);
        const uint32 slotID = pSurfProp->m_nPlantSlotID;
        CPlantMgr::MoveLocTriToList(&CPlantMgr::m_CloseLocTriListHead[slotID], &CPlantMgr::m_UnusedLocTriListHead,
                                    this);
        m_nSurfaceType = 0xFF;
    }

    m_createsPlants = false;
    m_createsObjects = false;
    m_createdObjects = false;
}

CPlantColEntEntry *CPlantColEntEntry::AddEntry(CEntity *pEntity)
{
    m_pEntity = pEntity;
    pEntity->RegisterReference(&m_pEntity);

    CColModel *pColModel = &pEntity->GetColModel();
    CCollisionData *pColData = pColModel->GetCollisionData();

    if (pColData)
    {
        if (pColData->m_nNoOfTriangles > 0)
        {
            const int32 numTris = pColData->m_nNoOfTriangles;
            m_nNumTris = numTris;
            m_LocTriArray = (CPlantLocTri **)CMemoryMgr::Malloc(numTris * sizeof(CPlantLocTri *), 0);

            for (int32 i = 0; i < numTris; i++)
                m_LocTriArray[i] = NULL;

            CPlantMgr::MoveColEntToList(&CPlantMgr::m_UnusedColEntListHead, &CPlantMgr::m_CloseColEntListHead, this);
            return this;
        }
    }

    return NULL;
}

void CPlantColEntEntry::ReleaseEntry()
{
    if (m_LocTriArray)
    {
        for (int32 i = 0; i < m_nNumTris; i++)
        {
            CPlantLocTri *pTri = m_LocTriArray[i];
            if (pTri)
                pTri->Release();
        }

        CMemoryMgr::Free(m_LocTriArray);
        m_LocTriArray = NULL;
        m_nNumTris = 0;
    }

    if (m_pEntity)
    {
        m_pEntity->CleanUpOldReference(&m_pEntity);
        m_pEntity = NULL;
    }

    CPlantMgr::MoveColEntToList(&CPlantMgr::m_CloseColEntListHead, &CPlantMgr::m_UnusedColEntListHead, this);
}

static RwTexture *tex_gras07Si;

static RpClump *ReadGrassClump(const char *pPath)
{
    RpClump *pClump = NULL;
    RwStream *pStream = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMREAD, pPath);

    if (pStream && RwStreamFindChunk(pStream, rwID_CLUMP, NULL, NULL))
        pClump = RpClumpStreamRead(pStream);

    RwStreamClose(pStream, NULL);

    return pClump;
}

static RwTexture *ReadGrassTexture(const char *pName, const char *pMask)
{
    RwTexture *pTexture = RwTextureRead(pName, pMask);
    RwTextureSetFilterMode(pTexture, rwFILTERLINEAR);
    RwTextureSetAddressing(pTexture, rwTEXTUREADDRESSWRAP);
    return pTexture;
}

static RpMaterial *setGrassMaterial(RpMaterial *pMaterial, void *pData)
{
    RwRGBA *pColor = (RwRGBA *)pData;
    pMaterial->color = *pColor;
    RpMaterialSetTexture(pMaterial, tex_gras07Si);
    return pMaterial;
}

static void setGrassMaterials(RpAtomic *pAtomic, RwRGBA color)
{
    RpGeometryForAllMaterials(RpAtomicGetGeometry(pAtomic), setGrassMaterial, &color);
}

// (tri, 2026-11-13) Triage, first difference by the stage that decides it: loop optimiser, before any logged stage:
// pNewTriangles is made the induction pointer (tv271) where the original walks pTriangles.
// (swp, 2026-11-12) Also tried: gp3b's gen.py with every adjacent swap and every move of a statement within its block
// (up to 8 places), with its other generators: nothing closer.
// (gp3a, 2026-11-12) Also tried: statement-level batch variants (adjacent swaps, sinks/hoists, tail-merge shapes,
// if/else arm swaps, call brackets per callee, accessor subsets, 1-7 valued-local probes): none closer.
// (al1, 2026-11-12) Not the allocator: both loops walk one pointer in esi (C2's tv271, prio 84, coloured third) and
// reach the other as walked + (other - walked) in edi. The original walks pTriangles, this walks pNewTriangles, so what
// differs is which pointer the loop optimiser makes the induction variable, before any register is given out.
// A draft, kept out of NONMATCHING's #ifdef as loadGrassModelSet calls it. 29 bytes differ, all in the triangles:
// the original loads pGeometry's into eax and walks it in the loop (esi), with the new geometry's at [esp + 14h], where this
// loads and walks the new geometry's. The counts and the texture coordinates in this order took it from 57 bytes. Tried
// (gc7): the two triangle locals the other way round, declared ahead of either earlier memcpy or between them, the
// triangle memcpy straight from the fields, the loop as pointers walked (one, the other or both), as pTriangles + i,
// through a material local or reading the fields, and 1 to 7 valued dead locals ahead of everything.
// Also tried (gc8): either triangle as a local pointer in the loop, either one post-incremented in its call, and
// either array read from its geometry in the loop.
static RpAtomic *copyAtomicGeometry(RpAtomic *pAtomic)
{
    RpGeometry *pGeometry = RpAtomicGetGeometry(pAtomic);

    if (RpGeometryGetFlags(pGeometry) & rpGEOMETRYPRELIT)
        return pAtomic;

    int32 numVertices = pGeometry->numVertices;
    int32 numTriangles = pGeometry->numTriangles;
    RpMorphTarget *pMorphTarget = pGeometry->morphTarget;

    RpGeometry *pNewGeometry = RpGeometryCreate(numVertices, numTriangles, rpGEOMETRYTRISTRIP | rpGEOMETRYTEXTURED | rpGEOMETRYPRELIT);
    RwTexCoords *pTexCoords = pGeometry->texCoords[0];
    RwTexCoords *pNewTexCoords = pNewGeometry->texCoords[0];

    memcpy(pNewGeometry->morphTarget->verts, pMorphTarget->verts, numVertices * sizeof(RwV3d));
    memcpy(pNewTexCoords, pTexCoords, numVertices * sizeof(RwTexCoords));

    RpTriangle *pTriangles = pGeometry->triangles;
    RpTriangle *pNewTriangles = pNewGeometry->triangles;
    memcpy(pNewTriangles, pTriangles, numTriangles * sizeof(RpTriangle));

    for (int32 i = 0; i < numTriangles; i++)
    {
        RpGeometryTriangleSetMaterial(pNewGeometry, &pNewTriangles[i],
                                      RpGeometryTriangleGetMaterial(pGeometry, &pTriangles[i]));
    }

    RpGeometryUnlock(pNewGeometry);
    pNewGeometry->flags |= rpGEOMETRYPOSITIONS;
    RpAtomicSetGeometry(pAtomic, pNewGeometry, rpATOMICSAMEBOUNDINGSPHERE);

    return pAtomic;
}

// The colour is a CRGBA by value: a parameter of a class with a destructor keeps cl from inlining this into
// loadGrassModelSet, which calls it as the original does (with an RwRGBA it inlines it)
static bool8 setGeometryPreLitLum(RpGeometry *pGeometry, CRGBA color)
{
    if (!(RpGeometryGetFlags(pGeometry) & rpGEOMETRYPRELIT))
        return false;

    RpGeometryLock(pGeometry, rpGEOMETRYLOCKALL);

    uint32 *pPreLit = (uint32 *)pGeometry->preLitLum;
    if (pPreLit)
    {
        int32 numVertices = pGeometry->numVertices;
        uint32 value = *(uint32 *)&color;
        for (int32 i = 0; i < numVertices; i++)
            pPreLit[i] = value;
    }

    RpGeometryUnlock(pGeometry);

    return true;
}

// CPlantMgr::Initialise passes ppAtomics and ppNames in ecx and eax. The geometry keeps its prelit colours (set to white
// here) and drops its normals and lighting, as the mask the original clears (0x30) says.
static bool8 loadGrassModelSet(RpAtomic **ppAtomics, const char **ppNames)
{
    char path[128];
    RwRGBA color = {0, 0, 0, 50};

    for (int32 i = 0; i < 4; i++)
    {
        sprintf(path, "models\\grass\\%s", ppNames[i]);

        RpClump *pClump = ReadGrassClump(path);
        RpAtomic *pAtomic = GetFirstAtomic(pClump);

        SetFilterModeOnAtomicsTextures(pAtomic, rwFILTERMIPLINEAR);
        copyAtomicGeometry(pAtomic);

        RpGeometry *pGeometry = RpAtomicGetGeometry(pAtomic);
        RpGeometryLock(pGeometry, rpGEOMETRYLOCKALL);
        RpGeometrySetFlags(pGeometry, (RpGeometryGetFlags(pGeometry) & ~(rpGEOMETRYNORMALS | rpGEOMETRYLIGHT)) | rpGEOMETRYMODULATEMATERIALCOLOR);
        RpGeometryUnlock(pGeometry);

        setGeometryPreLitLum(pGeometry, CRGBA(255, 255, 255, 255));

        setGrassMaterials(pAtomic, color);

        RpAtomic *pClone = RpAtomicClone(pAtomic);
        RpClumpDestroy(pClump);

        SetFilterModeOnAtomicsTextures(pClone, rwFILTERLINEAR);
        RpAtomicSetFrame(pClone, RwFrameCreate());

        ppAtomics[i] = pClone;
    }

    return true;
}

bool8 CPlantMgr::Initialise()
{
    if (!ReloadConfig())
        return false;

    CStreaming::MakeSpaceFor(0x8800);
    CStreaming::ImGonnaUseStreamingMemory();
    CTxdStore::PushCurrentTxd();

    int32 txdSlot = CTxdStore::FindTxdSlot("grass_pc");
    if (txdSlot == -1)
        txdSlot = CTxdStore::AddTxdSlot("grass_pc");

    CTxdStore::LoadTxd(txdSlot, "models\\grass\\plant1.txd");
    CTxdStore::AddRef(txdSlot);
    CTxdStore::SetCurrentTxd(txdSlot);

    PC_PlantTextureTab0[0] = ReadGrassTexture("txgrass0_0", NULL);
    PC_PlantTextureTab0[1] = ReadGrassTexture("txgrass0_1", NULL);
    PC_PlantTextureTab0[2] = ReadGrassTexture("txgrass0_2", NULL);
    PC_PlantTextureTab0[3] = ReadGrassTexture("txgrass0_3", NULL);
    PC_PlantTextureTab1[0] = ReadGrassTexture("txgrass1_0", NULL);
    PC_PlantTextureTab1[1] = ReadGrassTexture("txgrass1_1", NULL);
    PC_PlantTextureTab1[2] = ReadGrassTexture("txgrass1_2", NULL);
    PC_PlantTextureTab1[3] = ReadGrassTexture("txgrass1_3", NULL);
    tex_gras07Si = ReadGrassTexture("gras07Si", NULL);

    CTxdStore::PopCurrentTxd();
    CStreaming::IHaveUsedStreamingMemory();

    PC_PlantSlotTextureTab[0] = PC_PlantTextureTab0;
    PC_PlantSlotTextureTab[1] = PC_PlantTextureTab1;
    PC_PlantSlotTextureTab[2] = PC_PlantTextureTab0;
    PC_PlantSlotTextureTab[3] = PC_PlantTextureTab1;

    const char *grass0[4] = {"grass0_1.dff", "grass0_2.dff", "grass0_3.dff", "grass0_4.dff"};
    if (!loadGrassModelSet(PC_PlantModelsTab0, grass0))
        return false;

    const char *grass1[4] = {"grass1_1.dff", "grass1_2.dff", "grass1_3.dff", "grass1_4.dff"};
    if (!loadGrassModelSet(PC_PlantModelsTab1, grass1))
        return false;

    PC_PlantModelSlotTab[0] = PC_PlantModelsTab0;
    PC_PlantModelSlotTab[1] = PC_PlantModelsTab1;
    PC_PlantModelSlotTab[2] = PC_PlantModelsTab0;
    PC_PlantModelSlotTab[3] = PC_PlantModelsTab1;

    CGrassRenderer::SetPlantModelsTab(0, PC_PlantModelSlotTab[0]);
    CGrassRenderer::SetPlantModelsTab(1, PC_PlantModelSlotTab[0]);
    CGrassRenderer::SetPlantModelsTab(2, PC_PlantModelSlotTab[0]);
    CGrassRenderer::SetPlantModelsTab(3, PC_PlantModelSlotTab[0]);
    CGrassRenderer::SetCloseFarAlphaDist(3.0f, 60.0f);

    return true;
}
