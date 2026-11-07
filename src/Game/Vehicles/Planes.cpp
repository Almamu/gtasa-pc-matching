#include <new>
#include "Planes.h"
#include "Heli.h"
#include "../Core/Camera.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Effects/fx.h"
#include "../Effects/fxManager.h"
#include "../Effects/fxSystem.h"
#include "../Effects/fxUtils.h"
#include "../Maths/Vector2D.h"
#include "../Peds/Ped.h"

bool CPlane::GenPlane_Active = true;

Int32 CPlane::GenPlane_Status;
Int32 CPlane::GenPlane_ModelIndex;
UInt32 CPlane::GenPlane_LastTimeGenerated;

// this file's constants, in .rdata in the order they're read: literals in Android, and cl doesn't fold these
static const float unk_871900 = 1000.0f;
static const float unk_871a78 = 1118.0f;
static const float unk_871a7c = 541.0f;
static const float unk_871a80 = -1122.0f;
static const float unk_871a84 = -1668.0f;
static const float unk_871a88 = 2200.0f;
static const float unk_871a8c = 1300.0f;
static const float unk_871a90 = -2626.0f;
static const float unk_871a94 = -2743.0f;
static const float unk_871a98 = -675.0f;
static const float unk_871a9c = -1073.0f;
static const float unk_871aa0 = 659.0f;
static const float unk_871aa4 = -1836.0f;
static const float unk_871aa8 = -1237.0f;
static const float unk_871aac = 1522.0f;

CPlane::~CPlane()
{
    if (m_GunflashFxPtrs)
    {
        for (int i = 0; i < GetPlaneNumGuns(); i++)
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

    for (int32 i = 0; i < 4; i++)
    {
        if (m_fxSysNozzle[i])
        {
            m_fxSysNozzle[i]->Kill();
            m_fxSysNozzle[i] = NULL;
        }
    }

    if (m_fxSysFire)
    {
        m_fxSysFire->Kill();
        m_fxSysFire = NULL;
    }

    m_VehicleAudioEntity.Terminate();
}

void CPlane::ProcessControl()
{
    if (GetStatus() == STATUS_PLAYER && (GetModelIndex() == 512 || GetModelIndex() == 513))
    {
        int32 playerId = 0;
        if (pDriver && pDriver->GetPedType() == 1)
            playerId = 1;
        CPad *pPad = CPad::GetPad(playerId);

        if (pPad->ShockButtonRJustDown())
            m_fxActive = !m_fxActive;
    }

    if (m_fxActive)
    {
        if (!m_nVehicleFlags.bEngineOn || m_nVehicleFlags.bIsDrowning || pDriver == NULL)
            m_fxActive = false;
    }

    if (GetModelIndex() == 460)
    {
        for (int i = 0; i < 4; i++)
            Damage.SetWheelStatus(i, 2);
    }

    CAutomobile::ProcessControl();

    if (m_nStallCounter > 0)
    {
        m_VehicleAudioEntity.m_nStallCounter = m_nStallCounter;
        m_nStallCounter = 0;
    }
    else
        m_VehicleAudioEntity.m_nStallCounter = m_nStallCounter;

    ProcessWeapons();

    if (GetModelIndex() == 539)
    {
        for (int i = 0; i < 4; i++)
            m_aWheelState[i] = 0;
    }

    if (m_fxSysFire)
    {
        m_fireTime += (int32)(-1000.0f * (CTimer::GetTimeStep() * 0.02f));

        RwMatrix fireMat;
        m_fxSysFire->GetCompositeMatrix(&fireMat);
        RwV3d *pFirePos = &fireMat.pos;

        CVector vel = -m_vecMoveSpeed * 5.0f;

        FxPrtMult_c fxMults(0.0f, 0.0f, 0.0f, 0.2f, 1.0f, 1.0f, 0.1f);
        g_fx.m_fxSysSmokeHuge->AddParticle(pFirePos, &vel, 0.0f, &fxMults, -1.0f, 1.2f, 0.6f, false);
        g_fx.m_fxSysSmokeHuge->AddParticle(pFirePos, &vel, 0.05f, &fxMults, -1.0f, 1.2f, 0.6f, false);

        if (m_fireTime <= 0 || m_nVehicleFlags.bIsDrowning)
        {
            m_fxSysFire->Kill();
            m_fxSysFire = NULL;
        }
    }
}

void CPlane::Render()
{
    DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 3000;

    CVehicle::Render();
}

void CPlane::IsAlreadyFlying()
{
    m_OnGroundTimer = CTimer::GetTimeInMilliseconds() - 20000;
}

void CPlane::Fix()
{
    Damage.ResetDamageStatus();

    if (pHandling->mFlags & 0x100)
    {
        Damage.SetDoorStatus((eDoors)2, 4);
        Damage.SetDoorStatus((eDoors)3, 4);
        Damage.SetDoorStatus((eDoors)4, 4);
        Damage.SetDoorStatus((eDoors)5, 4);
    }

    m_nVehicleFlags.bIsDamaged = false;
}

void CPlane::SetupDamageAfterLoad()
{
    m_nVehicleFlags.bIsDamaged = false;
}

void CPlane::SetGearUp()
{
    m_fLGearAngle = 1.0f;
    m_fAirResistance = pFlyingHandling->fGearUpResMult * (pHandling->fDragCoeff / unk_871900 * 0.5f);

    Damage.m_Wheel[0] = 2;
    Damage.m_Wheel[1] = 2;
    Damage.m_Wheel[2] = 2;
    Damage.m_Wheel[3] = 2;
}

void CPlane::SetGearDown()
{
    m_fLGearAngle = 0.0f;
    m_fAirResistance = pHandling->fDragCoeff / unk_871900 * 0.5f;

    Damage.m_Wheel[0] = 0;
    Damage.m_Wheel[1] = 0;
    Damage.m_Wheel[2] = 0;
    Damage.m_Wheel[3] = 0;
}

// nothing here writes it, as with CBmx's: the name is lost
static bool unk_c1cafc;

void CPlane::OpenDoor(CPed *pPed, int32 index, eDoors DoorID, float timeRatio, bool bPlaySoundSample)
{
    CAutomobile::OpenDoor(pPed, index, DoorID, timeRatio, bPlaySoundSample);

    if (GetModelIndex() == 513 && unk_c1cafc)
    {
        CMatrix matrix(RwFrameGetMatrix(m_aCarNodes[index]), false);
        CVector posn = matrix.GetTranslate();
        posn.y += Door[DoorID].m_fAngle - Door[DoorID].m_fPrevAngle;
        matrix.SetTranslate(posn);
        matrix.UpdateRW();
    }
}

Int32 CPlane::CountPlanesAndHelis()
{
    Int32 Number = 0;
    CVehiclePool &VehPool = CPools::GetVehiclePool();
    int32 i = VehPool.GetSize();
    while (i--)
    {
        CVehicle *pVehicle = VehPool.GetSlot(i);
        if (pVehicle)
        {
            if (pVehicle->GetVehicleType() == VEHICLE_TYPE_HELI || pVehicle->GetVehicleType() == VEHICLE_TYPE_PLANE)
                Number++;
        }
    }
    return Number;
}

bool CPlane::AreWeInNoPlaneZone()
{
    CVector TestCoors = TheCamera.GetPosition();

    if (CVector(TestCoors.x - unk_871a9c, TestCoors.y - unk_871a98, TestCoors.z - 50.0f).Magnitude() < 200.0f)
        return true;

    if (TestCoors.x > unk_871a94 && TestCoors.x < unk_871a90 && TestCoors.y > unk_871a8c && TestCoors.y < unk_871a88)
        return true;

    if (TestCoors.x > unk_871a84 && TestCoors.x < unk_871a80 && TestCoors.y > unk_871a7c && TestCoors.y < unk_871a78)
        return true;

    return false;
}

bool CPlane::AreWeInNoBigPlaneZone()
{
    CVector TestCoors = TheCamera.GetPosition();

    if (CVector2D(TestCoors.x - unk_871aac, TestCoors.y - unk_871aa8).Magnitude() < 800.0f)
        return true;

    if (CVector2D(TestCoors.x - unk_871aa4, TestCoors.y - unk_871aa0).Magnitude() < 800.0f)
        return true;

    return false;
}

void CPlane::InitPlaneGenerationAndRemoval()
{
    GenPlane_Status = 0;
    GenPlane_LastTimeGenerated = 0;
    GenPlane_Active = true;
}

void CPlane::SwitchAmbientPlanes(bool bActive)
{
    if (GenPlane_Active && !bActive)
    {
        CVehiclePool &VehPool = CPools::GetVehiclePool();
        CVehicle *pVehicle;
        int32 i = VehPool.GetSize();
        while (i--)
        {
            pVehicle = VehPool.GetSlot(i);
            if (pVehicle)
            {
                if (pVehicle->GetVehicleType() == VEHICLE_TYPE_HELI || pVehicle->GetVehicleType() == VEHICLE_TYPE_PLANE)
                {
                    if (pVehicle->GetVehicleCreatedBy() == 1)
                    {
                        CWorld::Remove(pVehicle);
                        delete pVehicle;
                    }
                }
            }
        }
    }

    GenPlane_Active = bActive;
}
