#include "Shadows.h"

#include <rwcore.h>

#include "RealTimeShadow.h"
#include "Sprite.h"
#include "pointlights.h"
#include "weather.h"
#include "../Collision/ColModel.h"
#include "../Collision/ColTriangle.h"
#include "../Collision/Collision.h"
#include "../Core/Camera.h"
#include "../Core/Fire.h"
#include "../Core/Physical.h"
#include "../Core/PtrList.h"
#include "../Core/TimeCycle.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Maths/Rect.h"
#include "../Core/player.h"
#include "../ModelInfo/BaseModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PlayerPed.h"
#include "../Vehicles/Vehicle.h"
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

float MAX_DISTANCE_PED_SHADOWS = 15.0f;

void CShadows::StoreShadowForPedObject(CEntity *pPed, float ShadowDisplacementX, float ShadowDisplacementY,
                                       float ShadowFrontX, float ShadowFrontY, float ShadowSideX, float ShadowSideY)
{
    // FAKEMATCH (#FM2): three unused locals, for the operand order of the distance's x term; the original has some
    // locals Android doesn't
    Int32 Unused1 = 0;
    Int32 Unused2 = 0;
    Int32 Unused3 = 0;
    CVector ShadowPos;
    ((CPed *)pPed)->GetBonePosition(ShadowPos, 0, false);
    float DistSqr = (ShadowPos.x - TheCamera.GetPosition().x) * (ShadowPos.x - TheCamera.GetPosition().x) +
                    (ShadowPos.y - TheCamera.GetPosition().y) * (ShadowPos.y - TheCamera.GetPosition().y);
    if (DistSqr < MAX_DISTANCE_PED_SHADOWS_SQR)
    {
        CEntity *pPlayer = FindPlayerPed(-1);
        bool bIsPlayer = pPlayer == pPed;
        // the original compares again here rather than testing bIsPlayer
        if (pPed == pPlayer || TheCamera.IsSphereVisible(pPed->GetPosition(), 2.0f))
        {
            float Dist = CMaths::Sqrt(DistSqr);
            Int16 ShadowStrength;
            if (Dist < MAX_DISTANCE_PED_SHADOWS * 0.5f)
                ShadowStrength = CTimeCycle::GetShadowStrength();
            else
                ShadowStrength = CTimeCycle::GetShadowStrength() *
                                 (1.0f - (Dist - MAX_DISTANCE_PED_SHADOWS * 0.5f) / (MAX_DISTANCE_PED_SHADOWS * 0.5f));

            ShadowPos.x += ShadowDisplacementX;
            ShadowPos.y += ShadowDisplacementY;

            StoreShadowToBeRendered(SHAD_TYPE_DARK, gpShadowPedTex, &ShadowPos, ShadowFrontX, ShadowFrontY, ShadowSideX,
                                    ShadowSideY, ShadowStrength, ShadowStrength, ShadowStrength, ShadowStrength, 4.0f,
                                    false, 1.0f, NULL, bIsPlayer);
        }
    }
}

#ifdef NONMATCHING
// 43 bytes from the original, all scheduling: one unused local at the top fixes the operand order of the distance's x
// term (as in StoreShadowForPedObject), and then the original still copies dir into the argument and works out
// ShadowPos.x -= ShadowDisplacementX * 2.5f before the stack is popped after CalcPedShadowValues, where this does it
// after. Moving the local, and writing the subtraction, the 2.5 product or dir another way changed nothing
void CShadows::StoreRealTimeShadow(CPhysical *pPhysical, float ShadowDisplacementX, float ShadowDisplacementY,
                                   float ShadowFrontX, float ShadowFrontY, float ShadowSideX, float ShadowSideY)
{
    CRealTimeShadow *pRealTimeShadow = pPhysical->m_pRealTimeShadow;
    if (pRealTimeShadow)
    {
        CVector ShadowPos = pPhysical->GetPosition();
        if (pPhysical->GetIsTypePed())
            ((CPed *)pPhysical)->GetBonePosition(ShadowPos, 0, false);

        float DistSqr = (ShadowPos.x - TheCamera.GetPosition().x) * (ShadowPos.x - TheCamera.GetPosition().x) +
                        (ShadowPos.y - TheCamera.GetPosition().y) * (ShadowPos.y - TheCamera.GetPosition().y);
        if (DistSqr < MAX_DISTANCE_PED_SHADOWS_SQR)
        {
            if (pPhysical == FindPlayerPed(-1) || TheCamera.IsSphereVisible(ShadowPos, 2.0f))
            {
                float Dist = CMaths::Sqrt(DistSqr);
                Int16 ShadowStrength;
                if (Dist < MAX_DISTANCE_PED_SHADOWS * 0.5f)
                {
                    ShadowStrength = CTimeCycle::GetShadowStrength();
                }
                else
                {
                    ShadowStrength = CTimeCycle::GetShadowStrength() *
                                     (1.0f - (Dist - MAX_DISTANCE_PED_SHADOWS * 0.5f) / (MAX_DISTANCE_PED_SHADOWS * 0.5f));
                }
                ShadowStrength = ShadowStrength * (pRealTimeShadow->m_fadeVal * 0.01f);

                RwTexture *pTexture = pRealTimeShadow->GetShadowRwTexture();

                RwRGBA borderColor = {0, 0, 0, 255};
                pRealTimeShadow->DrawBorderAroundTexture(borderColor);

                CVector sunVec = -CTimeCycle::m_VectorToSun[CTimeCycle::m_CurrentStoredValue];
                float azimuth = CMaths::ATan2(sunVec.x, sunVec.y) * (180.0f / PI);
                float elevation = CMaths::ATan2(sunVec.y, sunVec.z) * (180.0f / PI);
                RwFrame *pLightFrame = pRealTimeShadow->SetLightProperties(azimuth, -elevation, true);

                CVector dir(RwFrameGetMatrix(pLightFrame)->at);
                dir.Normalise();

                CalcPedShadowValues(dir, &ShadowFrontX, &ShadowFrontY, &ShadowSideX, &ShadowSideY,
                                    &ShadowDisplacementX, &ShadowDisplacementY);
                ShadowPos.x -= ShadowDisplacementX * 2.5f;
                ShadowPos.y -= ShadowDisplacementY * 2.5f;

                const float SHADOW_SCALE_FACTOR = 1.5f;
                StoreShadowToBeRendered(SHAD_TYPE_MASKCOLOR, pTexture, &ShadowPos, ShadowFrontX * SHADOW_SCALE_FACTOR,
                                        ShadowFrontY * SHADOW_SCALE_FACTOR, ShadowSideX * SHADOW_SCALE_FACTOR,
                                        ShadowSideY * SHADOW_SCALE_FACTOR, ShadowStrength, ShadowStrength,
                                        ShadowStrength, ShadowStrength, 4.0f, false, 1.0f, pRealTimeShadow, false);
            }
        }
    }
}
#endif

void CShadows::RenderExtraPlayerShadows()
{
    if (CTimeCycle::GetLightShadowStrength() == 0)
        return;

    CVehicle *pCar = FindPlayerVehicle(-1, false);
    if (!pCar || pCar->GetModelIndex() == 441 || pCar->GetVehicleAppearance() == APR_BIKE)
        return;
    if (pCar->GetBaseVehicleType() == VEHICLE_TYPE_BIKE || pCar->GetBaseVehicleType() == VEHICLE_TYPE_FAKE_PLANE ||
        pCar->GetBaseVehicleType() == VEHICLE_TYPE_BOAT)
        return;

    for (Int32 Light = 0; Light < CPointLights::NumLights; Light++)
    {
        if (CPointLights::aLights[Light].Type == 0 && CPointLights::aLights[Light].bCastsShadowFromPlayerCarAndPed)
        {
            if (CPointLights::aLights[Light].Red != 0.0f || CPointLights::aLights[Light].Green != 0.0f ||
                CPointLights::aLights[Light].Blue != 0.0f)
            {
                CVector Diff = CPointLights::aLights[Light].Coors - FindPlayerCoors(-1);
                const float Distance = Diff.Magnitude();
                if (Distance < CPointLights::aLights[Light].Range)
                {
                    Int16 Darkness;
                    if (Distance < CPointLights::aLights[Light].Range * 0.5f)
                        Darkness = 5 * CTimeCycle::GetLightShadowStrength() / 8;
                    else
                        Darkness = (1.0f - (Distance * 2.0f - CPointLights::aLights[Light].Range) /
                                               CPointLights::aLights[Light].Range) *
                                   (5 * CTimeCycle::GetLightShadowStrength() / 8);

                    Diff *= 1.0f / Distance;

                    CVector ShadowPos = FindPlayerVehicle(-1, false)->GetPosition();
                    ShadowPos.x -= Diff.x * 1.2f;
                    ShadowPos.y -= Diff.y * 1.2f;

                    const float ShadowLength =
                        pCar->GetColModel().GetBoundBoxMax().y - pCar->GetColModel().GetBoundBoxMin().y;
                    const float ShadowWidth =
                        pCar->GetColModel().GetBoundBoxMax().x - pCar->GetColModel().GetBoundBoxMin().x;

                    const float Displace = ShadowLength * 0.5f - pCar->GetColModel().GetBoundBoxMax().y;
                    ShadowPos.x -= Displace * pCar->GetMatrix().GetForward().x;
                    ShadowPos.y -= Displace * pCar->GetMatrix().GetForward().y;

                    if (pCar->GetMatrix().GetUp().z > 0.0f)
                    {
                        StoreShadowToBeRendered(SHAD_TYPE_DARK, gpShadowCarTex, &ShadowPos,
                                                (ShadowLength * 0.5f) * pCar->GetMatrix().GetForward().x,
                                                (ShadowLength * 0.5f) * pCar->GetMatrix().GetForward().y,
                                                (ShadowWidth * 0.5f) * pCar->GetMatrix().GetRight().x,
                                                (ShadowWidth * 0.5f) * pCar->GetMatrix().GetRight().y, Darkness, 0, 0, 0,
                                                4.5f, false, 1.0f, NULL, false);
                    }
                    else
                    {
                        StoreShadowToBeRendered(SHAD_TYPE_DARK, gpShadowCarTex, &ShadowPos,
                                                (ShadowLength * 0.5f) * pCar->GetMatrix().GetForward().x,
                                                (ShadowLength * 0.5f) * pCar->GetMatrix().GetForward().y,
                                                -(ShadowWidth * 0.5f) * pCar->GetMatrix().GetRight().x,
                                                -(ShadowWidth * 0.5f) * pCar->GetMatrix().GetRight().y, Darkness, 0, 0,
                                                0, 4.5f, false, 1.0f, NULL, false);
                    }
                }
            }
        }
    }
}

// PC has no skipDraw here: renderAdditive isn't read, and every shadow is drawn
void CShadows::RenderStaticShadows(bool renderAdditive)
{
    RenderBuffer::ClearRenderBuffer();

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);
    RwRenderStateSet((RwRenderState)30, (void *)0);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void *)rwFILTERLINEAR);

    for (Int32 C = 0; C < 48; C++)
        aStaticShadows[C].bRendered = false;

    for (Int32 C = 0; C < 48; C++)
    {
        if (!aStaticShadows[C].pFirstBunch || aStaticShadows[C].bRendered)
            continue;

        SetRenderModeForShadowType(aStaticShadows[C].Type);
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, RwTextureGetRaster(aStaticShadows[C].pTex));

        for (Int32 C2 = C; C2 < 48; C2++)
        {
            if (!aStaticShadows[C2].pFirstBunch || aStaticShadows[C].Type != aStaticShadows[C2].Type ||
                aStaticShadows[C].pTex != aStaticShadows[C2].pTex)
                continue;

            for (CPolyBunch *pBunch = aStaticShadows[C2].pFirstBunch; pBunch; pBunch = pBunch->pNext)
            {
                UInt8 r, g, b;
                AffectColourWithLighting(aStaticShadows[C2].Type, aStaticShadows[C2].lightingMult,
                                         aStaticShadows[C2].Red, aStaticShadows[C2].Green, aStaticShadows[C2].Blue, &r,
                                         &g, &b);

                RwImVertexIndex *pIndex;
                RwIm3DVertex *pVertex;
                RenderBuffer::StartStoring((pBunch->NumPoints - 2) * 3, pBunch->NumPoints, &pIndex, &pVertex);
                Int32 QuickAlpha = aStaticShadows[C2].Brightness * (1.0f - CWeather::Foggyness * 0.5f);

                for (Int32 i = 0; i < pBunch->NumPoints; i++)
                {
                    RwIm3DVertexSetRGBA(&pVertex[i], r, g, b, QuickAlpha);
                    RwIm3DVertexSetU(&pVertex[i], pBunch->nTextureX[i] * 0.005f);
                    RwIm3DVertexSetV(&pVertex[i], pBunch->nTextureY[i] * 0.005f);
                    RwIm3DVertexSetPos(&pVertex[i], pBunch->Coors[i].x, pBunch->Coors[i].y,
                                       pBunch->Coors[i].z + 0.06f);
                }
                for (Int32 i = 0; i < (pBunch->NumPoints - 2) * 3; i++)
                    pIndex[i] = ShadowIndexList[i];

                RenderBuffer::StopStoring();
            }
            aStaticShadows[C2].bRendered = true;
        }
        RenderBuffer::RenderStuffInBuffer();
    }

    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
}

void CShadows::CastShadowSectorList(CPtrList &list, float XMin, float YMin, float XMax, float YMax, CVector *pShadowPos,
                                    float ForwardX, float ForwardY, float SideX, float SideY, Int16 Brightness,
                                    UInt8 Red, UInt8 Green, UInt8 Blue, float ShadowDepth, float TextureScale,
                                    CPolyBunch **ppBunch, UInt8 *lightingMult, Int32 ShadowType)
{
    CPtrNode *pNode = list.GetHeadPtr();
    while (pNode)
    {
        CEntity *pEntity = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity->GetScanCode() != CWorld::GetCurrentScanCode())
        {
            pEntity->SetScanCode(CWorld::GetCurrentScanCode());
            if (pEntity->GetUsesCollision() && !pEntity->m_nFlags.bDontCastShadowsOn && pEntity->IsInCurrentArea() &&
                pEntity->GetMatrix().GetUp().z > 0.97f)
            {
                CRect BoundRect = pEntity->GetBoundRect();
                if (XMin < BoundRect.right && XMax > BoundRect.left && YMin < BoundRect.top && YMax > BoundRect.bottom)
                {
                    if (pShadowPos->z - ShadowDepth <
                            pEntity->GetPosition().z +
                                CModelInfo::GetModelInfo(pEntity->GetModelIndex())->GetColModel().GetBoundBoxMax().z &&
                        pEntity->GetPosition().z +
                                CModelInfo::GetModelInfo(pEntity->GetModelIndex())->GetColModel().GetBoundBoxMin().z <
                            pShadowPos->z)
                    {
                        CastShadowEntityXY(pEntity, XMin, YMin, XMax, YMax, pShadowPos, ForwardX, ForwardY, SideX,
                                           SideY, Brightness, Red, Green, Blue, ShadowDepth, TextureScale, ppBunch,
                                           lightingMult, ShadowType);
                    }
                }
            }
        }
    }
}

void CShadows::CastPlayerShadowSectorList(CPtrList &list, float XMin, float YMin, float XMax, float YMax,
                                          CVector *pShadowPos, float ForwardX, float ForwardY, float SideX, float SideY,
                                          Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue, float ShadowDepth,
                                          float TextureScale, CPolyBunch **ppBunch, UInt8 *lightingMult,
                                          Int32 ShadowType)
{
    CPtrNode *pNode = list.GetHeadPtr();
    while (pNode)
    {
        CEntity *pEntity = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity->GetScanCode() != CWorld::GetCurrentScanCode())
        {
            pEntity->SetScanCode(CWorld::GetCurrentScanCode());
            if (pEntity->GetUsesCollision() && pEntity->IsInCurrentArea() && pEntity->GetMatrix().GetUp().z > 0.97f)
            {
                CRect BoundRect = pEntity->GetBoundRect();
                if (XMin < BoundRect.right && XMax > BoundRect.left && YMin < BoundRect.top && YMax > BoundRect.bottom)
                {
                    if (pShadowPos->z - ShadowDepth <
                            pEntity->GetPosition().z +
                                CModelInfo::GetModelInfo(pEntity->GetModelIndex())->GetColModel().GetBoundBoxMax().z &&
                        pEntity->GetPosition().z +
                                CModelInfo::GetModelInfo(pEntity->GetModelIndex())->GetColModel().GetBoundBoxMin().z <
                            pShadowPos->z)
                    {
                        CastShadowEntityXY(pEntity, XMin, YMin, XMax, YMax, pShadowPos, ForwardX, ForwardY, SideX,
                                           SideY, Brightness, Red, Green, Blue, ShadowDepth, TextureScale, ppBunch,
                                           lightingMult, ShadowType);
                    }
                }
            }
        }
    }
}

void CShadows::CastRealTimeShadowSectorList(CPtrList &list, float XMin, float YMin, float XMax, float YMax,
                                            CVector *pShadowPos, float ForwardX, float ForwardY, float SideX,
                                            float SideY, Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue,
                                            float ShadowDepth, float TextureScale, CPolyBunch **ppBunch,
                                            CRealTimeShadow *pRealTimeShadow, UInt8 *lightingMult)
{
    CPtrNode *pNode = list.GetHeadPtr();
    while (pNode)
    {
        CEntity *pEntity = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity->GetScanCode() != CWorld::GetCurrentScanCode())
        {
            pEntity->SetScanCode(CWorld::GetCurrentScanCode());
            if (pEntity->GetUsesCollision() && !pEntity->m_nFlags.bDontCastShadowsOn && pEntity->IsInCurrentArea())
            {
                CRect BoundRect = pEntity->GetBoundRect();
                if (XMin < BoundRect.right && XMax > BoundRect.left && YMin < BoundRect.top && YMax > BoundRect.bottom)
                {
                    if (pShadowPos->z - ShadowDepth <
                            pEntity->GetPosition().z +
                                CModelInfo::GetModelInfo(pEntity->GetModelIndex())->GetColModel().GetBoundBoxMax().z &&
                        pEntity->GetPosition().z +
                                CModelInfo::GetModelInfo(pEntity->GetModelIndex())->GetColModel().GetBoundBoxMin().z <
                            pShadowPos->z)
                    {
                        CastShadowEntityXYZ(pEntity, pShadowPos, ForwardX, ForwardY, SideX, SideY, Brightness, Red,
                                            Green, Blue, ShadowDepth, TextureScale, ppBunch, pRealTimeShadow,
                                            lightingMult);
                    }
                }
            }
        }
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
