#include "Bike.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/RpAnimBlend.h"
#include "../Control/darkel.h"
#include "../Core/Camera.h"
#include "../Core/General.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ClumpModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Peds/Ped.h"
#include "../RwStuff/VisibilityPlugins.h"
#include "../Weapons/explosion.h"
#include <stdio.h>

CBike::~CBike()
{
    m_VehicleAudioEntity.Terminate();
}

void CBike::SetModelIndex(uint32 index)
{
    CVehicle::SetModelIndex(index);
    SetupModelNodes();
}

void CBike::SetupModelNodes()
{
    for (int32 i = 0; i < 10; i++)
        m_aBikeNodes[i] = NULL;
    CClumpModelInfo::FillFrameArray((RpClump *)m_pRwObject, m_aBikeNodes);
}

void CBike::GetComponentWorldPosition(int32 component, CVector &posn)
{
    if (m_aBikeNodes[component])
    {
        // FAKEMATCH (#786): Android copies through CVector's RwV3d constructor
        posn = *(CVector *)RwMatrixGetPos(RwFrameGetLTM(m_aBikeNodes[component]));
    }
    else
        printf("BikeNode missing: %d %d\n", GetModelIndex(), component);
}

bool CBike::IsComponentPresent(int32 component) const
{
    return m_aBikeNodes[component];
}

void CBike::dmgDrawCarCollidingParticles(const CVector &DamagePosition, float fImpulse, eWeaponType weaponType)
{
}

CPed *CBike::KnockOffRider(eWeaponType nHitType, uint8 nLocalDirn, CPed *pPed, bool bBeingJacked)
{
    return pPed;
}

void CBike::SetRemoveAnimFlags(CPed *pPed)
{
    if (pPed->GetType() == ENTITY_TYPE_PED)
    {
        CAnimBlendAssociation *pAnim = RpAnimBlendClumpGetFirstAssociation((RpClump *)pPed->m_pRwObject, 0x1000);
        while (pAnim)
        {
            pAnim->SetFlag(ASSOC_DELETEFADEDOUT);
            pAnim = RpAnimBlendGetNextAssociation(pAnim, 0x1000);
        }
    }
}

void CBike::ReduceHornCounter()
{
    if (m_cHorn > 0)
        m_cHorn--;
}

// sits among this file's constants, and nothing says what it was called
static const float flt_871284 = 1.0f;

void CBike::ProcessControlCollisionCheck(bool bDoMovement)
{
    CMatrix matOld(GetMatrix());

    SetIsStuck(false);

    SkipPhysics();

    m_fTrueDistanceTravelled = 0.0f;
    m_nPhysicalFlags.bSkipLineCol = false;
    m_nPhysicalFlags.bHalfSpeedCollision = false;

    for (int32 i = 0; i < 4; i++)
        m_aWheelRatios[i] = flt_871284;

    if (bDoMovement)
    {
        ApplyMoveSpeed();
        ApplyTurnSpeed();

        uint16 nCounter = 0;
        while (CheckCollision() && nCounter++ < 5)
        {
            GetMatrix() = matOld;
            ApplyMoveSpeed();
            ApplyTurnSpeed();
        }
    }
    else
    {
        bool bUsesCollision = GetUsesCollision();
        SetUsesCollision(false);
        CheckCollision();
        SetUsesCollision(bUsesCollision);
    }

    SetIsStuck(false);
    SetIsInSafePosition(true);
}

void CBike::Teleport(CVector NewCoors, Bool8 bClearOrientation)
{
    CWorld::Remove(this);

    SetPosition(NewCoors);
    if (bClearOrientation)
        SetOrientation(0.0f, 0.0f, 0.0f);

    SetMoveSpeed(0.0f, 0.0f, 0.0f);
    m_vecTurnSpeed = CVector(0.0f, 0.0f, 0.0f);

    ResetSuspension();

    CWorld::Add(this);
}

void CBike::ResetSuspension()
{
    for (int32 i = 0; i < 2; i++)
    {
        m_aWheelPitchAngles[i] = 0.0f;
        m_aWheelState[i] = 0;  // WS_ROLLING
    }

    for (int32 i = 0; i < 4; i++)
    {
        m_aWheelRatios[i] = 1.0f;
        m_aWheelCounts[i] = 0.0f;
    }
}

void CBike::Render()
{
    Int32 alphaTestRef = 0;
    RwRenderStateGet(rwRENDERSTATEALPHATESTFUNCTIONREF, &alphaTestRef);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, (void *)1);

    DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 3000;

    CVehicle::Render();

    if (m_bLightOnFR)
    {
        CalculateLeanMatrix();
        DoHeadLightBeam(0, m_LeanMatrix, true);
    }

    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, (void *)alphaTestRef);
}

Bool8 CBike::GetAllWheelsOffGround()
{
    return m_nDriveWheelsOnGround == 0;
}

void CBike::DebugCode()
{
}

void CBike::BlowUpCar(CEntity *pCulprit, Bool8 bInACutscene)
{
    if (!m_nVehicleFlags.bCanBeDamaged)
        return;

    m_vecMoveSpeed.z += 0.13f;

    SetStatus(STATUS_WRECKED);
    m_nPhysicalFlags.bRenderScorched = true;

    CVisibilityPlugins::SetClumpForAllAtomicsFlag((RpClump *)m_pRwObject, 0x4000);

    m_nHealth = 0.0f;
    DelayedExplosion = 0;

    TheCamera.CamShake(0.4f, GetPosition().x, GetPosition().y, GetPosition().z);

    KillPedsInVehicle();

    m_nVehicleFlags.bLightsOn = false;
    OverrideLights = 0;
    m_nVehicleFlags.bEngineOn = false;

    ChangeLawEnforcerState(false);

    CExplosion::AddExplosion(this, pCulprit, EXP_TYPE_CAR, GetPosition(), 0, true, -1.0f, bInACutscene);

    CDarkel::RegisterCarBlownUpByPlayer(this, 0);
}

void CBike::RemoveRefsToVehicle(CEntity *pEntity)
{
    for (int32 i = 0; i < 4; i++)
    {
        if (m_aGroundPhysicalPtrs[i] == pEntity)
            m_aGroundPhysicalPtrs[i] = NULL;
    }
}

bool CBike::SetUpWheelColModel(CColModel *pColModel)
{
    CVector posn;
    RwFrame *pFrame;
    RwFrame *pParentFrame = m_aBikeNodes[1];
    RwMatrix tempNodeMatrx;
    CCollisionData *pColData = pColModel->GetCollisionData();

    CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());
    CColModel &colModel = GetColModel();

    pColModel->GetBoundSphere() = colModel.GetBoundSphere();
    pColModel->GetBoundBox() = colModel.GetBoundBox();

    pFrame = m_aBikeNodes[4];

    tempNodeMatrx = *RwFrameGetMatrix(pFrame);
    pFrame = RwFrameGetParent(pFrame);
    while (pFrame)
    {
        RwMatrixTransform(&tempNodeMatrx, RwFrameGetMatrix(pFrame), rwCOMBINEPOSTCONCAT);
        pFrame = RwFrameGetParent(pFrame);
        if (pFrame == pParentFrame)
            pFrame = NULL;
    }
    pColData->m_pSphereArray[0].Set(pModelInfo->m_wheelScale * 0.5f, tempNodeMatrx.pos, 67, 13, 255);

    pFrame = m_aBikeNodes[5];

    tempNodeMatrx = *RwFrameGetMatrix(pFrame);
    pFrame = RwFrameGetParent(pFrame);
    while (pFrame)
    {
        RwMatrixTransform(&tempNodeMatrx, RwFrameGetMatrix(pFrame), rwCOMBINEPOSTCONCAT);
        pFrame = RwFrameGetParent(pFrame);
        if (pFrame == pParentFrame)
            pFrame = NULL;
    }
    pColData->m_pSphereArray[1].Set(pModelInfo->m_wheelScaleRear * 0.5f, tempNodeMatrx.pos, 67, 15, 255);
    pColData->m_nNoOfSpheres = 2;
    return true;
}

void CBike::Fix()
{
    m_nVehicleFlags.bIsDamaged = false;
    m_nBikeFlags.bEngineOnFire = false;

    m_nWheelStatus[0] = 0;
    m_nWheelStatus[1] = 0;
}

void CBike::SetupDamageAfterLoad()
{
}

void CBike::PlayCarHorn()
{
    UInt32 r;

    if (IsAlarmActivated())
        return;
    if (m_cHorn != 0)
        return;
    if (m_NoHornCount > 0)
    {
        m_NoHornCount--;
        return;
    }

    m_NoHornCount = (CGeneral::GetRandomNumber() & 127) + 150;

    r = m_NoHornCount & 7;

    if (r < 2)
    {
        m_cHorn = 45;
    }
    else if (r < 4)
    {
        if (pDriver && AutoPilot.SlowingDownForCar)
            pDriver->Say(22, 0, 1.0f, false, false, false);
        m_cHorn = 45;
    }
    else
    {
        if (pDriver)
            pDriver->Say(22, 0, 1.0f, false, false, false);
    }
}

void CBike::PlayHornIfNecessary()
{
    if (AutoPilot.SlowingDownForPed || AutoPilot.SlowingDownForCar)
        PlayCarHorn();
}

// sits among this file's constants, and nothing says what it was called
static const float flt_871290 = -0.05f;

void CBike::CalculateLeanMatrix()
{
    if (m_bLeanMatrix)
        return;

    CMatrix matTemp;
    matTemp.SetRotateX(CMaths::Abs(RideAnimData.m_fLeanAngle) * flt_871290);
    matTemp.RotateY(RideAnimData.m_fLeanAngle);
    m_LeanMatrix = GetMatrix();
    m_LeanMatrix *= matTemp;

    CVector vecDrop =
        GetMatrix().GetUp() * GetColModel().GetBoundBoxMin().z * (1.0f - CMaths::Cos(RideAnimData.m_fLeanAngle));
    m_LeanMatrix.tx += vecDrop.x;
    m_LeanMatrix.ty += vecDrop.y;
    m_LeanMatrix.tz += vecDrop.z;

    m_bLeanMatrix = true;
}

bool CBike::IsRoomForPedToLeaveCar(uint32 nDoor, CVector *pvecCarJackOffset)
{
    return true;
}

void CBike::ProcessDrivingAnims(CPed *pPed, bool8 playRadioAnim)
{
    if (!m_nFlags.bOffscreen || GetStatus() == STATUS_PLAYER)
        ProcessRiderAnims(pPed, this, &RideAnimData, pBikeHandling, 0);
}

float CBike::FindWheelWidth(bool bRear)
{
    return 0.15f;
}
