#include "clouds.h"
#include "Sprite.h"
#include "weather.h"
#include "../Core/Camera.h"
#include "../Core/General.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"
#include "../RwStuff/TxdStore.h"
#include "../RwStuff/setup.h"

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

float CClouds::VolumetricCloudsGetMaxDistance()
{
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
