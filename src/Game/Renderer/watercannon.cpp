#include <rwcore.h>

#include "watercannon.h"
#include "../Core/Fire.h"
#include "../Core/Timer.h"

CWaterCannon CWaterCannons::aCannons[NUM_WATERCANNONS];

// Android's statics; written at several offsets, so declared here and left in the asm (c80550 and c80700)
extern RwIm3DVertex WaterCannonVertices[12];
extern RwImVertexIndex WaterCannonIndexList[18];

void CWaterCannon::Init()
{
    ID = 0;
    PointClosestToOrigin = 0;
    LastTimeElementStored = CTimer::GetTimeInMilliseconds();

    for (Int16 i = 0; i < NUM_WATERCANNON_POINTS; i++)
    {
        aPointsUsed[i] = false;
    }

    for (int32 i = 0; i < 3; i++)
    {
        int32 indexOff = i * 6;
        int32 vertexOff = i * 4;

        WaterCannonIndexList[indexOff + 0] = vertexOff + 0;
        WaterCannonIndexList[indexOff + 1] = vertexOff + 1;
        WaterCannonIndexList[indexOff + 2] = vertexOff + 2;
        WaterCannonIndexList[indexOff + 3] = vertexOff + 1;
        WaterCannonIndexList[indexOff + 4] = vertexOff + 3;
        WaterCannonIndexList[indexOff + 5] = vertexOff + 2;
    }

    m_AEWaterCannonAudioEntity.Initialise(this);
}

void CWaterCannon::Update_OncePerFrame(Int16 StreamNumber)
{
    Int16 i, Point;

    if (CTimer::GetTimeInMilliseconds() > LastTimeElementStored + 150)
    {
        PointClosestToOrigin = (PointClosestToOrigin + 1) % NUM_WATERCANNON_POINTS;
        aPointsUsed[PointClosestToOrigin] = false;
    }

    for (i = 0; i < NUM_WATERCANNON_POINTS; i++)
    {
        if (aPointsUsed[i])
        {
            aSpeed[i].z -= CTimer::ms_fTimeStep * 0.004f;
            aPoints[i] += aSpeed[i] * CTimer::ms_fTimeStep;
        }
    }

    for (i = 0; i < NUM_WATERCANNON_POINTS; i++)
    {
        if (aPointsUsed[i])
        {
            gFireManager.ExtinguishPointWithWater(aPoints[i], 2.0f, 0.5f);
        }
    }

    if (((CTimer::m_FrameCounter + StreamNumber) & 3) == 0)
    {
        PushPeds();
    }

    for (Point = 0; Point < NUM_WATERCANNON_POINTS; Point++)
    {
        if (aPointsUsed[Point])
            return;
    }

    ID = 0;
}

void CWaterCannon::Update_NewInput(CVector *pCoors, CVector *pSpeed)
{
    aPoints[PointClosestToOrigin] = *pCoors;
    aSpeed[PointClosestToOrigin] = *pSpeed;
    aPointsUsed[PointClosestToOrigin] = true;
}

void CWaterCannons::Init()
{
    for (Int16 i = 0; i < NUM_WATERCANNONS; i++)
    {
        aCannons[i].Init();
    }
}

void CWaterCannons::UpdateOne(UInt32 ID, CVector *pCoors, CVector *pSpeed)
{
    Int16 i = 0;

    while (i < NUM_WATERCANNONS && aCannons[i].ID != ID)
        i++;

    if (i < NUM_WATERCANNONS)
    {
        aCannons[i].Update_NewInput(pCoors, pSpeed);
        return;
    }

    i = 0;
    while (i < NUM_WATERCANNONS && aCannons[i].ID != 0)
        i++;

    if (i < NUM_WATERCANNONS)
    {
        aCannons[i].Init();
        aCannons[i].ID = ID;
        aCannons[i].Update_NewInput(pCoors, pSpeed);
    }
}

void CWaterCannons::Update()
{
    for (Int16 i = 0; i < NUM_WATERCANNONS; i++)
    {
        aCannons[i].m_AEWaterCannonAudioEntity.Service();

        if (aCannons[i].ID)
        {
            aCannons[i].Update_OncePerFrame(i);
        }
    }
}

void CWaterCannons::Render()
{
    for (Int16 i = 0; i < NUM_WATERCANNONS; i++)
    {
        if (aCannons[i].ID)
        {
            aCannons[i].Render();
        }
    }
}
