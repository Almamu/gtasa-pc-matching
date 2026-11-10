#include "QuadBike.h"
#include "handlingMgr.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Core/Camera.h"
#include "../Core/Pad.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"
#include "../Control/cheat.h"
#include "../Control/record.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Task/TaskTypes.h"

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
// round. Neither order in the source, a local, an extern const, an inline accessor, nor dead locals turn it round, and
// moving the declarations or making it a static inside the function doesn't either. The literal `y * -0.0035f` loads y
// first, but cl then folds the sign into `fsubr` with 0.0035f, where the original has `fadd` and reads -0.0035f here.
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

// Android's TweakFloats, in .rdata here after ProcessControl's constants
static const float QUAD_INAIR_ROTF = 0.0015f;
static const float QUAD_INAIR_ROTLIM = 0.03f;
static const float QUAD_INAIR_MOUSE_MULT = 0.01f;

// PC's: the mouse turns the quad in the air when it's on for the camera (Android tests for a keyboard), each dot product
// is taken once, and the lean angle subtracts the steering's share where Android divides by the negated lock. The lean
// forces test for no wheels on the ground first, cap the speed with MIN and the constant first, and take the time step
// in the call as Bike.cpp does (with Android's `fLeanForce *= CTimer::GetTimeStep();` the second one's fchs and fstp
// are scheduled after the integer moves around them)
bool CQuadBike::ProcessAI(uint32 &nProcContFlags)
{
    if (GetStatus() != STATUS_PLAYER)
    {
        return CAutomobile::ProcessAI(nProcContFlags);
    }

    CColModel *pColModel = &GetColModel();

    AutoPilot.SlowingDownForCar = false;
    AutoPilot.SlowingDownForPed = false;

    if (AutoPilot.RecordingNumber >= 0 && !CVehicleRecording::bUseCarAI[AutoPilot.RecordingNumber])
    {
        return false;
    }

    m_vecCOM = pHandling->CentreOfMass;

    if (pDriver && pDriver->IsPlayer())
    {
        PruneReferences();

        if (pDriver->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_SIMPLE_CAR_WAIT_TO_SLOW_DOWN) ||
            pDriver->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_CAR_SLOW_BE_DRAGGED_OUT) ||
            pDriver->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_CAR_QUICK_BE_DRAGGED_OUT) ||
            pDriver->GetPedState() == PED_ARRESTED)
        {
            SetIsHandbrakeOn(true);
            SetBrakePedal(1.0f);
            SetGasPedal(0.0f);
        }
        else
        {
            CPad *pPad = NULL;

            if (pDriver && pDriver->IsPlayer())
            {
                ProcessControlInputs(((CPlayerPed *)pDriver)->m_nPedType);
                pPad = ((CPlayerPed *)pDriver)->GetPadFromPlayer();
            }

            float fLeanForce = 0.0f;
            float fRotSpeed = DotProduct(m_vecTurnSpeed, GetMatrix().GetRight());

            if (RideAnimData.m_fLeanFwd < 0.0f && fRotSpeed < pBikeHandling->fLeanBakCOMMult)
            {
                if (nNoOfContactWheels == 0)
                {
                    fLeanForce = RideAnimData.m_fLeanFwd * m_fTurnMass * QUAD_INAIR_ROTF;
                }
                else if (GetBrakePedal() == 0.0f && !GetIsHandbrakeOn())
                {
                    fLeanForce = RideAnimData.m_fLeanFwd * m_fTurnMass * pBikeHandling->fLeanBakForceMult *
                                 MIN(0.1f, m_vecMoveSpeed.Magnitude());
                }

                ApplyTurnForce(-fLeanForce * CTimer::GetTimeStep() * GetMatrix().GetUp(),
                               m_vecCOM + GetMatrix().GetForward());
            }
            else if (RideAnimData.m_fLeanFwd > 0.0f && fRotSpeed > -pBikeHandling->fLeanFwdCOMMult)
            {
                if (nNoOfContactWheels == 0)
                {
                    fLeanForce = RideAnimData.m_fLeanFwd * m_fTurnMass * QUAD_INAIR_ROTF;
                }
                else if (GetBrakePedal() > 0.0f)
                {
                    fLeanForce = RideAnimData.m_fLeanFwd * m_fTurnMass * pBikeHandling->fLeanFwdForceMult *
                                 MIN(0.1f, m_vecMoveSpeed.Magnitude());
                }

                ApplyTurnForce(-fLeanForce * CTimer::GetTimeStep() * GetMatrix().GetUp(),
                               m_vecCOM + GetMatrix().GetForward());
            }

            if (m_aWheelRatios[FRONT_LEFT_WHEEL] == 1.0f && m_aWheelRatios[REAR_LEFT_WHEEL] == 1.0f &&
                m_aWheelRatios[FRONT_RIGHT_WHEEL] == 1.0f && m_aWheelRatios[REAR_RIGHT_WHEEL] == 1.0f && pPad)
            {
                float fStickX = pPad->GetSteeringLeftRight() * (1.0f / 128.0f);

                if (CCamera::m_bUseMouse3rdPerson && CMaths::Abs(fStickX) < 0.05f)
                {
                    fStickX =
                        CMaths::Min(1.5f, CMaths::Max(-1.5f, pPad->GetAmountMouseMoved().x * QUAD_INAIR_MOUSE_MULT));
                }

                if (GetIsHandbrakeOn())
                {
                    float fRotUp = DotProduct(m_vecTurnSpeed, GetMatrix().GetUp());

                    if ((fRotUp < QUAD_INAIR_ROTLIM && fStickX < 0.0f) || (fRotUp > -QUAD_INAIR_ROTLIM && fStickX > 0.0f))
                    {
                        ApplyTurnForce((CTimer::GetTimeStep() * m_fTurnMass * QUAD_INAIR_ROTF * fStickX) *
                                           GetMatrix().GetRight(),
                                       m_vecCOM + GetMatrix().GetForward());
                    }
                }
                else if (!pPad->GetAccelerate())
                {
                    float fRotFwd = DotProduct(m_vecTurnSpeed, GetMatrix().GetForward());

                    if ((fRotFwd < QUAD_INAIR_ROTLIM && fStickX < 0.0f) || (fRotFwd > -QUAD_INAIR_ROTLIM && fStickX > 0.0f))
                    {
                        ApplyTurnForce((CTimer::GetTimeStep() * m_fTurnMass * QUAD_INAIR_ROTF * fStickX) *
                                           GetMatrix().GetRight(),
                                       m_vecCOM + GetMatrix().GetUp());
                    }
                }
            }

            float fLeanRateOfChange = CMaths::Pow(pBikeHandling->fDesLeanReturnFrac, CTimer::GetTimeStep());
            RideAnimData.m_fLeanAngle = fLeanRateOfChange * RideAnimData.m_fLeanAngle -
                                        (1.0f - fLeanRateOfChange) * (pBikeHandling->fFullAnimAngle * m_fSteerAngle /
                                                                      (pHandling->fSteeringLock * (PI / 180.0f)));

            DoDriveByShootings();

            if (CCheat::IsCheatActive(CCheat::BACKTOTHEFUTURE_CHEAT))
            {
                DoHoverSuspensionRatios();
            }
        }
    }

    return false;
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
