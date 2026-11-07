#include "PedIK.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "../Animation/AnimBlendClumpData.h"
#include "../Animation/RpAnimBlend.h"
#include "../Core/General.h"
#include "../Maths/Maths.h"
#include "../Maths/matrix.h"
#include "../RwStuff/handy.h"
#include "../Task/Task.h"
#include "../Task/TaskTypes.h"
#include "../Weapons/WeaponInfo.h"

// unconfirmed: where the original defines these (BoneNode.cpp has its own DEGTORAD); this form gives the
// original's constants
#define DEGTORAD(x) ((x) * PI / 180.0f)
#define RADTODEG(x) ((x) * 180.0f / PI)

// unconfirmed: none of these names is in the DWARF; the values are the ones the original uses
enum
{
    PEDIK_GUN_POINTED_SUCCESSFULLY = 1,
    PEDIK_LOOKING = 2,
    PEDIK_SLOPE_PITCH = 8,
};

enum
{
    PED_FRAME_MID = 1,
    PED_FRAME_NECK = 16,
    PED_FRAME_NECK2 = 17,
};

enum
{
    BONE_PELVIS = 2,
    BONE_L_THIGH = 41,
    BONE_L_CALF = 42,
    BONE_L_FOOT = 43,
    BONE_R_THIGH = 51,
    BONE_R_CALF = 52,
    BONE_R_FOOT = 53,
};

LimbMovementInfo CPedIK::ms_headInfo = {DEGTORAD(90.0f), DEGTORAD(-90.0f), DEGTORAD(15.0f),
                                        DEGTORAD(45.0f), DEGTORAD(-45.0f), DEGTORAD(8.0f)};
LimbMovementInfo CPedIK::ms_headRestoreInfo = {DEGTORAD(90.0f), DEGTORAD(-90.0f), DEGTORAD(10.0f),
                                               DEGTORAD(45.0f), DEGTORAD(-45.0f), DEGTORAD(5.0f)};
LimbMovementInfo CPedIK::ms_torsoInfo = {DEGTORAD(50.0f), DEGTORAD(-50.0f), DEGTORAD(3.0f),
                                         DEGTORAD(60.0f), DEGTORAD(-55.0f), DEGTORAD(5.0f)};
LimbMovementInfo CPedIK::ms_upperArmInfo = {DEGTORAD(5.0f),  DEGTORAD(-120.0f), DEGTORAD(20.0f),
                                            DEGTORAD(70.0f), DEGTORAD(-70.0f),  DEGTORAD(20.0f)};
LimbMovementInfo CPedIK::ms_lowerArmInfo = {DEGTORAD(60.0f), DEGTORAD(0.0f),   DEGTORAD(15.0f),
                                            DEGTORAD(90.0f), DEGTORAD(-90.0f), DEGTORAD(10.0f)};

RwV3d CPedIK::XaxisIK = {1.0f, 0.0f, 0.0f};
RwV3d CPedIK::YaxisIK = {0.0f, 1.0f, 0.0f};
RwV3d CPedIK::ZaxisIK = {0.0f, 0.0f, 1.0f};

float fTempTestTorsoRoll = 1.0f;

// unconfirmed: Android has both as local constants; here they are read from memory
static bool bTestMoveNeck = true;
static bool TEST_ABS_FOR_HIPS;

CPedIK::CPedIK(CPed *pPed)
{
    m_pPed = pPed;
    m_flags = 0;
    m_torsoOrien.yaw = 0.0f;
    m_torsoOrien.pitch = 0.0f;
    m_fSlopePitch = 0.0f;
    m_fSlopePitchLimitMult = 0.0f;
    m_fSlopeRoll = 0.0f;
    m_fBodyRoll = 0.0f;
}

RwMatrix *CPedIK::GetWorldMatrix(RwFrame *pFrame, RwMatrix *pMatrix)
{
    *pMatrix = *RwFrameGetMatrix(pFrame);

    for (pFrame = RwFrameGetParent(pFrame); pFrame; pFrame = RwFrameGetParent(pFrame))
    {
        RwMatrixTransform(pMatrix, RwFrameGetMatrix(pFrame), rwCOMBINEPOSTCONCAT);
    }

    return pMatrix;
}

void CPedIK::ExtractYawAndPitchWorld(RwMatrix *pMatrix, float &yaw, float &pitch)
{
    float dotp;

    dotp = DotProduct(CVector(pMatrix->up), CVector(0.0f, 1.0f, 0.0f));
    if (dotp < -1.0f)
        dotp = -1.0f;
    else if (dotp > 1.0f)
        dotp = 1.0f;

    yaw = CMaths::ACos(dotp);
    if (pMatrix->up.x > 0.0f)
        yaw = -yaw;

    dotp = DotProduct(CVector(pMatrix->right), CVector(0.0f, 0.0f, 1.0f));
    if (dotp < -1.0f)
        dotp = -1.0f;
    else if (dotp > 1.0f)
        dotp = 1.0f;

    pitch = CMaths::ACos(dotp);
    if (pMatrix->up.z > 0.0f)
        pitch = -pitch;
}

MoveLimbResult CPedIK::MoveLimb(LimbOrientation &limb, float yaw, float pitch, LimbMovementInfo &limbInfo)
{
    MoveLimbResult rt = HAVENT_REACHED_TARGET;

    if (CMaths::Abs(limb.yaw - yaw) < limbInfo.yawD)
    {
        limb.yaw = yaw;
        rt = REACHED_TARGET;
    }
    else if (limb.yaw < yaw)
        limb.yaw += limbInfo.yawD;
    else if (limb.yaw > yaw)
        limb.yaw -= limbInfo.yawD;

    if (limb.yaw > limbInfo.maxYaw)
    {
        limb.yaw = limbInfo.maxYaw;
        rt = CANT_REACH_TARGET;
    }
    else if (limb.yaw < limbInfo.minYaw)
    {
        limb.yaw = limbInfo.minYaw;
        rt = CANT_REACH_TARGET;
    }

    if (CMaths::Abs(limb.pitch - pitch) < limbInfo.pitchD)
        limb.pitch = pitch;
    else if (limb.pitch < pitch)
    {
        limb.pitch += limbInfo.pitchD;
        rt = HAVENT_REACHED_TARGET;
    }
    else if (limb.pitch > pitch)
    {
        limb.pitch -= limbInfo.pitchD;
        rt = HAVENT_REACHED_TARGET;
    }

    if (limb.pitch > limbInfo.maxPitch)
    {
        limb.pitch = limbInfo.maxPitch;
        rt = CANT_REACH_TARGET;
    }
    else if (limb.pitch < limbInfo.minPitch)
    {
        limb.pitch = limbInfo.minPitch;
        rt = CANT_REACH_TARGET;
    }

    return rt;
}

MoveLimbResult CPedIK::MoveLimb(LimbOrientation &limb, float yaw, float pitch, LimbMovementInfo &limbInfo,
                                float fBlendAmount)
{
    MoveLimbResult rt = HAVENT_REACHED_TARGET;

    limb.yaw = yaw * fBlendAmount;
    limb.pitch = pitch * fBlendAmount;

    if (limb.yaw > limbInfo.maxYaw)
    {
        limb.yaw = limbInfo.maxYaw;
        rt = CANT_REACH_TARGET;
    }
    else if (limb.yaw < limbInfo.minYaw)
    {
        limb.yaw = limbInfo.minYaw;
        rt = CANT_REACH_TARGET;
    }

    if (limb.pitch > limbInfo.maxPitch)
    {
        limb.pitch = limbInfo.maxPitch;
        rt = CANT_REACH_TARGET;
    }
    else if (limb.pitch < limbInfo.minPitch)
    {
        limb.pitch = limbInfo.minPitch;
        rt = CANT_REACH_TARGET;
    }

    if (rt != CANT_REACH_TARGET && fBlendAmount > 0.9f)
        rt = REACHED_TARGET;

    return rt;
}

bool CPedIK::PointGunAtPosition(const CVector &pos, float fBlendAmount)
{
    float desiredYaw, desiredPitch;
    float xyMag, xD, yD;
    CWeaponInfo *pWeaponInfo =
        CWeaponInfo::GetWeaponInfo(m_pPed->GetWeapon()->GetWeaponType(), m_pPed->GetWeaponSkill());

    CVector vecAimFrom = m_pPed->GetPosition();
    // FAKEMATCH (#729): Android reads both in place, which gives other registers
    CMatrix *pMat = m_pPed->m_pMat;
    bool bDucking = m_pPed->m_nPedFlags.bIsDucking;
    vecAimFrom += pWeaponInfo->GetAimOffsetX(bDucking) * pMat->GetRight();
    vecAimFrom += pWeaponInfo->GetAimOffsetZ(bDucking) * pMat->GetUp();

    desiredYaw = CGeneral::GetRadianAngleBetweenPoints(pos.x, pos.y, vecAimFrom.x, vecAimFrom.y);

    xD = vecAimFrom.x - pos.x;
    yD = vecAimFrom.y - pos.y;
    xyMag = CMaths::Sqrt(xD * xD + yD * yD);
    desiredPitch = CGeneral::GetRadianAngleBetweenPoints(pos.z, xyMag, vecAimFrom.z, 0.0f);

    return PointGunInDirection(desiredYaw, desiredPitch, false, fBlendAmount);
}

bool CPedIK::PointGunInDirection(float yaw, float pitch, bool bRollPitch, float fBlendAmount)
{
    bool rt = true;
    MoveLimbResult bodyRt;

    yaw = yaw - m_pPed->GetCurrentHeading();
    yaw = CGeneral::LimitRadianAngle(yaw);

    ClearFlag(PEDIK_GUN_POINTED_SUCCESSFULLY);
    SetFlag(PEDIK_LOOKING);

    {
        RpHAnimHierarchy *pHierarchy = GetAnimHierarchyFromSkinClump((RpClump *)m_pPed->m_pRwObject);
        int32 bone = RpHAnimIDGetIndex(pHierarchy, m_pPed->m_aPedFrames[PED_FRAME_NECK]->boneTag);
        RwMatrix *pNeckLTM = RwMatrixCreate();
        *pNeckLTM = RpHAnimHierarchyGetMatrixArray(pHierarchy)[bone];

        RwMatrixDestroy(pNeckLTM);

        if (fBlendAmount >= 0.0f)
            bodyRt = MoveLimb(m_torsoOrien, yaw, pitch, ms_torsoInfo, fBlendAmount);
        else
            bodyRt = MoveLimb(m_torsoOrien, yaw, pitch, ms_torsoInfo);

        if (bodyRt == CANT_REACH_TARGET)
            rt = false;
        else if (bodyRt == REACHED_TARGET)
            SetFlag(PEDIK_GUN_POINTED_SUCCESSFULLY);
    }

    RpHAnimHierarchy *pHierarchy2 = GetAnimHierarchyFromSkinClump((RpClump *)m_pPed->m_pRwObject);
    int32 nTestBone = 2;
    RwMatrix *pMatrix = &RpHAnimHierarchyGetMatrixArray(pHierarchy2)[nTestBone];

    // FAKEMATCH (#729): two locals, as as a plain ATan2 call the original's load order doesn't come out
    float fHipYaw = -pMatrix->at.y;
    float fHipX = -pMatrix->at.x;
    fHipYaw = CMaths::ATan2(fHipYaw, fHipX) - m_pPed->GetCurrentHeading();
    fHipYaw = CGeneral::LimitRadianAngle(fHipYaw);
    fHipYaw = -fHipYaw;

    RwV3d PitchAxis;
    PitchAxis.x = 0.0f;
    if (bRollPitch)
    {
        PitchAxis.y = CMaths::Cos(fHipYaw);
        PitchAxis.z = CMaths::Sin(fHipYaw);
    }
    else
    {
        PitchAxis.y = -CMaths::Sin(fHipYaw);
        PitchAxis.z = CMaths::Cos(fHipYaw);
    }

    RpHAnimBlendInterpFrame *iFrame = m_pPed->m_aPedFrames[PED_FRAME_MID]->pStdKeyFrame;
    RtQuatRotate(&iFrame->q, &PitchAxis, RADTODEG(m_torsoOrien.pitch), rwCOMBINEPOSTCONCAT);
    RtQuatRotate(&iFrame->q, &XaxisIK, RADTODEG(m_torsoOrien.yaw), rwCOMBINEPOSTCONCAT);
    m_pPed->m_nPedFlags.bUpdateMatricesRequired = true;

    return rt;
}

void CPedIK::RotateTorso(AnimBlendFrameData *pFrameData, LimbOrientation &torso, bool bCancelRoll)
{
    RpHAnimBlendInterpFrame *iFrame = pFrameData->pStdKeyFrame;

    if (bCancelRoll)
        RtQuatRotate(&iFrame->q, &XaxisIK, RADTODEG(torso.yaw), rwCOMBINEPRECONCAT);
    else
        RtQuatRotate(&iFrame->q, &XaxisIK, RADTODEG(torso.yaw), rwCOMBINEREPLACE);
    RtQuatRotate(&iFrame->q, &ZaxisIK, RADTODEG(torso.pitch), rwCOMBINEPRECONCAT);
    m_pPed->m_nPedFlags.bUpdateMatricesRequired = true;
}

void CPedIK::RotateTorsoForArm(const CVector &vecTarget)
{
    static const float fConst_86c860 = DEGTORAD(45.0f);
    static const float fConst_86c864 = DEGTORAD(45.0f);
    static const float fConst_86c868 = DEGTORAD(-60.0f);
    static const float fConst_86c86c = DEGTORAD(-20.0f);
    float fTargetHeading =
        CMaths::ATan2(-(vecTarget.x - m_pPed->GetPosition().x), vecTarget.y - m_pPed->GetPosition().y);
    if (fTargetHeading > m_pPed->GetCurrentHeading() + PI)
        fTargetHeading -= TWOPI;
    else if (fTargetHeading < m_pPed->GetCurrentHeading() - PI)
        fTargetHeading += TWOPI;

    fTargetHeading -= m_pPed->GetCurrentHeading();

    if (fTargetHeading > fConst_86c860)
    {
        fTargetHeading -= fConst_86c860;
        if (fTargetHeading > fConst_86c864)
            fTargetHeading = fConst_86c864;
    }
    else if (fTargetHeading < fConst_86c868)
    {
        fTargetHeading -= fConst_86c868;
        if (fTargetHeading < fConst_86c86c)
            fTargetHeading = fConst_86c86c;
    }
    else
        fTargetHeading = 0.0f;

    if (fTargetHeading != 0.0f)
    {
        if (bTestMoveNeck)
        {
            fTargetHeading *= 0.5f;
            RpHAnimBlendInterpFrame *iFrame2 = m_pPed->m_aPedFrames[PED_FRAME_NECK2]->pStdKeyFrame;
            RtQuatRotate(&iFrame2->q, &XaxisIK, RADTODEG(fTargetHeading), rwCOMBINEPOSTCONCAT);
        }

        RpHAnimBlendInterpFrame *iFrame = m_pPed->m_aPedFrames[PED_FRAME_MID]->pStdKeyFrame;
        RtQuatRotate(&iFrame->q, &XaxisIK, RADTODEG(fTargetHeading), rwCOMBINEPOSTCONCAT);
    }
}

void CPedIK::PitchForSlope()
{
    static const float fConst_86c870 = DEGTORAD(30.0f);
    static const float fConst_86c874 = DEGTORAD(-35.0f);
    static const float fConst_86c878 = 1.0f;
    static const float fConst_86c87c = 0.85f;
    static const float fConst_86c880 = 0.9f;
    static const float fConst_86c884 = DEGTORAD(45.0f);
    static const float fConst_86c888 = DEGTORAD(30.0f);
    static const float fConst_86c88c = 0.75f;
    static const float fConst_86c890 = 0.3f;
    static const float fConst_86c894 = 0.5f;
    static const float fConst_86c898 = 0.75f;
    static const float fConst_86c89c = -30.0f;
    static const float fConst_86c8a0 = 30.0f;
    static const float fConst_86c8a4 = -30.0f;

    CAnimBlendClumpData *pAnimBlendClump = *RPANIMBLENDCLUMPDATA((RpClump *)m_pPed->m_pRwObject);
    RpHAnimHierarchy *pHierarchy = GetAnimHierarchyFromSkinClump((RpClump *)m_pPed->m_pRwObject);
    bool bOnTheGround = false;

    if (m_pPed->GetPedState() == PED_DIE || m_pPed->GetPedState() == PED_DEAD || m_pPed->m_nPedFlags.bFallenDown)
        bOnTheGround = true;

    if ((m_fSlopePitch > 0.01f || m_fSlopePitch < -0.01f) && m_pPed->GetPedState() != PED_DIE &&
        m_pPed->GetPedState() != PED_DEAD)
    {
        float fDesiredLimit = fConst_86c878;
        if (m_pPed->GetMoveState() == PEDMOVE_WALK)
            fDesiredLimit = fConst_86c87c;

        m_fSlopePitchLimitMult = fConst_86c880 * m_fSlopePitchLimitMult + (1.0f - fConst_86c880) * fDesiredLimit;

        if (m_fSlopePitch > m_fSlopePitchLimitMult * fConst_86c870)
            m_fSlopePitch = m_fSlopePitchLimitMult * fConst_86c870;
        else if (m_fSlopePitch < m_fSlopePitchLimitMult * fConst_86c874)
            m_fSlopePitch = m_fSlopePitchLimitMult * fConst_86c874;
    }

    if ((m_fSlopeRoll > 0.01f || m_fSlopeRoll < -0.01f) && m_pPed->GetPedState() != PED_DIE &&
        m_pPed->GetPedState() != PED_DEAD)
    {
        if (m_fSlopeRoll > fConst_86c884)
            m_fSlopeRoll = fConst_86c884;
        if (m_fSlopeRoll < -fConst_86c884)
            m_fSlopeRoll = -fConst_86c884;
    }

    if (m_fBodyRoll > 0.01f || m_fBodyRoll < -0.01f)
    {
        if (m_fBodyRoll > fConst_86c888)
            m_fBodyRoll = fConst_86c888;
        if (m_fBodyRoll < -fConst_86c888)
            m_fBodyRoll = -fConst_86c888;
    }

    if (bOnTheGround)
    {
        CMatrix bodyMat(m_pPed->GetRwMatrix(), false);
        CMatrix rotMat;

        rotMat.SetTranslate(0.0f, 0.0f, 1.0f);
        rotMat.RotateX(-m_fSlopePitch);
        rotMat.RotateY(m_fSlopeRoll);
        bodyMat *= rotMat;
        bodyMat.Translate(0.0f, 0.0f, -1.0f);

        bodyMat.UpdateRW();
        m_pPed->UpdateRwFrame();
    }
    else
    {
        if (m_fSlopePitch > 0.01f || m_fSlopePitch < -0.01f)
        {
            int32 boneIndex = RpHAnimIDGetIndex(pHierarchy, BONE_PELVIS);
            RpHAnimBlendInterpFrame *iFrame = pAnimBlendClump->GetFrameDataArray()[boneIndex].pStdKeyFrame;

            if (m_pPed->GetPedIntelligence()->GetTaskActive() &&
                m_pPed->GetPedIntelligence()->GetTaskActive()->GetTaskType() == CTaskTypes::TASK_SIMPLE_STEALTH_KILL)
            {
                RtQuatRotate(&iFrame->q, &ZaxisIK, RADTODEG(m_fSlopePitch), rwCOMBINEPRECONCAT);
                m_pPed->m_nPedFlags.bUpdateMatricesRequired = true;
            }
            else
            {
                RtQuatRotate(&iFrame->q, &ZaxisIK, RADTODEG(-m_fSlopePitch) * fConst_86c898, rwCOMBINEPRECONCAT);
                m_pPed->m_nPedFlags.bUpdateMatricesRequired = true;

                float fHipAngle;
                float fApplyAngle;

                RwMatrix *pMatrix =
                    &RpHAnimHierarchyGetMatrixArray(pHierarchy)[RpHAnimIDGetIndex(pHierarchy, BONE_R_THIGH)];
                fHipAngle = CMaths::ASin(pMatrix->up.z);

                if (TEST_ABS_FOR_HIPS)
                    fApplyAngle = CMaths::Abs(fHipAngle) * m_fSlopePitch * fConst_86c8a0;
                else
                    fApplyAngle = fConst_86c8a0 * m_fSlopePitch * fHipAngle;
                iFrame = pAnimBlendClump->GetFrameDataArray()[RpHAnimIDGetIndex(pHierarchy, BONE_R_THIGH)].pStdKeyFrame;
                RtQuatRotate(&iFrame->q, &ZaxisIK, fApplyAngle, rwCOMBINEPOSTCONCAT);

                fApplyAngle = CMaths::Max(0.0f, -(fHipAngle * m_fSlopePitch)) * fConst_86c89c;
                iFrame = pAnimBlendClump->GetFrameDataArray()[RpHAnimIDGetIndex(pHierarchy, BONE_R_CALF)].pStdKeyFrame;
                RtQuatRotate(&iFrame->q, &ZaxisIK, fApplyAngle, rwCOMBINEPOSTCONCAT);

                fApplyAngle = CMaths::Max(0.0f, fHipAngle) * m_fSlopePitch * fConst_86c8a4;
                iFrame = pAnimBlendClump->GetFrameDataArray()[RpHAnimIDGetIndex(pHierarchy, BONE_R_FOOT)].pStdKeyFrame;
                RtQuatRotate(&iFrame->q, &ZaxisIK, fApplyAngle, rwCOMBINEPOSTCONCAT);

                pMatrix = &RpHAnimHierarchyGetMatrixArray(pHierarchy)[RpHAnimIDGetIndex(pHierarchy, BONE_L_THIGH)];
                fHipAngle = CMaths::ASin(pMatrix->up.z);

                if (TEST_ABS_FOR_HIPS)
                    fApplyAngle = CMaths::Abs(fHipAngle) * m_fSlopePitch * fConst_86c8a0;
                else
                    fApplyAngle = fConst_86c8a0 * m_fSlopePitch * fHipAngle;
                iFrame = pAnimBlendClump->GetFrameDataArray()[RpHAnimIDGetIndex(pHierarchy, BONE_L_THIGH)].pStdKeyFrame;
                RtQuatRotate(&iFrame->q, &ZaxisIK, fApplyAngle, rwCOMBINEPOSTCONCAT);

                fApplyAngle = CMaths::Max(0.0f, -(fHipAngle * m_fSlopePitch)) * fConst_86c89c;
                iFrame = pAnimBlendClump->GetFrameDataArray()[RpHAnimIDGetIndex(pHierarchy, BONE_L_CALF)].pStdKeyFrame;
                RtQuatRotate(&iFrame->q, &ZaxisIK, fApplyAngle, rwCOMBINEPOSTCONCAT);

                fApplyAngle = CMaths::Max(0.0f, fHipAngle) * m_fSlopePitch * fConst_86c8a4;
                iFrame = pAnimBlendClump->GetFrameDataArray()[RpHAnimIDGetIndex(pHierarchy, BONE_L_FOOT)].pStdKeyFrame;
                RtQuatRotate(&iFrame->q, &ZaxisIK, fApplyAngle, rwCOMBINEPOSTCONCAT);

                CMatrix bodyMat(m_pPed->GetRwMatrix(), false);
                CMatrix rotMat;

                rotMat.SetTranslate(0.0f, 0.0f, 0.0f);
                rotMat.RotateX(-(fConst_86c894 * m_fSlopePitch));
                bodyMat *= rotMat;

                // FAKEMATCH (#729): without the local the address of the forward vector goes in a register
                const CMatrix *pPedMat = m_pPed->m_pMat;
                bodyMat.Translate(fConst_86c88c * CMaths::Sin(m_fSlopePitch) * pPedMat->GetForward());
                bodyMat.Translate(0.0f, 0.0f, fConst_86c890 / CMaths::Cos(m_fSlopeRoll) - fConst_86c890);
                bodyMat.UpdateRW();
                m_pPed->UpdateRwFrame();
            }
        }
        else
        {
            m_fSlopePitch = 0.0f;
        }

        if (m_fSlopeRoll > 0.01f || m_fSlopeRoll < -0.01f)
        {
            int32 boneIndex = RpHAnimIDGetIndex(pHierarchy, BONE_L_FOOT);
            RpHAnimBlendInterpFrame *iFrame = pAnimBlendClump->GetFrameDataArray()[boneIndex].pStdKeyFrame;
            RwMatrix *pMatrix = &RpHAnimHierarchyGetMatrixArray(pHierarchy)[boneIndex];
            // FAKEMATCH (#729): two locals, as in PointGunInDirection
            float fFootYaw = pMatrix->at.y;
            float fFootX = pMatrix->at.x;
            fFootYaw = CMaths::ATan2(fFootYaw, fFootX) - m_pPed->GetCurrentHeading();
            fFootYaw = CGeneral::LimitRadianAngle(fFootYaw);

            RwV3d PitchAxis = {0.0f, CMaths::Cos(fFootYaw), CMaths::Sin(fFootYaw)};
            RtQuatRotate(&iFrame->q, &PitchAxis, RADTODEG(m_fSlopeRoll), rwCOMBINEPRECONCAT);

            boneIndex = RpHAnimIDGetIndex(pHierarchy, BONE_R_FOOT);
            iFrame = pAnimBlendClump->GetFrameDataArray()[boneIndex].pStdKeyFrame;
            pMatrix = &RpHAnimHierarchyGetMatrixArray(pHierarchy)[boneIndex];
            fFootYaw = pMatrix->at.y;
            fFootX = pMatrix->at.x;
            fFootYaw = CMaths::ATan2(fFootYaw, fFootX) - m_pPed->GetCurrentHeading();
            fFootYaw = CGeneral::LimitRadianAngle(fFootYaw);

            PitchAxis.y = CMaths::Cos(fFootYaw);
            PitchAxis.z = CMaths::Sin(fFootYaw);
            RtQuatRotate(&iFrame->q, &PitchAxis, RADTODEG(m_fSlopeRoll), rwCOMBINEPRECONCAT);

            m_pPed->m_nPedFlags.bUpdateMatricesRequired = true;
        }
        else
        {
            m_fSlopeRoll = 0.0f;
        }
    }

    ClearFlag(PEDIK_SLOPE_PITCH);
}
