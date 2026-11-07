#include "QuadBike.h"
#include "handlingMgr.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Core/Camera.h"
#include "../Core/Pad.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"

class CBike
{
public:
    static void ProcessRiderAnims(CPed *pPed, CVehicle *pVehicle, CRideAnimData *pRideAnimData,
                                  tBikeHandlingData *pBikeHandling, int16 nSeatFlags);
};

CQuadBike::CQuadBike(int nModelIndex, UInt8 CreatedBy)
    : CAutomobile(nModelIndex, CreatedBy, false)
{
    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(nModelIndex);

    RideAnimData.m_animGroup = (AssocGroupId)10;

    int32 nHandlingIndex = pModelInfo->GetHandlingId();
    pBikeHandling = mod_HandlingManager.GetBikePointer(nHandlingIndex);

    m_vehicleType = VEHICLE_TYPE_QUADBIKE;

    m_fForkYOffset = 0.0f;
    m_fForkZOffset = 0.0f;
    m_fSteerAngleTan = 0.0f;

    SetupSuspensionLines();

    m_fSteerAngle = 0.0f;
    bWheelieForCamera = false;
}

CQuadBike::~CQuadBike()
{
}

void CQuadBike::SetupSuspensionLines()
{
    m_fSwingArmLength = 1.0f;

    CAutomobile::SetupSuspensionLines();
}

void CQuadBike::ResetSuspension()
{
    CAutomobile::ResetSuspension();
}

#ifdef NONMATCHING
CVector vecQuadResistance(0.995f, 0.995f, 1.0f);

bool bDoQuadDamping = true;

// these sit just before CQuadBike's vtable, and nothing says what they were called
static const float flt_871abc = 0.995f;
static const float flt_871ac0 = 0.5f;
static const float flt_871ac4 = 1.0f;
static const float flt_871ac8 = 1.0f;

// all but 4 bytes: the second ApplyTurnForce's sum has `fld [edi + 0x10]; fadd [eax]` for x and this has them the other
// way round. Five dead locals turn it, and the first sum's x with it, however the two sums and forces are split up.
void CQuadBike::ProcessControl()
{
    if (GetStatus() == STATUS_PLAYER && bDoQuadDamping)
    {
        float fSpeedMultX = flt_871ac0;
        float fSpeedMultY = flt_871ac4;
        CVector TurnResistance = vecQuadResistance;
        CVector m_vecTurnSpeedTemp = Multiply3x3(m_vecTurnSpeed, GetMatrix());

        if (m_aWheelRatios[0] == 1.0f && m_aWheelRatios[2] == 1.0f)
        {
            fSpeedMultX = flt_871abc;

            if ((m_aWheelRatios[1] < 1.0f || m_aWheelRatios[3] < 1.0f) && GetMatrix().GetForward().z > 0.0f)
            {
                float fTemp = 0.25f * CMaths::Abs(pBikeHandling->fWheelieBalancePoint - GetMatrix().GetForward().z);
                TurnResistance.x -= MIN(0.07f, fTemp);
            }
            else
            {
                fSpeedMultY = flt_871ac8;
                TurnResistance.x = flt_871abc;
            }
        }
        else if (m_aWheelCounts[1] == 1.0f && m_aWheelCounts[3] == 1.0f)
        {
            fSpeedMultX = flt_871abc;

            if (GetMatrix().GetForward().z < 0.0f)
            {
                float fTemp = 0.3f * CMaths::Abs(pBikeHandling->fStoppieBalancePoint - GetMatrix().GetForward().z);
                TurnResistance.x *= MIN(0.1f, fTemp) + 0.9f;
            }
        }

        TurnResistance.x = TurnResistance.x / (1.0f + m_vecTurnSpeedTemp.x * m_vecTurnSpeedTemp.x * fSpeedMultX);
        TurnResistance.y = TurnResistance.y / (1.0f + m_vecTurnSpeedTemp.y * m_vecTurnSpeedTemp.y * fSpeedMultY);

        TurnResistance.x = CMaths::Pow(TurnResistance.x, CTimer::GetTimeStep());
        TurnResistance.y = CMaths::Pow(TurnResistance.y, CTimer::GetTimeStep());

        float fTempTurnForceX = m_vecTurnSpeedTemp.x * TurnResistance.x - m_vecTurnSpeedTemp.x;
        float fTempTurnForceY = m_vecTurnSpeedTemp.y * TurnResistance.y - m_vecTurnSpeedTemp.y;

        CVector vecForce = -1.0f * GetMatrix().GetUp() * fTempTurnForceY * m_fTurnMass;
        ApplyTurnForce(vecForce, GetMatrix().GetRight() + Multiply3x3(GetMatrix(), m_vecCOM));

        vecForce = fTempTurnForceX * GetMatrix().GetUp() * m_fTurnMass;
        ApplyTurnForce(vecForce, GetMatrix().GetForward() + Multiply3x3(GetMatrix(), m_vecCOM));
    }

    CAutomobile::ProcessControl();
}
#endif

#ifdef NONMATCHING
// the bytes are the same but for one spot: the original has `fld y; fmul flt_871ad8` where this loads them the other way
// round. Neither order in the source, a local, an extern const, an inline accessor, nor dead locals turn it round.
// PC's mouse steering: these sit just before CQuadBike's vtable, and nothing says what they were called
static const float flt_871ad8 = -0.0035f;
static const float flt_871adc = 0.35f;
static const float flt_871ae0 = 0.98f;

void CQuadBike::ProcessControlInputs(uint8 CtrlNum)
{
    CAutomobile::ProcessControlInputs(CtrlNum);

    if (CCamera::m_bUseMouse3rdPerson && CVehicle::m_bEnableMouseSteering)
    {
        if (CPad::GetPad(CtrlNum)->NewMouseControllerState.m_AmountMoved.x != 0.0f ||
            CPad::GetPad(CtrlNum)->NewMouseControllerState.m_AmountMoved.y != 0.0f ||
            (CMaths::Abs(fSteer) > 0.0f && CVehicle::m_nLastControlInput == 2 &&
             CPad::GetPad(CtrlNum)->GetSteeringLeftRight() == 0 && CPad::GetPad(CtrlNum)->GetSteeringUpDown() == 0))
        {
            CVehicle::m_nLastControlInput = 2;

            if (!CPad::GetPad(CtrlNum)->NewState.m_bVehicleMouseLook)
            {
                RideAnimData.m_fLeanFwd += CPad::GetPad(CtrlNum)->NewMouseControllerState.m_AmountMoved.y * flt_871ad8;
            }

            if (CMaths::Abs(RideAnimData.m_fLeanFwd) < flt_871adc || CPad::GetPad(CtrlNum)->NewState.m_bVehicleMouseLook)
            {
                RideAnimData.m_fLeanFwd *= CMaths::Pow(flt_871ae0, CTimer::GetTimeStep());
            }
        }
        else if (CPad::GetPad(CtrlNum)->GetSteeringUpDown() != 0 || CVehicle::m_nLastControlInput != 2)
        {
            CVehicle::m_nLastControlInput = 0;
            RideAnimData.m_fLeanFwd +=
                (-CPad::GetPad(CtrlNum)->GetSteeringUpDown() * (1.0f / 128.0f) - RideAnimData.m_fLeanFwd) * 0.2f *
                CTimer::GetTimeStep();
        }
    }
    else
    {
        RideAnimData.m_fLeanFwd +=
            (-CPad::GetPad(CtrlNum)->GetSteeringUpDown() * (1.0f / 128.0f) - RideAnimData.m_fLeanFwd) * 0.2f *
            CTimer::GetTimeStep();
    }

    RideAnimData.m_fLeanFwd = MIN(MAX(RideAnimData.m_fLeanFwd, -1.0f), 1.0f);

    if (CPad::GetPad(CtrlNum)->DisablePlayerControls)
    {
        RideAnimData.m_fLeanFwd = 0.0f;
    }
}
#endif

void CQuadBike::ProcessSuspension()
{
    CAutomobile::ProcessSuspension();
}

void CQuadBike::ProcessDrivingAnims(CPed *pPed, bool8 playRadioAnim)
{
    if (!m_nFlags.bOffscreen)
    {
        CBike::ProcessRiderAnims(pPed, this, &RideAnimData, pBikeHandling, 0);
    }
}

float QUAD_HBSTEER_ANIM_MULT = -0.4f;

void CQuadBike::PreRender()
{
    CAutomobile::PreRender();

    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());
    float fDiffWheelZ;
    float fAngY;
    CMatrix matrix;
    CVector wheelPosn, posn;

    pModelInfo->GetWheelPosn(1, wheelPosn, false);
    SetTransmissionRotation(m_aCarNodes[16], m_aWheelSuspensionHeights[1], m_aWheelSuspensionHeights[3], wheelPosn,
                            false);

    pModelInfo->GetWheelPosn(0, wheelPosn, false);

    if (m_aCarNodes[15])
    {
        matrix.Attach(RwFrameGetMatrix(m_aCarNodes[15]), false);
        posn = matrix.GetTranslate();

        fDiffWheelZ = m_aWheelSuspensionHeights[0] - wheelPosn.z;

        fAngY = CMaths::ATan2(fDiffWheelZ, CMaths::Abs(wheelPosn.x));

        matrix.SetRotateY(fAngY);
        matrix.Translate(posn);
        matrix.UpdateRW();
    }

    if (m_aCarNodes[14])
    {
        matrix.Attach(RwFrameGetMatrix(m_aCarNodes[14]), false);
        posn = matrix.GetTranslate();

        fDiffWheelZ = m_aWheelSuspensionHeights[2] - wheelPosn.z;

        fAngY = CMaths::ATan2(fDiffWheelZ, CMaths::Abs(wheelPosn.x));

        matrix.SetRotateY(-fAngY);
        matrix.Translate(posn);
        matrix.UpdateRW();
    }

    if (m_aCarNodes[17])
    {
        matrix.Attach(RwFrameGetMatrix(m_aCarNodes[17]), false);
        posn = matrix.GetTranslate();

        matrix.SetRotateZ(QUAD_HBSTEER_ANIM_MULT * RideAnimData.m_fAnimLeanLeft);
        matrix.Translate(posn);
        matrix.UpdateRW();
    }
}

void CQuadBike::Fix()
{
    Damage.ResetDamageStatus();

    Damage.SetDoorStatus(FRONT_LEFT_DOOR, 4);
    Damage.SetDoorStatus(FRONT_RIGHT_DOOR, 4);
    Damage.SetDoorStatus(REAR_LEFT_DOOR, 4);
    Damage.SetDoorStatus(REAR_RIGHT_DOOR, 4);

    m_nVehicleFlags.bIsDamaged = false;

    RpClumpForAllAtomics((RpClump *)m_pRwObject, CVehicleModelInfo::HideAllComponentsAtomicCB, (void *)2);

    Damage.SetWheelStatus(0, 0);
    Damage.SetWheelStatus(1, 0);
    Damage.SetWheelStatus(2, 0);
    Damage.SetWheelStatus(3, 0);
}

void CQuadBike::SetupDamageAfterLoad()
{
    if (m_aCarNodes[12])
    {
        SetBumperDamage(FRONT_BUMPER, false);
    }

    if (m_aCarNodes[13])
    {
        SetDoorDamage(BONNET, false);
    }
}
