#include <new>
#include "Heli.h"
#include "../Audio/AEVehicleAudioEntity.h"
#include "../Collision/Collision.h"
#include "../Core/General.h"
#include "../Core/Timer.h"
#include "../Core/player.h"
#include "../Effects/fxManager.h"
#include "../Effects/fxSystem.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Peds/PlayerPed.h"

// FAKEMATCH (#791): this is CVector::Set, which can't go in Vector.h yet: one more member there changes the registers of
// CAEPoliceScannerAudioEntity::FinishedPlayingScannerDialogue (#693)
inline void SetVector(CVector &Vector, float x, float y, float z)
{
    Vector.x = x;
    Vector.y = y;
    Vector.z = z;
}

CHeli *CHeli::pHelis[2];
HeliSearchLight CHeli::HeliSearchLights[4];
UInt32 CHeli::NumberOfSearchLights;
UInt32 CHeli::TestForNewRandomHelisTimer;
bool CHeli::bHeliControlsCheat;
bool CHeli::bPoliceHelisAllowed = true;

CHeli::CHeli(int MI, UInt8 CreatedBy)
    : CAutomobile(MI, CreatedBy, true)
{
    m_vehicleType = VEHICLE_TYPE_HELI;

    m_fYawControl = 0.0f;
    m_fPitchControl = 0.0f;
    m_fRollControl = 0.0f;
    m_fThrottleControl = 0.0f;
    m_fEngineSpeed = 0.0f;
    m_fMainRotorAngle = 0.0f;
    m_fRearRotorAngle = 0.0f;

    m_MinHeightAboveTerrain = 10.0f;
    m_LowestFlightHeight = 10.0f;
    m_DesiredHeight = 10.0f;
    m_FlightDirection = 0.0f;

    m_nHeliFlags.bStopFlyingForAWhile = false;
    m_nHeliFlags.bUseSearchLightOnTarget = false;
    m_LightBrightness = 0.0f;

    m_nPhysicalFlags.bFlyer = true;

    if (MI == 425)
    {
        Damage.SetDoorStatus(FRONT_LEFT_DOOR, 0);
        Door[FRONT_LEFT_DOOR].Init(PI * 0.3f, 0.0f, 3, 1, 16);
    }

    m_nSwatOnBoard = 4;

    for (int32 i = 0; i < 4; i++)
        m_SwatRopeActive[i] = false;

    m_LastSearchLightSample = CTimer::GetTimeInMilliseconds();

    for (int32 i = 0; i < 6; i++)
        m_OldSearchLightY[i] = m_OldSearchLightX[i] = 0.0f;

    m_LastTimeSearchLightWasTooFarAwayToShoot = 0;
    m_nNextTalkTimer = CTimer::GetTimeInMilliseconds();

    m_nVehicleFlags.bNeverUseSmallerRemovalRange = true;

    AutoPilot.TargetReachedDist = 10;

    m_GunflashFxPtrs = NULL;
    m_FiringRateMultiplier = 16;

    m_bStopFlyingForAWhile = false;

    m_bSearchLightOn = false;

    m_crashAndBurnTurnSpeed = CGeneral::GetRandomNumberInRange(2.0f, 8.0f);
}

CHeli::~CHeli()
{
    if (m_GunflashFxPtrs)
    {
        for (int32 i = 0; i < GetPlaneNumGuns(); i++)
        {
            if (m_GunflashFxPtrs[i])
            {
                m_GunflashFxPtrs[i]->Kill();
                g_fxMan.DestroyFxSystem(m_GunflashFxPtrs[i]);
            }
        }

        delete[] m_GunflashFxPtrs;
        m_GunflashFxPtrs = NULL;
    }

    m_VehicleAudioEntity.Terminate();
}

void CHeli::Render()
{
    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());
    DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 3000;

    pModelInfo->SetVehicleColour(m_colour1, m_colour2, m_colour3, m_colour4);

    const int ROTOR_MOVING_MAX_ALPHA = 255;

    {
        int32 alpha1 = ROTOR_MOVING_MAX_ALPHA, alpha2 = 0;
        RpAtomic *pRotorAtomic = NULL;
        RpAtomic **ppAtomicData = &pRotorAtomic;

        if (m_aCarNodes[12])
        {
            RwFrameForAllObjects(m_aCarNodes[12], GetCurrentAtomicObjectCB, ppAtomicData);
            if (pRotorAtomic)
                SetComponentAtomicAlpha(pRotorAtomic, alpha1);
        }

        pRotorAtomic = NULL;
        if (m_aCarNodes[14])
        {
            RwFrameForAllObjects(m_aCarNodes[14], GetCurrentAtomicObjectCB, ppAtomicData);
            if (pRotorAtomic)
                SetComponentAtomicAlpha(pRotorAtomic, alpha1);
        }

        pRotorAtomic = NULL;
        if (m_aCarNodes[13])
        {
            RwFrameForAllObjects(m_aCarNodes[13], GetCurrentAtomicObjectCB, ppAtomicData);
            if (pRotorAtomic)
                SetComponentAtomicAlpha(pRotorAtomic, alpha2);
        }

        pRotorAtomic = NULL;
        if (m_aCarNodes[15])
        {
            RwFrameForAllObjects(m_aCarNodes[15], GetCurrentAtomicObjectCB, ppAtomicData);
            if (pRotorAtomic)
                SetComponentAtomicAlpha(pRotorAtomic, alpha2);
        }
    }

    CEntity::Render();
}

void CHeli::Fix()
{
    Damage.ResetDamageStatus();
    m_nVehicleFlags.bIsDamaged = false;
}

void CHeli::SetupDamageAfterLoad()
{
    m_nVehicleFlags.bIsDamaged = false;
}

void CHeli::InitHelis()
{
    int32 C;

    // FAKEMATCH (#791): Android has one loop, and the original has a zero of its own for these
    for (C = 0; C < 2; C++)
        pHelis[C] = NULL;

    for (C = 0; C < 2; C++)
    {
        SetVector(HeliSearchLights[C].vecSourcePosition, 0.0f, 0.0f, 0.0f);
        SetVector(HeliSearchLights[C].vecTargetPosition, 0.0f, 0.0f, 0.0f);
        HeliSearchLights[C].radius = 0.0f;
        HeliSearchLights[C].brightness = 0.0f;
    }

    NumberOfSearchLights = 0;
    bPoliceHelisAllowed = true;
}

void CHeli::AddHeliSearchLight(const CVector &vecSource, const CVector &vecDest, const float radius,
                               const float brightness, UInt32 UniqueID, bool8 clipIfColliding, bool8 bRenderGroundLight)
{
    SetVector(HeliSearchLights[NumberOfSearchLights].vecSourcePosition, vecSource.x, vecSource.y, vecSource.z);
    SetVector(HeliSearchLights[NumberOfSearchLights].vecTargetPosition, vecDest.x, vecDest.y, vecDest.z);
    HeliSearchLights[NumberOfSearchLights].radius = radius;
    HeliSearchLights[NumberOfSearchLights].brightness = brightness;
    HeliSearchLights[NumberOfSearchLights].UniqueID = UniqueID;
    HeliSearchLights[NumberOfSearchLights].ClipIfColliding = clipIfColliding;
    HeliSearchLights[NumberOfSearchLights].bRenderGroundLight = bRenderGroundLight;

    NumberOfSearchLights++;
}

void CHeli::RenderAllHeliSearchLights()
{
    UInt8 loop;

    for (loop = 0; loop < NumberOfSearchLights; loop++)
    {
        SearchLightCone(HeliSearchLights[loop].UniqueID, HeliSearchLights[loop].vecSourcePosition,
                        HeliSearchLights[loop].vecTargetPosition, HeliSearchLights[loop].radius,
                        HeliSearchLights[loop].brightness, HeliSearchLights[loop].ClipIfColliding,
                        HeliSearchLights[loop].bRenderGroundLight,
                        &HeliSearchLights[loop].vecEllipseCentre, &HeliSearchLights[loop].vecEllipseForward,
                        &HeliSearchLights[loop].vecEllipseSide, false, 0.05f, 0.0f, 0.0f, 1.0f);
    }
}

#ifdef NONMATCHING
// the original squares z first, from the copy of it on the FPU stack (`fld st(0)` twice), then adds x*x and y*y: neither
// Magnitude nor that sum written out gets it
bool CHeli::TestSniperCollision(CVector *pStartCoors, CVector *pEndCoors)
{
    float DistZ, LineDist;
    bool bRetVal = false;

    CVector Diff = *pEndCoors - *pStartCoors;

    DistZ = Diff.z;
    LineDist = Diff.Magnitude() * 0.5f;

    if (DistZ < LineDist)
    {
        for (int32 C = 0; C < 2; C++)
        {
            if (pHelis[C] && !pHelis[C]->m_nPhysicalFlags.bNotDamagedByBullets)
            {
                CVector Pos = pHelis[C]->GetMatrix() * CVector(-0.43f, 1.49f, 1.5f);

                if (CCollision::DistToLine(pStartCoors, pEndCoors, &Pos) < 0.8f)
                {
                    pHelis[C]->ZRotSpeed = CGeneral::GetRandomTrueFalse() * 0.1f - 0.05f;
                    pHelis[C]->BlowUpCar(FindPlayerPed(-1), false);
                    pHelis[C]->m_nSwatOnBoard = 0;
                    bRetVal = true;
                }
            }
        }
    }

    return bRetVal;
}
#endif

void CHeli::Pre_SearchLightCone()
{
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (void *)NULL);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);

    RwRenderStateSet(rwRENDERSTATESHADEMODE, (void *)rwSHADEMODEGOURAUD);

    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTION, (void *)rwALPHATESTFUNCTIONGREATEREQUAL);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, (void *)0);
}

void CHeli::Post_SearchLightCone()
{
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLBACK);

    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTION, (void *)rwALPHATESTFUNCTIONGREATER);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, (void *)2);
}

CVector CHeli::FindSwatPositionRelativeToHeli(Int32 SwatNumber)
{
    switch (SwatNumber)
    {
    case 3:
        return CVector(1.2f, 1.0f, -0.5f);
    case 2:
        return CVector(-1.2f, 1.0f, -0.5f);
    case 1:
        return CVector(1.2f, -1.0f, -0.5f);
    case 0:
        return CVector(-1.2f, -1.0f, -0.5f);
    }

    return CVector(0.0f, 0.0f, 0.0f);
}

void CHeli::SwitchPoliceHelis(bool bSwitch)
{
    bPoliceHelisAllowed = bSwitch;
}

void CHeli::SpecialHeliPreRender()
{
}
