#include "Shadows.h"

#include <rwcore.h>

#include "Sprite.h"
#include "../Collision/ColTriangle.h"
#include "../Collision/Collision.h"
#include "../Core/Fire.h"
#include "../Core/Timer.h"
#include "../Pipes/CustomBuildingRenderer.h"
#include "../RwStuff/TxdStore.h"

RwTexture *gpShadowCarTex;
RwTexture *gpShadowPedTex;
RwTexture *gpShadowHeliTex;
RwTexture *gpShadowBikeTex;
RwTexture *gpShadowBaronTex;
RwTexture *gpShadowExplosionTex;
RwTexture *gpShadowHeadLightsTex;
RwTexture *gpShadowHeadLightsTex2;
RwTexture *gpBloodPoolTex;
RwTexture *gpHandManTex;
RwTexture *gpCrackedGlassTex;
RwTexture *gpPostShadowTex;

UInt16 CShadows::ShadowsStoredToBeRendered;
CStoredShadow CShadows::asShadowsStored[48];
CPolyBunch CShadows::aPolyBunches[360];
CStaticShadow CShadows::aStaticShadows[48];
CPolyBunch *CShadows::pEmptyBunchList;
CPermanentShadow CShadows::aPermanentShadows[48];

// static in Android; Init writes it at every offset, which a static can't be checked at
extern RwImVertexIndex ShadowIndexList[24];

void CShadows::Init()
{
    CTxdStore::PushCurrentTxd();
    CTxdStore::SetCurrentTxd(CTxdStore::FindTxdSlot("particle"));

    gpShadowCarTex = RwTextureRead("shad_car", NULL);
    gpShadowPedTex = RwTextureRead("shad_ped", NULL);
    gpShadowHeliTex = RwTextureRead("shad_heli", NULL);
    gpShadowBikeTex = RwTextureRead("shad_bike", NULL);
    gpShadowBaronTex = RwTextureRead("shad_rcbaron", NULL);
    gpShadowExplosionTex = RwTextureRead("shad_exp", NULL);
    gpShadowHeadLightsTex = RwTextureRead("headlight", NULL);
    gpShadowHeadLightsTex2 = RwTextureRead("headlight1", NULL);
    gpBloodPoolTex = RwTextureRead("bloodpool_64", NULL);
    gpHandManTex = RwTextureRead("handman", NULL);
    gpCrackedGlassTex = RwTextureRead("wincrack_32", NULL);
    gpPostShadowTex = RwTextureRead("lamp_shad_64", NULL);

    CTxdStore::PopCurrentTxd();

    // FAKEMATCH (#FM1): Android fills this in a loop of 8, which the original has unrolled into these stores; cl keeps
    // the loop, whether a for or a do-while, over Int32, Int16 or UInt16
    Int32 C;
    ShadowIndexList[0] = 0;
    ShadowIndexList[1] = 2;
    ShadowIndexList[2] = 1;
    ShadowIndexList[3] = 0;
    ShadowIndexList[4] = 3;
    ShadowIndexList[5] = 2;
    ShadowIndexList[6] = 0;
    ShadowIndexList[7] = 4;
    ShadowIndexList[8] = 3;
    ShadowIndexList[9] = 0;
    ShadowIndexList[10] = 5;
    ShadowIndexList[11] = 4;
    ShadowIndexList[12] = 0;
    ShadowIndexList[13] = 6;
    ShadowIndexList[14] = 5;
    ShadowIndexList[15] = 0;
    ShadowIndexList[16] = 7;
    ShadowIndexList[17] = 6;
    ShadowIndexList[18] = 0;
    ShadowIndexList[19] = 8;
    ShadowIndexList[20] = 7;
    ShadowIndexList[21] = 0;
    ShadowIndexList[22] = 9;
    ShadowIndexList[23] = 8;
    for (C = 0; C < 48; C++)
    {
        aStaticShadows[C].ID = 0;
        aStaticShadows[C].pFirstBunch = NULL;
    }

    pEmptyBunchList = &aPolyBunches[0];
    for (C = 0; C < 359; C++)
        aPolyBunches[C].pNext = &aPolyBunches[C + 1];
    aPolyBunches[359].pNext = NULL;

    for (C = 0; C < 48; C++)
        aPermanentShadows[C].Type = SHAD_TYPE_NONE;
}

void CShadows::Shutdown()
{
    RwTextureDestroy(gpShadowCarTex);
    RwTextureDestroy(gpShadowPedTex);
    RwTextureDestroy(gpShadowHeliTex);
    RwTextureDestroy(gpShadowBikeTex);
    RwTextureDestroy(gpShadowBaronTex);
    RwTextureDestroy(gpShadowExplosionTex);
    RwTextureDestroy(gpShadowHeadLightsTex);
    RwTextureDestroy(gpShadowHeadLightsTex2);
    RwTextureDestroy(gpBloodPoolTex);
    RwTextureDestroy(gpHandManTex);
    RwTextureDestroy(gpCrackedGlassTex);
    RwTextureDestroy(gpPostShadowTex);
}

void CShadows::AddPermanentShadow(UInt8 Type, RwTexture *pTexture, CVector *pCoors, float ForwardX, float ForwardY,
                                  float SideX, float SideY, Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue,
                                  float ShadowDepth, UInt32 Duration, float TextureScale)
{
    Int32 C;
    for (C = 0; C < 48; C++)
    {
        if (aPermanentShadows[C].Type == SHAD_TYPE_NONE)
            break;
    }

    if (C >= 48)
    {
        UInt32 OldestTime = 0xffffffff;
        for (Int32 C2 = 0; C2 < 48; C2++)
        {
            if (aPermanentShadows[C2].ForwardX * aPermanentShadows[C2].ForwardX +
                        aPermanentShadows[C2].ForwardY * aPermanentShadows[C2].ForwardY <
                    0.25f &&
                aPermanentShadows[C2].SideX * aPermanentShadows[C2].SideX +
                        aPermanentShadows[C2].SideY * aPermanentShadows[C2].SideY <
                    0.25f &&
                aPermanentShadows[C2].StartTime < OldestTime)
            {
                C = C2;
                OldestTime = aPermanentShadows[C2].StartTime;
            }
        }
    }

    if (C < 48)
    {
        aPermanentShadows[C].Type = Type;
        aPermanentShadows[C].pTex = pTexture;
        aPermanentShadows[C].Coors = *pCoors;
        aPermanentShadows[C].ForwardX = ForwardX;
        aPermanentShadows[C].ForwardY = ForwardY;
        aPermanentShadows[C].SideX = SideX;
        aPermanentShadows[C].SideY = SideY;
        aPermanentShadows[C].Brightness = Brightness;
        aPermanentShadows[C].Red = Red;
        aPermanentShadows[C].Green = Green;
        aPermanentShadows[C].Blue = Blue;
        aPermanentShadows[C].ShadowDepth = ShadowDepth;
        aPermanentShadows[C].Duration = Duration;
        aPermanentShadows[C].TextureScale = TextureScale;
        aPermanentShadows[C].StartTime = CTimer::m_snTimeInMilliseconds;
    }
}

void CShadows::StoreShadowToBeRendered(UInt8 Type, RwTexture *pTexture, CVector *pCoors, float ForwardX, float ForwardY,
                                       float SideX, float SideY, Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue,
                                       float ShadowDepth, bool OnWater, float TextureScale,
                                       CRealTimeShadow *pRealTimeShadow, bool bIsPlayer)
{
    if (ShadowsStoredToBeRendered >= 48)
        return;

    CStoredShadow *pStoredShadow = &asShadowsStored[ShadowsStoredToBeRendered];
    pStoredShadow->Type = Type;
    pStoredShadow->pTex = pTexture;
    pStoredShadow->Coors = *pCoors;
    pStoredShadow->ForwardX = ForwardX;
    pStoredShadow->ForwardY = ForwardY;
    pStoredShadow->SideX = SideX;
    pStoredShadow->SideY = SideY;
    pStoredShadow->Brightness = Brightness;
    pStoredShadow->Red = Red;
    pStoredShadow->Green = Green;
    pStoredShadow->Blue = Blue;
    pStoredShadow->ShadowDepth = ShadowDepth;
    pStoredShadow->bIsPlayer = bIsPlayer;
    pStoredShadow->OnWater = OnWater;
    pStoredShadow->TextureScale = TextureScale;
    pStoredShadow->pRealTimeShadow = pRealTimeShadow;
    ShadowsStoredToBeRendered++;
}

void CShadows::StoreShadowForTree(CEntity *pTree)
{
}

void CShadows::SetRenderModeForShadowType(UInt8 ShadowType)
{
    switch (ShadowType)
    {
    case SHAD_TYPE_DARK:
    case SHAD_TYPE_OIL:
    case SHAD_TYPE_OIL_BURNING:
    case SHAD_TYPE_OIL_DONE_BURNING:
    case SHAD_TYPE_SCRIPT_OIL:
        RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
        break;
    case SHAD_TYPE_ADDITIVE:
        RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDONE);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDONE);
        break;
    case SHAD_TYPE_MASKCOLOR:
        RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDZERO);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCCOLOR);
        break;
    }
}

void CShadows::RemoveOilInArea(float MinX, float MaxX, float MinY, float MaxY)
{
    for (Int32 C = 0; C < 48; C++)
    {
        if ((aPermanentShadows[C].Type == SHAD_TYPE_SCRIPT_OIL || aPermanentShadows[C].Type == SHAD_TYPE_OIL) &&
            aPermanentShadows[C].Coors.x > MinX && aPermanentShadows[C].Coors.x < MaxX &&
            aPermanentShadows[C].Coors.y > MinY && aPermanentShadows[C].Coors.y < MaxY)
        {
            aPermanentShadows[C].Type = SHAD_TYPE_NONE;
        }
    }
}

void CShadows::GunShotSetsOilOnFire(const CVector *pShotStart, const CVector *pShotEnd)
{
    float SmallestDist = 1.0f;
    Int32 NearestOilSlick = -1;
    CVector ShotStart = *pShotStart;
    CVector ShotEnd = *pShotEnd;

    ShotStart.z *= 0.27f;
    ShotEnd.z *= 0.27f;

    for (Int32 C = 0; C < 48; C++)
    {
        if (aPermanentShadows[C].Type == SHAD_TYPE_OIL || aPermanentShadows[C].Type == SHAD_TYPE_SCRIPT_OIL)
        {
            CVector OilCoors = aPermanentShadows[C].Coors;
            OilCoors.z *= 0.27f;
            float Dist = CCollision::DistToLine(&ShotStart, &ShotEnd, &OilCoors);
            if (Dist < SmallestDist)
            {
                SmallestDist = Dist;
                NearestOilSlick = C;
            }
        }
    }

    if (NearestOilSlick >= 0)
    {
        aPermanentShadows[NearestOilSlick].Type = SHAD_TYPE_OIL_BURNING;
        gFireManager.StartFire(aPermanentShadows[NearestOilSlick].Coors, 1.8f, false, NULL, 2000, 0, true);
    }
}

void CStaticShadow::Free()
{
    if (pFirstBunch)
    {
        CPolyBunch *pOldEmptyBunchList = CShadows::pEmptyBunchList;
        CShadows::pEmptyBunchList = pFirstBunch;
        CPolyBunch *pCurrentBunch = pFirstBunch;
        while (pCurrentBunch->pNext)
            pCurrentBunch = pCurrentBunch->pNext;
        pCurrentBunch->pNext = pOldEmptyBunchList;
    }
    pFirstBunch = NULL;
    ID = 0;
}

void CShadows::PrintDebugPoly(CVector *pVect1, CVector *pVect2, CVector *pVect3)
{
}

void CShadows::CalcPedShadowValues(CVector UnitVecToLight, float *pShadowFrontX, float *pShadowFrontY,
                                   float *pShadowSideX, float *pShadowSideY, float *pShadowDisplacementX,
                                   float *pShadowDisplacementY)
{
    *pShadowFrontX = -UnitVecToLight.x;
    *pShadowFrontY = -UnitVecToLight.y;
    float Length = CMaths::Sqrt(*pShadowFrontX * *pShadowFrontX + *pShadowFrontY * *pShadowFrontY);
    float Mult = (Length + 1.0f) / Length;
    *pShadowFrontX *= Mult;
    *pShadowFrontY *= Mult;
    *pShadowSideX = -UnitVecToLight.y / Length;
    *pShadowSideY = UnitVecToLight.x / Length;
    *pShadowDisplacementX = -UnitVecToLight.x;
    *pShadowDisplacementY = -UnitVecToLight.y;
    const float SHADOW_SCALE_FACTOR = 0.5f;
    *pShadowFrontX *= SHADOW_SCALE_FACTOR;
    *pShadowFrontY *= SHADOW_SCALE_FACTOR;
    *pShadowSideX *= SHADOW_SCALE_FACTOR;
    *pShadowSideY *= SHADOW_SCALE_FACTOR;
    *pShadowDisplacementX *= SHADOW_SCALE_FACTOR;
    *pShadowDisplacementY *= SHADOW_SCALE_FACTOR;
}

void CShadows::TidyUpShadows()
{
    for (Int32 C = 0; C < 48; C++)
        aPermanentShadows[C].Type = SHAD_TYPE_NONE;
}

Int32 RenderBuffer::IndicesToBeStored;
Int32 RenderBuffer::VerticesToBeStored;

void RenderBuffer::ClearRenderBuffer()
{
    TempBufferIndicesStored = 0;
    TempBufferVerticesStored = 0;
}

void RenderBuffer::StopStoring()
{
    for (Int32 C = TempBufferIndicesStored; C < TempBufferIndicesStored + IndicesToBeStored; C++)
        TempBufferRenderIndexList[C] += TempBufferVerticesStored;
    TempBufferIndicesStored += IndicesToBeStored;
    TempBufferVerticesStored += VerticesToBeStored;
}

void RenderBuffer::RenderStuffInBuffer()
{
    if (TempBufferVerticesStored)
    {
        if (RwIm3DTransform(TempVertexBuffer.m_3d, TempBufferVerticesStored, NULL, rwIM3D_VERTEXUV))
        {
            RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, TempBufferRenderIndexList, TempBufferIndicesStored);
            RwIm3DEnd();
        }
    }
    ClearRenderBuffer();
}

void CShadows::AffectColourWithLighting(UInt8 shadowType, UInt8 lightingMult, UInt8 origR, UInt8 origG, UInt8 origB,
                                        UInt8 *r, UInt8 *g, UInt8 *b)
{
    float colMult;
    if (shadowType == SHAD_TYPE_ADDITIVE)
        colMult = 1.0f;
    else
    {
        float dayNightLightingMult = 1.0f - cbrGetDayNightBalanceParam();
        dayNightLightingMult = dayNightLightingMult * 0.6f + 0.4f;
        float polyLightingMult = CColTriangle::CalculateLighting(lightingMult, 0.5f);
        polyLightingMult = polyLightingMult * 0.7f + 0.3f;
        colMult = CMaths::Min(dayNightLightingMult, polyLightingMult);
    }
    *r = origR * colMult;
    *g = origG * colMult;
    *b = origB * colMult;
}

void CShadows::StoreShadowToBeRendered(UInt8 Type, CVector *pCoors, float ForwardX, float ForwardY, float SideX,
                                       float SideY, Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue)
{
    switch (Type)
    {
    case 0:
        return;
    case 1:
        StoreShadowToBeRendered(SHAD_TYPE_DARK, gpShadowCarTex, pCoors, ForwardX, ForwardY, SideX, SideY, Brightness,
                                Red, Green, Blue, 15.0f, false, 1.0f, NULL, false);
        return;
    case 2:
        StoreShadowToBeRendered(SHAD_TYPE_DARK, gpShadowPedTex, pCoors, ForwardX, ForwardY, SideX, SideY, Brightness,
                                Red, Green, Blue, 15.0f, false, 1.0f, NULL, false);
        return;
    case 3:
        StoreShadowToBeRendered(SHAD_TYPE_ADDITIVE, gpShadowExplosionTex, pCoors, ForwardX, ForwardY, SideX, SideY,
                                Brightness, Red, Green, Blue, 15.0f, false, 1.0f, NULL, false);
        return;
    case 4:
        StoreShadowToBeRendered(SHAD_TYPE_DARK, gpShadowHeliTex, pCoors, ForwardX, ForwardY, SideX, SideY, Brightness,
                                Red, Green, Blue, 15.0f, false, 1.0f, NULL, false);
        return;
    case 5:
        StoreShadowToBeRendered(SHAD_TYPE_ADDITIVE, gpShadowHeadLightsTex, pCoors, ForwardX, ForwardY, SideX, SideY,
                                Brightness, Red, Green, Blue, 15.0f, false, 1.0f, NULL, false);
        return;
    case 6:
        StoreShadowToBeRendered(SHAD_TYPE_DARK, gpBloodPoolTex, pCoors, ForwardX, ForwardY, SideX, SideY, Brightness,
                                Red, Green, Blue, 15.0f, false, 1.0f, NULL, false);
        return;
    }
}

void CShadows::UpdateStaticShadows()
{
    for (Int32 C = 0; C < 48; C++)
    {
        if (aStaticShadows[C].pFirstBunch && !aStaticShadows[C].UpdatedThisFrame &&
            (!aStaticShadows[C].bFromTree || CTimer::m_snTimeInMilliseconds > aStaticShadows[C].TimeAdded + 5000))
        {
            aStaticShadows[C].Free();
        }
        aStaticShadows[C].UpdatedThisFrame = false;
    }
}

void RenderBuffer::StartStoring(Int32 IndicesWeNeed, Int32 VerticesWeNeed, RwImVertexIndex **ppIndex,
                                RwIm3DVertex **ppVertex)
{
    if (TempBufferIndicesStored + IndicesWeNeed >= 4096)
        RenderStuffInBuffer();
    if (TempBufferVerticesStored + VerticesWeNeed >= 2048)
        RenderStuffInBuffer();
    *ppIndex = &TempBufferRenderIndexList[TempBufferIndicesStored];
    *ppVertex = &TempVertexBuffer.m_3d[TempBufferVerticesStored];
    IndicesToBeStored = IndicesWeNeed;
    VerticesToBeStored = VerticesWeNeed;
}
