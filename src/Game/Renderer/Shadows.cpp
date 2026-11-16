#include "Shadows.h"

#include <rwcore.h>

#include "RealTimeShadow.h"
#include "Sprite.h"
#include "pointlights.h"
#include "specialfx.h"
#include "weather.h"
#include "../Animation/CutsceneMgr.h"
#include "../Collision/ColModel.h"
#include "../Collision/ColSphere.h"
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
#include "../Maths/Vector2D.h"
#include "../Core/player.h"
#include "../ModelInfo/BaseModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PlayerPed.h"
#include "../Vehicles/Bike.h"
#include "../Vehicles/Vehicle.h"
#include "../Vehicles/WaterLevel.h"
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

    Int32 C;
    RwImVertexIndex *pIndex = ShadowIndexList;
    for (C = 0; C < 8; C++)
    {
        *pIndex++ = 0;
        *pIndex++ = C + 2;
        *pIndex++ = C + 1;
    }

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
        aPermanentShadows[C].StartTime = CTimer::GetTimeInMilliseconds();
    }
}

bool CShadows::StoreStaticShadow(UInt32 ID, UInt8 Type, RwTexture *pTexture, CVector *pCoors, float ForwardX,
                                 float ForwardY, float SideX, float SideY, Int16 Brightness, UInt8 Red, UInt8 Green,
                                 UInt8 Blue, float ShadowDepth, float TextureScale, float MaxDist, bool bFromTree,
                                 float Margin)
{
    Int16 ShadowNum;
    float DistSqr, Dist, ShadowStrength;

    DistSqr = (pCoors->x - TheCamera.GetPosition().x) * (pCoors->x - TheCamera.GetPosition().x) +
              (pCoors->y - TheCamera.GetPosition().y) * (pCoors->y - TheCamera.GetPosition().y);

    if (MaxDist * MaxDist > DistSqr || MaxDist == 0.0f)
    {
        if (MaxDist != 0.0f)
        {
            Dist = CMaths::Sqrt(DistSqr);
            if (!(Dist < MaxDist * 0.75f))
            {
                ShadowStrength = (1.0f - (Dist - MaxDist * 0.75f) * (4.0f / MaxDist));
                Brightness = Brightness * ShadowStrength;
                Red = Red * ShadowStrength;
                Green = Green * ShadowStrength;
                Blue = Blue * ShadowStrength;
            }
        }

        ShadowNum = 0;
        while (ShadowNum < 48 && (ID != aStaticShadows[ShadowNum].ID || aStaticShadows[ShadowNum].pFirstBunch == NULL))
        {
            ShadowNum++;
        }

        if (ShadowNum < 48)
        {
            if ((CMaths::Abs(pCoors->x - aStaticShadows[ShadowNum].Coors.x) < Margin &&
                 CMaths::Abs(pCoors->y - aStaticShadows[ShadowNum].Coors.y) < Margin) ||
                (CMaths::Abs(pCoors->x - aStaticShadows[ShadowNum].Coors.x) < 0.05f &&
                 CMaths::Abs(pCoors->y - aStaticShadows[ShadowNum].Coors.y) < 0.05f &&
                 CMaths::Abs(pCoors->z - aStaticShadows[ShadowNum].Coors.z) < 2.0f &&
                 ForwardX == aStaticShadows[ShadowNum].ForwardX && ForwardY == aStaticShadows[ShadowNum].ForwardY &&
                 SideX == aStaticShadows[ShadowNum].SideX && SideY == aStaticShadows[ShadowNum].SideY))
            {
                aStaticShadows[ShadowNum].UpdatedThisFrame = true;
                aStaticShadows[ShadowNum].Type = Type;
                aStaticShadows[ShadowNum].pTex = pTexture;
                aStaticShadows[ShadowNum].Brightness = Brightness;
                aStaticShadows[ShadowNum].Red = Red;
                aStaticShadows[ShadowNum].Green = Green;
                aStaticShadows[ShadowNum].Blue = Blue;
                aStaticShadows[ShadowNum].ShadowDepth = ShadowDepth;
                aStaticShadows[ShadowNum].TextureScale = TextureScale;
                aStaticShadows[ShadowNum].bFromTree = bFromTree;
                aStaticShadows[ShadowNum].TimeAdded = CTimer::GetTimeInMilliseconds();
                return true;
            }
            aStaticShadows[ShadowNum].Free();
        }
        else
        {
            ShadowNum = 0;
            while (ShadowNum < 48 && aStaticShadows[ShadowNum].pFirstBunch)
            {
                ShadowNum++;
            }
            if (ShadowNum == 48)
                return true;
        }

        {
            aStaticShadows[ShadowNum].ID = ID;
            aStaticShadows[ShadowNum].Type = Type;
            aStaticShadows[ShadowNum].pTex = pTexture;
            aStaticShadows[ShadowNum].Brightness = Brightness;
            aStaticShadows[ShadowNum].Red = Red;
            aStaticShadows[ShadowNum].Green = Green;
            aStaticShadows[ShadowNum].Blue = Blue;
            aStaticShadows[ShadowNum].ShadowDepth = ShadowDepth;
            aStaticShadows[ShadowNum].TextureScale = TextureScale;
            aStaticShadows[ShadowNum].Coors = *pCoors;
            aStaticShadows[ShadowNum].ForwardX = ForwardX;
            aStaticShadows[ShadowNum].ForwardY = ForwardY;
            aStaticShadows[ShadowNum].SideX = SideX;
            aStaticShadows[ShadowNum].SideY = SideY;
            aStaticShadows[ShadowNum].UpdatedThisFrame = true;
            aStaticShadows[ShadowNum].bFromTree = bFromTree;
            aStaticShadows[ShadowNum].TimeAdded = CTimer::GetTimeInMilliseconds();
            GeneratePolysForStaticShadow(ShadowNum);
            if (aStaticShadows[ShadowNum].pFirstBunch == NULL)
                return false;
        }
    }
    return true;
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

// at 70f9b0, filed under Sprite.cpp: true when the effects quality is at least 1 and the camera's raster has 32 bits
// or more. Its name is unknown
bool sub_70f9b0();

// PC starts with sub_70f9b0, has no realtime shadows for cars, fades the shadow its own way and has a model -2 that
// Android doesn't. The model indices' names aren't in the headers. It only matches with StoreStaticShadow's body
// earlier in the file
// Also tried (nr2): both parentheses searches (call arguments and product terms too) and 1-3 levels of
// parentheses at each site.
void CShadows::StoreShadowForVehicle(CVehicle *pVehicle, VEH_SHD_TYPE VehicleShadowType)
{
    if (sub_70f9b0())
        return;

    RwTexture *pShadowTexture = gpShadowCarTex;
    Int16 ShadowStrength = CTimeCycle::GetShadowStrength();

    if (ShadowStrength)
    {
        float ShadowDepth = 4.5f;
        CVector ShadowPos = pVehicle->GetPosition();
        CVector CamPos = TheCamera.GetPosition();

        float DistSqr =
            (ShadowPos.x - CamPos.x) * (ShadowPos.x - CamPos.x) + (ShadowPos.y - CamPos.y) * (ShadowPos.y - CamPos.y);
        if (CCutsceneMgr::IsCutsceneRunning())
            DistSqr /= TheCamera.LODDistMultiplier * TheCamera.LODDistMultiplier * 4.0f;

        float fMAX_SHADOW_DISTANCE;
        bool bDrawShadow = false;
        switch (VehicleShadowType)
        {
        case VEHICLE_SHADOW_PLANE:
        case VEHICLE_SHADOW_RCBARON:
            if (DistSqr < 144.0f * 144.0f)
                bDrawShadow = true;
            fMAX_SHADOW_DISTANCE = 144.0f;
            break;
        case VEHICLE_SHADOW_HUGEPLANE:
            if (DistSqr < 288.0f * 288.0f)
                bDrawShadow = true;
            fMAX_SHADOW_DISTANCE = 288.0f;
            break;
        case VEHICLE_SHADOW_HELI:
            if (DistSqr < 144.0f * 144.0f)
                bDrawShadow = true;
            fMAX_SHADOW_DISTANCE = 144.0f;
            break;
        default:
            if (DistSqr < 18.0f * 18.0f)
                bDrawShadow = true;
            fMAX_SHADOW_DISTANCE = 18.0f;
            break;
        }

        if (bDrawShadow)
        {
            const float Dist = CMaths::Sqrt(DistSqr);
            if (Dist < fMAX_SHADOW_DISTANCE * 0.75f)
                ShadowStrength = CTimeCycle::GetShadowStrength();
            else
                ShadowStrength = CTimeCycle::GetShadowStrength() *
                                 (1.0f - (Dist - fMAX_SHADOW_DISTANCE * 0.75f) / (fMAX_SHADOW_DISTANCE * 0.25f));

            const UInt32 ModelIndex = pVehicle->GetModelIndex();
            CColModel *pColModel = &pVehicle->GetColModel();
            float ShadowLength = pColModel->GetBoundBoxMax().y - pColModel->GetBoundBoxMin().y;
            float ShadowWidth = pColModel->GetBoundBoxMax().x - pColModel->GetBoundBoxMin().x;
            float DisplaceScale = 1.0f;

            switch (ModelIndex)
            {
            case 465:
            case 501:
                ShadowLength *= 1.5f;
                ShadowWidth *= 2.0f;
                DisplaceScale = 0.2f;
                break;
            case 417:
            case 425:
            case 447:
            case 469:
            case 487:
            case 497:
                ShadowWidth *= 3.0f;
                ShadowLength *= 1.4f;
                DisplaceScale = 0.5f;
                break;
            case 448:
            case 461:
            case 462:
            case 481:
            case 509:
            case 510:
            case 521:
            case 522:
                ShadowLength *= 1.2f;
                DisplaceScale = 0.05f;
                break;
            case 463:
            case 468:
            case 523:
                ShadowLength *= 1.5f;
                DisplaceScale = 0.03f;
                break;
            case (UInt32)-2:
                ShadowLength *= 0.9f;
                ShadowWidth *= 0.4f;
                break;
            case 539:
                return;
            }

            float Displace = (ShadowLength * 0.5f - pColModel->GetBoundBoxMax().y) * DisplaceScale;
            ShadowPos.x -= pVehicle->GetMatrix().GetForward().x * Displace;
            ShadowPos.y -= pVehicle->GetMatrix().GetForward().y * Displace;

            switch (VehicleShadowType)
            {
            case VEHICLE_SHADOW_BIKE:
            {
                const float _1_8_rad = 16.0f / PI;
                CBike *pBike = (CBike *)pVehicle;
                float scale = 1.0f;
                scale += CMaths::Abs(pBike->RideAnimData.m_fLeanAngle) * _1_8_rad;
                // status 4: the original's value; its name is unconfirmed
                if (pVehicle->GetStatus() == 4)
                {
                    float fZet = CMaths::Abs(pVehicle->GetMatrix().GetRight().z);
                    if (fZet > 0.6f)
                        scale = scale + fZet * 4.0f;
                }
                ShadowWidth *= scale;
                pShadowTexture = gpShadowBikeTex;
                break;
            }
            case VEHICLE_SHADOW_HELI:
                pShadowTexture = gpShadowHeliTex;
                if (pVehicle == FindPlayerVehicle(-1, false))
                    ShadowDepth = 50.0f;
                break;
            case VEHICLE_SHADOW_PLANE:
            case VEHICLE_SHADOW_HUGEPLANE:
                pShadowTexture = gpShadowBaronTex;
                ShadowStrength = CTimeCycle::GetShadowStrength();
                if (pVehicle == FindPlayerVehicle(-1, false))
                    ShadowDepth = 50.0f;
                break;
            case VEHICLE_SHADOW_RCBARON:
                pShadowTexture = gpShadowBaronTex;
                ShadowLength *= 1.5f;
                ShadowWidth *= 2.2f;
                break;
            case VEHICLE_SHADOW_CAR:
                pShadowTexture = gpShadowCarTex;
                break;
            }

            CVector2D ParamL, ParamW;
            ParamL.x = pVehicle->GetMatrix().GetForward().x;
            ParamL.y = pVehicle->GetMatrix().GetForward().y;

            CVector worldUpVec(0.0f, 0.0f, 1.0f);
            CVector carRightVec = CrossProduct(pVehicle->GetMatrix().GetForward(), worldUpVec);

            ParamW.x = carRightVec.x;
            ParamW.y = carRightVec.y;

            float lengthParamW = CMaths::Sqrt(ParamW.x * ParamW.x + ParamW.y * ParamW.y);
            if (lengthParamW < 0.5f)
            {
                ParamW.x = ParamW.x / lengthParamW * 0.5f;
                ParamW.y = ParamW.y / lengthParamW * 0.5f;
            }
            if (pVehicle->GetMatrix().GetUp().z < 0.0f)
            {
                ParamW.x = -ParamW.x;
                ParamW.y = -ParamW.y;
            }

            switch (VehicleShadowType)
            {
            case VEHICLE_SHADOW_BIKE:
                if (CMaths::Abs(pVehicle->GetMatrix().GetRight().z) > 0.6f)
                {
                    ParamW.x = pVehicle->GetMatrix().GetUp().x;
                    ParamW.y = pVehicle->GetMatrix().GetUp().y;
                }
                break;
            case VEHICLE_SHADOW_HELI:
                if (CMaths::Abs(pVehicle->GetMatrix().GetRight().z) > 0.57f)
                {
                    ParamW.x = pVehicle->GetMatrix().GetUp().x;
                    ParamW.y = pVehicle->GetMatrix().GetUp().y;
                }
                if (CMaths::Abs(pVehicle->GetMatrix().GetForward().z) > 0.57f)
                {
                    ParamL.x = pVehicle->GetMatrix().GetUp().x;
                    ParamL.y = pVehicle->GetMatrix().GetUp().y;
                }
                break;
            default:
                break;
            }

            bool bIsPlayerVehicle = false;
            if (pVehicle->m_nVehicleFlags.bIsRCVehicle)
                bIsPlayerVehicle = true;
            else
                bIsPlayerVehicle = (pVehicle == FindPlayerVehicle(-1, false));

            if (pVehicle->m_vecMoveSpeed.Magnitude() * CTimer::GetTimeStep() > 0.1f || bIsPlayerVehicle)
            {
                if (pVehicle->GetMatrix().GetUp().z > 0.0f)
                {
                    StoreShadowToBeRendered(SHAD_TYPE_DARK, pShadowTexture, &ShadowPos,
                                            ParamL.x * (ShadowLength * 0.5f), ParamL.y * (ShadowLength * 0.5f),
                                            ParamW.x * (ShadowWidth * 0.5f), ParamW.y * (ShadowWidth * 0.5f),
                                            ShadowStrength, ShadowStrength, ShadowStrength, ShadowStrength, ShadowDepth,
                                            bIsPlayerVehicle, 1.0f, NULL, bIsPlayerVehicle);
                }
                else
                {
                    StoreShadowToBeRendered(SHAD_TYPE_DARK, pShadowTexture, &ShadowPos,
                                            ParamL.x * (ShadowLength * 0.5f), ParamL.y * (ShadowLength * 0.5f),
                                            -(ShadowWidth * 0.5f) * ParamW.x, -(ShadowWidth * 0.5f) * ParamW.y,
                                            ShadowStrength, ShadowStrength, ShadowStrength, ShadowStrength, ShadowDepth,
                                            bIsPlayerVehicle, 1.0f, NULL, bIsPlayerVehicle);
                }
            }
            else
            {
                if (pVehicle->GetMatrix().GetUp().z > 0.0f)
                {
                    StoreStaticShadow((UInt32)pVehicle + 1, SHAD_TYPE_DARK, pShadowTexture, &ShadowPos,
                                      ParamL.x * (ShadowLength * 0.5f), ParamL.y * (ShadowLength * 0.5f),
                                      ParamW.x * (ShadowWidth * 0.5f), ParamW.y * (ShadowWidth * 0.5f), ShadowStrength,
                                      ShadowStrength, ShadowStrength, ShadowStrength, 4.5f, 1.0f, 0.0f, false, 0.1f);
                }
                else
                {
                    StoreStaticShadow((UInt32)pVehicle + 1, SHAD_TYPE_DARK, pShadowTexture, &ShadowPos,
                                      ParamL.x * (ShadowLength * 0.5f), ParamL.y * (ShadowLength * 0.5f),
                                      -(ShadowWidth * 0.5f) * ParamW.x, -(ShadowWidth * 0.5f) * ParamW.y,
                                      ShadowStrength, ShadowStrength, ShadowStrength, ShadowStrength, 4.5f, 1.0f, 0.0f,
                                      false, 0.1f);
                }
            }
        }
    }
}

// PC's isn't Android's: it fades by distance itself, skips the camera test from the top-down cameras and in cutscenes,
// and a moving car or the player's gets its light stored to be rendered rather than as a static shadow
void CShadows::StoreCarLightShadow(CVehicle *pCar, Int32 ID, RwTexture *pTexture, CVector *pShadowPos, float ForwardX,
                                   float ForwardY, float SideX, float SideY, UInt8 Red, UInt8 Green, UInt8 Blue,
                                   float Radius)
{
    CVector CamPos = TheCamera.GetPosition();
    float DistSqr = (pShadowPos->x - CamPos.x) * (pShadowPos->x - CamPos.x) +
                    (pShadowPos->y - CamPos.y) * (pShadowPos->y - CamPos.y);
    bool bSpecialCam = TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_TOPDOWN ||
                       TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_TOP_DOWN_PED ||
                       CCutsceneMgr::IsCutsceneRunning();

    if (DistSqr < 27.0f * 27.0f || bSpecialCam)
    {
        if (bSpecialCam || (pShadowPos->x - TheCamera.GetPosition().x) * TheCamera.CamFrontXNorm +
                                   (pShadowPos->y - TheCamera.GetPosition().y) * TheCamera.CamFrontYNorm >
                               -Radius)
        {
            float Dist = CMaths::Sqrt(DistSqr);
            if (!(Dist < 27.0f * 0.75f) && !bSpecialCam)
            {
                float Strength = 1.0f - (Dist - 18.0f) * (1.0f / 9.0f);
                Red = Red * Strength;
                Green = Green * Strength;
                Blue = Blue * Strength;
            }

            if (pCar->m_vecMoveSpeed.Magnitude() * CTimer::ms_fTimeStep > 0.4f || pCar == FindPlayerVehicle(-1, false))
            {
                StoreShadowToBeRendered(SHAD_TYPE_ADDITIVE, pTexture, pShadowPos, ForwardX, ForwardY, SideX, SideY,
                                        128, Red, Green, Blue, 6.0f, false, 1.0f, NULL,
                                        pCar == FindPlayerVehicle(-1, false));
            }
            else
            {
                StoreStaticShadow((UInt32)pCar + ID, SHAD_TYPE_ADDITIVE, pTexture, pShadowPos, ForwardX, ForwardY,
                                  SideX, SideY, 128, Red, Green, Blue, 6.0f, 1.0f, 0.0f, false, 0.4f);
            }
        }
    }
}

float MAX_DISTANCE_PED_SHADOWS = 15.0f;
float MAX_DISTANCE_PED_SHADOWS_SQR = MAX_DISTANCE_PED_SHADOWS * MAX_DISTANCE_PED_SHADOWS;

void CShadows::StoreShadowForPedObject(CEntity *pPed, float ShadowDisplacementX, float ShadowDisplacementY,
                                       float ShadowFrontX, float ShadowFrontY, float ShadowSideX, float ShadowSideY)
{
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

// PC's returns nothing (it never sets al), so it's void here. The angles are bracketed as Android's RADTODEG(x) macro,
// ((x) * 180.0f / PI), and with the parentheses round the first 2.5 product they give the scheduling round
// CalcPedShadowValues; the scale is a literal 1.5f on PC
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
                float azimuth = ((CMaths::ATan2(sunVec.x, sunVec.y)) * 180.0f / PI);
                float elevation = ((CMaths::ATan2(sunVec.y, sunVec.z)) * 180.0f / PI);
                RwFrame *pLightFrame = pRealTimeShadow->SetLightProperties(azimuth, -elevation, true);

                CVector dir(RwFrameGetMatrix(pLightFrame)->at);
                dir.Normalise();

                CalcPedShadowValues(dir, &ShadowFrontX, &ShadowFrontY, &ShadowSideX, &ShadowSideY,
                                    &ShadowDisplacementX, &ShadowDisplacementY);
                ShadowPos.x -= (ShadowDisplacementX * 2.5f);
                ShadowPos.y -= ShadowDisplacementY * 2.5f;

                StoreShadowToBeRendered(SHAD_TYPE_MASKCOLOR, pTexture, &ShadowPos, ShadowFrontX * 1.5f, ShadowFrontY * 1.5f,
                                        ShadowSideX * 1.5f, ShadowSideY * 1.5f, ShadowStrength, ShadowStrength,
                                        ShadowStrength, ShadowStrength, 4.0f, false, 1.0f, pRealTimeShadow, false);
            }
        }
    }
}

void CShadows::StoreShadowForTree(CEntity *pTree)
{
}

// PC starts with sub_70f9b0, which Android doesn't have, and the displacements' bracket closes after the half length
// (-(Length * 0.5f) * sun) where Android's goes round the whole product: with a bracket round the product cl has a
// bracket pseudo-instruction between each fmul and its fchs, which holds the x87 chain back in the scheduler and lets
// the intensity's division in ahead of it (45 bytes).
void CShadows::StoreShadowForPole(CEntity *pPole, float OffsetX, float OffsetY, float ShiftUp, float Length,
                                  float Width, UInt32 Number)
{
    if (sub_70f9b0())
        return;

    if (CTimeCycle::GetPoleShadowStrength() == 0)
        return;

    {
        CVector ShadowPos;
        float DisplacementX, DisplacementY;
        Int32 ShadowStrength;

        if (pPole->HasFullTransform() && pPole->GetMatrix().GetUp().z < 0.5f)
            return;

        ShadowStrength = CTimeCycle::GetPoleShadowStrength() * (pPole->GetMatrix().GetUp().z - 0.5f) * 2.0f;

        ShadowPos = pPole->GetPosition();

        ShadowPos.x += pPole->GetMatrix().GetForward().x * OffsetY + pPole->GetMatrix().GetRight().x * OffsetX;
        ShadowPos.y += pPole->GetMatrix().GetForward().y * OffsetY + pPole->GetMatrix().GetRight().y * OffsetX;
        ShadowPos.z += ShiftUp;

        DisplacementX = -(Length * 0.5f) * CTimeCycle::m_VectorToSun[CTimeCycle::m_CurrentStoredValue].x;
        DisplacementY = -(Length * 0.5f) * CTimeCycle::m_VectorToSun[CTimeCycle::m_CurrentStoredValue].y;
        ShadowPos.x += DisplacementX;
        ShadowPos.y += DisplacementY;

        StoreStaticShadow((UInt32)pPole + Number + 51, SHAD_TYPE_DARK, gpPostShadowTex, &ShadowPos, DisplacementX,
                          DisplacementY, CTimeCycle::m_fShadowSideX[CTimeCycle::m_CurrentStoredValue] * Width,
                          CTimeCycle::m_fShadowSideY[CTimeCycle::m_CurrentStoredValue] * Width,
                          (Int16)(2 * ShadowStrength / 3), 0, 0, 0, 9.0f, 1.0f, 40.0f, false, 0.0f);
    }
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

#ifdef NONMATCHING
// (s70, 2026-11-16) Unchanged, but both requirements are now exact. (1) No #615 between U's `fadd 1.0` and its
// `fmul 0.5` in ALL FOUR corners (any three leave 4 to 27 masked): with `static inline float H(float v) { return v *
// 0.5f; }` as a probe and `U = H(DotProduct(...) * (1.0f / SideSqr) + 1.0f)` the draft is 2 masked / 17 bytes, all of
// it corner 0's V term order. A by-value parameter is the only form found without that node: splitting U
// (`U = ... + 1.0f; U *= 0.5f;` or `U = U * 0.5f;`), `/ 2.0f`, `DU / SideSqr` and every one of 288 bracket shapes of
// U (12 product shapes, both sum orders, double brackets) keep it or give worse; 408 shapes of V gain nothing. (2) Two
// or more fewer locals-class symbols ahead of corner 0 (x70's finding below). With (1), either MaxDeltaX/MaxDeltaY at
// function scope or dropping Android's `CColPoint TestColPoint;` gives an exact match (try-func `matches`), but the
// DWARF declares MaxDeltaX/Y in the RenderShadowNum block (1659/1660) and TestColPoint at function scope (1573), so
// both contradict it. One fewer (only MaxDeltaX shared) isn't enough. Corner 0's V difference written by components,
// `CVector((float)X - Coors.x, (float)Y - Coors.y, -Coors.z)`, is 1 masked / 10 bytes: it fixes the term order but
// subtracts x before loading the y float. The sector getter's `this`, the U/V locals (folded into the setters) and
// a CVector2D for the water pass's MaxDelta don't count; X declared at MinX's place renumbers the main pass (117).
// CORRECTION to x70's note: rs.py's "one more #615 before the fstp" was a simulator artifact (its rebuild ranks an
// inserted node by number, so heights came out wrong). Rebuilt in block order, no single #615 inserted anywhere in
// region 51 gives the original's order, with or without the region's last node pushed out; removing the inner #615
// does, alone or with a node added almost anywhere else in the region (283 of 384 edges).
// (x70, 2026-11-16) Unchanged; measured with the pool hooks (sym/free). Corner 0's y members are made in C2's late split
// pass as copy pairs (6 $Ts x y,z per dot product, the FIRST dot product statement taking the lower numbers whichever of
// U and V it is), so each number is the live count of locals-class symbols plus its place in the pass. Moving them needs
// a locals-class change AHEAD of the corners, and the main pass doesn't care about +-1 there (a named float local in
// corner 0 shifts every number by 1 and stays at 750 bytes / 40 masked; the CVector local's 1551 bytes were its frame,
// sub esp 0xf8). Two fewer such symbols give the original's V term order: declaring MaxDeltaX/MaxDeltaY once at the
// top and assigning them in both passes takes V's y members to 1370/1362 (1370 + 2 * 1362 = 4094, rank fff0 over x's
// c190) and every other dot product keeps its order, 750 -> 733 bytes, 40 -> 38 masked. libGTASA's DWARF declares both
// inside the RenderShadowNum block (1659/1660), so that form is invented and isn't applied. What's left is scheduler
// region 51 (corner 0's U): the original issues the RGBA's last `or edx, ecx` before U's `fstp [edi+28]`; ours puts it
// a cycle later because U's assignment #615 takes the integer unit's slot in that cycle. In the simulator, the region
// gives the original's order without the #615 between the `+ 1.0f` and the `* 0.5f` (it stays when U is split into two
// statements) or with one more #615 before the fstp, but an extra bracket round U opens a pool (x members +32) and moves
// the region's end, 42 masked. Tried on top: brackets on U/V, U split, U written into the setter, MaxDelta written out.
// (w13a, 2026-11-16) Unchanged. Brackets round a bare local, a member or a constant ((Z), (SideX), (SideSqr), (0.5f),
// one extra pair round the RGBA's product) leave no #615 node. The region cut isn't the first difference: the original
// starts the first corner's V dot product with its y term, which the edges (fmul x -> fld y, latency 0) don't let the
// scheduler do, so it's operand order. Corner 0's V sorts x (rank c190) before y, whose members are $1372 and $1364:
// 32 * (1372 + 2 * 1364) + 48 wraps past 0x20000 to 00b0. y comes first if 1372 + 2 * 1364 drops by 6 or more, while
// every other dot product keeps its order (corner 0's U already sorts y first; the others wrap). A CVector local for
// the corner's position in corner 0 gives that (y member numbers 1367, 1363) but adds a local, which renumbers the main
// pass (1551 bytes). Swapping DotProduct's arguments or computing V before U leaves the numbers where they are.
// (solo22, 2026-11-14) Unchanged. libGTASA's line table has this function's lines up to 1768 (RenderStuffInBuffer)
// and then 2006 (the closing render states): the water pass, which Android compiles out, took about 238 lines of the
// original's file, against about 60 here and the macro's 10, so its corners were probably written out. Tried with
// the count as it is now: U and V split into a dot product and its scaling (787 bytes), the colour set first (1288),
// U and V straight into the setters with the colour first (1432), and the position first (1425).
// (mtx, 2026-11-13) Unchanged. The four corners are still sched regions r51-r55 (82, 82, 82, 82, 70 nodes; 7 #615s in
// the first); the first region ends after `fld $T[esp]; fmul; fld $T+4` where the original stores U and the RGBA and
// starts V's dot product with its y term. Redundant pairs round `Z = WaterZ * 1.0f` ahead of the first corner (1 to 7)
// gave 78 instructions for 1-3 and 7, 73 for 4-6, no match; a bracket-move search over U and V (unwrap one pair and/or
// wrap one product chain, 27 variants) changed nothing.
// Draft: 750 bytes differ, 102 instructions by shape, all in the four WATER_SHADOW_VERTEX corners and all of it order:
// each stretch between two calls has the original's instructions. With Android's unused CColPoint TestColPoint
// declared (ch5, 2026-11-13: it was missing, and it's what a pad of 2 to 15 dead locals stood for) each dot product
// multiplies its y term first, then x, then z, as the original does. What's left is the scheduler: the four corners
// are one block of 402 nodes, in regions of 82, and the original's first break is 3 nodes later than ours (it weaves
// the first corner's V after fld y / fmul y / fld x / fmul x, where our region ends between fmul x and fld y), so
// three more bracket pseudo-instructions (#615) are wanted in the first corner's U or ahead of it. V without its outer
// brackets is the closest (with them 786 and 113), and brackets round U's dot product 93 instructions but 793 bytes;
// brackets round U's product, round all of U or round the Z + 0.06f turn the dot products' terms round again (1120
// to 1130 bytes), as they change the function's count of temporaries. The main pass matches.
// One corner of a quad on the water: U and V are worked out first, each with its own copy of the corner's offset from
// the shadow's centre
#define WATER_SHADOW_VERTEX(N, VX, VY) \
    { \
        float U = (DotProduct(CVector((float)(VX), (float)(VY), 0.0f) - asShadowsStored[ShadowNum].Coors, CVector(asShadowsStored[ShadowNum].SideX, asShadowsStored[ShadowNum].SideY, 0.0f)) * (1.0f / SideSqr) + 1.0f) * 0.5f; \
        float V = 0.5f - DotProduct(CVector((float)(VX), (float)(VY), 0.0f) - asShadowsStored[ShadowNum].Coors, CVector(asShadowsStored[ShadowNum].ForwardX, asShadowsStored[ShadowNum].ForwardY, 0.0f)) * (1.0f / ForwardSqr) * 0.5f; \
        RwIm3DVertexSetRGBA(&pVertex[N], asShadowsStored[ShadowNum].Red, asShadowsStored[ShadowNum].Green, \
                            asShadowsStored[ShadowNum].Blue, (UInt8)(asShadowsStored[ShadowNum].Brightness * 0.6f)); \
        RwIm3DVertexSetU(&pVertex[N], U); \
        RwIm3DVertexSetV(&pVertex[N], V); \
        RwIm3DVertexSetPos(&pVertex[N], (float)(VX), (float)(VY), Z + 0.06f); \
    }

// Tried before the count was right (gpl2, 2026-11-12): DotProduct's arguments swapped in U, V or both, U and/or V
// written straight into the setters, a CVector local for the difference, the dot products written out: all far worse.
// PC has no skipDraw or useFullAlpha: renderAdditive isn't read, every shadow is drawn and the list is always emptied.
// It adds a pass that draws each shadow stored OnWater onto the water's waves, in 2 by 2 quads
void CShadows::RenderStoredShadows(bool renderAdditive)
{
    CVector ShadowPos;
    CColPoint TestColPoint;
    UInt8 lightingMult;

    RenderBuffer::ClearRenderBuffer();

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, (void *)rwTEXTUREADDRESSCLAMP);
    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLNONE);
    RwRenderStateSet((RwRenderState)30, (void *)0);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void *)rwFILTERLINEAR);

    for (Int32 ShadowNum = 0; ShadowNum < ShadowsStoredToBeRendered; ShadowNum++)
        asShadowsStored[ShadowNum].bRendered = false;

    for (Int32 ShadowNum = 0; ShadowNum < ShadowsStoredToBeRendered; ShadowNum++)
    {
        if (asShadowsStored[ShadowNum].bRendered == false)
        {
            SetRenderModeForShadowType(asShadowsStored[ShadowNum].Type);

            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, RwTextureGetRaster(asShadowsStored[ShadowNum].pTex));

            for (Int32 RenderShadowNum = ShadowNum; RenderShadowNum < ShadowsStoredToBeRendered; RenderShadowNum++)
            {
                if (asShadowsStored[ShadowNum].Type == asShadowsStored[RenderShadowNum].Type &&
                    asShadowsStored[ShadowNum].pTex == asShadowsStored[RenderShadowNum].pTex)
                {
                    float MaxDeltaX = CMaths::Abs(asShadowsStored[RenderShadowNum].ForwardX) +
                                      CMaths::Abs(asShadowsStored[RenderShadowNum].SideX);
                    float MaxDeltaY = CMaths::Abs(asShadowsStored[RenderShadowNum].ForwardY) +
                                      CMaths::Abs(asShadowsStored[RenderShadowNum].SideY);

                    ShadowPos = asShadowsStored[RenderShadowNum].Coors;

                    float XMin = ShadowPos.x - MaxDeltaX;
                    float XMax = ShadowPos.x + MaxDeltaX;
                    float YMin = ShadowPos.y - MaxDeltaY;
                    float YMax = ShadowPos.y + MaxDeltaY;

                    Int32 nLeft = MAX((Int32)CMaths::Floor(XMin / 50.0f + 60.0f), 0);
                    Int32 nBottom = MAX((Int32)CMaths::Floor(YMin / 50.0f + 60.0f), 0);
                    Int32 nRight = MIN((Int32)CMaths::Floor(XMax / 50.0f + 60.0f), 119);
                    Int32 nTop = MIN((Int32)CMaths::Floor(YMax / 50.0f + 60.0f), 119);

                    CWorld::AdvanceCurrentScanCode();

                    CStoredShadow *pShadow = &asShadowsStored[RenderShadowNum];

                    for (Int32 LoopY = nBottom; LoopY <= nTop; LoopY++)
                    {
                        for (Int32 LoopX = nLeft; LoopX <= nRight; LoopX++)
                        {
                            CSector &sector = CWorld::GetSector(LoopX, LoopY);
                            if (pShadow->pRealTimeShadow)
                            {
                                CastRealTimeShadowSectorList(sector.GetOverlapBuildingPtrList(), XMin, YMin, XMax, YMax,
                                                             &ShadowPos, pShadow->ForwardX, pShadow->ForwardY,
                                                             pShadow->SideX, pShadow->SideY, pShadow->Brightness,
                                                             pShadow->Red, pShadow->Green, pShadow->Blue,
                                                             pShadow->ShadowDepth, pShadow->TextureScale, NULL,
                                                             pShadow->pRealTimeShadow, &lightingMult);
                            }
                            else if (pShadow->bIsPlayer)
                            {
                                CastPlayerShadowSectorList(sector.GetOverlapBuildingPtrList(), XMin, YMin, XMax, YMax,
                                                           &ShadowPos, pShadow->ForwardX, pShadow->ForwardY,
                                                           pShadow->SideX, pShadow->SideY, pShadow->Brightness,
                                                           pShadow->Red, pShadow->Green, pShadow->Blue,
                                                           pShadow->ShadowDepth, pShadow->TextureScale, NULL,
                                                           &lightingMult, asShadowsStored[ShadowNum].Type);
                            }
                            else
                            {
                                CastShadowSectorList(sector.GetOverlapBuildingPtrList(), XMin, YMin, XMax, YMax,
                                                     &ShadowPos, pShadow->ForwardX, pShadow->ForwardY, pShadow->SideX,
                                                     pShadow->SideY, pShadow->Brightness, pShadow->Red,
                                                     pShadow->Green, pShadow->Blue, pShadow->ShadowDepth,
                                                     pShadow->TextureScale, NULL, &lightingMult,
                                                     asShadowsStored[ShadowNum].Type);
                            }
                        }
                    }
                    asShadowsStored[RenderShadowNum].bRendered = true;
                }
            }
            RenderBuffer::RenderStuffInBuffer();
        }

        if (asShadowsStored[ShadowNum].OnWater)
        {
            float WaterZ, BigWaves, SmallWaves;
            if (CWaterLevel::GetWaterLevelNoWaves(ShadowPos.x, ShadowPos.y, ShadowPos.z, &WaterZ, &BigWaves,
                                                  &SmallWaves) &&
                WaterZ < asShadowsStored[ShadowNum].Coors.z)
            {
                float MaxDeltaX = CMaths::Abs(asShadowsStored[ShadowNum].ForwardX) +
                                  CMaths::Abs(asShadowsStored[ShadowNum].SideX);
                float MaxDeltaY = CMaths::Abs(asShadowsStored[ShadowNum].ForwardY) +
                                  CMaths::Abs(asShadowsStored[ShadowNum].SideY);

                Int32 MinX = (Int32)CMaths::Floor((asShadowsStored[ShadowNum].Coors.x - MaxDeltaX) * 0.5f) * 2;
                Int32 MinY = (Int32)CMaths::Floor((asShadowsStored[ShadowNum].Coors.y - MaxDeltaY) * 0.5f) * 2;
                Int32 MaxX = (Int32)CMaths::Ceil((asShadowsStored[ShadowNum].Coors.x + MaxDeltaX) * 0.5f) * 2;
                Int32 MaxY = (Int32)CMaths::Ceil((asShadowsStored[ShadowNum].Coors.y + MaxDeltaY) * 0.5f) * 2;

                float ForwardSqr = asShadowsStored[ShadowNum].ForwardX * asShadowsStored[ShadowNum].ForwardX +
                                   asShadowsStored[ShadowNum].ForwardY * asShadowsStored[ShadowNum].ForwardY;
                float SideSqr = asShadowsStored[ShadowNum].SideX * asShadowsStored[ShadowNum].SideX +
                                asShadowsStored[ShadowNum].SideY * asShadowsStored[ShadowNum].SideY;

                RenderBuffer::ClearRenderBuffer();

                for (Int32 X = MinX; X <= MaxX; X += 2)
                {
                    for (Int32 Y = MinY; Y <= MaxY; Y += 2)
                    {
                        RwImVertexIndex *pIndex;
                        RwIm3DVertex *pVertex;
                        RenderBuffer::StartStoring(6, 4, &pIndex, &pVertex);

                        float Z;
                        Z = WaterZ;
                        CWaterLevel::AddWaveToResult(X, Y, &Z, BigWaves, SmallWaves);
                        WATER_SHADOW_VERTEX(0, X, Y);
                        Z = WaterZ;
                        CWaterLevel::AddWaveToResult(X + 2, Y, &Z, BigWaves, SmallWaves);
                        WATER_SHADOW_VERTEX(1, X + 2, Y);
                        Z = WaterZ;
                        CWaterLevel::AddWaveToResult(X, Y + 2, &Z, BigWaves, SmallWaves);
                        WATER_SHADOW_VERTEX(2, X, Y + 2);
                        Z = WaterZ;
                        CWaterLevel::AddWaveToResult(X + 2, Y + 2, &Z, BigWaves, SmallWaves);
                        WATER_SHADOW_VERTEX(3, X + 2, Y + 2);

                        pIndex[0] = 0;
                        pIndex[1] = 1;
                        pIndex[2] = 2;
                        pIndex[3] = 1;
                        pIndex[4] = 3;
                        pIndex[5] = 2;

                        RenderBuffer::StopStoring();
                    }
                }
                RenderBuffer::RenderStuffInBuffer();
            }
        }
    }

    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, (void *)rwTEXTUREADDRESSWRAP);
    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLBACK);

    ShadowsStoredToBeRendered = 0;
}

#undef WATER_SHADOW_VERTEX
#endif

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

void CShadows::GeneratePolysForStaticShadow(Int16 ShadowNum)
{
    CVector ShadowPos;
    float MaxDeltaX, MaxDeltaY;
    Int32 nLeft, nRight, nTop, nBottom, LoopX, LoopY;
    float XMin, XMax, YMin, YMax;

    MaxDeltaX = CMaths::Abs(aStaticShadows[ShadowNum].ForwardX) + CMaths::Abs(aStaticShadows[ShadowNum].SideX);
    MaxDeltaY = CMaths::Abs(aStaticShadows[ShadowNum].ForwardY) + CMaths::Abs(aStaticShadows[ShadowNum].SideY);

    ShadowPos = aStaticShadows[ShadowNum].Coors;

    XMin = ShadowPos.x - MaxDeltaX;
    XMax = ShadowPos.x + MaxDeltaX;
    YMin = ShadowPos.y - MaxDeltaY;
    YMax = ShadowPos.y + MaxDeltaY;

    nLeft = MAX((Int32)CMaths::Floor(XMin / 50.0f + 60.0f), 0);
    nBottom = MAX((Int32)CMaths::Floor(YMin / 50.0f + 60.0f), 0);
    nRight = MIN((Int32)CMaths::Floor(XMax / 50.0f + 60.0f), 119);
    nTop = MIN((Int32)CMaths::Floor(YMax / 50.0f + 60.0f), 119);

    CWorld::AdvanceCurrentScanCode();

    for (LoopY = nBottom; LoopY <= nTop; LoopY++)
    {
        for (LoopX = nLeft; LoopX <= nRight; LoopX++)
        {
            CSector &sector = CWorld::GetSector(LoopX, LoopY);
            CastShadowSectorList(sector.GetOverlapBuildingPtrList(), XMin, YMin, XMax, YMax, &ShadowPos,
                                 aStaticShadows[ShadowNum].ForwardX, aStaticShadows[ShadowNum].ForwardY,
                                 aStaticShadows[ShadowNum].SideX, aStaticShadows[ShadowNum].SideY, 0, 0, 0, 0,
                                 aStaticShadows[ShadowNum].ShadowDepth, aStaticShadows[ShadowNum].TextureScale,
                                 &aStaticShadows[ShadowNum].pFirstBunch, &aStaticShadows[ShadowNum].lightingMult, 0);
        }
    }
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

// (last2, 2026-11-15) MATCHED, with ten redundant brackets that only set C2's late-temporary numbers (FAKEMATCH #2735;
// rank arithmetic of #2727, tvhook): ForwardTX's and SideTX's right-hand sides (+1 each to the function walk ahead of the
// plane read, so the plane's array pointer [tv+0] ranks above Tri*10's temp), the first product of the first two
// closing cuts' Distance (+1 each after it, so the edges' net shift stays 0 mod 4), four in the plane-z loop (52
// unroller temps each before the bunch loop, so C*12's temp passes pOurBunch's rank), and two in the second closing cut.
// That cut now stores x before y, as Android's does: the y-first order (orret) gave the same bytes with the members
// swapped, which only the relocations (masked by rank-drafts) show. wl12a's dead `pFromList[Point].z` read and bDebug
// local are no longer needed and are gone.
// (wl12a, 2026-11-15) 19 -> 2 masked instructions with two dead-read probes (since dropped, see above). The plane
// read's `movsx eax, [edx + eax + 4]` needs the array pointer ([tv3629+0], rank 4008h) ranked above Tri*10 (tv3632,
// 8c00h); the bunch copy's `lea ecx, [esi + ebx]` needs C*12's temp (tv8227, 08c0h) above pOurBunch ($477, 3ba0h).
// (num2, 2026-11-15) The triangle test is Android's `CMaths::Abs(pColData->m_pTrianglePlaneArray[Tri].GetNormalZ())`
// now: the DWARF's Tri block declares only Tri and tri (no plane reference) and inlines CColTrianglePlane::GetNormalZ
// at its line 2674. It gives the same 19 masked instructions as nbix's plane reference did. line-diff pairs every line
// of the three edges and the closing cuts with Android's text at libGTASA's columns ('=' throughout), so no operand
// order or bracket in them has backing; the relative list x / list y shift the rank model below asks for is still
// without a backed source.
// (wl11, 2026-11-15) The tv shift is not enough. tvhook: each edge's loop pointers are strength-reduction temps
// (list x tv6203/6212, list y tv6193/6202, texture tv6186-6208; second edge tv6738-6765, third tv7283-7308), and
// (1 - Interp) is tv3705 (function VN). A list x sum turns round for a shift of 1 or 2 (mod 4) of its pair, but a
// whole-edge shift turns that edge's list y or texture sums too: one whole-right-hand-side bracket moves its edge's
// temps alike (+9 in its own edge, +3 or +11 in the others; +1 everywhere before the loops, +12 after them), and none
// of the 76 single brackets lowers the masked count (19). A rank model, checked against those logs,
// says the original needs, inside the first and third edges, the list x pair moved 1 or 2 past the list y pair (an
// extra strength-reduced temp between them), with the second edge's net shift 0 mod 4. No natural form found.
// (solo101, 2026-11-15) 41 -> 19 instructions (the frame's slots all the original's now): the world transform's x line
// reads pToList[C].x, not TempListX, as libGTASA's columns have it (3040: the first `*` 15 columns after the `=`, 12
// characters of operand, where 3041's y line has TempListX's), and as the original's asm does; TempListX's third
// reference was what put it a slot below EndTri and NumSect. Left: the four Point-first list x sums (708f23, 708fd8,
// 7094a5, 70955e) are C2's second commute of the sum, ranked by its two address temporaries (line 1391: the
// (1 - Interp) product over tv6203 at 103.fcb8 goes before Interp's over tv6212 at 103.3a20), so it's their numbers,
// not the text; the second edge's fxch pair, the plane's [edx + eax] and the bunch copy's lea are operand order too.
// (s24, 2026-11-13) S4 (macro vs CMaths::Min/Max) doesn't apply: the twelve CMaths::Min/Max calls are Android's and
// their code already matches; a sequence diff leaves only the slot pair, the plane's [eax + edx] and the world
// transform's fld st(1)/st(0) choice. Unchanged.
// (ch5, 2026-11-13) 1 to 32 dead locals at the top: none better than none (229 bytes at 1-5, 14 and 32; 2076 to 2570
// at 17-31), so it isn't the function's count of locals.
// (orret, 2026-11-12) 488 -> 229 bytes (28 -> 14 normalised instructions): the second of the three cut points that
// close an edge's loop (Points[] edges two and three) stores the list's y before its x, with the ++ on the x (meaning
// unchanged). y first at the other two, either order at all three, the list lines before the texture ones or the step
// on its own line are worse. Left: the slot pair (esp+48h/44h against 44h/40h), the [eax+edx] vs [edx+eax] order and
// the fld st(1)/st(0) choice in the world transform. Splitting `!pColData || ... == 0` into two returns, dropping
// returns, and gen.py's other generators (one greedy round from here) changed nothing else.
// Android's, but for the normal's compressed z, PointsOnToList zeroed before InOrOut, and Distance tested before InOrOut
// when closing each edge. 0x15 bytes short of the original (0x25 without the parentheses round Points[0]'s two sums), a
// local placed 4 bytes higher (esp+48h against 44h) from +4a8, and the x87 code that interpolates a cut point: in the
// first and third edges' cases the original works out the list's x as Point's term first (fld st(1) twice), where this
// and every texture line take Point - 1's first, and in the second edge it schedules one store pair earlier, with an
// fxch more; the loop paddings after them then differ. Writing the terms the other way round, either factor first, or
// the list lines before the texture ones changed nothing. With Android's InOrOut-first test in the third edge it comes
// out the original's size, but that block then sits after the loop instead of inside it.
// (nbix; num2 replaced the reference with Android's GetNormalZ read, same result) Reading the plane through a
// reference, as the triangle is, took it from 2084 bytes to 488 (the first and
// second edges' interpolation now match, and the size is the original's). Left: a local 4 bytes lower than the
// original's in several slots (TempListX at esp+40h against 4ch), the third edge's interpolation, the x line of the
// world transform (the original multiplies pToList[C].x read from memory, not TempListX), and two base/index orders:
// the plane's [Tri*10 + array] (original [array + Tri*10]) and the bunch loop's Coors[C] lea. Tried without effect:
// each loop's counter shared or block-scoped (one at a time and all), Tri/StartTri/EndTri at the top, a counter of its
// own for the sections loop, the plane as a pointer/const reference/pointer sum, GetNormal through the plane
// (2587 bytes), a NumIndices local for StartStoring (fixes the lea in its inlined test but 2084 bytes), TempListX and
// NormOffSet non-const or at the top, the bunch copy by component or written as pointer sums, valued-locals probes 1-5,
// and the parentheses search (its one keep, ((ShadowZXFormed - ShadowDepth)), is fewer bytes but more instructions)
void CShadows::CastShadowEntityXY(CEntity *pEntity, float XMin, float YMin, float XMax, float YMax, CVector *pShadowPos,
                                  float ForwardX, float ForwardY, float SideX, float SideY, Int16 Brightness, UInt8 Red,
                                  UInt8 Green, UInt8 Blue, float ShadowDepth, float TextureScale, CPolyBunch **ppBunch,
                                  UInt8 *lightingMult, Int32 ShadowType)
{
    static CVector List[2][10];
    static CVector Texture[2][10];
    static CVector Points[4];
    CVector *pToList, *pFromList, *pToTexture, *pFromTexture;
    CVector Vtx1, Vtx2, Vtx3;
    Int32 i, PointsOnToList, PointsOnFromList;
    float DeltaX, DeltaY, Distance, OldDistance, Interp;
    Int16 InOrOut, ToList, FromList;
    // InOrOut's values: the DWARF's anonymous enum, declared in this function (Shadows.cpp:2579)
    enum
    {
        INOROUT_FIRST,  // the polygon's first point
        INOROUT_IN,
        INOROUT_OUT,
    };

    CColModel *pColModel = &CModelInfo::GetColModel(pEntity->GetModelIndex());
    CCollisionData *pColData = pColModel->GetCollisionData();
    if (!pColData || pColData->m_nNoOfTriangles == 0)
        return;

    CCollision::CalculateTrianglePlanes(pColModel);

    // FAKEMATCH (#2735): the brackets round ForwardTX's and SideTX's right-hand sides
    const float ForwardTX = (ForwardX * pEntity->GetMatrix().GetRight().x + ForwardY * pEntity->GetMatrix().GetRight().y);
    const float ForwardTY =
        ForwardX * pEntity->GetMatrix().GetForward().x + ForwardY * pEntity->GetMatrix().GetForward().y;
    const float SideTX = (SideX * pEntity->GetMatrix().GetRight().x + SideY * pEntity->GetMatrix().GetRight().y);
    const float SideTY = SideX * pEntity->GetMatrix().GetForward().x + SideY * pEntity->GetMatrix().GetForward().y;
    const float BaseX = pShadowPos->x - pEntity->GetPosition().x;
    const float BaseY = pShadowPos->y - pEntity->GetPosition().y;
    const float BaseTX = BaseX * pEntity->GetMatrix().GetRight().x + BaseY * pEntity->GetMatrix().GetRight().y;
    const float BaseTY = BaseX * pEntity->GetMatrix().GetForward().x + BaseY * pEntity->GetMatrix().GetForward().y;

    // FAKEMATCH (#2735): the brackets round Points[0]'s two sums (2535 bytes off without them); libGTASA's columns for
    // 2607-2608 are Android's, with no bracket
    Points[0].x = (BaseTX + ForwardTX - SideTX);
    Points[0].y = (BaseTY + ForwardTY - SideTY);
    Points[1].x = BaseTX + ForwardTX + SideTX;
    Points[1].y = BaseTY + ForwardTY + SideTY;
    Points[2].x = BaseTX - ForwardTX + SideTX;
    Points[2].y = BaseTY - ForwardTY + SideTY;
    Points[3].x = BaseTX - ForwardTX - SideTX;
    Points[3].y = BaseTY - ForwardTY - SideTY;

    const float ShadowZXFormed = pShadowPos->z - pEntity->GetPosition().z;

    float MinTX, MaxTX, MinTY, MaxTY;

    MinTX = CMaths::Min(CMaths::Min(Points[0].x, Points[1].x), CMaths::Min(Points[2].x, Points[3].x));
    MaxTX = CMaths::Max(CMaths::Max(Points[0].x, Points[1].x), CMaths::Max(Points[2].x, Points[3].x));
    MinTY = CMaths::Min(CMaths::Min(Points[0].y, Points[1].y), CMaths::Min(Points[2].y, Points[3].y));
    MaxTY = CMaths::Max(CMaths::Max(Points[0].y, Points[1].y), CMaths::Max(Points[2].y, Points[3].y));

    Int32 NumSect = pColData->m_useColModelSections ? pColData->GetNoOfColModelSections() : 1;

    for (i = 0; i < NumSect; i++)
    {
        bool bDoThisSegment = true;
        Int32 StartTri, EndTri;
        if (pColData->m_useColModelSections)
        {
            const CColModelSection &section = pColData->GetColModelSection(i);
            if (MaxTX > section.bb.m_vecMin.x && MinTX < section.bb.m_vecMax.x && MaxTY > section.bb.m_vecMin.y &&
                MinTY < section.bb.m_vecMax.y)
            {
                StartTri = section.startIndex;
                EndTri = section.endIndex + 1;
            }
            else
                bDoThisSegment = false;
        }
        else
        {
            StartTri = 0;
            EndTri = pColData->m_nNoOfTriangles;
        }

        if (bDoThisSegment)
        {
            for (int32 Tri = StartTri; Tri < EndTri; Tri++)
            {
                if (CMaths::Abs(pColData->m_pTrianglePlaneArray[Tri].GetNormalZ()) > 0.1f)
                {
                    CColTriangle &tri = pColData->m_pTriangleArray[Tri];
                    pColData->GetTrianglePoint(Vtx1, tri.m_nIndex1);
                    pColData->GetTrianglePoint(Vtx2, tri.m_nIndex2);
                    pColData->GetTrianglePoint(Vtx3, tri.m_nIndex3);

                    if (Vtx1.x > MinTX || Vtx2.x > MinTX || Vtx3.x > MinTX)
                        if (Vtx1.x < MaxTX || Vtx2.x < MaxTX || Vtx3.x < MaxTX)
                            if (Vtx1.y > MinTY || Vtx2.y > MinTY || Vtx3.y > MinTY)
                                if (Vtx1.y < MaxTY || Vtx2.y < MaxTY || Vtx3.y < MaxTY)
                                    if (Vtx1.z < ShadowZXFormed || Vtx2.z < ShadowZXFormed || Vtx3.z < ShadowZXFormed)
                                        if (Vtx1.z > (ShadowZXFormed - ShadowDepth) ||
                                            Vtx2.z > (ShadowZXFormed - ShadowDepth) ||
                                            Vtx3.z > (ShadowZXFormed - ShadowDepth))
                                        {
                                            List[0][0].x = Points[0].x;
                                            List[0][0].y = Points[0].y;
                                            List[0][1].x = Points[1].x;
                                            List[0][1].y = Points[1].y;
                                            List[0][2].x = Points[2].x;
                                            List[0][2].y = Points[2].y;
                                            List[0][3].x = Points[3].x;
                                            List[0][3].y = Points[3].y;
                                            Texture[0][0].x = 0.0f;
                                            Texture[0][0].y = 0.0f;
                                            Texture[0][1].x = 1.0f;
                                            Texture[0][1].y = 0.0f;
                                            Texture[0][2].x = 1.0f;
                                            Texture[0][2].y = 1.0f;
                                            Texture[0][3].x = 0.0f;
                                            Texture[0][3].y = 1.0f;

                                            PointsOnToList = 0;
                                            InOrOut = INOROUT_FIRST;
                                            PointsOnFromList = 4;
                                            ToList = 1;
                                            FromList = 0;

                                            pToList = List[ToList];
                                            pFromList = List[FromList];
                                            pToTexture = Texture[ToList];
                                            pFromTexture = Texture[FromList];

                                            for (Int32 Point = 0; Point < PointsOnFromList; Point++)
                                            {
                                                DeltaX = Vtx2.x - Vtx1.x;
                                                DeltaY = Vtx2.y - Vtx1.y;
                                                Distance = (pFromList[Point].x - Vtx1.x) * DeltaY -
                                                           (pFromList[Point].y - Vtx1.y) * DeltaX;
                                                if (Distance > 0.0f)
                                                {
                                                    switch (InOrOut)
                                                    {
                                                    case INOROUT_FIRST:
                                                        pToTexture[PointsOnToList].x = pFromTexture[Point].x;
                                                        pToTexture[PointsOnToList].y = pFromTexture[Point].y;
                                                        pToList[PointsOnToList].x = pFromList[Point].x;
                                                        pToList[PointsOnToList++].y = pFromList[Point].y;
                                                        break;
                                                    case INOROUT_IN:
                                                        pToTexture[PointsOnToList].x = pFromTexture[Point].x;
                                                        pToTexture[PointsOnToList].y = pFromTexture[Point].y;
                                                        pToList[PointsOnToList].x = pFromList[Point].x;
                                                        pToList[PointsOnToList++].y = pFromList[Point].y;
                                                        break;
                                                    case INOROUT_OUT:
                                                        OldDistance = (pFromList[Point - 1].x - Vtx1.x) * DeltaY -
                                                                      (pFromList[Point - 1].y - Vtx1.y) * DeltaX;
                                                        Interp = CMaths::Abs(OldDistance) /
                                                                 (CMaths::Abs(OldDistance) + CMaths::Abs(Distance));
                                                        pToTexture[PointsOnToList].x =
                                                            pFromTexture[Point].x * Interp +
                                                            pFromTexture[Point - 1].x * (1.0f - Interp);
                                                        pToTexture[PointsOnToList].y =
                                                            pFromTexture[Point].y * Interp +
                                                            pFromTexture[Point - 1].y * (1.0f - Interp);
                                                        pToList[PointsOnToList].x =
                                                            pFromList[Point].x * Interp +
                                                            pFromList[Point - 1].x * (1.0f - Interp);
                                                        pToList[PointsOnToList++].y =
                                                            pFromList[Point].y * Interp +
                                                            pFromList[Point - 1].y * (1.0f - Interp);
                                                        pToTexture[PointsOnToList].x = pFromTexture[Point].x;
                                                        pToTexture[PointsOnToList].y = pFromTexture[Point].y;
                                                        pToList[PointsOnToList].x = pFromList[Point].x;
                                                        pToList[PointsOnToList++].y = pFromList[Point].y;
                                                        break;
                                                    }
                                                    InOrOut = INOROUT_IN;
                                                }
                                                else
                                                {
                                                    switch (InOrOut)
                                                    {
                                                    case INOROUT_IN:
                                                        OldDistance = (pFromList[Point - 1].x - Vtx1.x) * DeltaY -
                                                                      (pFromList[Point - 1].y - Vtx1.y) * DeltaX;
                                                        Interp = CMaths::Abs(OldDistance) /
                                                                 (CMaths::Abs(OldDistance) + CMaths::Abs(Distance));
                                                        pToTexture[PointsOnToList].x =
                                                            pFromTexture[Point].x * Interp +
                                                            pFromTexture[Point - 1].x * (1.0f - Interp);
                                                        pToTexture[PointsOnToList].y =
                                                            pFromTexture[Point].y * Interp +
                                                            pFromTexture[Point - 1].y * (1.0f - Interp);
                                                        pToList[PointsOnToList].x =
                                                            pFromList[Point].x * Interp +
                                                            pFromList[Point - 1].x * (1.0f - Interp);
                                                        pToList[PointsOnToList++].y =
                                                            pFromList[Point].y * Interp +
                                                            pFromList[Point - 1].y * (1.0f - Interp);
                                                        break;
                                                    }
                                                    InOrOut = INOROUT_OUT;
                                                }
                                            }
                                            // FAKEMATCH (#2735): the brackets round the first product
                                            Distance =
                                                ((pFromList[0].x - Vtx1.x) * DeltaY) - (pFromList[0].y - Vtx1.y) * DeltaX;
                                            if ((Distance > 0.0f && InOrOut == INOROUT_OUT) ||
                                                (Distance <= 0.0f && InOrOut == INOROUT_IN))
                                            {
                                                OldDistance = (pFromList[PointsOnFromList - 1].x - Vtx1.x) * DeltaY -
                                                              (pFromList[PointsOnFromList - 1].y - Vtx1.y) * DeltaX;
                                                Interp = CMaths::Abs(OldDistance) /
                                                         (CMaths::Abs(OldDistance) + CMaths::Abs(Distance));
                                                pToTexture[PointsOnToList].x =
                                                    pFromTexture[0].x * Interp +
                                                    pFromTexture[PointsOnFromList - 1].x * (1.0f - Interp);
                                                pToTexture[PointsOnToList].y =
                                                    pFromTexture[0].y * Interp +
                                                    pFromTexture[PointsOnFromList - 1].y * (1.0f - Interp);
                                                pToList[PointsOnToList].x =
                                                    pFromList[0].x * Interp +
                                                    pFromList[PointsOnFromList - 1].x * (1.0f - Interp);
                                                pToList[PointsOnToList++].y =
                                                    pFromList[0].y * Interp +
                                                    pFromList[PointsOnFromList - 1].y * (1.0f - Interp);
                                            }

                                            PointsOnFromList = PointsOnToList;
                                            FromList = ToList;
                                            ToList = 1 - ToList;
                                            pFromList = List[FromList];
                                            pToList = List[ToList];
                                            pFromTexture = Texture[FromList];
                                            pToTexture = Texture[ToList];

                                            PointsOnToList = 0;
                                            InOrOut = INOROUT_FIRST;
                                            for (Int32 Point = 0; Point < PointsOnFromList; Point++)
                                            {
                                                DeltaX = Vtx3.x - Vtx2.x;
                                                DeltaY = Vtx3.y - Vtx2.y;
                                                Distance = (pFromList[Point].x - Vtx2.x) * DeltaY -
                                                           (pFromList[Point].y - Vtx2.y) * DeltaX;
                                                if (Distance > 0.0f)
                                                {
                                                    switch (InOrOut)
                                                    {
                                                    case INOROUT_FIRST:
                                                        pToTexture[PointsOnToList].x = pFromTexture[Point].x;
                                                        pToTexture[PointsOnToList].y = pFromTexture[Point].y;
                                                        pToList[PointsOnToList].x = pFromList[Point].x;
                                                        pToList[PointsOnToList++].y = pFromList[Point].y;
                                                        break;
                                                    case INOROUT_IN:
                                                        pToTexture[PointsOnToList].x = pFromTexture[Point].x;
                                                        pToTexture[PointsOnToList].y = pFromTexture[Point].y;
                                                        pToList[PointsOnToList].x = pFromList[Point].x;
                                                        pToList[PointsOnToList++].y = pFromList[Point].y;
                                                        break;
                                                    case INOROUT_OUT:
                                                        OldDistance = (pFromList[Point - 1].x - Vtx2.x) * DeltaY -
                                                                      (pFromList[Point - 1].y - Vtx2.y) * DeltaX;
                                                        Interp = CMaths::Abs(OldDistance) /
                                                                 (CMaths::Abs(OldDistance) + CMaths::Abs(Distance));
                                                        pToTexture[PointsOnToList].x =
                                                            pFromTexture[Point].x * Interp +
                                                            pFromTexture[Point - 1].x * (1.0f - Interp);
                                                        pToTexture[PointsOnToList].y =
                                                            pFromTexture[Point].y * Interp +
                                                            pFromTexture[Point - 1].y * (1.0f - Interp);
                                                        pToList[PointsOnToList].x =
                                                            pFromList[Point].x * Interp +
                                                            pFromList[Point - 1].x * (1.0f - Interp);
                                                        pToList[PointsOnToList++].y =
                                                            pFromList[Point].y * Interp +
                                                            pFromList[Point - 1].y * (1.0f - Interp);
                                                        pToTexture[PointsOnToList].x = pFromTexture[Point].x;
                                                        pToTexture[PointsOnToList].y = pFromTexture[Point].y;
                                                        pToList[PointsOnToList].x = pFromList[Point].x;
                                                        pToList[PointsOnToList++].y = pFromList[Point].y;
                                                        break;
                                                    }
                                                    InOrOut = INOROUT_IN;
                                                }
                                                else
                                                {
                                                    switch (InOrOut)
                                                    {
                                                    case INOROUT_IN:
                                                        OldDistance = (pFromList[Point - 1].x - Vtx2.x) * DeltaY -
                                                                      (pFromList[Point - 1].y - Vtx2.y) * DeltaX;
                                                        Interp = CMaths::Abs(OldDistance) /
                                                                 (CMaths::Abs(OldDistance) + CMaths::Abs(Distance));
                                                        pToTexture[PointsOnToList].x =
                                                            pFromTexture[Point].x * Interp +
                                                            pFromTexture[Point - 1].x * (1.0f - Interp);
                                                        pToTexture[PointsOnToList].y =
                                                            pFromTexture[Point].y * Interp +
                                                            pFromTexture[Point - 1].y * (1.0f - Interp);
                                                        pToList[PointsOnToList].x =
                                                            pFromList[Point].x * Interp +
                                                            pFromList[Point - 1].x * (1.0f - Interp);
                                                        pToList[PointsOnToList++].y =
                                                            pFromList[Point].y * Interp +
                                                            pFromList[Point - 1].y * (1.0f - Interp);
                                                        break;
                                                    }
                                                    InOrOut = INOROUT_OUT;
                                                }
                                            }
                                            // FAKEMATCH (#2735): the brackets round the first product
                                            Distance =
                                                ((pFromList[0].x - Vtx2.x) * DeltaY) - (pFromList[0].y - Vtx2.y) * DeltaX;
                                            if ((Distance > 0.0f && InOrOut == INOROUT_OUT) ||
                                                (Distance <= 0.0f && InOrOut == INOROUT_IN))
                                            {
                                                OldDistance = (pFromList[PointsOnFromList - 1].x - Vtx2.x) * DeltaY -
                                                              (pFromList[PointsOnFromList - 1].y - Vtx2.y) * DeltaX;
                                                Interp = CMaths::Abs(OldDistance) /
                                                         (CMaths::Abs(OldDistance) + CMaths::Abs(Distance));
                                                pToTexture[PointsOnToList].x =
                                                    pFromTexture[0].x * Interp +
                                                    pFromTexture[PointsOnFromList - 1].x * (1.0f - Interp);
                                                pToTexture[PointsOnToList].y =
                                                    pFromTexture[0].y * Interp +
                                                    pFromTexture[PointsOnFromList - 1].y * (1.0f - Interp);
                                                // FAKEMATCH (#2735): the brackets round the x line's first product and the y line's second
                                                pToList[PointsOnToList].x =
                                                    (pFromList[0].x * Interp) +
                                                    pFromList[PointsOnFromList - 1].x * (1.0f - Interp);
                                                pToList[PointsOnToList++].y =
                                                    pFromList[0].y * Interp +
                                                    (pFromList[PointsOnFromList - 1].y * (1.0f - Interp));
                                            }

                                            PointsOnFromList = PointsOnToList;
                                            FromList = ToList;
                                            ToList = 1 - ToList;
                                            pFromList = List[FromList];
                                            pToList = List[ToList];
                                            pFromTexture = Texture[FromList];
                                            pToTexture = Texture[ToList];

                                            PointsOnToList = 0;
                                            InOrOut = INOROUT_FIRST;
                                            for (Int32 Point = 0; Point < PointsOnFromList; Point++)
                                            {
                                                DeltaX = Vtx1.x - Vtx3.x;
                                                DeltaY = Vtx1.y - Vtx3.y;
                                                Distance = (pFromList[Point].x - Vtx3.x) * DeltaY -
                                                           (pFromList[Point].y - Vtx3.y) * DeltaX;
                                                if (Distance > 0.0f)
                                                {
                                                    switch (InOrOut)
                                                    {
                                                    case INOROUT_FIRST:
                                                        pToTexture[PointsOnToList].x = pFromTexture[Point].x;
                                                        pToTexture[PointsOnToList].y = pFromTexture[Point].y;
                                                        pToList[PointsOnToList].x = pFromList[Point].x;
                                                        pToList[PointsOnToList++].y = pFromList[Point].y;
                                                        break;
                                                    case INOROUT_IN:
                                                        pToTexture[PointsOnToList].x = pFromTexture[Point].x;
                                                        pToTexture[PointsOnToList].y = pFromTexture[Point].y;
                                                        pToList[PointsOnToList].x = pFromList[Point].x;
                                                        pToList[PointsOnToList++].y = pFromList[Point].y;
                                                        break;
                                                    case INOROUT_OUT:
                                                        OldDistance = (pFromList[Point - 1].x - Vtx3.x) * DeltaY -
                                                                      (pFromList[Point - 1].y - Vtx3.y) * DeltaX;
                                                        Interp = CMaths::Abs(OldDistance) /
                                                                 (CMaths::Abs(OldDistance) + CMaths::Abs(Distance));
                                                        pToTexture[PointsOnToList].x =
                                                            pFromTexture[Point].x * Interp +
                                                            pFromTexture[Point - 1].x * (1.0f - Interp);
                                                        pToTexture[PointsOnToList].y =
                                                            pFromTexture[Point].y * Interp +
                                                            pFromTexture[Point - 1].y * (1.0f - Interp);
                                                        pToList[PointsOnToList].x =
                                                            pFromList[Point].x * Interp +
                                                            pFromList[Point - 1].x * (1.0f - Interp);
                                                        pToList[PointsOnToList++].y =
                                                            pFromList[Point].y * Interp +
                                                            pFromList[Point - 1].y * (1.0f - Interp);
                                                        pToTexture[PointsOnToList].x = pFromTexture[Point].x;
                                                        pToTexture[PointsOnToList].y = pFromTexture[Point].y;
                                                        pToList[PointsOnToList].x = pFromList[Point].x;
                                                        pToList[PointsOnToList++].y = pFromList[Point].y;
                                                        break;
                                                    }
                                                    InOrOut = INOROUT_IN;
                                                }
                                                else
                                                {
                                                    switch (InOrOut)
                                                    {
                                                    case INOROUT_IN:
                                                        OldDistance = (pFromList[Point - 1].x - Vtx3.x) * DeltaY -
                                                                      (pFromList[Point - 1].y - Vtx3.y) * DeltaX;
                                                        Interp = CMaths::Abs(OldDistance) /
                                                                 (CMaths::Abs(OldDistance) + CMaths::Abs(Distance));
                                                        pToTexture[PointsOnToList].x =
                                                            pFromTexture[Point].x * Interp +
                                                            pFromTexture[Point - 1].x * (1.0f - Interp);
                                                        pToTexture[PointsOnToList].y =
                                                            pFromTexture[Point].y * Interp +
                                                            pFromTexture[Point - 1].y * (1.0f - Interp);
                                                        pToList[PointsOnToList].x =
                                                            pFromList[Point].x * Interp +
                                                            pFromList[Point - 1].x * (1.0f - Interp);
                                                        pToList[PointsOnToList++].y =
                                                            pFromList[Point].y * Interp +
                                                            pFromList[Point - 1].y * (1.0f - Interp);
                                                        break;
                                                    }
                                                    InOrOut = INOROUT_OUT;
                                                }
                                            }
                                            Distance =
                                                (pFromList[0].x - Vtx3.x) * DeltaY - (pFromList[0].y - Vtx3.y) * DeltaX;
                                            if ((Distance > 0.0f && InOrOut == INOROUT_OUT) ||
                                                (Distance <= 0.0f && InOrOut == INOROUT_IN))
                                            {
                                                OldDistance = (pFromList[PointsOnFromList - 1].x - Vtx3.x) * DeltaY -
                                                              (pFromList[PointsOnFromList - 1].y - Vtx3.y) * DeltaX;
                                                Interp = CMaths::Abs(OldDistance) /
                                                         (CMaths::Abs(OldDistance) + CMaths::Abs(Distance));
                                                pToTexture[PointsOnToList].x =
                                                    pFromTexture[0].x * Interp +
                                                    pFromTexture[PointsOnFromList - 1].x * (1.0f - Interp);
                                                pToTexture[PointsOnToList].y =
                                                    pFromTexture[0].y * Interp +
                                                    pFromTexture[PointsOnFromList - 1].y * (1.0f - Interp);
                                                pToList[PointsOnToList].x =
                                                    pFromList[0].x * Interp +
                                                    pFromList[PointsOnFromList - 1].x * (1.0f - Interp);
                                                pToList[PointsOnToList++].y =
                                                    pFromList[0].y * Interp +
                                                    pFromList[PointsOnFromList - 1].y * (1.0f - Interp);
                                            }

                                            if (PointsOnToList >= 3)
                                            {
                                                CVector normal;
                                                pColData->m_pTrianglePlaneArray[Tri].GetNormal(normal);
                                                const float NormOffSet = DotProduct(normal, Vtx1);
                                                // FAKEMATCH (#2735): the four brackets beyond the original's -(...) / normal.z.
                                                // The products' operands are the original's order, where Android has
                                                // normal's first: libGTASA's 3030-3031 put each `*` after pToList[C]'s
                                                // member (3030: `.x` at 42, `*` at 44, `+` at 55). Without the brackets
                                                // it is 1 byte off (+129a).
                                                for (int32 C = 0; C < PointsOnToList; C++)
                                                    pToList[C].z = (((-((pToList[C].x * normal.x + pToList[C].y * normal.y -
                                                                     NormOffSet)) /
                                                                   normal.z)));

                                                for (int32 C = 0; C < PointsOnToList; C++)
                                                {
                                                    const float TempListX = pToList[C].x;
                                                    pToList[C].x = pToList[C].x * pEntity->GetMatrix().GetRight().x +
                                                                   pToList[C].y * pEntity->GetMatrix().GetForward().x +
                                                                   pEntity->GetPosition().x;
                                                    pToList[C].y = TempListX * pEntity->GetMatrix().GetRight().y +
                                                                   pToList[C].y * pEntity->GetMatrix().GetForward().y +
                                                                   pEntity->GetPosition().y;
                                                    pToList[C].z = pEntity->GetPosition().z + pToList[C].z;
                                                }

                                                *lightingMult = pColData->m_pTriangleArray[Tri].m_nLighting;

                                                if (ppBunch)
                                                {
                                                    if (pEmptyBunchList)
                                                    {
                                                        CPolyBunch *pOurBunch = pEmptyBunchList;
                                                        pEmptyBunchList = pEmptyBunchList->pNext;
                                                        pOurBunch->pNext = *ppBunch;
                                                        *ppBunch = pOurBunch;
                                                        pOurBunch->NumPoints = PointsOnToList;
                                                        for (int32 C = 0; C < PointsOnToList; C++)
                                                        {
                                                            pOurBunch->Coors[C] = pToList[C];
                                                            pOurBunch->nTextureX[C] = pToTexture[C].x * 200.0f;
                                                            pOurBunch->nTextureY[C] = pToTexture[C].y * 200.0f;
                                                        }
                                                    }
                                                }
                                                else
                                                {
                                                    RwIm3DVertex *pVertices;
                                                    RwImVertexIndex *pIndices;
                                                    RenderBuffer::StartStoring((PointsOnToList - 2) * 3, PointsOnToList,
                                                                               &pIndices, &pVertices);
                                                    uint8 colR, colG, colB;
                                                    AffectColourWithLighting(ShadowType, *lightingMult, Red, Green,
                                                                             Blue, &colR, &colG, &colB);
                                                    for (int32 C = 0; C < PointsOnToList; C++)
                                                    {
                                                        RwIm3DVertexSetRGBA(&pVertices[C], colR, colG, colB,
                                                                            Brightness);
                                                        RwIm3DVertexSetU(&pVertices[C], pToTexture[C].x * TextureScale);
                                                        RwIm3DVertexSetV(&pVertices[C], pToTexture[C].y * TextureScale);
                                                        RwIm3DVertexSetPos(&pVertices[C], pToList[C].x, pToList[C].y,
                                                                           pToList[C].z + 0.06f);
                                                    }
                                                    for (int32 C = 0; C < (PointsOnToList - 2) * 3; C++)
                                                        pIndices[C] = ShadowIndexList[C];
                                                    RenderBuffer::StopStoring();
                                                }
                                            }
                                        }
                }
            }
        }
    }
}

struct ProjectionParam
{
    RwV3d at;  // 0x0
    RwMatrix invShdMatrix;  // 0xc
    RwUInt8 shadowValue;  // 0x4c
    RwBool fade;  // 0x50
    RwUInt32 numIm3DBatch;  // 0x54
    RwMatrix AtomicLTM;  // 0x58
};

// sub_709cf0. PC's doesn't push the triangle out along its normal again before projecting it, and lifts each vertex by
// 0.06. Only CastShadowEntityXYZ calls it, so cl gives it the triangle in ebx, the normal in eax and the param in edi
static CVector *IntersectEntityRenderTriangleCB(CVector *collTriangle, CVector *collNormal, void *data)
{
    ProjectionParam *param = (ProjectionParam *)data;
    RwV3d collVerts[3];

    RwV3dTransformPoints(collVerts, collTriangle, 3, &param->AtomicLTM);

    if (DotProduct(*collNormal, CVector(param->at)) > 0.0f)
        return collTriangle;

    RwV3d vShad[3];
    RwV3dTransformPoints(vShad, collVerts, 3, &param->invShdMatrix);

    const float ZCLIP = 0.0f;
    if (vShad[0].z < ZCLIP && vShad[1].z < ZCLIP && vShad[2].z < ZCLIP)
        return collTriangle;
    if (vShad[0].x < 0.0f && vShad[1].x < 0.0f && vShad[2].x < 0.0f)
        return collTriangle;
    if (vShad[0].x > 1.0f && vShad[1].x > 1.0f && vShad[2].x > 1.0f)
        return collTriangle;
    if (vShad[0].y < 0.0f && vShad[1].y < 0.0f && vShad[2].y < 0.0f)
        return collTriangle;
    if (vShad[0].y > 1.0f && vShad[1].y > 1.0f && vShad[2].y > 1.0f)
        return collTriangle;

    {
        RwIm3DVertex *pVertices;
        RwIm3DVertex *imv;
        RwImVertexIndex *pIndices;

        RenderBuffer::StartStoring(3, 3, &pIndices, &pVertices);
        imv = pVertices;

        RwIm3DVertexSetPos(&imv[0], collVerts[0].x, collVerts[0].y, collVerts[0].z + 0.06f);
        RwIm3DVertexSetPos(&imv[1], collVerts[1].x, collVerts[1].y, collVerts[1].z + 0.06f);
        RwIm3DVertexSetPos(&imv[2], collVerts[2].x, collVerts[2].y, collVerts[2].z + 0.06f);

        RwIm3DVertexSetU(&imv[0], vShad[0].x);
        RwIm3DVertexSetU(&imv[1], vShad[1].x);
        RwIm3DVertexSetU(&imv[2], vShad[2].x);

        RwIm3DVertexSetV(&imv[0], vShad[0].y);
        RwIm3DVertexSetV(&imv[1], vShad[1].y);
        RwIm3DVertexSetV(&imv[2], vShad[2].y);

        if (param->fade)
        {
            RwReal fadeVal = 1.0f - vShad[0].z * vShad[0].z;
            RwUInt8 val = (fadeVal < 0.0f) ? 0 : (RwUInt8)(fadeVal * param->shadowValue);
            RwIm3DVertexSetRGBA(&imv[0], val, val, val, val);

            fadeVal = 1.0f - vShad[1].z * vShad[1].z;
            val = (fadeVal < 0.0f) ? 0 : (RwUInt8)(fadeVal * param->shadowValue);
            RwIm3DVertexSetRGBA(&imv[1], val, val, val, val);

            fadeVal = 1.0f - vShad[2].z * vShad[2].z;
            val = (fadeVal < 0.0f) ? 0 : (RwUInt8)(fadeVal * param->shadowValue);
            RwIm3DVertexSetRGBA(&imv[2], val, val, val, val);
        }
        else
        {
            RwUInt8 val = param->shadowValue;
            RwIm3DVertexSetRGBA(&imv[0], val, val, val, val);
            RwIm3DVertexSetRGBA(&imv[1], val, val, val, val);
            RwIm3DVertexSetRGBA(&imv[2], val, val, val, val);
        }

        pIndices[0] = 0;
        pIndices[1] = 1;
        pIndices[2] = 2;

        RenderBuffer::StopStoring();
    }

    return collTriangle;
}

// PC tilts the shadow camera's matrix by -45 degrees about x first, scales x and y by 0.9 of the view window and z by
// 0.8 of it, translates by 0.5 in x only, and tests a sphere of 2 placed 1.1 times the shadow's forward vector back from
// the clump's centre and 0.5 down
void CShadows::CastShadowEntityXYZ(CEntity *pEntity, CVector *pShadowPos, float ForwardX, float ForwardY, float SideX,
                                   float SideY, Int16 Brightness, UInt8 Red, UInt8 Green, UInt8 Blue,
                                   float ShadowDepth, float TextureScale, CPolyBunch **ppBunch,
                                   CRealTimeShadow *pRealTimeShadow, UInt8 *lightingMult)
{
    if (pRealTimeShadow)
    {
        CShadowCamera *shadowCamera = pRealTimeShadow->GetShadowCamera();

        CColModel *pColModel = &CModelInfo::GetColModel(pEntity->GetModelIndex());
        CCollisionData *pColData = pColModel->GetCollisionData();

        if (pColData)
        {
            CCollision::CalculateTrianglePlanes(pColModel);

            RwMatrix shadowMatrix = *RwFrameGetMatrix(RwCameraGetFrame(shadowCamera->GetRwCamera()));

            // The block is the original's scope for Xaxis: a local whose address goes to a call is live with everything in
            // its scope (the frame log's `live:` lists every variable without the block), and the original's Xaxis
            // shares the slot center and collNormal use later, so its scope ended here
            {
                const RwV3d Xaxis = {1.0f, 0.0f, 0.0f};
                RwMatrixRotate(&shadowMatrix, &Xaxis, -45.0f, rwCOMBINEPRECONCAT);
            }

            ProjectionParam param;

            param.at = shadowMatrix.at;
            pEntity->GetMatrix().CopyToRwMatrix(&param.AtomicLTM);

            RwMatrixInvert(&param.invShdMatrix, &shadowMatrix);

            const float radius = shadowCamera->GetRwCamera()->viewWindow.x;

            RwV3d scl;
            scl.x = scl.y = -0.5f / (radius * 0.9f);
            scl.z = 1.0f / (radius * 0.8f);
            RwMatrixScale(&param.invShdMatrix, &scl, rwCOMBINEPOSTCONCAT);

            RwV3d tr;
            tr.x = 0.5f;
            tr.y = 0.0f;
            tr.z = 0.0f;
            RwMatrixTranslate(&param.invShdMatrix, &tr, rwCOMBINEPOSTCONCAT);

            param.fade = FALSE;
            param.shadowValue = Brightness;

            const float MAX_COLL_DIST = 2.0f;

            RwMatrix LTMmatrix;
            pEntity->GetMatrix().CopyToRwMatrix(&LTMmatrix);
            RwMatrix invLTMmatrix;
            RwMatrixInvert(&invLTMmatrix, &LTMmatrix);

            RwSphere collSphereObj;
            {
                RwSphere *pCollSphereWorld = pRealTimeShadow->GetClumpWorldBoundingSphere();

                CVector center = pCollSphereWorld->center;
                center += CVector(ForwardX * -1.1f, ForwardY * -1.1f, -0.5f);

                RwV3dTransformPoints(&collSphereObj.center, &center, 1, &invLTMmatrix);
                collSphereObj.radius = MAX_COLL_DIST;
            }

            CColSphere collSphereObj2;
            collSphereObj2.Set(collSphereObj.radius, CVector(collSphereObj.center), 0, 0, 255);

            for (Int32 Tri = 0; Tri < pColData->m_nNoOfTriangles; Tri++)
            {
                CVector collTriangle[3];

                const UInt16 Index1 = pColData->m_pTriangleArray[Tri].m_nIndex1;
                const UInt16 Index2 = pColData->m_pTriangleArray[Tri].m_nIndex2;
                const UInt16 Index3 = pColData->m_pTriangleArray[Tri].m_nIndex3;

                pColData->GetTrianglePoint(collTriangle[0], Index1);
                pColData->GetTrianglePoint(collTriangle[1], Index2);
                pColData->GetTrianglePoint(collTriangle[2], Index3);

                if (CCollision::TestSphereTriangle(collSphereObj2, pColData->m_pTriCompressedVectorArray,
                                                   pColData->m_pTriangleArray[Tri],
                                                   pColData->m_pTrianglePlaneArray[Tri]))
                {
                    const float NORMAL_SCALE = 0.028f;
                    CVector collNormal;
                    collNormal.x = pColData->m_pTrianglePlaneArray[Tri].GetNormalX();
                    collNormal.y = pColData->m_pTrianglePlaneArray[Tri].GetNormalY();
                    collNormal.z = pColData->m_pTrianglePlaneArray[Tri].GetNormalZ();

                    CVector collNormalScaled = collNormal * NORMAL_SCALE;
                    collTriangle[0] += collNormalScaled;
                    collTriangle[1] += collNormalScaled;
                    collTriangle[2] += collNormalScaled;

                    if (IntersectEntityRenderTriangleCB(collTriangle, &collNormal, &param) == NULL)
                        return;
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

// PC has no texture reloading for Android's shadow setting
void CShadows::UpdatePermanentShadows()
{
    for (Int32 C = 0; C < 48; C++)
    {
        if (aPermanentShadows[C].Type != SHAD_TYPE_NONE)
        {
            UInt32 UnderWay = CTimer::GetTimeInMilliseconds() - aPermanentShadows[C].StartTime;
            if (UnderWay >= aPermanentShadows[C].Duration)
            {
                aPermanentShadows[C].Type = SHAD_TYPE_NONE;
            }
            else if (UnderWay < aPermanentShadows[C].Duration * 3 / 4)
            {
                if (!StoreStaticShadow(
                        (UInt32)&aPermanentShadows[C], aPermanentShadows[C].Type, aPermanentShadows[C].pTex,
                        &aPermanentShadows[C].Coors, aPermanentShadows[C].ForwardX, aPermanentShadows[C].ForwardY,
                        aPermanentShadows[C].SideX, aPermanentShadows[C].SideY, aPermanentShadows[C].Brightness,
                        aPermanentShadows[C].Red, aPermanentShadows[C].Green, aPermanentShadows[C].Blue,
                        aPermanentShadows[C].ShadowDepth, 1.0f, 40.0f, false, 0.0f))
                {
                    if (aPermanentShadows[C].Type != SHAD_TYPE_SCRIPT_OIL)
                        aPermanentShadows[C].Type = SHAD_TYPE_NONE;
                }
            }
            else
            {
                const float Mult = 1.0f - (float)(UnderWay - aPermanentShadows[C].Duration * 3 / 4) /
                                              (float)(aPermanentShadows[C].Duration / 4);
                if (!StoreStaticShadow(
                        (UInt32)&aPermanentShadows[C], aPermanentShadows[C].Type, aPermanentShadows[C].pTex,
                        &aPermanentShadows[C].Coors, aPermanentShadows[C].ForwardX, aPermanentShadows[C].ForwardY,
                        aPermanentShadows[C].SideX, aPermanentShadows[C].SideY, aPermanentShadows[C].Brightness * Mult,
                        aPermanentShadows[C].Red * Mult, aPermanentShadows[C].Green * Mult,
                        aPermanentShadows[C].Blue * Mult, aPermanentShadows[C].ShadowDepth, 1.0f, 40.0f, false, 0.0f))
                {
                    if (aPermanentShadows[C].Type != SHAD_TYPE_SCRIPT_OIL)
                        aPermanentShadows[C].Type = SHAD_TYPE_NONE;
                }
            }
        }
    }

    if ((CTimer::m_FrameCounter & 3) == 0)
    {
        for (Int32 C = 0; C < 48; C++)
        {
            if (aPermanentShadows[C].Type != SHAD_TYPE_OIL_BURNING)
                continue;

            aPermanentShadows[C].Type = SHAD_TYPE_OIL_DONE_BURNING;
            aPermanentShadows[C].StartTime = CTimer::GetTimeInMilliseconds();
            aPermanentShadows[C].Duration = 2000;

            float ClosestDist = 3.0f;
            Int32 Closest = -1;
            for (Int32 C2 = 0; C2 < 48; C2++)
            {
                if (aPermanentShadows[C2].Type == SHAD_TYPE_OIL || aPermanentShadows[C2].Type == SHAD_TYPE_SCRIPT_OIL)
                {
                    float Dist = (aPermanentShadows[C].Coors - aPermanentShadows[C2].Coors).Magnitude();
                    if (Dist < ClosestDist)
                    {
                        ClosestDist = Dist;
                        Closest = C2;
                    }
                }
            }

            if (Closest >= 0)
            {
                aPermanentShadows[Closest].Type = SHAD_TYPE_OIL_JUST_IGNITED;
                gFireManager.StartFire(aPermanentShadows[Closest].Coors, 1.8f, false, NULL, 2000, 0, true);

                float DirX = aPermanentShadows[Closest].Coors.x - aPermanentShadows[C].Coors.x;
                float DirY = aPermanentShadows[Closest].Coors.y - aPermanentShadows[C].Coors.y;
                ClosestDist = 3.0f;
                Closest = -1;
                for (Int32 C2 = 0; C2 < 48; C2++)
                {
                    if (aPermanentShadows[C2].Type == SHAD_TYPE_OIL ||
                        aPermanentShadows[C2].Type == SHAD_TYPE_SCRIPT_OIL)
                    {
                        float Dist = (aPermanentShadows[C].Coors - aPermanentShadows[C2].Coors).Magnitude();
                        if (Dist < ClosestDist &&
                            (aPermanentShadows[C2].Coors.x - aPermanentShadows[C].Coors.x) * DirX +
                                    (aPermanentShadows[C2].Coors.y - aPermanentShadows[C].Coors.y) * DirY <
                                0.0f)
                        {
                            ClosestDist = Dist;
                            Closest = C2;
                        }
                    }
                }

                if (Closest >= 0)
                {
                    aPermanentShadows[Closest].Type = SHAD_TYPE_OIL_JUST_IGNITED;
                    gFireManager.StartFire(aPermanentShadows[Closest].Coors, 1.8f, false, NULL, 2000, 0, true);
                }
            }
        }

        for (Int32 C = 0; C < 48; C++)
        {
            if (aPermanentShadows[C].Type == SHAD_TYPE_OIL_JUST_IGNITED)
                aPermanentShadows[C].Type = SHAD_TYPE_OIL_BURNING;
        }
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

// PC writes out MAX(ForwardX, -SideY) at each call, where Android keeps it in Size, and has COLMISSIONMARKER's
// values as constants
void CShadows::RenderIndicatorShadow(UInt32 ID, UInt8 Type, RwTexture *pTexture, CVector *pCoors, float ForwardX,
                                     float ForwardY, float SideX, float SideY, Int16 Brightness)
{
    CVector Pos = *pCoors;
    C3dMarkers::PlaceMarkerSet(ID, MARKER3D_CYLINDER2, Pos, MAX(ForwardX, -SideY) * 0.8f, 255, 0, 0, 255, 2048, 0.2f,
                               0);
    C3dMarkers::PlaceMarkerSet(ID, MARKER3D_CYLINDER2, Pos, MAX(ForwardX, -SideY) * 0.9f, 255, 0, 0, 255, 2048, 0.2f,
                               0);
    C3dMarkers::PlaceMarkerSet(ID, MARKER3D_CYLINDER2, Pos, MAX(ForwardX, -SideY), 255, 0, 0, 255, 2048, 0.2f, 0);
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
