#include "Bmx.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "../Animation/RpAnimBlend.h"
#include "../Control/cheat.h"
#include "../Core/Pad.h"
#include "../Core/Stats.h"
#include "../Core/Timer.h"
#include "../Core/player.h"
#include "../Maths/Maths.h"
#include "../Maths/Quaternion.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Peds/PlayerPed.h"
#include "../Renderer/Shadows.h"

CBmx::CBmx(int nModelIndex, UInt8 CreatedBy)
    : CBike(nModelIndex, CreatedBy)
{
    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(nModelIndex);

    m_vehicleType = VEHICLE_TYPE_BMX;

    RideAnimData.m_animGroup = CAnimManager::ms_aAnimBlocks[pModelInfo->GetAnimFileIndex()].m_firstAssocGroup;

    if (RideAnimData.m_animGroup < ANIM_BMX_PED || RideAnimData.m_animGroup > ANIM_CHOPPA_PED)
        RideAnimData.m_animGroup = ANIM_BMX_PED;

    m_fControlJump = 0.0f;
    m_fControlPedaling = 0.0f;
    m_fSprintLeanAngle = 0.0f;
    m_fCrankAngle = 0.0f;
    m_fPedalAngleL = 0.0f;
    m_fPedalAngleR = 0.0f;

    m_nFixLeftHand = 0;
    m_nFixRightHand = 0;

    m_bIsFreewheeling = false;

    CVector posnF, posnR;
    RwFrame *pFrame;
    RwFrame *pParentFrame;
    RwMatrix tempNodeMatrx;

    pFrame = m_aBikeNodes[4];
    tempNodeMatrx = *RwFrameGetMatrix(pFrame);
    pParentFrame = RwFrameGetParent(pFrame);
    while (pParentFrame)
    {
        RwMatrixTransform(&tempNodeMatrx, RwFrameGetMatrix(pParentFrame), rwCOMBINEPOSTCONCAT);
        pParentFrame = RwFrameGetParent(pParentFrame);
        if (pParentFrame == pFrame)
            pParentFrame = NULL;
    }
    posnF = CVector(tempNodeMatrx.pos);

    pFrame = m_aBikeNodes[5];
    tempNodeMatrx = *RwFrameGetMatrix(pFrame);
    pParentFrame = RwFrameGetParent(pFrame);
    while (pParentFrame)
    {
        RwMatrixTransform(&tempNodeMatrx, RwFrameGetMatrix(pParentFrame), rwCOMBINEPOSTCONCAT);
        pParentFrame = RwFrameGetParent(pParentFrame);
        if (pParentFrame == pFrame)
            pParentFrame = NULL;
    }
    posnR = CVector(tempNodeMatrx.pos);

    m_fMidWheelDistY = posnF.y - posnR.y;

    m_fMidWheelFracY = posnF.y / m_fMidWheelDistY;
}

CBmx::~CBmx()
{
    m_VehicleAudioEntity.Terminate();
}

float BMX_SPRINT_LEANSTART = PI / 2.0f;
float BMX_SPRINT_LEANMULT = 0.3f;
float BMX_PEDAL_LEANMULT = 0.07f;
float MTB_SPRINT_LEANMULT = 0.087f;
float MTB_PEDAL_LEANMULT = 0.02f;
float BMX_PEDAL_LEANSTART;

void CBmx::ProcessControl()
{
    CBike::ProcessControl();

    if (GetWasPostponed())
        return;

    if (GetStatus() == STATUS_PLAYER && pDriver)
    {
        CAnimBlendAssociation *pAnimSprint =
            RpAnimBlendClumpGetAssociation((RpClump *)pDriver->m_pRwObject, ANIM_BIKE_SPRINT);
        if (pAnimSprint && pAnimSprint->GetBlendAmount() > 0.01f)
        {
            float fSprintMult = BMX_SPRINT_LEANMULT;
            if (GetModelIndex() == 510)
                fSprintMult = MTB_SPRINT_LEANMULT;

            m_fSprintLeanAngle =
                pAnimSprint->GetBlendAmount() * fSprintMult *
                CMaths::Sin(BMX_SPRINT_LEANSTART + pAnimSprint->GetCurrentTime() * TWOPI / pAnimSprint->GetTotalTime());
        }
        else
        {
            float fPedalLeanMult = BMX_PEDAL_LEANMULT;
            if (GetModelIndex() == 510)
                fPedalLeanMult = MTB_PEDAL_LEANMULT;

            pAnimSprint = RpAnimBlendClumpGetAssociation((RpClump *)pDriver->m_pRwObject, ANIM_BIKE_PEDAL);
            if (pAnimSprint && pAnimSprint->GetBlendAmount() > 0.01f)
                RideAnimData.m_fLeanAngle += fPedalLeanMult * pAnimSprint->GetBlendAmount() *
                                             CMaths::Sin(BMX_PEDAL_LEANSTART + pAnimSprint->GetCurrentTime() * TWOPI /
                                                                                   pAnimSprint->GetTotalTime());

            m_fSprintLeanAngle *= 0.95f;
        }
    }
}

// the same value as a literal in Android: this file's own constants, which cl reads rather than folds
static const float unk_871514 = 25.0f;
static const float unk_871518 = 0.2f;
static const float unk_87151c = 0.06f;
static const float unk_871520 = 0.01f;
static const float unk_871524 = 1.5f;

void CBmx::ProcessBunnyHop()
{
    CAnimBlendAssociation *pAnimHop = NULL;
    if (pDriver)
        pAnimHop = RpAnimBlendClumpGetAssociation((RpClump *)pDriver->m_pRwObject, ANIM_BIKE_BUNNYHOP);

    if (GetStatus() == STATUS_PLAYER && pDriver && pDriver->IsPlayer())
    {
        CPad *pPad = ((CPlayerPed *)pDriver)->GetPadFromPlayer();

        if (pPad->NewState.LeftShoulder1 && !pPad->OldState.LeftShoulder1 && !pPad->DisablePlayerControls &&
            m_fControlJump == 0.0f)
        {
            m_fControlJump += CTimer::GetTimeStep();
            pAnimHop = CAnimManager::BlendAnimation((RpClump *)pDriver->m_pRwObject, RideAnimData.m_animGroup,
                                                    ANIM_BIKE_BUNNYHOP, 8.0f);
            pAnimHop->SetCurrentTime(0.0f);
            pAnimHop->ClearFlag(1);
        }

        if (m_fControlJump > 0.0f)
        {
            if (pPad->DisablePlayerControls)
            {
                m_fControlJump = 0.0f;
                if (pAnimHop)
                {
                    pAnimHop->SetFlag(1);
                    pAnimHop->SetBlendDelta(-8.0f);
                    pAnimHop->SetFlag(4);
                }
            }
            else if (pAnimHop == NULL)
            {
                m_fControlJump = 0.0f;
            }
            else if (pPad->NewState.LeftShoulder1 && !pAnimHop->IsFlagSet(1))
            {
                m_fControlJump += CTimer::GetTimeStep();
                if (m_fControlJump > unk_871514)
                    m_fControlJump = unk_871514;

                pAnimHop->SetCurrentTime(m_fControlJump / unk_871514 * unk_871518);
            }
            else if (!pAnimHop->IsFlagSet(1))
            {
                if (pAnimHop->GetCurrentTime() < unk_871518)
                {
                    float fNewTime = (unk_871518 - pAnimHop->GetCurrentTime()) / unk_871518;
                    fNewTime *= pAnimHop->GetTotalTime() - unk_871518;
                    fNewTime += unk_871518;
                    pAnimHop->SetCurrentTime(fNewTime);
                }

                pAnimHop->SetSpeed(unk_871524);
                pAnimHop->SetFlag(1);
                pAnimHop->SetFinishCallback(LaunchBunnyHopCB, this);
            }
        }
        else if (pAnimHop)
        {
            pAnimHop->SetFlag(1);
            pAnimHop->SetBlendDelta(-8.0f);
            pAnimHop->SetFlag(4);
        }

        if (pAnimHop && pAnimHop->GetBlendAmount() > 0.5f)
        {
            SetGasPedal(0.0f);
            FindPlayerPed(-1)->GetPlayerData()->m_fSprintControlCounter = 0.0f;

            if (!GetIsHandbrakeOn() && (m_aWheelRatios[0] < 1.0f || m_aWheelRatios[1] < 1.0f ||
                                        m_aWheelRatios[2] < 1.0f || m_aWheelRatios[3] < 1.0f))
                m_bIsFreewheeling = true;
        }
    }
    else if (pAnimHop)
    {
        pAnimHop->SetFlag(1);
        pAnimHop->SetBlendDelta(-8.0f);
        pAnimHop->SetFlag(4);
    }
}

void CBmx::LaunchBunnyHopCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CBmx *pBmx = (CBmx *)pData;

    if ((pBmx->m_aWheelCounts[0] > 0.0f || pBmx->m_aWheelCounts[1] > 0.0f) &&
        (pBmx->m_aWheelCounts[2] > 0.0f || pBmx->m_aWheelCounts[3] > 0.0f))
    {
        float fJumpForce = CMaths::Min(1.0f, pBmx->m_fControlJump / unk_871514) + 1.0f;

        if (pBmx->GetStatus() == STATUS_PLAYER)
            fJumpForce *= CStats::GetFatAndMuscleModifier(STAT_MODIFIER_BMX_BUNNYHOP);

        if (CCheat::IsCheatActive(49))
            fJumpForce *= 5.0f;

        pBmx->ApplyMoveForce(unk_87151c * pBmx->m_fMass * fJumpForce * pBmx->GetMatrix().GetUp());
        pBmx->ApplyTurnForce(unk_871520 * pBmx->m_fTurnMass * fJumpForce * pBmx->GetMatrix().GetUp(),
                             pBmx->GetMatrix().GetForward());
    }
}

void CBmx::GetFrameOffset(float &fZOffset, float &fAngleOffset)
{
    float fMoveFront = m_aWheelSuspensionHeights[0] - m_aWheelOrigHeights[0];
    float fMoveRear = m_aWheelSuspensionHeights[1] - m_aWheelOrigHeights[1];
    fZOffset = m_fMidWheelFracY * fMoveRear + fMoveFront * (1.0f - m_fMidWheelFracY);
    fAngleOffset = CMaths::ATan2(fMoveFront - fMoveRear, m_fMidWheelDistY);
}

// this file's other constants: see above
static const float unk_8714e0 = 0.4f;
static const float unk_8714e4 = 0.7f;
static const float unk_8714e8 = 0.95f;
static const float unk_8714ec = 0.01f;
static const float unk_8714f0 = 3.0f;
static const float unk_8714f4 = 2.5f;
static const float unk_8714f8 = 5.0f;
static const float unk_8714fc = 2.0f;
static const float unk_871500 = 0.0f;
static const float unk_871504 = PI;
static const float unk_871508 = 0.0f;
static const float unk_87150c = PI / 2.0f;
static const float unk_871510 = 0.97f;

void CBmx::ProcessDrivingAnims(CPed *pPed, bool8 playRadioAnim)
{
    if (m_nFlags.bOffscreen && (pPed == NULL || !pPed->IsPlayer()))
        return;

    m_nFixLeftHand = true;
    m_nFixRightHand = true;

    CAnimBlendAssociation *pAnimHop = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_BIKE_BUNNYHOP);
    if (pAnimHop)
    {
        m_fCrankAngle = (1.0f - pAnimHop->GetBlendAmount()) * m_fCrankAngle + unk_87150c * pAnimHop->GetBlendAmount();
        m_fPedalAngleL = -m_fCrankAngle;
        m_fPedalAngleR = -m_fCrankAngle;
    }
    else
    {
        if (pPed->GetPlayerData())
            pPed->SetMoveState(PEDMOVE_NONE);

        float fForwardSpeed = DotProduct(m_vecMoveSpeed, GetMatrix().GetForward());
        CAnimBlendAssociation *pAnimPedal =
            RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_BIKE_PEDAL);
        CAnimBlendAssociation *pAnimSprint =
            RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_BIKE_SPRINT);
        CAnimBlendAssociation *pAnimLeanLeft = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, 196);
        CAnimBlendAssociation *pAnimLeanRight = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, 197);
        CAnimBlendAssociation *pAnimLeanFwd = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, 199);
        CAnimBlendAssociation *pAnimDriveBy = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, 202);
        if (pAnimDriveBy == NULL)
            pAnimDriveBy = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, 203);
        if (pAnimDriveBy == NULL)
            pAnimDriveBy = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, 204);

        float fLeanBlendLimit;
        fLeanBlendLimit = m_fControlPedaling > 5.0f ? unk_8714e4 : unk_8714e0;

        if (CMaths::Abs(RideAnimData.m_fLeanAngle) < fLeanBlendLimit && RideAnimData.m_fLeanFwd < fLeanBlendLimit &&
            fForwardSpeed > unk_8714ec && pAnimDriveBy == NULL)
        {
            float fPedalSpeed;
            float fSprintSpeedMax;
            if (GetModelIndex() == 510)
            {
                if (m_nCurrentGear < 1)
                    fPedalSpeed = 0.0f;
                else
                    fPedalSpeed =
                        unk_8714f8 * fForwardSpeed / (m_nCurrentGear * pHandling->Transmission.m_fMaxFlatVelocity - 0.25f);
                fSprintSpeedMax = unk_8714fc;
            }
            else
            {
                fPedalSpeed = unk_8714f0 * fForwardSpeed;
                fSprintSpeedMax = unk_8714f4;
            }

            bool bJustBlendedAnim = false;
            if (m_fControlPedaling > 5.0f && fPedalSpeed < fSprintSpeedMax)
            {
                if (pAnimSprint == NULL ||
                    (pAnimSprint->GetBlendAmount() < 1.0f && pAnimSprint->GetBlendDelta() <= 0.0f))
                {
                    pAnimSprint = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, RideAnimData.m_animGroup,
                                                               ANIM_BIKE_SPRINT, 4.0f);
                    bJustBlendedAnim = true;
                }

                pAnimSprint->SetFlag(1);
                if (pAnimPedal)
                {
                    pAnimPedal->SetFlag(1);
                    pAnimPedal->SetSpeed(fPedalSpeed);
                }
                else
                {
                    pAnimSprint->SetSpeed(fPedalSpeed);
                    pAnimPedal = pAnimSprint;
                }
            }
            else if (GetGasPedal() != 0.0f || m_fControlPedaling > 0.0f || GetStatus() == STATUS_SIMPLE)
            {
                if (pAnimPedal == NULL || (pAnimPedal->GetBlendAmount() < 1.0f && pAnimPedal->GetBlendDelta() <= 0.0f))
                {
                    pAnimPedal = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, RideAnimData.m_animGroup,
                                                              ANIM_BIKE_PEDAL, 4.0f);
                    bJustBlendedAnim = true;
                }

                pAnimPedal->SetFlag(1);
                pAnimPedal->SetSpeed(fPedalSpeed);
            }
            else
            {
                if (pAnimPedal == NULL || (pAnimPedal->GetBlendAmount() < 1.0f && pAnimPedal->GetBlendDelta() <= 0.0f))
                {
                    pAnimPedal = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, RideAnimData.m_animGroup,
                                                              ANIM_BIKE_PEDAL, 4.0f);
                    bJustBlendedAnim = true;
                }

                pAnimPedal->ClearFlag(1);

                if (!GetIsHandbrakeOn() && (m_aRatioHistory[0] < 1.0f || m_aRatioHistory[1] < 1.0f ||
                                            m_aRatioHistory[2] < 1.0f || m_aRatioHistory[3] < 1.0f))
                    m_bIsFreewheeling = true;
            }

            if (pAnimPedal)
            {
                float fDesiredCrankAngle = -1000.0f;
                if (bJustBlendedAnim)
                {
                    if (pAnimLeanLeft && pAnimLeanLeft->GetBlendAmount() > 0.5f)
                        fDesiredCrankAngle = unk_871504;
                    else if (pAnimLeanRight && pAnimLeanRight->GetBlendAmount() > 0.5f)
                        fDesiredCrankAngle = unk_871508;
                    else if (pAnimLeanFwd && pAnimLeanFwd->GetBlendAmount() > 0.5f)
                        fDesiredCrankAngle = unk_87150c;
                }

                if (fDesiredCrankAngle > -1000.0f)
                {
                    fDesiredCrankAngle = (unk_871500 - fDesiredCrankAngle) / TWOPI;
                    if (fDesiredCrankAngle < 0.0f)
                        fDesiredCrankAngle += 1.0f;

                    pAnimPedal->SetCurrentTime(pAnimPedal->GetTotalTime() * fDesiredCrankAngle);
                    m_fCrankAngle = fDesiredCrankAngle;
                }
                else
                {
                    m_fCrankAngle = unk_871500 - pAnimPedal->GetCurrentTime() / pAnimPedal->GetTotalTime() * TWOPI;
                }
            }
            else
            {
                m_fCrankAngle = CMaths::Pow(unk_871510, CTimer::GetTimeStep()) * m_fCrankAngle;
            }

            if (CMaths::Abs(RideAnimData.m_fAnimLeanLeft) > 0.05f || CMaths::Abs(RideAnimData.m_fAnimLeanFwd) > 0.05f)
            {
                RideAnimData.m_fAnimLeanLeft *= unk_8714e8;
                RideAnimData.m_fAnimLeanFwd *= unk_8714e8;
            }
        }
        else
        {
            if ((pAnimPedal && pAnimPedal->GetBlendDelta() >= 0.0f && pAnimPedal->GetBlendAmount() > 0.0f) ||
                (pAnimSprint && pAnimSprint->GetBlendDelta() >= 0.0f && pAnimSprint->GetBlendAmount() > 0.0f))
            {
                if (pAnimPedal)
                {
                    pAnimPedal->SetBlendDelta(-8.0f);
                    pAnimPedal->ClearFlag(1);
                }

                if (pAnimSprint)
                {
                    pAnimSprint->SetBlendDelta(-8.0f);
                    pAnimSprint->ClearFlag(1);
                }

                RideAnimData.m_fAnimLeanLeft *= unk_8714e8;
                RideAnimData.m_fAnimLeanFwd *= unk_8714e8;
            }
            else
            {
                CBike::ProcessRiderAnims(pPed, this, &RideAnimData, pBikeHandling, 0);
            }

            if (pAnimPedal || pAnimSprint)
            {
                if (pAnimPedal == NULL)
                    pAnimPedal = pAnimSprint;

                m_fCrankAngle = unk_871500 - pAnimPedal->GetCurrentTime() / pAnimPedal->GetTotalTime() * TWOPI;
            }
            else
            {
                m_fCrankAngle = 0.0f;
            }

            if (pAnimLeanLeft && pAnimLeanLeft->GetBlendAmount() > 0.1f)
            {
                m_fCrankAngle = (1.0f - pAnimLeanLeft->GetBlendAmount()) * m_fCrankAngle +
                                unk_871504 * pAnimLeanLeft->GetBlendAmount();
                m_bIsFreewheeling = true;
            }
            else if (pAnimLeanRight && pAnimLeanRight->GetBlendAmount() > 0.1f)
            {
                m_fCrankAngle = (1.0f - pAnimLeanRight->GetBlendAmount()) * m_fCrankAngle +
                                unk_871508 * pAnimLeanRight->GetBlendAmount();
                m_bIsFreewheeling = true;
            }
            else if (pAnimLeanFwd && pAnimLeanFwd->GetBlendAmount() > 0.1f)
            {
                m_fCrankAngle = (1.0f - pAnimLeanFwd->GetBlendAmount()) * m_fCrankAngle +
                                unk_87150c * pAnimLeanFwd->GetBlendAmount();
            }
            else
            {
                m_fCrankAngle = CMaths::Pow(unk_871510, CTimer::GetTimeStep()) * m_fCrankAngle;
            }

            if (pAnimDriveBy)
            {
                m_nFixRightHand = false;
                m_bIsFreewheeling = true;
            }
        }

        if (pPed->IsPlayer())
        {
            m_nBikeFlags.bWheelieForCamera = false;

            if (m_aWheelCounts[0] <= 0.0f && m_aWheelCounts[1] <= 0.0f && GetMatrix().GetForward().z > 0.0f &&
                (m_aWheelCounts[2] > 0.0f || m_aWheelCounts[3] > 0.0))
            {
                float fWheelieAngle = pBikeHandling->fWheelieBalancePoint - GetMatrix().GetForward().z;
                if (fWheelieAngle < pBikeHandling->fWheelieBalancePoint * 0.5f)
                    m_nBikeFlags.bWheelieForCamera = true;
            }
            else if (m_aWheelCounts[2] <= 0.0f && m_aWheelCounts[3] <= 0.0f && GetMatrix().GetForward().z < 0.0f &&
                     (m_aWheelCounts[0] > 0.0f || m_aWheelCounts[1] > 0.0f))
            {
                float fStoppieAngle = pBikeHandling->fStoppieBalancePoint - GetMatrix().GetForward().z;
                if (fStoppieAngle > pBikeHandling->fStoppieBalancePoint * 0.6f)
                    m_nBikeFlags.bWheelieForCamera = true;
            }
        }

        m_fPedalAngleL = -m_fCrankAngle;
        m_fPedalAngleR = -m_fCrankAngle;
    }
}

static const float unk_8714bc = 1.0f;
static const float unk_8714c0 = -0.05f;
// what Android has left of it is an unused local, bMoveWheels: nothing here writes it
static bool unk_c1c83c;

void CBmx::PreRender()
{
    CVehicle::PreRender();

    CColModel &colModel = GetColModel();
    CCollisionData *pColData = colModel.GetCollisionData();

    if (m_nVehicleFlags.bVehicleColProcessed)
    {
        DoBurstAndSoftGroundRatios();

        float ratio = 1.0f - m_fSuspensionLength[0] / m_fLineLength[0];
        ratio = (MIN(m_aWheelRatios[1], m_aWheelRatios[0]) - ratio) / (1.0f - ratio);

        float fHeight = pColData->m_pLineArray[0].m_vecStart.z;
        if (ratio > 0.0f)
            fHeight -= m_fSuspensionLength[0] * ratio;

        m_aWheelSuspensionHeights[0] += (fHeight - m_aWheelSuspensionHeights[0]) * 0.75f;

        ratio = 1.0f - m_fSuspensionLength[2] / m_fLineLength[2];
        ratio = (MIN(m_aWheelRatios[3], m_aWheelRatios[2]) - ratio) / (1.0f - ratio);

        fHeight = pColData->m_pLineArray[2].m_vecStart.z;
        if (ratio > 0.0f)
            fHeight -= m_fSuspensionLength[2] * ratio;

        m_aWheelSuspensionHeights[1] += (fHeight - m_aWheelSuspensionHeights[1]) * 0.75f;
    }

    if (GetStatus() == STATUS_PHYSICS || GetStatus() == STATUS_PLAYER || GetStatus() == STATUS_PLAYER_PLAYBACKFROMBUFFER ||
        GetStatus() == STATUS_SIMPLE)
    {
        float fTempSpeed = m_vecMoveSpeed.Magnitude();
        float fOutsideVector;
        uint32 nWheelParticleFlags;
        int32 nUseWheelLine, nExtendToLine = -1;  // nExtendToLine unused
        CVector vecWheelColPoint;

        for (int32 i = 0; i < 2; i++)
        {
            if (i == 0)
            {
                nUseWheelLine = 0;
                if (m_aRatioHistory[0] >= unk_8714bc && m_aRatioHistory[1] < unk_8714bc)
                    nUseWheelLine = 1;
            }
            else
            {
                nUseWheelLine = 3;
                if (m_aRatioHistory[3] >= unk_8714bc && m_aRatioHistory[2] < unk_8714bc)
                    nUseWheelLine = 2;
            }
            nWheelParticleFlags = 0;
            if (i == 0 || m_aWheelState[1] == 3)
                nWheelParticleFlags = 4;

            float fTyreTouchSide = GetColModel().GetBoundBoxMin().z * 0.8f * CMaths::Sin(RideAnimData.m_fLeanAngle);
            CVector vecRearWheelColPoint = m_aWheelColPoints[nUseWheelLine].GetPosition();
            vecRearWheelColPoint += fTyreTouchSide * GetMatrix().GetRight();

            if (bWheelBloody[i])
                nWheelParticleFlags += 1;

            if (bMoreSkidMarks[i])
                nWheelParticleFlags += 2;

            fOutsideVector = RideAnimData.m_fLeanAngle > 0.0f ? -1.0f : 1.0f;

            AddSingleWheelParticles(m_aWheelState[i], m_nWheelStatus[i], m_aRatioHistory[nUseWheelLine], fTempSpeed,
                                    &m_aWheelColPoints[nUseWheelLine], &vecRearWheelColPoint, fOutsideVector, i,
                                    aWheelSkidmarkType[i], &bWheelBloody[i], nWheelParticleFlags);
        }
    }

    m_bLeanMatrix = false;
    CalculateLeanMatrix();

    CShadows::StoreShadowForVehicle(this, VEHICLE_SHADOW_BIKE);

    CMatrix matrix;
    CVector posn;
    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());
    CVector vecWheelSpeed;
    CVector vecWheelOffset;
    float fSin = CMaths::Sin(m_fSteerAngle);
    float fCos = CMaths::Cos(m_fSteerAngle);
    CVector vecFrontForward = Multiply3x3(GetMatrix(), CVector(-fSin, fCos, 0.0f));
    CVector vecRearForward = GetMatrix().GetForward();

    if (m_aWheelCounts[0] > 0.0f || m_aWheelCounts[1] > 0.0f)
    {
        vecWheelOffset.x = 0.0f;
        vecWheelOffset.y = (pColData->m_pLineArray[0].m_vecStart.y + pColData->m_pLineArray[1].m_vecStart.y) * 0.5f;
        vecWheelOffset.z = pColData->m_pLineArray[0].m_vecStart.z -
                           MIN(m_aRatioHistory[0], m_aRatioHistory[1]) * m_fSuspensionLength[0] -
                           pModelInfo->m_wheelScale * 0.5f;
        vecWheelSpeed = GetSpeed(vecWheelOffset);

        m_aWheelAngularVelocity[0] =
            ProcessWheelRotation(WS_ROLLING, vecFrontForward, vecWheelSpeed, pModelInfo->m_wheelScale * 0.5f);
        m_aWheelPitchAngles[0] += m_aWheelAngularVelocity[0] * CTimer::GetTimeStep();
    }

    if (m_aWheelCounts[2] > 0.0f || m_aWheelCounts[3] > 0.0f)
    {
        vecWheelOffset.x = 0.0f;
        vecWheelOffset.y = (pColData->m_pLineArray[2].m_vecStart.y + pColData->m_pLineArray[3].m_vecStart.y) * 0.5f;
        vecWheelOffset.z = pColData->m_pLineArray[2].m_vecStart.z -
                           MIN(m_aRatioHistory[2], m_aRatioHistory[3]) * m_fSuspensionLength[2] -
                           pModelInfo->m_wheelScale * 0.5f;
        vecWheelSpeed = GetSpeed(vecWheelOffset);

        m_aWheelAngularVelocity[1] =
            ProcessWheelRotation(m_aWheelState[1], vecRearForward, vecWheelSpeed, pModelInfo->m_wheelScaleRear * 0.5f);
        m_aWheelPitchAngles[1] += m_aWheelAngularVelocity[1] * CTimer::GetTimeStep();
    }

    if (m_aBikeNodes[2])
    {
        matrix.Attach(RwFrameGetMatrix(m_aBikeNodes[2]), false);
        posn = matrix.GetTranslate();

        CMatrix tempMat;
        RwMatrix tempRwMat;
        tempMat.m_pRwMat = &tempRwMat;
        tempMat.SetUnity();
        tempMat.UpdateRW();

        CQuaternion tempQuat;
        CVector vecRotAxis(0.0f, CMaths::Sin(pModelInfo->GetSteerAngle() * PI / 180.0f),
                           -CMaths::Cos(pModelInfo->GetSteerAngle() * PI / 180.0f));
        vecRotAxis.Normalise();

        tempQuat.Set(&vecRotAxis, -RideAnimData.m_fBarSteerAngle);
        tempQuat.Get(tempMat.GetRwMatrix());
        tempMat.Update();

        matrix.SetUnity();
        matrix = matrix * tempMat;
        matrix.Translate(posn);
        matrix.UpdateRW();

        if (m_aBikeNodes[6])
        {
            matrix.Attach(RwFrameGetMatrix(m_aBikeNodes[6]), false);
            posn = matrix.GetTranslate();
            if (GetStatus() == STATUS_ABANDONED || GetStatus() == STATUS_WRECKED)
            {
                matrix.SetUnity();
                matrix *= tempMat;
                matrix.Translate(posn);
            }
            else
            {
                matrix.SetTranslate(posn);
            }
            matrix.UpdateRW();
        }
    }

    if (m_aBikeNodes[3])
    {
        float fRotateAng = CMaths::ASin((m_aWheelSuspensionHeights[1] - m_aWheelOrigHeights[1]) / m_fSwingArmLength) * -1.0f;
        matrix.Attach(RwFrameGetMatrix(m_aBikeNodes[3]), false);
        posn = matrix.GetTranslate();
        matrix.SetRotate(fRotateAng, 0.0f, 0.0f);
        matrix.Translate(posn);
        matrix.UpdateRW();
    }

    matrix.Attach(RwFrameGetMatrix(m_aBikeNodes[4]), false);
    posn = matrix.GetTranslate();
    if (unk_c1c83c)
    {
        posn.z = m_aWheelSuspensionHeights[0] - m_fForkZOffset;
        posn.y = (pColData->m_pLineArray[0].m_vecStart.y + pColData->m_pLineArray[1].m_vecStart.y) * 0.5f -
                 m_fForkYOffset - (m_aWheelSuspensionHeights[0] - m_aWheelOrigHeights[0]) * m_fSteerAngleTan;
    }
    if (m_nWheelStatus[0] == 1)
        matrix.SetRotate(m_aWheelPitchAngles[0], 0.0f, CMaths::Sin(m_aWheelPitchAngles[0]) * 0.02f);
    else
        matrix.SetRotateX(m_aWheelPitchAngles[0]);
    matrix.Translate(posn);
    matrix.UpdateRW();

    matrix.Attach(RwFrameGetMatrix(m_aBikeNodes[5]), false);
    posn = matrix.GetTranslate();
    if (unk_c1c83c && m_aBikeNodes[3] == NULL)
        posn.z = m_aWheelSuspensionHeights[1];
    if (m_nWheelStatus[1] == 1)
        matrix.SetRotate(m_aWheelPitchAngles[1], 0.0f, CMaths::Sin(m_aWheelPitchAngles[1]) * 0.04f);
    else
        matrix.SetRotateX(m_aWheelPitchAngles[1]);
    matrix.Translate(posn);
    matrix.UpdateRW();

    if (m_aBikeNodes[1])
    {
        float fMoveChassisZ = 0.0f;
        float fRotateChassisX = 0.0f;
        if (!unk_c1c83c)
            GetFrameOffset(fMoveChassisZ, fRotateChassisX);

        matrix.Attach(RwFrameGetMatrix(m_aBikeNodes[1]), false);
        posn = matrix.GetTranslate();
        posn.z = fMoveChassisZ + colModel.GetBoundBoxMin().z * 0.9f * (1.0f - CMaths::Cos(RideAnimData.m_fLeanAngle));
        matrix.SetRotateX(CMaths::Abs(RideAnimData.m_fLeanAngle) * unk_8714c0 + fRotateChassisX);
        matrix.RotateY(RideAnimData.m_fLeanAngle + m_fSprintLeanAngle);
        matrix.Translate(posn);
        matrix.UpdateRW();
    }

    if (m_aBikeNodes[7])
    {
        matrix.Attach(RwFrameGetMatrix(m_aBikeNodes[7]), false);
        posn = matrix.GetTranslate();
        matrix.SetRotate(m_fCrankAngle, 0.0f, 0.0f);
        matrix.Translate(posn);
        matrix.UpdateRW();
    }

    if (m_aBikeNodes[8])
    {
        matrix.Attach(RwFrameGetMatrix(m_aBikeNodes[8]), false);
        posn = matrix.GetTranslate();
        matrix.SetRotate(m_fPedalAngleL, 0.0f, 0.0f);
        matrix.Translate(posn);
        matrix.UpdateRW();
    }

    if (m_aBikeNodes[9])
    {
        matrix.Attach(RwFrameGetMatrix(m_aBikeNodes[9]), false);
        posn = matrix.GetTranslate();
        matrix.SetRotate(m_fPedalAngleR, 0.0f, 0.0f);
        matrix.Translate(posn);
        matrix.UpdateRW();
    }
}
