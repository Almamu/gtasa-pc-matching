#include <new>
#include "Planes.h"
#include "Heli.h"
#include "../Collision/ColBox.h"
#include "../Collision/ColSphere.h"
#include "../Collision/Collision.h"
#include "../Control/carctrl.h"
#include "../Control/darkel.h"
#include "../Core/Camera.h"
#include "../Core/Fire.h"
#include "../Core/General.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/Stats.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Effects/fx.h"
#include "../Effects/fxManager.h"
#include "../Effects/fxSystem.h"
#include "../Effects/fxUtils.h"
#include "../Maths/Vector2D.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PlayerPed.h"
#include "../RwStuff/VisibilityPlugins.h"
#include "../RwStuff/handy.h"
#include "../Weapons/explosion.h"
#include "../Animation/CutsceneMgr.h"
#include "../Control/gamelogic.h"
#include "../Control/script.h"
#include "../Core/Game.h"
#include "../Event/Events.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PopCycle.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/weather.h"

bool CPlane::GenPlane_Active = true;
int16 CPlane::HARRIER_NOZZLE_ROTATE_LIMIT = 5000;
int16 CPlane::HARRIER_NOZZLE_SWITCH_LIMIT = 3000;
float CPlane::PLANE_MIN_PROP_SPEED = 0.05f;
float CPlane::PLANE_STD_PROP_SPEED = 0.18f;
float CPlane::PLANE_MAX_PROP_SPEED = 0.34f;
float CPlane::PLANE_ROC_PROP_SPEED = 0.01f;

Int32 CPlane::GenPlane_Status;
Int32 CPlane::GenPlane_ModelIndex;
UInt32 CPlane::GenPlane_LastTimeGenerated;

// this file's constants, in .rdata in the order they're read: literals in Android, and cl doesn't fold these
static const float unk_871900 = 1000.0f;
static const float PLANE_RETRACT_GEAR_RATE = 0.02f;  // m_fLGearAngle's change per time step
// PC's mouse flying: Android has none of it, so no names
static const float unk_871908 = 0.0015f;
static const float unk_87190c = 0.15f;
static const float unk_871910 = 0.99f;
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

CPlane::CPlane(int nModelIndex, UInt8 CreatedBy)
    : CAutomobile(nModelIndex, CreatedBy, true)
{
    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(nModelIndex);

    m_vehicleType = VEHICLE_TYPE_PLANE;

    m_fYawControl = 0.0f;
    m_fPitchControl = 0.0f;
    m_fRollControl = 0.0f;
    m_fThrottleControl = 0.0f;
    m_fScriptThrottleControl = 1.0f;

    m_fEngineSpeed = 0.0f;
    m_fPropellerAngle = 0.0f;
    m_fLGearAngle = 0.0f;
    m_nStallCounter = 0;

    m_TakeOffDirection = 0.0f;
    m_FlightDirection = 0.0f;
    m_FlightDirectionAvoidingTerrain = 0.0f;
    m_LowestFlightHeight = 15.0f;
    m_DesiredHeight = 25.0f;
    m_MinHeightAboveTerrain = 20.0f;

    m_OldTilt = 0.0f;
    m_OnGroundTimer = 0;
    m_fPreviousRoll = 0.0f;

    if (GetModelIndex() != 539)
        m_nPhysicalFlags.bFlyer = true;

    ExtendedRemovalRange = 255;
    m_nVehicleFlags.bNeverUseSmallerRemovalRange = true;
    m_nVehicleFlags.bIsBig = true;

    if (nModelIndex == 520 || nModelIndex == 476 || nModelIndex == 512)
    {
        Damage.SetDoorStatus((eDoors)2, 0);
        Door[2].Init(PI * 0.6f, 0.0f, 3, 1, 16);
    }
    else if (nModelIndex == 519)
    {
        Damage.SetDoorStatus((eDoors)2, 0);
        Door[2].Init(-PI * 0.75f, 0.0f, 2, 1, 16);
        RwObject *pRwObject = GetFirstObject(m_aCarNodes[5]);
        pRwObject->flags = 0;
    }
    else if (nModelIndex == 553)
    {
        Damage.SetDoorStatus((eDoors)2, 0);
        Door[2].Init(-PI * 0.4f, 0.0f, 4, 2, 16);
    }
    else if (nModelIndex == 539)
    {
        if (BouncingPanels[0].GetCompIndex() == -1)
            BouncingPanels[0].SetPanel(21, 1, -0.25f);
    }
    else if (nModelIndex == 513)
    {
        Damage.SetDoorStatus((eDoors)2, 0);
        Door[2].Init(PI * 0.6f, 0.0f, 3, 1, 16);
        RwObject *pRwObject = GetFirstObject(m_aCarNodes[7]);
        pRwObject->flags = 0;
        pRwObject = GetFirstObject(m_aCarNodes[4]);
        pRwObject->flags = 0;
    }

    for (int i = 0; i < 4; i++)
    {
        CVector posn1, posn2;
        pModelInfo->GetWheelPosn(i, posn1, false);
        pModelInfo->GetWheelPosn(i, posn2, true);
        m_aWheelSuspensionHeights[i] = m_aWheelSuspensionHeights[i] - posn1.z + posn2.z;
    }

    m_nDamageControlWaveCounter = 0;
    m_GunflashFxPtrs = NULL;
    m_FiringRateMultiplier = 16;
    m_FireMissilePressedTime = 0;
    m_pLastMissileTarget = NULL;

    for (int32 i = 0; i < 4; i++)
        m_fxSysNozzle[i] = NULL;
    m_fxSysFire = NULL;

    if (GetModelIndex() == 520)
        m_nSuspensionHydraulics = HARRIER_NOZZLE_ROTATE_LIMIT;

    m_fxActive = false;
}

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

float HARRIER_NOZZLE_ROTATERATE = 25.0f;

void CPlane::ProcessControlInputs(uint8 CtrlNum)
{
    float fSpeed = DotProduct(m_vecMoveSpeed, GetMatrix().GetForward());

    if (CCamera::m_bUseMouse3rdPerson && CVehicle::m_bEnableMouseFlying)
    {
        if (CPad::GetPad(CtrlNum)->GetAmountMouseMoved().x != 0.0f ||
            CPad::GetPad(CtrlNum)->GetAmountMouseMoved().y != 0.0f ||
            ((CMaths::Abs(m_fRollControl) > 0.0f || CMaths::Abs(m_fPitchControl) > 0.0f) &&
             CVehicle::m_nLastControlInput == 2 && CPad::GetPad(CtrlNum)->GetSteeringLeftRight() == 0 &&
             CPad::GetPad(CtrlNum)->GetSteeringUpDown() == 0))
        {
            CVehicle::m_nLastControlInput = 2;

            if (!CPad::GetPad(CtrlNum)->NewState.m_bVehicleMouseLook)
            {
                m_fRollControl += CPad::GetPad(CtrlNum)->GetAmountMouseMoved().x * unk_871908;
                m_fPitchControl += CPad::GetPad(CtrlNum)->GetAmountMouseMoved().y * unk_871908;
            }

            if (CMaths::Abs(m_fRollControl) < unk_87190c)
                m_fRollControl *= CMaths::Pow(unk_871910, CTimer::GetTimeStep());

            if (CMaths::Abs(m_fPitchControl) < unk_87190c)
                m_fPitchControl *= CMaths::Pow(unk_871910, CTimer::GetTimeStep());
        }
        else if (CPad::GetPad(CtrlNum)->GetSteeringLeftRight() != 0 ||
                 CPad::GetPad(CtrlNum)->GetSteeringUpDown() != 0 || CVehicle::m_nLastControlInput != 2)
        {
            CVehicle::m_nLastControlInput = 0;
            m_fRollControl += CTimer::GetTimeStep() *
                              (CPad::GetPad(CtrlNum)->GetSteeringLeftRight() / 128.0f - m_fRollControl) * 0.2f;
            m_fPitchControl += CTimer::GetTimeStep() *
                               (CPad::GetPad(CtrlNum)->GetSteeringUpDown() / 128.0f - m_fPitchControl) * 0.2f;
        }
    }
    else
    {
        CVehicle::m_nLastControlInput = 0;
        m_fRollControl +=
            CTimer::GetTimeStep() * (CPad::GetPad(CtrlNum)->GetSteeringLeftRight() / 128.0f - m_fRollControl) * 0.2f;
        m_fPitchControl +=
            CTimer::GetTimeStep() * (CPad::GetPad(CtrlNum)->GetSteeringUpDown() / 128.0f - m_fPitchControl) * 0.2f;
    }

    m_fRollControl = MIN(MAX(m_fRollControl, -1.0f), 1.0f);
    m_fPitchControl = MIN(MAX(m_fPitchControl, -1.0f), 1.0f);

    if (GetModelIndex() == 539)
    {
        m_fYawControl +=
            CTimer::GetTimeStep() * (CPad::GetPad(CtrlNum)->GetSteeringLeftRight() / 128.0f - m_fYawControl) * 0.2f;
        m_fYawControl = MIN(MAX(m_fYawControl, -1.0f), 1.0f);
    }
    else
    {
        float fYawControl = CPad::GetPad(CtrlNum)->GetLookRight();
        if (CPad::GetPad(CtrlNum)->GetLookLeft())
            fYawControl = -1.0f;
        m_fYawControl += (fYawControl - m_fYawControl) * CTimer::GetTimeStep() * 0.2f;
        m_fYawControl = MIN(MAX(m_fYawControl, -1.0f), 1.0f);
    }

    float fSteerMult = MAX(0.1f, 1.0f - fSpeed);
    SetSteerAngle(m_fYawControl * -(pHandling->fSteeringLock * PI / 180.0f) * fSteerMult);

    if (GetModelIndex() == 539 && CPad::GetPad(CtrlNum)->GetHandBrake())
    {
        SetSteerAngle(GetSteerAngle() * 1.5f);
        m_fYawControl *= 1.5f;
    }

    m_fThrottleControl = (CPad::GetPad(CtrlNum)->GetAccelerate() - CPad::GetPad(CtrlNum)->GetBrake()) / 255.0f;

    if (CPad::GetPad(CtrlNum)->ShockButtonRJustDown() && m_aWheelRatios[0] == 1.0f && m_aWheelRatios[1] == 1.0f &&
        m_aWheelRatios[2] == 1.0f && m_aWheelRatios[3] == 1.0f && pFlyingHandling->fGearUpResMult < 1.0f &&
        GetModelIndex() != 464)
    {
        if (m_fLGearAngle == 0.0f)
        {
            m_fLGearAngle += CTimer::GetTimeStep() * PLANE_RETRACT_GEAR_RATE;

            Damage.m_Wheel[0] = 2;
            Damage.m_Wheel[1] = 2;
            Damage.m_Wheel[2] = 2;
            Damage.m_Wheel[3] = 2;
        }
        else if (m_fLGearAngle == 1.0f)
        {
            m_fLGearAngle = CTimer::GetTimeStep() * PLANE_RETRACT_GEAR_RATE - 1.0f;
        }
        else
        {
            m_fLGearAngle *= -1.0f;
        }
    }
    else if (m_fLGearAngle < 0.0f)
    {
        m_fLGearAngle += CTimer::GetTimeStep() * PLANE_RETRACT_GEAR_RATE;
        if (m_fLGearAngle >= 0.0f)
            SetGearDown();
    }
    else if (m_fLGearAngle > 0.0f && m_fLGearAngle < 1.0f)
    {
        m_fLGearAngle += CTimer::GetTimeStep() * PLANE_RETRACT_GEAR_RATE;
        if (m_fLGearAngle >= 1.0f)
            SetGearUp();
    }

    if (GetModelIndex() == 520 && CMaths::Abs(CPad::GetPad(CtrlNum)->GetCarGunUpDown()) > 10.0f)
    {
        m_nOldSuspensionHydraulics = m_nSuspensionHydraulics;
        m_nSuspensionHydraulics =
            MAX(0, m_nSuspensionHydraulics + (int16)(CTimer::GetTimeStep() * CPad::GetPad(CtrlNum)->GetCarGunUpDown() *
                                                     HARRIER_NOZZLE_ROTATERATE / 128.0f));

        if (m_nSuspensionHydraulics > HARRIER_NOZZLE_ROTATE_LIMIT)
            m_nSuspensionHydraulics = HARRIER_NOZZLE_ROTATE_LIMIT;
    }

    SetIsHandbrakeOn(false);

    SetGasPedal(0.0f);

    if (fSpeed > 0.0f && CPad::GetPad(CtrlNum)->GetBrake())
    {
        if (fSpeed > 0.35f)
            SetBrakePedal(CPad::GetPad(CtrlNum)->GetBrake() * 0.5f / 255.0f);
        else
            SetBrakePedal(CPad::GetPad(CtrlNum)->GetBrake() / 255.0f);
    }
    else if (m_vecMoveSpeed.Magnitude() < 0.1f && CPad::GetPad(CtrlNum)->GetBrake() < 10 &&
             CPad::GetPad(CtrlNum)->GetAccelerate() < 10)
    {
        SetBrakePedal(0.5f);
    }
    else
    {
        SetBrakePedal(0.0f);
    }

    if (CPad::GetPad(CtrlNum)->DisablePlayerControls)
    {
        SetBrakePedal(1.0f);
        SetIsHandbrakeOn(true);
        SetGasPedal(0.0f);

        FindPlayerPed(-1)->KeepAreaAroundPlayerClear();

        float Speed = m_vecMoveSpeed.Magnitude();
        if (Speed > 0.28f)
            SetMoveSpeed(m_vecMoveSpeed * (0.28f / Speed));
    }
}

float PLANE_DAMAGE_WAVE_COUNTER_VAR = 0.75f;

void CPlane::ProcessFlyingCarStuff()
{
    if (CTimer::GetTimeStep() <= 0.0f)
        return;

    CVector vecSmokePosn;
    m_nDamageControlWaveCounter += (uint32)(CTimer::GetTimeElapsedInMilliseconds() *
                                            CGeneral::GetRandomNumberInRange(1.0f - PLANE_DAMAGE_WAVE_COUNTER_VAR,
                                                                             1.0 + PLANE_DAMAGE_WAVE_COUNTER_VAR));
    float fDamageControlSpeed = MIN(1.0f, m_vecMoveSpeed.Magnitude() * 3.0f);

    float fApplyYawControl = m_fYawControl;
    float fApplyPitchControl = m_fPitchControl;
    float fApplyRollControl = m_fRollControl;

    if (m_nHealth < 250.0f && GetStatus() == STATUS_PLAYER)
    {
        Damage.SetAeroplaneCompStatus(12, 2);
        Damage.SetAeroplaneCompStatus(13, 2);

        fApplyYawControl += 0.5f;
        if (CMaths::Abs(GetRoll()) < 3.0f * PI / 4.0f)
            fApplyRollControl += 0.75f;
        if (CMaths::Abs(GetRoll()) > PI / 2.0f)
            fApplyPitchControl += 0.5f;
    }

    if (GetModelIndex() != 464)
    {
        for (int nComp = 12; nComp < 25; nComp++)
        {
            float fDamageRatio = 0.0f;
            int nDamageLevel = Damage.GetAeroplaneCompStatus(nComp);

            if (m_aCarNodes[nComp] && nDamageLevel > 0)
            {
                int nBounceIndex = -1;
                for (int i = 0; i <= 3; i++)  // original bug: reads past BouncingPanels[2] into ChassisDoor
                {
                    if (BouncingPanels[i].m_nComponentIndex == nComp)
                    {
                        nBounceIndex = i;
                        break;
                    }
                }

                switch (nComp)
                {
                case 12:
                case 13:
                case 14:
                case 15:
                {
                    static float PLANE_THROTTLE_DAMAGE_MULT = 0.2f;
                    static float PLANE_THROTTLE_DAMAGE_VAR = 0.8f;
                    static uint32 PLANE_THROTTLE_WAVE_PERIOD = 2500;

                    if (m_fThrottleControl > 0.0f)
                    {
                        m_fThrottleControl +=
                            PLANE_THROTTLE_DAMAGE_MULT * nDamageLevel * nDamageLevel * CTimer::GetTimeStep() *
                            CGeneral::GetRandomNumberInRange(1.0f - PLANE_THROTTLE_DAMAGE_VAR,
                                                             1.0f + PLANE_THROTTLE_DAMAGE_VAR) *
                            (CMaths::Sin(m_nDamageControlWaveCounter * TWOPI / PLANE_THROTTLE_WAVE_PERIOD) - 1.0f);
                    }

                    fDamageRatio = 0.5f * nDamageLevel;
                    break;
                }
                case 16:
                {
                    static float PLANE_YAW_DAMAGE_VAR = 0.05f;
                    static float PLANE_YAW_DAMAGE_BOUNCEVAR = 0.002f;
                    static float PLANE_YAW_DAMAGE_BOUNCEMULT = 10.0f;

                    m_fYawControl *= (1.0f - 0.2f * nDamageLevel);
                    m_fYawControl += nDamageLevel * nDamageLevel * fDamageControlSpeed *
                                     CGeneral::GetRandomNumberInRange(-PLANE_YAW_DAMAGE_VAR, PLANE_YAW_DAMAGE_VAR) *
                                     CTimer::GetTimeStep();
                    fApplyYawControl = m_fYawControl;

                    if (nBounceIndex >= 0)
                    {
                        BouncingPanels[nBounceIndex].m_vecBounceTurnSpeed.y +=
                            nDamageLevel * nDamageLevel * fDamageControlSpeed *
                            CGeneral::GetRandomNumberInRange(-PLANE_YAW_DAMAGE_BOUNCEVAR, PLANE_YAW_DAMAGE_BOUNCEVAR) *
                            CTimer::GetTimeStep();

                        if (nComp == 19)
                            fApplyYawControl +=
                                PLANE_YAW_DAMAGE_BOUNCEMULT * BouncingPanels[nBounceIndex].m_vecBounceAngle.y;
                        else
                            fApplyYawControl -=
                                PLANE_YAW_DAMAGE_BOUNCEMULT * BouncingPanels[nBounceIndex].m_vecBounceAngle.y;
                    }

                    fDamageRatio = 0.2f * nDamageLevel;
                    break;
                }
                case 17:
                case 18:
                {
                    static float PLANE_PITCH_DAMAGE_VAR = 0.05f;
                    static float PLANE_PITCH_DAMAGE_BOUNCEVAR = 0.002f;
                    static float PLANE_PITCH_DAMAGE_BOUNCEMULT = 10.0f;

                    m_fPitchControl *= (1.0f - 0.2f * nDamageLevel);
                    m_fPitchControl +=
                        nDamageLevel * nDamageLevel * fDamageControlSpeed *
                        CGeneral::GetRandomNumberInRange(-PLANE_PITCH_DAMAGE_VAR, PLANE_PITCH_DAMAGE_VAR) *
                        CTimer::GetTimeStep();
                    fApplyPitchControl = m_fPitchControl;

                    if (nBounceIndex >= 0)
                    {
                        BouncingPanels[nBounceIndex].m_vecBounceTurnSpeed.y +=
                            nDamageLevel * nDamageLevel * fDamageControlSpeed *
                            CGeneral::GetRandomNumberInRange(-PLANE_PITCH_DAMAGE_BOUNCEVAR,
                                                             PLANE_PITCH_DAMAGE_BOUNCEVAR) *
                            CTimer::GetTimeStep();

                        if (nComp == 19)
                            fApplyPitchControl +=
                                PLANE_PITCH_DAMAGE_BOUNCEMULT * BouncingPanels[nBounceIndex].m_vecBounceAngle.y;
                        else
                            fApplyPitchControl -=
                                PLANE_PITCH_DAMAGE_BOUNCEMULT * BouncingPanels[nBounceIndex].m_vecBounceAngle.y;
                    }

                    fDamageRatio = 0.15f * nDamageLevel;
                    break;
                }
                case 19:
                case 20:
                {
                    static float PLANE_ROLL_DAMAGE_VAR = 0.05f;
                    static float PLANE_ROLL_DAMAGE_BOUNCEVAR = 0.002f;
                    static float PLANE_ROLL_DAMAGE_BOUNCEMULT = 10.0f;

                    m_fRollControl *= (1.0f - 0.2f * nDamageLevel);
                    m_fRollControl += nDamageLevel * nDamageLevel * fDamageControlSpeed *
                                      CGeneral::GetRandomNumberInRange(-PLANE_ROLL_DAMAGE_VAR, PLANE_ROLL_DAMAGE_VAR) *
                                      CTimer::GetTimeStep();
                    fApplyRollControl = m_fRollControl;

                    if (nBounceIndex >= 0)
                    {
                        BouncingPanels[nBounceIndex].m_vecBounceTurnSpeed.y +=
                            nDamageLevel * nDamageLevel * fDamageControlSpeed *
                            CGeneral::GetRandomNumberInRange(-PLANE_ROLL_DAMAGE_BOUNCEVAR,
                                                             PLANE_ROLL_DAMAGE_BOUNCEVAR) *
                            CTimer::GetTimeStep();

                        if (nComp == 19)
                            fApplyRollControl +=
                                PLANE_ROLL_DAMAGE_BOUNCEMULT * BouncingPanels[nBounceIndex].m_vecBounceAngle.y;
                        else
                            fApplyRollControl -=
                                PLANE_ROLL_DAMAGE_BOUNCEMULT * BouncingPanels[nBounceIndex].m_vecBounceAngle.y;
                    }

                    fDamageRatio = 0.25f * nDamageLevel;
                    break;
                }
                }
            }

            if (fDamageRatio > 0.0f && !m_nVehicleFlags.bIsDrowning &&
                (fDamageControlSpeed > 0.3f || (CGeneral::GetRandomNumber() & 7) == 0))
            {
                CVector camToVeh = GetPosition() - TheCamera.GetPosition();
                float distToVehSqr = camToVeh.MagnitudeSqr();

                if ((distToVehSqr < 6400.0f || GetStatus() == STATUS_PLAYER) && m_aCarNodes[nComp])
                {
                    vecSmokePosn = CVector(RwFrameGetMatrix(m_aCarNodes[nComp])->pos);
                    vecSmokePosn = GetMatrix() * vecSmokePosn;

                    FxPrtMult_c fxMults(0.0f, 0.0f, 0.0f, 0.2f, 1.0f, 1.0f, fDamageRatio);
                    RwV3d velAdd = 0.25f * m_vecMoveSpeed * 50.0f;
                    velAdd.x *= CGeneral::GetRandomNumberInRange(0.9f, 1.1f);
                    velAdd.y *= CGeneral::GetRandomNumberInRange(0.9f, 1.1f);
                    velAdd.z *= CGeneral::GetRandomNumberInRange(0.9f, 1.1f);
                    fxMults.m_life = CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
                    vecSmokePosn.x += CGeneral::GetRandomNumberInRange(-fDamageRatio, fDamageRatio);
                    vecSmokePosn.y += CGeneral::GetRandomNumberInRange(-fDamageRatio, fDamageRatio);
                    vecSmokePosn.z += CGeneral::GetRandomNumberInRange(-fDamageRatio, fDamageRatio);
                    g_fx.m_fxSysSmokeHuge->AddParticle(&vecSmokePosn, &velAdd, 0.0f, &fxMults, -1.0f, 1.2f, 0.6f,
                                                       false);
                }
            }
        }
    }

    if (GetStatus() == STATUS_PLAYER || GetStatus() == STATUS_PLAYER_REMOTE || GetStatus() == STATUS_PHYSICS)
    {
        float fDesEngineSpeed = PLANE_STD_PROP_SPEED;
        if (m_fThrottleControl > 0.0f)
            fDesEngineSpeed = PLANE_STD_PROP_SPEED + m_fThrottleControl * (PLANE_MAX_PROP_SPEED - PLANE_STD_PROP_SPEED);
        else if (m_fThrottleControl < 0.0f)
            fDesEngineSpeed = PLANE_STD_PROP_SPEED + m_fThrottleControl * (PLANE_STD_PROP_SPEED - PLANE_MIN_PROP_SPEED);

        if (GetStatus() == STATUS_PLAYER || GetStatus() == STATUS_PLAYER_REMOTE)
        {
            eFlightModel nType = m_nModelIndex == 464 ? FLIGHTMODEL_RCPLANE : FLIGHTMODEL_PLANE;
            if (HeightAboveCeiling(GetPosition().z, nType) > 0.0f)
            {
                fDesEngineSpeed *= CMaths::Max(0.0f, HeightAboveCeiling(GetPosition().z, nType) / 50.0f);
                m_fThrottleControl =
                    CMaths::Max(-1.0f, m_fThrottleControl - HeightAboveCeiling(GetPosition().z, nType) / 25.0f);
            }
        }

        m_fEngineSpeed += (fDesEngineSpeed - m_fEngineSpeed) * CTimer::GetTimeStep() * PLANE_ROC_PROP_SPEED;

        if (m_nVehicleFlags.bIsDrowning)
        {
            m_fEngineSpeed = 0.0f;
            m_fThrottleControl = 0.0f;
            m_nVehicleFlags.bEngineOn = false;
        }

        if (m_nModelIndex == 464)
        {
            if (!m_nVehicleFlags.bIsDrowning && m_nVehicleFlags.bEngineOn)
                FlyingControl(FLIGHTMODEL_RCPLANE, fApplyYawControl, fApplyPitchControl, fApplyRollControl,
                              m_fThrottleControl);
        }
        else if (m_nVehicleFlags.bEngineOn &&
                 (m_fEngineSpeed > PLANE_MIN_PROP_SPEED || m_vecMoveSpeed.MagnitudeSqr() > 0.05))
        {
            if (GetModelIndex() == 520 && GetStatus() == STATUS_PLAYER &&
                m_nSuspensionHydraulics >= HARRIER_NOZZLE_SWITCH_LIMIT)
            {
                tFlyingHandlingData *pPlaneHandling = pFlyingHandling;
                CVehicleModelInfo *pHeliModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(425);
                pFlyingHandling = mod_HandlingManager.GetFlyingPointer(pHeliModelInfo->m_handlingId);

                static float HARRIER_HOVER_THRUST_MULT = 0.25f;
                if (m_fThrottleControl > 0.0 || !(nNoOfContactWheels >= 4 || m_nPhysicalFlags.bForceFullWaterCheck))
                    FlyingControl(FLIGHTMODEL_HELI, fApplyYawControl, fApplyPitchControl, -fApplyRollControl,
                                  HARRIER_HOVER_THRUST_MULT * m_fThrottleControl);

                pFlyingHandling = pPlaneHandling;
            }
            else
                FlyingControl(FLIGHTMODEL_PLANE, fApplyYawControl, fApplyPitchControl, fApplyRollControl,
                              m_fThrottleControl);
        }
    }
    else
    {
        if (m_fEngineSpeed > 0.001f * CTimer::GetTimeStep())
        {
            if (m_fEngineSpeed > PLANE_STD_PROP_SPEED)
                m_fEngineSpeed -= 0.003f * CTimer::GetTimeStep();
            else
                m_fEngineSpeed -= 0.001f * CTimer::GetTimeStep();

            m_nNoOfStaticFrames = 0;
        }
        else
        {
            m_fEngineSpeed = 0.0f;
            m_nVehicleFlags.bEngineOn = false;
        }
    }
}

float PLANE_DAMAGE_THRESHHOLD = 500.0f;
float PLANE_DAMAGE_SCALE_MASS = 10000.0f;
float PLANE_DAMAGE_DESTROY_THRESHHOLD = 5000.0f;

void CPlane::VehicleDamage(float fImpulse, uint16 nPieceType, CEntity *pDamageEntity, CVector *pVecDamagePos,
                           CVector *pVecDamageNormal, eWeaponType weaponType)
{
    bool bDamageDone;
    bool bExplosion = false;
    float fAffectHealthMult = 0.333f;
    float fDamageThreshhold = PLANE_DAMAGE_THRESHHOLD;
    float fDestroyThreshhold = PLANE_DAMAGE_DESTROY_THRESHHOLD;

    if (GetModelIndex() == 539)
    {
        CAutomobile::VehicleDamage(fImpulse, nPieceType, pDamageEntity, pVecDamagePos, pVecDamageNormal, weaponType);
        return;
    }

    if (!m_nVehicleFlags.bCanBeDamaged)
        return;

    if (GetStatus() != STATUS_PLAYER && m_nPhysicalFlags.bOnlyDamagedByPlayer &&
        GetDamageEntity() != FindPlayerPed(-1) && GetDamageEntity() != FindPlayerVehicle(-1, false))
        return;

    if (fImpulse == 0.0f)
    {
        fImpulse = GetDamageImpulseMagnitude();
        fAffectHealthMult = 1.0f;
        fDamageThreshhold *= CMaths::Max(1.0f, m_fMass / PLANE_DAMAGE_SCALE_MASS);
        fDestroyThreshhold *= m_fMass / PLANE_DAMAGE_SCALE_MASS;

        pVecDamagePos = &m_vecDamagePos;
        // FAKEMATCH (#885): Android reads it twice at the test, and this keeps bExplosion in a register
        CEntity *pEntity = GetDamageEntity();

        if (fImpulse <= 0.0f)
            return;

        if (m_nPhysicalFlags.bNotDamagedByCollisions)
            return;

        if (pEntity && pEntity->GetIsTypePed())
            return;
    }
    else
    {
        bool8 bIgnore = false;
        if (!CanVehicleBeDamaged(pDamageEntity, weaponType, &bIgnore))
            return;

        if (weaponType == 19 || weaponType == 20 || weaponType == 21 || weaponType == 51)
        {
            bExplosion = true;
            fImpulse = 0.0f;
        }
        else
        {
            return;
        }
    }

    float fOldHealth = m_nHealth;
    float fHealthImpulse = fImpulse * pHandling->fCollisionDamageMultiplier;

    if (this == FindPlayerVehicle(-1, false))
    {
        if (!m_nVehicleFlags.bTakeLessDamage)
            m_nHealth -= fHealthImpulse / 2.0f;
        else
            m_nHealth -= fHealthImpulse / 6.0f;
    }
    else if (!m_nVehicleFlags.bTakeLessDamage)
    {
        if (GetDamageEntity() && GetDamageEntity() == FindPlayerVehicle(-1, false))
            m_nHealth -= fHealthImpulse / 1.5f;
        else
            m_nHealth -= fHealthImpulse / 4.0f;
    }
    else
    {
        m_nHealth -= fHealthImpulse / 12.0f;
    }

    if (m_nHealth <= 0.0f && fOldHealth > 0.0f)
        m_nHealth = 1.0f;

    if (fImpulse > fDestroyThreshhold || (m_nHealth <= 1.0f && fOldHealth > 0.0f))
    {
        BlowUpCar(this, false);
        return;
    }

    if ((fImpulse > fDamageThreshhold || bExplosion) && GetStatus() != STATUS_WRECKED && m_fMass > 1000.0f)
    {
        CVector vecDamageLocal = *pVecDamagePos - GetPosition();
        vecDamageLocal = Multiply3x3(vecDamageLocal, GetMatrix());
        CVector vecComponentPos;
        float fComponentDist;
        float fClosestDist = 1000.0f;
        int nClosestComponent = -1;
        for (int i = 12; i < 25; i++)
        {
            if (m_aCarNodes[i])
            {
                vecComponentPos = CVector(RwFrameGetMatrix(m_aCarNodes[i])->pos);
                fComponentDist = (vecComponentPos - vecDamageLocal).MagnitudeSqr();
                if (fComponentDist < fClosestDist * fClosestDist)
                {
                    fClosestDist = CMaths::Sqrt(fComponentDist);
                    nClosestComponent = i;
                }
            }
        }

        if (nClosestComponent > -1)
        {
            if (nClosestComponent == 16 && CGeneral::GetRandomNumber() & 1)
            {
                if (m_aCarNodes[17] && CGeneral::GetRandomNumber() & 1)
                    nClosestComponent = 17;
                else if (m_aCarNodes[18])
                    nClosestComponent = 18;
            }

            if (Damage.ProgressAeroplaneDamage(nClosestComponent))
            {
                if (Damage.GetAeroplaneCompStatus(nClosestComponent) == 1 && nClosestComponent >= 16 &&
                    nClosestComponent <= 22)
                {
                    // the original walks four panels: the fourth reads past BouncingPanels into ChassisDoor
                    for (int i = 0; i <= 3; i++)
                    {
                        if (BouncingPanels[i].GetCompIndex() == -1)
                        {
                            BouncingPanels[i].SetPanel(nClosestComponent, 0, -0.02f);
                            break;
                        }
                        else if (BouncingPanels[i].GetCompIndex() == nClosestComponent)
                        {
                            break;
                        }
                    }
                }
                else if (Damage.GetAeroplaneCompStatus(nClosestComponent) == 2)
                {
                    SetComponentVisibility(m_aCarNodes[nClosestComponent], 2);
                }
            }

            dmgDrawCarCollidingParticles(*pVecDamagePos, fAffectHealthMult * fImpulse, weaponType);

            vecComponentPos = CVector(RwFrameGetMatrix(m_aCarNodes[nClosestComponent])->pos);

            if (m_fxSysFire)
            {
                m_fxSysFire->Kill();
                m_fxSysFire = NULL;
            }

            RwMatrix *pParentMat = GetRwMatrix();
            if (pParentMat)
            {
                m_fxSysFire = g_fxMan.CreateFxSystem("fire_med", &vecComponentPos, pParentMat, false);

                if (m_fxSysFire)
                {
                    m_fxSysFire->Play();
                    RwV3d velAdd = -m_vecMoveSpeed * 5.0f;
                    m_fxSysFire->SetVelAdd(&velAdd);
                    m_fxSysFire->SetLocalParticles(true);
                    m_fireTime = CGeneral::GetRandomNumberInRange(2000, 4000);
                }
            }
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

#ifdef NONMATCHING
// the same instructions, but for one: the `add esp, 8` after FindPlayerCoors comes right after the `fild` here, and just
// before the arguments to GetATanOfXY in the original. Tried: the vector first, a local for the distance, one expression
// for the target (which gives other code).
void CPlane::FindPlaneCreationCoors(CVector *pCoors, CVector *pTargetCoors, float *pPlaneOrientation,
                                    float *pFlightHeight, bool bBigPlane)
{
    Int32 IncreasedHeight = 0;
    float CreateDist, BaseHeight;

    if (bBigPlane)
    {
        CreateDist = 340.0f;
        BaseHeight = 200.0f;
    }
    else
    {
        CreateDist = 140.0f;
        BaseHeight = 25.0f;
    }

    bool bClearRun = false;
    while (!bClearRun && IncreasedHeight < 500)
    {
        float RandomAngle;
        RandomAngle = (CGeneral::GetRandomNumber() % 360) * PI / 180.0f;
        *pCoors = FindPlayerCoors(-1);
        *pFlightHeight = BaseHeight + (CGeneral::GetRandomNumber() & 15) + IncreasedHeight;
        pCoors->x += CreateDist * CMaths::Cos(RandomAngle);
        pCoors->y += CreateDist * CMaths::Sin(RandomAngle);
        pCoors->z = *pFlightHeight + pCoors->z;
        *pTargetCoors = FindPlayerCoors(-1);
        *pTargetCoors += ((CGeneral::GetRandomNumber() & 31) + 20.0f) * TheCamera.m_cameraMatrix.GetForward();
        pTargetCoors->z += *pFlightHeight;
        *pPlaneOrientation = CGeneral::GetATanOfXY(pTargetCoors->x - pCoors->x, pTargetCoors->y - pCoors->y);

        CVector VecEnd = *pTargetCoors + (*pTargetCoors - *pCoors);
        CWorld::AdvanceCurrentScanCode();
        CColBox NotUsed;
        CColSphere Sphere;
        Sphere.Set(15.0f, *pCoors, 0, 0, 255);
        if (CWorld::GetIsLineOfSightClear(*pCoors, VecEnd, true, false, false, false, false, false, false) &&
            !CCollision::CheckCameraCollisionBuildings(pCoors->x, pCoors->y, &NotUsed, &Sphere, &Sphere, &Sphere))
            bClearRun = true;
        else
            IncreasedHeight += 10;
    }

    *pFlightHeight += 20.0f;
    pTargetCoors->z += 20.0f;
}

#endif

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

void CPlane::DoPlaneGenerationAndRemoval()
{
    if ((CTimer::m_FrameCounter & 31) == 30 && GenPlane_Active)
    {
        Int32 NumPlanesAndHelis = CountPlanesAndHelis();
        switch (GenPlane_Status)
        {
        case PGEN_NOPLANE:
            if (CGame::currArea == AREA_MAIN_MAP && NumPlanesAndHelis < 5 && !AreWeInNoPlaneZone() &&
                !CCutsceneMgr::IsCutsceneProcessing())
            {
                if (FindPlayerPed(-1)->GetWantedLevel() > 3 && FindPlayerVehicle(-1, false) &&
                    (FindPlayerVehicle(-1, false)->GetVehicleType() == VEHICLE_TYPE_PLANE ||
                     FindPlayerVehicle(-1, false)->GetVehicleType() == VEHICLE_TYPE_HELI))
                {
                    if (FindPlayerVehicle(-1, false)->GetModelIndex() != 577 &&
                        FindPlayerVehicle(-1, false)->GetModelIndex() != 592)
                    {
                        if (CTimer::GetTimeInMilliseconds() > GenPlane_LastTimeGenerated + 60000)
                        {
                            Int32 NumPolicePlanes = 0;
                            CVehiclePool &VehPool = CPools::GetVehiclePool();
                            CVehicle *pVehicle;
                            int32 i = VehPool.GetSize();
                            while (i--)
                            {
                                pVehicle = VehPool.GetSlot(i);
                                if (pVehicle)
                                {
                                    if (pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_PLANE_ATTACK_PLAYER_POLICE)
                                        NumPolicePlanes++;
                                }
                            }

                            if (NumPolicePlanes < 1 || (NumPolicePlanes < 2 && FindPlayerPed(-1)->GetWantedLevel() > 4))
                            {
                                GenPlane_ModelIndex = 520;
                                GenPlane_Status = PGEN_PLANEPENDING;
                            }
                        }
                    }
                }

                if (NumPlanesAndHelis < 1)
                {
                    if (GenPlane_Status == PGEN_NOPLANE)
                    {
                        if ((CWeather::WeatherRegion == WEATHER_REGION_DEFAULT ||
                             CWeather::WeatherRegion == WEATHER_REGION_DESERT) &&
                            CWeather::OldWeatherType != WEATHER_SANDSTORM_DESERT &&
                            CWeather::NewWeatherType != WEATHER_SANDSTORM_DESERT &&
                            !(FindPlayerVehicle(-1, false) &&
                              (FindPlayerVehicle(-1, false)->GetVehicleAppearance() == APR_HELI ||
                               FindPlayerVehicle(-1, false)->GetVehicleAppearance() == APR_PLANE)) &&
                            CTimer::GetTimeInMilliseconds() > GenPlane_LastTimeGenerated + 120000)
                        {
                            switch (CGeneral::GetRandomNumber() & 7)
                            {
                            case 0:
                            case 1:
                            case 2:
                            case 7:
                                GenPlane_ModelIndex = 476;
                                break;
                            case 3:
                            case 4:
                                GenPlane_ModelIndex = 512;
                                break;
                            case 5:
                            case 6:
                                GenPlane_ModelIndex = 511;
                                break;
                            }
                            GenPlane_Status = PGEN_PLANEPENDING;
                        }
                    }

                    if (GenPlane_Status == PGEN_NOPLANE)
                    {
                        if (CPopCycle::m_bCurrentZoneIsGangArea && !CTheScripts::IsPlayerOnAMission())
                        {
                            if (CTimer::GetTimeInMilliseconds() > GenPlane_LastTimeGenerated + 350000)
                            {
                                GenPlane_Status = PGEN_PLANEPENDING;
                                GenPlane_ModelIndex = 497;
                            }
                        }
                    }

                    if (GenPlane_Status == PGEN_NOPLANE)
                    {
                        if (CGameLogic::LaRiotsActiveHere())
                        {
                            GenPlane_Status = PGEN_PLANEPENDING;
                            GenPlane_ModelIndex = 497;
                        }
                    }
                    if (GenPlane_Status == PGEN_NOPLANE)
                    {
                        if (CWeather::WeatherRegion != WEATHER_REGION_DEFAULT &&
                            CWeather::WeatherRegion != WEATHER_REGION_DESERT && !CPopCycle::m_bCurrentZoneIsGangArea &&
                            CWeather::OldWeatherType != WEATHER_SANDSTORM_DESERT &&
                            CWeather::NewWeatherType != WEATHER_SANDSTORM_DESERT &&
                            CTimer::GetTimeInMilliseconds() > GenPlane_LastTimeGenerated + 200000 &&
                            !AreWeInNoBigPlaneZone() &&
                            !(FindPlayerVehicle(-1, false) &&
                              (FindPlayerVehicle(-1, false)->GetVehicleAppearance() == APR_HELI ||
                               FindPlayerVehicle(-1, false)->GetVehicleAppearance() == APR_PLANE)))
                        {
                            switch (CGeneral::GetRandomNumber() & 1)
                            {
                            case 0:
                                GenPlane_ModelIndex = 577;
                                break;
                            case 1:
                                GenPlane_ModelIndex = 592;
                                break;
                            }
                            GenPlane_Status = PGEN_PLANEPENDING;
                        }
                    }
                }
            }
            else
                GenPlane_LastTimeGenerated = CTimer::GetTimeInMilliseconds();
            break;
        case PGEN_PLANEPENDING:
            if (!CStreaming::HasModelLoaded(GenPlane_ModelIndex))
            {
                CStreaming::RequestModel(GenPlane_ModelIndex, STRFLAG_FORCE_LOAD);
            }
            else
            {
                CVector TargetCoors;
                float PlaneOrientation, FlightHeight;
                if (GenPlane_ModelIndex == 497)
                {
                    CVector Coors;
                    FindPlaneCreationCoors(&Coors, &TargetCoors, &PlaneOrientation, &FlightHeight, false);

                    CHeli *pHeli = new CHeli(GenPlane_ModelIndex, RANDOM_VEHICLE);
                    pHeli->SetPosition(Coors);
                    pHeli->SetMatrixForOrientation(PlaneOrientation);
                    CCarCtrl::JoinCarWithRoadSystem(pHeli);
                    pHeli->m_aWheelAngularVelocity[1] = 0.22f;
                    pHeli->SetStatus(STATUS_PHYSICS);

                    CWorld::Add(pHeli);

                    pHeli->AutoPilot.Mission = CAutoPilot::MISSION_HELI_FLYINDIRECTION;
                    pHeli->m_FlightDirection = PlaneOrientation;
                    pHeli->m_LowestFlightHeight = pHeli->m_MinHeightAboveTerrain = FlightHeight;
                    float FlightSpeed = 2.0f / 3.0f;
                    pHeli->SetMoveSpeed(CMaths::Cos(PlaneOrientation) * FlightSpeed,
                                        CMaths::Sin(PlaneOrientation) * FlightSpeed, 0.0f);
                    pHeli->m_nVehicleFlags.bNeverUseSmallerRemovalRange = true;
                    pHeli->ExtendedRemovalRange = 255;
                    pHeli->AutoPilot.CruiseSpeed = 50;
                    pHeli->SetEngineOn(true);

                    Int32 Random = CGeneral::GetRandomNumber() % 2;
                    switch (Random)
                    {
                    case 0:
                    {
                        CVehicle *pVictimCar =
                            CWorld::FindUnsuspectingTargetCar(pHeli->GetPosition(), FindPlayerCoors(-1));
                        if (pVictimCar)
                        {
                            pHeli->AutoPilot.Mission = CAutoPilot::MISSION_HELI_FOLLOW_ENTITY;
                            pHeli->AutoPilot.pTargetEntity = pVictimCar;
                            pVictimCar->RegisterReference(&pHeli->AutoPilot.pTargetEntity);
                            pHeli->m_nHeliFlags.bUseSearchLightOnTarget = true;
                            pHeli->AutoPilot.bWarnTargetEntity = true;
                            pHeli->AutoPilot.bLeaveAfterAWhile = true;
                        }
                        break;
                    }
                    case 1:
                    {
                        CPed *pVictimPed = CWorld::FindUnsuspectingTargetPed(pHeli->GetPosition(), FindPlayerCoors(-1));
                        if (pVictimPed)
                        {
                            pHeli->AutoPilot.Mission = CAutoPilot::MISSION_HELI_FOLLOW_ENTITY;
                            pHeli->AutoPilot.pTargetEntity = pVictimPed;
                            pVictimPed->RegisterReference(&pHeli->AutoPilot.pTargetEntity);
                            pHeli->m_nHeliFlags.bUseSearchLightOnTarget = true;
                            pHeli->AutoPilot.bWarnTargetEntity = true;
                            pHeli->AutoPilot.bLeaveAfterAWhile = true;
                            CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(pVictimPed);
                            if (pPedGroup && pPedGroup->GetGroupCreatedBy() != CPedGroup::MISSION_GROUP)
                            {
                                CEventDanger eventDanger(pHeli, 200.0f);
                                eventDanger.SetResponseTaskType(CTaskTypes::TASK_GROUP_FLEE_THREAT);
                                pPedGroup->GetGroupIntelligence()->AddEvent(eventDanger);
                            }
                            else if (!pVictimPed->IsPlayer() && pVictimPed->GetCharCreatedBy() != MISSION_CHAR &&
                                     pVictimPed->GetPedType() != PEDTYPE_COP)
                            {
                                CEventDanger eventDanger(pHeli, 200.0f);
                                eventDanger.SetResponseTaskType(CTaskTypes::TASK_COMPLEX_SMART_FLEE_ENTITY);
                                pVictimPed->GetPedIntelligence()->AddEvent(eventDanger, false);
                            }
                        }
                        break;
                    }
                    }
                }
                else
                {
                    CVector Coors;
                    bool bBigPlane = GenPlane_ModelIndex == 577 || GenPlane_ModelIndex == 592;
                    FindPlaneCreationCoors(&Coors, &TargetCoors, &PlaneOrientation, &FlightHeight, bBigPlane);

                    CPlane *pPlane = new CPlane(GenPlane_ModelIndex, RANDOM_VEHICLE);
                    pPlane->SetPosition(Coors);
                    pPlane->m_TakeOffDirection = PlaneOrientation;
                    pPlane->SetMatrixForOrientation(PlaneOrientation);
                    CCarCtrl::JoinCarWithRoadSystem(pPlane);
                    pPlane->SetStatus(STATUS_PHYSICS);

                    CWorld::Add(pPlane);

                    pPlane->AutoPilot.Mission = CAutoPilot::MISSION_PLANE_FLYINDIRECTION;
                    pPlane->m_FlightDirectionAvoidingTerrain = pPlane->m_FlightDirection = PlaneOrientation;
                    pPlane->m_LowestFlightHeight = pPlane->m_MinHeightAboveTerrain = FlightHeight;
                    float FlightSpeed = 2.0f / 3.0f;
                    pPlane->SetMoveSpeed(CMaths::Cos(PlaneOrientation) * FlightSpeed,
                                         CMaths::Sin(PlaneOrientation) * FlightSpeed, 0.0f);
                    pPlane->m_nVehicleFlags.bNeverUseSmallerRemovalRange = true;
                    if (bBigPlane || (GenPlane_ModelIndex == 520))
                    {
                        pPlane->ExtendedRemovalRange = 360;
                        if (bBigPlane)
                            pPlane->SetUsesCollision(false);
                    }
                    else
                    {
                        pPlane->ExtendedRemovalRange = 150;
                    }

                    if (GenPlane_ModelIndex == 520)
                    {
                        pPlane->AutoPilot.Mission = CAutoPilot::MISSION_PLANE_ATTACK_PLAYER_POLICE;
                        pPlane->m_nSuspensionHydraulics = 0;
                    }
                    pPlane->SetGearUp();
                    pPlane->SetEngineOn(true);

                    CStreaming::SetModelIsDeletable(GenPlane_ModelIndex);
                    CStreaming::SetModelTxdIsDeletable(GenPlane_ModelIndex);
                }

                GenPlane_LastTimeGenerated = CTimer::GetTimeInMilliseconds();
                GenPlane_Status = PGEN_NOPLANE;
            }
            break;
        }
    }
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

void CPlane::BlowUpCar(CEntity *pCulprit, Bool8 bInACutscene)
{
    if (!m_nVehicleFlags.bCanBeDamaged)
        return;

    if (GetStatus() != STATUS_PLAYER)
    {
        if (AutoPilot.Mission != 57 && GetModelIndex() != 464)
        {
            AutoPilot.Mission = 57;
            m_nHealth = 0.0f;
            return;
        }
    }

    if (pCulprit == FindPlayerPed(-1) || pCulprit == FindPlayerVehicle(-1, false))
    {
        CWorld::Players[CWorld::PlayerInFocus].HavocCaused += 20;
        CWorld::Players[CWorld::PlayerInFocus].CurrentChaseValue += 10.0f;
        CStats::IncrementStat(125, CGeneral::GetRandomNumber() % 6000 + 4000);
    }

    if (GetStatus() == STATUS_PLAYER)
    {
        if (pDriver)
            pDriver->m_nPedFlags.bDontRender = true;

        for (int32 i = 0; i < 8; i++)
        {
            if (pPassengers[i])
                pPassengers[i]->m_nPedFlags.bDontRender = true;
        }

        m_nFlags.bUsesCollision = false;
        m_nFlags.bIsVisible = false;
        m_vecMoveSpeed.x = m_vecMoveSpeed.y = m_vecMoveSpeed.z = 0.0f;
        m_vecTurnSpeed.x = m_vecTurnSpeed.y = m_vecTurnSpeed.z = 0.0f;
    }

    SetStatus(STATUS_WRECKED);

    m_nPhysicalFlags.bRenderScorched = true;
    m_nTimeOfDeath = CTimer::GetTimeInMilliseconds();

    CVisibilityPlugins::SetClumpForAllAtomicsFlag((RpClump *)m_pRwObject, 0x4000);

    Damage.FuckCarCompletely(false);

    if (GetModelIndex() != 464)
    {
        SetBumperDamage((ePanels)5, false);
        SetBumperDamage((ePanels)6, false);

        SetDoorDamage((eDoors)0, false);
        SetDoorDamage((eDoors)1, false);

        SetDoorDamage((eDoors)2, false);
        SetDoorDamage((eDoors)3, false);
        SetDoorDamage((eDoors)4, false);
        SetDoorDamage((eDoors)5, false);

        SpawnFlyingComponent(5, 1);

        if (m_aCarNodes[5])
        {
            RpAtomic *pCurrentAtomic = NULL;
            RpAtomic **ppAtomicData = &pCurrentAtomic;

            RwFrameForAllObjects(m_aCarNodes[5], GetCurrentAtomicObjectCB, ppAtomicData);
            if (pCurrentAtomic)
                RpAtomicSetFlags(pCurrentAtomic, 0);
        }
    }

    m_nHealth = 0.0f;
    DelayedExplosion = 0;
    BombOnBoard = 0;

    TheCamera.CamShake(0.4f, GetPosition().x, GetPosition().y, GetPosition().z);

    CVector Temp;
    KillPedsInVehicle();

    m_nVehicleFlags.bEngineOn = false;
    OverrideLights = 0;
    m_nVehicleFlags.bLightsOn = false;
    m_fxActive = false;
    m_nVehicleFlags.bSirenOrAlarm = false;
    m_nAutomobileFlags.bTaxiLight = false;

    if (m_nVehicleFlags.bIsAmbulanceOnDuty)
    {
        m_nVehicleFlags.bIsAmbulanceOnDuty = false;
        CCarCtrl::NumAmbulancesOnDuty--;
    }

    if (m_nVehicleFlags.bIsFireTruckOnDuty)
    {
        m_nVehicleFlags.bIsFireTruckOnDuty = false;
        CCarCtrl::NumFireTrucksOnDuty--;
    }

    ChangeLawEnforcerState(false);

    gFireManager.StartFire(this, pCulprit, 0.8f, true, 7000, 0);

    CDarkel::RegisterCarBlownUpByPlayer(this, 0);

    if (GetModelIndex() == 464)
        CExplosion::AddExplosion(this, pCulprit, (eExplosionType)12, GetPosition(), 0, true, -1.0f, false);
    else
        CExplosion::AddExplosion(this, pCulprit, (eExplosionType)7, GetPosition(), 0, true, -1.0f, false);
}
