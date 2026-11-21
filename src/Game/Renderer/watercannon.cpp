#include <rwcore.h>

#include "watercannon.h"
#include "../Core/Camera.h"
#include "../Core/Fire.h"
#include "../Core/General.h"
#include "../Core/Pad.h"
#include "../Core/player.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Collision/ColPoint.h"
#include "../Effects/fx.h"
#include "../Effects/fxSystem.h"
#include "../Effects/fxUtils.h"
#include "../Event/Events.h"
#include "../Maths/Maths.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/copped.h"
#include "../Vehicles/Automobile.h"
#include "../Core/ModelIds.h"

CWaterCannon CWaterCannons::aCannons[NUM_WATERCANNONS];
// Android's statics, defined the other way round from Android: the original's .bss has the vertices first (c80550) and
// the indices after them (c80700-c80723, the last two right ahead of the header constants)
static RwImVertexIndex WaterCannonIndexList[18];
static RwIm3DVertex WaterCannonVertices[12];

// In the file's read-only data, so they aren't folded into the expressions that use them; no names on Android
// libGTASA's DWARF name (a TweakFloat of this file), matched by use in CWaterCannon::PushPeds (was unk_872a28)
extern "C" const float WATER_CANNON_SPEED_FRACTION;  // 0.1f
// libGTASA's DWARF name (a TweakFloat of this file), matched by use in CWaterCannon::PushPeds (was unk_872a2c)
extern "C" const float WATER_CANNON_PUSH_FRACTION;  // 0.1f
// The fire truck's and SWAT van's cannon constants (CAutomobile::FireTruckControl): libGTASA's DWARF names, twelve
// constants of this file with the same values in the same order (the PC binary has them as data)
extern "C" const float PLAYER_FIRETRUCK_ELEVATION_MAX;  // 20 degrees in radians (was unk_872a30)
extern "C" const float PLAYER_FIRETRUCK_ELEVATION_MIN;  // -20 degrees (was unk_872a34)
extern "C" const float PLAYER_FIRETRUCK_GUN_ELEVATION;  // 15 degrees (was unk_872a38)
extern "C" const float PLAYER_SWATVAN_ELEVATION_MAX;  // 35 degrees (was unk_872a3c)
extern "C" const float PLAYER_SWATVAN_ELEVATION_MIN;  // -10 degrees (was unk_872a40)
extern "C" const float PLAYER_SWATVAN_GUN_ELEVATION;  // 22 degrees (was unk_872a44)
extern "C" const float PLAYER_FIRETRUCK_ROTATE_RATE;  // 0.05f (was unk_872a48)
extern "C" const float PLAYER_FIRETRUCK_ELEVATE_RATE;  // 0.02f (was unk_872a4c)
extern "C" const float FIRETRUCK_NOZZLE_LENGTH;  // 1.2f (was unk_872a50)
extern "C" const float SWATVAN_NOZZLE_LENGTH;  // 2.0f (was unk_872a54)
extern "C" const float FIRETRUCK_JET_SPEED;  // 0.5f (was unk_872a58)
extern "C" const float SWATVAN_JET_SPEED;  // 0.4f (was unk_872a5c)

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

void CWaterCannon::Render()
{
    Int16 i, Index, NextIndex;
    float Wider, TextCo;
    CVector Offset[3];

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);

    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTION, (void *)rwALPHATESTFUNCTIONGREATER);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, (void *)0);

    TextCo = (CGeneral::GetRandomNumber() & 255) / 256.0f;

    Index = PointClosestToOrigin % NUM_WATERCANNON_POINTS;
    NextIndex = Index - 1;
    if (NextIndex < 0)
        NextIndex += NUM_WATERCANNON_POINTS;

    bool bOffsetCalculated = false;
    bool8 bFinished = false;

    m_AEWaterCannonAudioEntity.ClearSplashInfo();

    i = 0;
    while (i < NUM_WATERCANNON_POINTS - 1 && !bFinished)
    {
        if (aPointsUsed[Index] && aPointsUsed[NextIndex])
        {
            CVector Diff;
            Diff = aPoints[NextIndex] - aPoints[Index];
            if (Diff.MagnitudeSqr() < 25.0f)
            {
                if (!bOffsetCalculated)
                {
                    float Length;

                    Diff = aPoints[NextIndex] - aPoints[Index];
                    Offset[0] = CrossProduct(Diff, TheCamera.GetMatrix().GetForward());
                    bOffsetCalculated = true;
                    Length = Offset[0].Magnitude();
                    Offset[0] *= 0.05f / Length;

                    Offset[1].x = CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
                    Offset[1].y = CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
                    Offset[1].z = CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
                    Offset[1].Normalise();
                    Offset[1] *= 0.05f;

                    Offset[2].x = CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
                    Offset[2].y = CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
                    Offset[2].z = CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
                    Offset[2].Normalise();
                    Offset[2] *= 0.05f;
                }

                Wider = i * i / 32.0f + 3.0f;

                int32 alpha = 64.0f - 64.0f * (i / 32.0f);

                for (int32 vtx = 0; vtx < 12; vtx++)
                {
                    RwIm3DVertexSetRGBA(&WaterCannonVertices[vtx], 200, 200, 255, alpha);
                }

                for (int32 offId = 0; offId < 3; offId++)
                {
                    RwIm3DVertexSetPos(&WaterCannonVertices[offId * 4 + 0], aPoints[Index].x - Wider * Offset[offId].x,
                                       aPoints[Index].y - Wider * Offset[offId].y,
                                       aPoints[Index].z - Wider * Offset[offId].z);
                    RwIm3DVertexSetPos(&WaterCannonVertices[offId * 4 + 1], aPoints[Index].x + Wider * Offset[offId].x,
                                       aPoints[Index].y + Wider * Offset[offId].y,
                                       aPoints[Index].z + Wider * Offset[offId].z);
                    RwIm3DVertexSetPos(
                        &WaterCannonVertices[offId * 4 + 2], aPoints[NextIndex].x - Wider * Offset[offId].x,
                        aPoints[NextIndex].y - Wider * Offset[offId].y, aPoints[NextIndex].z - Wider * Offset[offId].z);
                    RwIm3DVertexSetPos(
                        &WaterCannonVertices[offId * 4 + 3], aPoints[NextIndex].x + Wider * Offset[offId].x,
                        aPoints[NextIndex].y + Wider * Offset[offId].y, aPoints[NextIndex].z + Wider * Offset[offId].z);
                }

                CColPoint testColPoint;
                CEntity *testEntity;
                if (CWorld::ProcessLineOfSight(aPoints[NextIndex], aPoints[Index], testColPoint, testEntity, true, true,
                                               false, false, false, false, false, false))
                {
                    FxPrtMult_c fxMults(1.0f, 1.0f, 1.0f, 0.15f, 0.75f, 1.0f, 0.2f);

                    CVector vel = testColPoint.GetNormal() * 3.0f;
                    vel.x *= CGeneral::GetRandomNumberInRange(0.2f, 1.8f);
                    vel.y *= CGeneral::GetRandomNumberInRange(0.2f, 1.8f);
                    vel.z *= CGeneral::GetRandomNumberInRange(0.2f, 1.8f);

                    CVector vel2 = vel * 0.6f;

                    for (int32 k = 0; k < 2; k++)
                    {
                        float timeSince = CTimer::GetTimeElapsedInMilliseconds();
                        g_fx.m_fxSysWaterSplash->AddParticle(&testColPoint.GetPosition(), &vel, k / timeSince, &fxMults,
                                                             -1.0f, 1.2f, 0.6f, false);
                        g_fx.m_fxSysSmoke2->AddParticle(&testColPoint.GetPosition(), &vel2, k / timeSince, &fxMults,
                                                        -1.0f, 1.2f, 0.6f, false);
                    }

                    m_AEWaterCannonAudioEntity.SetSplashInfo(testColPoint.GetPosition(), vel.Magnitude());

                    bFinished = true;
                }

                if (RwIm3DTransform(WaterCannonVertices, 12, NULL, rwIM3D_VERTEXRGBA))
                {
                    RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, WaterCannonIndexList, 18);
                    RwIm3DEnd();
                }
            }
        }

        i++;

        Index = NextIndex;
        NextIndex = Index - 1;
        if (NextIndex < 0)
            NextIndex += NUM_WATERCANNON_POINTS;
    }

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);
}

// The hit block declares Android's vWaterSpeed and vWaterPos references (the DWARF's, 373/374, no location) and passes
// them to the event, which keeps the squared distance's x term the original's: they replace #2518's unused local (tagm,
// 2026-11-16). The pushes are written as libGTASA's columns order them (385/390: outer `*` 48, inner `*` 77, `.x` 92,
// `-` 94; 387: `fPush` 11, `*` 17), each line spelled alike (390 is 385 less `float `, column for column). Reading
// vWaterSpeed in the pushes or their tests doesn't match (332 and 405 bytes); the columns don't choose that spelling,
// since the constants' names are unknown. Android's chained Min/Max assignments change the code.
void CWaterCannon::PushPeds()
{
    Int32 i, Point;
    float MinX = 10000.0f, MaxX = -10000.0f, MinY = 10000.0f, MaxY = -10000.0f, MinZ = 10000.0f, MaxZ = -10000.0f;
    float DistSqr;

    for (i = 0; i < NUM_WATERCANNON_POINTS; i++)
    {
        if (aPointsUsed[i])
        {
            MinX = MIN(MinX, aPoints[i].x);
            MaxX = MAX(MaxX, aPoints[i].x);
            MinY = MIN(MinY, aPoints[i].y);
            MaxY = MAX(MaxY, aPoints[i].y);
            MinZ = MIN(MinZ, aPoints[i].z);
            MaxZ = MAX(MaxZ, aPoints[i].z);
        }
    }

    CPedPool &PedPool = CPools::GetPedPool();
    CPed *pPed;

    i = PedPool.GetSize();
    while (i--)
    {
        pPed = PedPool.GetSlot(i);
        if (pPed && pPed->GetUsesCollision())
        {
            if (pPed->GetPosition().x > MinX && pPed->GetPosition().x < MaxX && pPed->GetPosition().y > MinY &&
                pPed->GetPosition().y < MaxY && pPed->GetPosition().z > MinZ && pPed->GetPosition().z < MaxZ)
            {
                for (Point = 0; Point < NUM_WATERCANNON_POINTS; Point++)
                {
                    if (aPointsUsed[Point])
                    {
                        DistSqr =
                            (aPoints[Point].x - pPed->GetPosition().x) * (aPoints[Point].x - pPed->GetPosition().x) +
                            (aPoints[Point].y - pPed->GetPosition().y) * (aPoints[Point].y - pPed->GetPosition().y) +
                            (aPoints[Point].z - pPed->GetPosition().z) * (aPoints[Point].z - pPed->GetPosition().z);

                        if (DistSqr < 5.0f)
                        {
                            const CVector &vWaterSpeed = aSpeed[Point];
                            const CVector &vWaterPos = aPoints[Point];
                            CEventHitByWaterCannon event(vWaterPos, vWaterSpeed);
                            pPed->GetPedIntelligence()->AddEvent(event, false);

                            pPed->SetIsStanding(false);
                            pPed->SetWasStanding(false);

                            pPed->ApplyMoveForce(CVector(0.0f, 0.0f, CTimer::GetTimeStep()));

                            float fPush = WATER_CANNON_PUSH_FRACTION * (WATER_CANNON_SPEED_FRACTION * aSpeed[Point].x - pPed->m_vecMoveSpeed.x);
                            if (fPush * aSpeed[Point].x > 0.0f)
                                pPed->m_vecMoveSpeed.x += fPush;

                            fPush = WATER_CANNON_PUSH_FRACTION * (WATER_CANNON_SPEED_FRACTION * aSpeed[Point].y - pPed->m_vecMoveSpeed.y);
                            if (fPush * aSpeed[Point].y > 0.0f)
                                pPed->m_vecMoveSpeed.y += fPush;

                            RwV3d pos = pPed->GetPosition();
                            RwV3d vel1 = 0.3f * pPed->m_vecMoveSpeed;
                            RwV3d vel2 = CVector(0.0f, 0.0f, 0.5f) + -0.3f * pPed->m_vecMoveSpeed;

                            FxPrtMult_c fxMults(1.0f, 1.0f, 1.0f, 0.6f, 0.75f, 0.0f, 0.2f);

                            g_fx.m_fxSysSmoke2->AddParticle(&pos, &vel1, 0.0f, &fxMults, -1.0f, 1.2f, 0.6f, false);
                            g_fx.m_fxSysSmoke2->AddParticle(&pos, &vel2, 0.0f, &fxMults, -1.0f, 1.2f, 0.6f, false);

                            Point = NUM_WATERCANNON_POINTS;  // pushed once: stop
                        }
                    }
                }
            }
        }
    }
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
    Int16 i;
    for (i = 0; i < NUM_WATERCANNONS; i++)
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
    Int16 i;
    for (i = 0; i < NUM_WATERCANNONS; i++)
    {
        if (aCannons[i].ID)
        {
            aCannons[i].Render();
        }
    }
}

void CAutomobile::FireTruckControl(CFire *pFire)
{
    bool bFireWaterCannon = false;

    if (this == FindPlayerVehicle())
    {
        if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_CAM_ON_A_STRING)
        {
            CVector vecForward = TheCamera.Cams[TheCamera.ActiveCam].Front;
            vecForward = Multiply3x3(vecForward, GetMatrix());

            float fDesGunOrientation = CMaths::ATan2(-vecForward.x, vecForward.y);
            float fDesGunElevation = CMaths::ATan2(vecForward.z, vecForward.Magnitude2D());

            fDesGunElevation += (GetModelIndex() == MODEL_SWATVAN) ? PLAYER_SWATVAN_GUN_ELEVATION : PLAYER_FIRETRUCK_GUN_ELEVATION;

            if (fDesGunOrientation > GunOrientation + PI)
                fDesGunOrientation -= TWOPI;
            else if (fDesGunOrientation < GunOrientation - PI)
                fDesGunOrientation += TWOPI;

            float fMove = fDesGunOrientation - GunOrientation;
            float fMaxMove = CTimer::GetTimeStep() * PLAYER_FIRETRUCK_ROTATE_RATE;
            if (fMove > fMaxMove)
                GunOrientation += fMaxMove;
            else if (fMove < -fMaxMove)
                GunOrientation -= fMaxMove;
            else
                GunOrientation = fDesGunOrientation;

            fMove = fDesGunElevation - GunElevation;
            fMaxMove = CTimer::GetTimeStep() * PLAYER_FIRETRUCK_ELEVATE_RATE;
            if (fMove > fMaxMove)
                GunElevation += fMaxMove;
            else if (fMove < -fMaxMove)
                GunElevation -= fMaxMove;
            else
                GunElevation = fDesGunElevation;
        }
        else
        {
            // the global, not GetTimeStep(): through the inline, cl reads it before the call
            GunOrientation -= CPad::GetPad(0)->GetCarGunLeftRight() * CTimer::ms_fTimeStep * PLAYER_FIRETRUCK_ROTATE_RATE / 128.0f;
            GunElevation += CPad::GetPad(0)->GetCarGunUpDown() * CTimer::ms_fTimeStep * PLAYER_FIRETRUCK_ELEVATE_RATE / 128.0f;
        }

        if (GunOrientation < -PI)
            GunOrientation += TWOPI;
        else if (GunOrientation > PI)
            GunOrientation -= TWOPI;

        float fMin = PLAYER_FIRETRUCK_ELEVATION_MIN;
        float fMax = PLAYER_FIRETRUCK_ELEVATION_MAX;
        if (GetModelIndex() == MODEL_SWATVAN)
        {
            fMin = PLAYER_SWATVAN_ELEVATION_MIN;
            fMax = PLAYER_SWATVAN_ELEVATION_MAX;
        }

        if (GunElevation < fMin)
            GunElevation = fMin;
        else if (GunElevation > fMax)
            GunElevation = fMax;

        if (CPad::GetPad(0)->GetCarGunFired())
            bFireWaterCannon = true;
    }
    else
    {
        if (GetStatus() == STATUS_PHYSICS && pFire)
        {

            float fHeadingToFire =
                CMaths::ATan2(-(pFire->m_vLocation.x - GetPosition().x), pFire->m_vLocation.y - GetPosition().y);
            float fHeadingOfTruck = GetHeading();

            if (fHeadingToFire > fHeadingOfTruck + PI)
                fHeadingToFire -= TWOPI;
            else if (fHeadingToFire < fHeadingOfTruck - PI)
                fHeadingToFire += TWOPI;

            float fDesiredOrientation = fHeadingToFire - fHeadingOfTruck;

            if (fDesiredOrientation > GunOrientation + PI)
                fDesiredOrientation -= TWOPI;
            else if (fDesiredOrientation < GunOrientation - PI)
                fDesiredOrientation += TWOPI;

            float fDiff = fDesiredOrientation - GunOrientation;
            float fMaxChange = CTimer::GetTimeStep() * 0.01f;

            if (CMaths::Abs(fDiff) < fMaxChange)
                GunOrientation = fDesiredOrientation;
            else if (fDiff > 0.0f)
                GunOrientation += fMaxChange;
            else
                GunOrientation -= fMaxChange;

            GunElevation = CMaths::Sin((CTimer::GetTimeInMilliseconds() & 4095) * 6.28f / 4096.0f) * 0.15f + 0.0f;

            bFireWaterCannon = true;
        }
    }

    if (bFireWaterCannon)
    {
        CVector Offset, XFormed, Speed;

        if (m_aCarNodes[CAR_MISC_A])
        {
            XFormed = RwFrameGetLTM(m_aCarNodes[CAR_MISC_A])->pos;
        }
        else
        {
            Offset = CVector(0.0f, 1.5f, 1.8f);
            XFormed = GetMatrix() * Offset;
        }

        Offset = CVector(-CMaths::Sin(GunOrientation) * CMaths::Cos(GunElevation),
                         CMaths::Cos(GunOrientation) * CMaths::Cos(GunElevation), CMaths::Sin(GunElevation));
        Speed = Multiply3x3(GetMatrix(), Offset);

        if (m_aCarNodes[CAR_MISC_A])
        {
            if (GetModelIndex() == MODEL_SWATVAN)
                XFormed += SWATVAN_NOZZLE_LENGTH * Speed;
            else
                XFormed += FIRETRUCK_NOZZLE_LENGTH * Speed;

            Offset = XFormed - GetPosition();
            Offset = GetSpeed(Offset);
            XFormed += Offset * CTimer::GetTimeStep();
        }

        Speed.z += (CGeneral::GetRandomNumber() & 15) * 0.001f;
        Speed *= (GetModelIndex() == MODEL_SWATVAN) ? SWATVAN_JET_SPEED : FIRETRUCK_JET_SPEED;

        CVector vehSpeed = m_vecMoveSpeed;
        vehSpeed.z *= 0.3f;
        Speed += vehSpeed;

        CWaterCannons::UpdateOne((UInt32)this, &XFormed, &Speed);
    }
}

// The constants declared at the top, defined after their uses so the code reads them from the file's .rdata (872a28)
extern "C" const float WATER_CANNON_SPEED_FRACTION = 0.1f;
extern "C" const float WATER_CANNON_PUSH_FRACTION = 0.1f;
extern "C" const float PLAYER_FIRETRUCK_ELEVATION_MAX = 0.34906587f;
extern "C" const float PLAYER_FIRETRUCK_ELEVATION_MIN = -0.34906587f;
extern "C" const float PLAYER_FIRETRUCK_GUN_ELEVATION = 0.2617994f;
extern "C" const float PLAYER_SWATVAN_ELEVATION_MAX = 0.61086524f;
extern "C" const float PLAYER_SWATVAN_ELEVATION_MIN = -0.17453294f;
extern "C" const float PLAYER_SWATVAN_GUN_ELEVATION = 0.38397244f;
extern "C" const float PLAYER_FIRETRUCK_ROTATE_RATE = 0.05f;
extern "C" const float PLAYER_FIRETRUCK_ELEVATE_RATE = 0.02f;
extern "C" const float FIRETRUCK_NOZZLE_LENGTH = 1.2f;
extern "C" const float SWATVAN_NOZZLE_LENGTH = 2.0f;
extern "C" const float FIRETRUCK_JET_SPEED = 0.5f;
extern "C" const float SWATVAN_JET_SPEED = 0.4f;
