#include "QuadBike.h"
#include "handlingMgr.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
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
