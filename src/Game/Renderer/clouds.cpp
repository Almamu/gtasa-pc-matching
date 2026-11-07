#include "clouds.h"
#include "PostEffects.h"
#include "Sprite.h"
#include "weather.h"
#include "zonecull.h"
#include "../Core/Camera.h"
#include "../Core/Game.h"
#include "../Core/General.h"
#include "../Core/TimeCycle.h"
#include "../Core/player.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"
#include "../Peds/PlayerPed.h"
#include "../RwStuff/TxdStore.h"
#include "../RwStuff/setup.h"

static float fgMovingFogAlphaFader = 1.0f;

void CClouds::Init()
{
    CTxdStore::PushCurrentTxd();
    CTxdStore::SetCurrentTxd(CTxdStore::FindTxdSlot("particle"));
    gpCloudTex[0] = RwTextureRead("cloud1", NULL);
    gpCloudTex[1] = RwTextureRead("cloudmasked", NULL);
    gpMoonMask = RwTextureRead("lunar", "lunarm");
    ms_vc.pTexture[V_CLOUD_TEXTURE_1] = RwTextureRead("cloudhigh", "cloudhighm");
    CTxdStore::PopCurrentTxd();
    CloudRotation = 0.0f;
    VolumetricCloudsInit();
    MovingFogInit();
}

void CClouds::Shutdown()
{
    RwTextureDestroy(gpCloudTex[0]);
    gpCloudTex[0] = NULL;
    RwTextureDestroy(gpCloudTex[1]);
    gpCloudTex[1] = NULL;
    RwTextureDestroy(ms_vc.pTexture[V_CLOUD_TEXTURE_1]);
    ms_vc.pTexture[V_CLOUD_TEXTURE_1] = NULL;
}

void CClouds::Update()
{
    float AngleDiff = CMaths::Sin(TheCamera.Orientation - 0.85f);
    CloudRotation += AngleDiff * CWeather::Wind * 0.001f;
    IndividualRotation += (CTimer::GetTimeStep() * CWeather::Wind * 0.5f + 0.3f) * 60.0f;
}

void CClouds::SetUpOneSkyPoly(CVector Coors1, CVector Coors2, CVector Coors3, CVector Coors4, UInt8 R_1and2,
                              UInt8 G_1and2, UInt8 B_1and2, UInt8 R_3and4, UInt8 G_3and4, UInt8 B_3and4)
{
    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 0], R_1and2, G_1and2, B_1and2, 255);
    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 0], Coors1.x, Coors1.y, Coors1.z);
    RwIm3DVertexSetU(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 0], 0.0f);
    RwIm3DVertexSetV(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 0], 0.0f);

    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 1], R_1and2, G_1and2, B_1and2, 255);
    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 1], Coors2.x, Coors2.y, Coors2.z);
    RwIm3DVertexSetU(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 1], 0.0f);
    RwIm3DVertexSetV(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 1], 0.0f);

    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 2], R_3and4, G_3and4, B_3and4, 255);
    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 2], Coors3.x, Coors3.y, Coors3.z);
    RwIm3DVertexSetU(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 2], 0.0f);
    RwIm3DVertexSetV(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 2], 0.0f);

    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 3], R_3and4, G_3and4, B_3and4, 255);
    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 3], Coors4.x, Coors4.y, Coors4.z);
    RwIm3DVertexSetU(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 3], 0.0f);
    RwIm3DVertexSetV(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 3], 0.0f);

    TempBufferRenderIndexList[TempBufferIndicesStored + 0] = TempBufferVerticesStored + 0;
    TempBufferRenderIndexList[TempBufferIndicesStored + 1] = TempBufferVerticesStored + 2;
    TempBufferRenderIndexList[TempBufferIndicesStored + 2] = TempBufferVerticesStored + 1;
    TempBufferRenderIndexList[TempBufferIndicesStored + 3] = TempBufferVerticesStored + 1;
    TempBufferRenderIndexList[TempBufferIndicesStored + 4] = TempBufferVerticesStored + 2;
    TempBufferRenderIndexList[TempBufferIndicesStored + 5] = TempBufferVerticesStored + 3;

    TempBufferIndicesStored += 6;
    TempBufferVerticesStored += 4;
}

void CClouds::VolumetricCloudsInit()
{
    float sizeX = 1.0f;
    float sizeY = 1.0f;
    float sizeZ = 1.0f;

    float halfSizeX = sizeX * 0.5f;
    float halfSizeY = sizeY * 0.5f;
    float halfSizeZ = sizeZ * 0.5f;

    Int32 n = 0;

    // quad facing y
    ms_vc.quadNormal[0].x = 0.0f;
    ms_vc.quadNormal[0].y = 1.0f;
    ms_vc.quadNormal[0].z = 0.0f;

    ms_vc.modelX[n] = -halfSizeX;
    ms_vc.modelY[n] = 0.0f;
    ms_vc.modelZ[n] = halfSizeZ;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = halfSizeX;
    ms_vc.modelY[n] = 0.0f;
    ms_vc.modelZ[n] = halfSizeZ;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = -halfSizeX;
    ms_vc.modelY[n] = 0.0f;
    ms_vc.modelZ[n] = -halfSizeZ;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    ms_vc.modelX[n] = halfSizeX;
    ms_vc.modelY[n] = 0.0f;
    ms_vc.modelZ[n] = halfSizeZ;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = halfSizeX;
    ms_vc.modelY[n] = 0.0f;
    ms_vc.modelZ[n] = -halfSizeZ;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    ms_vc.modelX[n] = -halfSizeX;
    ms_vc.modelY[n] = 0.0f;
    ms_vc.modelZ[n] = -halfSizeZ;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    // quad facing z
    ms_vc.quadNormal[1].x = 0.0f;
    ms_vc.quadNormal[1].y = 0.0f;
    ms_vc.quadNormal[1].z = 1.0f;

    ms_vc.modelX[n] = -halfSizeX;
    ms_vc.modelY[n] = halfSizeY;
    ms_vc.modelZ[n] = 0.0f;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = halfSizeX;
    ms_vc.modelY[n] = halfSizeY;
    ms_vc.modelZ[n] = 0.0f;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = -halfSizeX;
    ms_vc.modelY[n] = -halfSizeY;
    ms_vc.modelZ[n] = 0.0f;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    ms_vc.modelX[n] = halfSizeX;
    ms_vc.modelY[n] = halfSizeY;
    ms_vc.modelZ[n] = 0.0f;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = halfSizeX;
    ms_vc.modelY[n] = -halfSizeY;
    ms_vc.modelZ[n] = 0.0f;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    ms_vc.modelX[n] = -halfSizeX;
    ms_vc.modelY[n] = -halfSizeY;
    ms_vc.modelZ[n] = 0.0f;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    // quad facing x
    ms_vc.quadNormal[2].x = 1.0f;
    ms_vc.quadNormal[2].y = 0.0f;
    ms_vc.quadNormal[2].z = 0.0f;

    ms_vc.modelX[n] = 0.0f;
    ms_vc.modelY[n] = -halfSizeY;
    ms_vc.modelZ[n] = halfSizeZ;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = 0.0f;
    ms_vc.modelY[n] = halfSizeY;
    ms_vc.modelZ[n] = halfSizeZ;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = 0.0f;
    ms_vc.modelY[n] = -halfSizeY;
    ms_vc.modelZ[n] = -halfSizeZ;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    ms_vc.modelX[n] = 0.0f;
    ms_vc.modelY[n] = halfSizeY;
    ms_vc.modelZ[n] = halfSizeZ;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = 0.0f;
    ms_vc.modelY[n] = halfSizeY;
    ms_vc.modelZ[n] = -halfSizeZ;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    ms_vc.modelX[n] = 0.0f;
    ms_vc.modelY[n] = -halfSizeY;
    ms_vc.modelZ[n] = -halfSizeZ;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    for (Int32 i = 0; i < NUM_VOLUMETRIC_CLOUDS; i++)
    {
        ms_vc.bUsed[i] = false;
        ms_vc.bJustCreated[i] = false;
    }
}

Int32 CClouds::VolumetricClouds_GetFirstFreeSlot()
{
    for (Int32 i = 0; i < m_VolumetricCloudsUsedNum; i++)
    {
        if (!ms_vc.bUsed[i])
            return i;
    }
    return -1;
}

void CClouds::VolumetricClouds_Delete(Int32 id)
{
    if (id < 0)
        id = 0;
    if (id > NUM_VOLUMETRIC_CLOUDS - 1)
        id = NUM_VOLUMETRIC_CLOUDS - 1;

    ms_vc.bUsed[id] = false;
    ms_vc.bJustCreated[id] = false;
}

Int32 CClouds::VolumetricClouds_Create(CVector *pPos)
{
    float fSizeFactor = CGeneral::GetRandomNumberInRange(1.0f, 5.0f);

    float minRandomSizeX = 20.0f * fSizeFactor;
    float maxRandomSizeX = 100.0f * fSizeFactor;

    float minRandomSizeY = 20.0f * fSizeFactor;
    float maxRandomSizeY = 100.0f * fSizeFactor;

    float minRandomSizeZ = 20.0f * fSizeFactor;
    float maxRandomSizeZ = 40.0f * fSizeFactor;

    if (pPos)
    {
        CVector pos = *pPos;
        Int32 numCloudModelsPerCloud = 5;
        Int32 randomPositionShift = fSizeFactor * 3.0f;

        for (Int32 n = 0; n < numCloudModelsPerCloud; n++)
        {
            Int32 i = VolumetricClouds_GetFirstFreeSlot();
            if (i == -1)
                return -1;

            ms_vc.bUsed[i] = true;
            ms_vc.bJustCreated[i] = true;

            ms_vc.alpha[i] = CGeneral::GetRandomNumberInRange(36, 128);

            ms_vc.size[i].x = CGeneral::GetRandomNumberInRange(minRandomSizeX, maxRandomSizeX);
            ms_vc.size[i].y = CGeneral::GetRandomNumberInRange(minRandomSizeY, maxRandomSizeY);
            ms_vc.size[i].z = CGeneral::GetRandomNumberInRange(minRandomSizeZ, maxRandomSizeZ);

            // FAKEMATCH (no issue yet: opening it was refused): the original calls
            // CGeneral::GetRandomNumberInRange(-randomPositionShift, randomPositionShift) with Android's body for it
            // (min + (int32)(num * (max - min)), as its out-of-line copy at 407180 has), where General.h has the form the
            // alpha line above needs; a plain expression folds max - min to 2 * shift, and only these blocks match
            {
                Int32 min = -randomPositionShift;
                Int32 max = randomPositionShift;
                float num = CGeneral::GetRandomNumber16() * (1.0f / 32768.0f);
                ms_vc.pos[i].x = pos.x + (min + (Int32)(num * (max - min)));
            }
            {
                Int32 min = -randomPositionShift;
                Int32 max = randomPositionShift;
                float num = CGeneral::GetRandomNumber16() * (1.0f / 32768.0f);
                ms_vc.pos[i].y = pos.y + (min + (Int32)(num * (max - min)));
            }
            {
                Int32 min = -randomPositionShift;
                Int32 max = randomPositionShift;
                float num = CGeneral::GetRandomNumber16() * (1.0f / 32768.0f);
                ms_vc.pos[i].z = pos.z + (min + (Int32)(num * (max - min)));
            }

            // FAKEMATCH (no issue yet: opening it was refused): Android copies the whole vector, which here keeps
            // &ms_vc.pos[i] in a register and spills n
            pos.x = ms_vc.pos[i].x;
            pos.y = ms_vc.pos[i].y;
            pos.z = ms_vc.pos[i].z;
        }
    }
    else
    {
        float maxRandomDistanceX = m_fVolumetricCloudMaxDistance;
        float maxRandomDistanceY = m_fVolumetricCloudMaxDistance;
        // the global again, not maxRandomDistanceX as Android has: the asm loads it three times
        float maxRandomDistanceZ = m_fVolumetricCloudMaxDistance * 0.25f;

        CVector posMain = TheCamera.GetPosition();

        for (Int32 i = 0; i < NUM_VOLUMETRIC_CLOUDS; i++)
        {
            ms_vc.bUsed[i] = true;
            ms_vc.bJustCreated[i] = true;

            ms_vc.alpha[i] = CGeneral::GetRandomNumberInRange(36, 128);

            ms_vc.size[i].x = CGeneral::GetRandomNumberInRange(minRandomSizeX, maxRandomSizeX);
            ms_vc.size[i].y = CGeneral::GetRandomNumberInRange(minRandomSizeY, maxRandomSizeY);
            ms_vc.size[i].z = CGeneral::GetRandomNumberInRange(minRandomSizeZ, maxRandomSizeZ);

            ms_vc.pos[i].x = posMain.x + CGeneral::GetRandomNumberInRange(-maxRandomDistanceX, maxRandomDistanceX);
            ms_vc.pos[i].y = posMain.y + CGeneral::GetRandomNumberInRange(-maxRandomDistanceY, maxRandomDistanceY);
            ms_vc.pos[i].z = posMain.z + CGeneral::GetRandomNumberInRange(-maxRandomDistanceZ, maxRandomDistanceZ);
        }
    }

    return -1;
}

float CClouds::VolumetricCloudsGetMaxDistance()
{
    // not Android's CMaths::Min(farPlane, 600.0f): the asm loads 600 first and keeps a copy of farPlane
    float maxDistance = 600.0f;
    float farPlane = RwCameraGetFarClipPlane(Scene.camera);

    if (farPlane < maxDistance)
        maxDistance = farPlane;

    return maxDistance;
}

void CClouds::MovingFogInit()
{
    ms_mf.quadVT[0] = 0;
    ms_mf.quadVT[1] = 1;
    ms_mf.quadVT[2] = 2;
    ms_mf.quadVT[3] = 0;
    ms_mf.quadVT[4] = 2;
    ms_mf.quadVT[5] = 3;

    for (Int32 i = 0; i < NUM_MOVING_FOG; i++)
        ms_mf.bUsed[i] = false;

    ms_mf.windVector.x = 0.06f;
    ms_mf.windVector.y = 0.06f;
    ms_mf.windVector.z = 0.0f;
}

float CClouds::MovingFog_GetFXIntensity()
{
    return CWeather::Foggyness_SF;
}

CVector CClouds::MovingFog_GetWind()
{
    return ms_mf.windVector;
}

Int32 CClouds::MovingFog_GetFirstFreeSlot()
{
    for (Int32 i = 0; i < NUM_MOVING_FOG; i++)
    {
        if (!ms_mf.bUsed[i])
            return i;
    }
    return -1;
}

void CClouds::MovingFog_Delete(Int32 id)
{
    if (id < 0)
        id = 0;
    if (id > NUM_MOVING_FOG - 1)
        id = NUM_MOVING_FOG - 1;

    ms_mf.bUsed[id] = false;
}

void CClouds::MovingFog_Create(CVector *pPos)
{
    Int32 i = MovingFog_GetFirstFreeSlot();
    if (i == -1)
        return;

    CVector posCreation = *pPos;

    ms_mf.pos[i].x = CGeneral::GetRandomNumberInRange(-58.0f, 58.0f);
    ms_mf.pos[i].y = CGeneral::GetRandomNumberInRange(-58.0f, 58.0f);
    ms_mf.pos[i].z = CGeneral::GetRandomNumberInRange(-5.0f, 5.0f);
    ms_mf.pos[i] += posCreation;

    ms_mf.fSize[i] = CGeneral::GetRandomNumberInRange(4.0f, 10.0f);
    ms_mf.fAlpha[i] = 1.0f;
    ms_mf.fAlphaMax[i] = CGeneral::GetRandomNumberInRange(8.0f, 20.0f);
    ms_mf.fSpeedFactor[i] = CGeneral::GetRandomNumberInRange(0.5f, 1.2f);

    ms_mf.bUsed[i] = true;
}

void CClouds::MovingFog_Update()
{
    if (MovingFog_GetFXIntensity() == 0.0f)
        return;

    CVector posCamera = TheCamera.GetPosition();

    float fDistanceMax = 60.0f;

    CVector wind = MovingFog_GetWind();

    for (Int32 i = 0; i < NUM_MOVING_FOG; i++)
    {
        float fDistance = (ms_mf.pos[i] - posCamera).Magnitude();

        if (ms_mf.bUsed[i])
        {
            ms_mf.pos[i].x += wind.x * ms_mf.fSpeedFactor[i];
            ms_mf.pos[i].y += wind.y * ms_mf.fSpeedFactor[i];

            if (fDistance > fDistanceMax)
            {
                ms_mf.fAlpha[i] -= CTimer::GetTimeStep();
                if (ms_mf.fAlpha[i] <= 0.0f)
                    MovingFog_Delete(i);
            }
            else
            {
                ms_mf.fAlpha[i] += CTimer::GetTimeStep();
                if (ms_mf.fAlpha[i] > ms_mf.fAlphaMax[i])
                    ms_mf.fAlpha[i] = ms_mf.fAlphaMax[i];
            }
        }
        else
        {
            MovingFog_Create(&posCamera);
        }
    }
}

void CClouds::MovingFogRender()
{
    if (MovingFog_GetFXIntensity() == 0.0f)
        return;

    if (CGame::currArea != AREA_MAIN_MAP || FindPlayerPed(-1)->GetAreaCode() != AREA_MAIN_MAP)
        return;

    float fadeSpeedFactor = 1.0f / 300.0f;
    float fadeValue = CTimer::GetTimeStep() * fadeSpeedFactor;

    if (!CCullZones::CamNoRain() || !CCullZones::PlayerNoRain())
    {
        fgMovingFogAlphaFader += fadeValue;
        if (fgMovingFogAlphaFader > 1.0f)
            fgMovingFogAlphaFader = 1.0f;
    }
    else
    {
        fgMovingFogAlphaFader -= fadeValue;
        if (fgMovingFogAlphaFader < 0.0f)
            fgMovingFogAlphaFader = 0.0f;
    }

    if (CWeather::UnderWaterness >= CPostEffects::GetWaterFXStartUnderWaterness())
        fgMovingFogAlphaFader = 0.0f;

    if (fgMovingFogAlphaFader == 0.0f)
        return;

    CVector posCamera = TheCamera.GetPosition();

    CVector camUp = TheCamera.GetUp();
    CVector camRight = TheCamera.GetRight();

    CPostEffects::ImmediateModeRenderStatesStore();
    CPostEffects::ImmediateModeRenderStatesSet();

    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);

    RwTexture *pTexture = gpCloudTex[1];
    RwRaster *pRaster = RwTextureGetRaster(pTexture);

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, pRaster);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void *)rwFILTERLINEAR);

    RwUInt32 transformFlags = rwIM3D_VERTEXUV | rwIM3D_VERTEXXYZ;

    RwReal x, y, z;
    RwReal u, v;
    RwReal s;

    Int32 n = 0;

    Int32 maxImmediateModeVerticesAvailable = 2046;

    const Int32 intensity = 132;
    Int32 r = CTimeCycle::GetFogRed() + intensity;
    if (r > 255)
        r = 255;
    Int32 g = CTimeCycle::GetFogGreen() + intensity;
    if (g > 255)
        g = 255;
    Int32 b = CTimeCycle::GetFogBlue() + intensity;
    if (b > 255)
        b = 255;

    for (Int32 c = 0; c < NUM_MOVING_FOG; c++)
    {
        if (ms_mf.bUsed[c])
        {
            s = ms_mf.fSize[c];
            x = ms_mf.pos[c].x;
            y = ms_mf.pos[c].y;
            z = ms_mf.pos[c].z;

            CVector up, right;

            float width;
            float height;

            width = s * 0.5f;
            height = s * 0.5f;

            up.x = camUp.x * height;
            up.y = camUp.y * height;
            up.z = camUp.z * height;

            right.x = camRight.x * width;
            right.y = camRight.y * width;
            right.z = camRight.z * width;

            const Int32 a = ms_mf.fAlpha[c] * MovingFog_GetFXIntensity() * fgMovingFogAlphaFader;

            for (Int32 i = 0; i < NUM_MOVING_FOG_VERTICES; i++)
            {
                RwReal vx, vy, vz;

                // an if chain here, a switch in Android
                if (ms_mf.quadVT[i] == 0)
                {
                    vx = x + right.x + up.x;
                    vy = y + right.y + up.y;
                    vz = z + right.z + up.z;
                    u = 0.0f;
                    v = 0.0f;
                }
                else if (ms_mf.quadVT[i] == 1)
                {
                    vx = x + right.x - up.x;
                    vy = y + right.y - up.y;
                    vz = z + right.z - up.z;
                    u = 1.0f;
                    v = 0.0f;
                }
                else if (ms_mf.quadVT[i] == 2)
                {
                    vx = x - right.x - up.x;
                    vy = y - right.y - up.y;
                    vz = z - right.z - up.z;
                    u = 1.0f;
                    v = 1.0f;
                }
                else if (ms_mf.quadVT[i] == 3)
                {
                    vx = x - right.x + up.x;
                    vy = y - right.y + up.y;
                    vz = z - right.z + up.z;
                    u = 0.0f;
                    v = 1.0f;
                }

                RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[n], vx, vy, vz);
                RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[n], r, g, b, a);
                RwIm3DVertexSetU(&TempVertexBuffer.m_3d[n], u);
                RwIm3DVertexSetV(&TempVertexBuffer.m_3d[n], v);
                n++;

                if (n == maxImmediateModeVerticesAvailable)
                {
                    if (RwIm3DTransform(TempVertexBuffer.m_3d, n, NULL, transformFlags))
                    {
                        RwIm3DRenderPrimitive(rwPRIMTYPETRILIST);
                        RwIm3DEnd();
                    }
                    n = 0;
                }
            }
        }
    }

    if (n > 0)
    {
        if (RwIm3DTransform(TempVertexBuffer.m_3d, n, NULL, transformFlags))
        {
            RwIm3DRenderPrimitive(rwPRIMTYPETRILIST);
            RwIm3DEnd();
        }
    }

    CPostEffects::ImmediateModeRenderStatesReStore();

    MovingFog_Update();
}
