#include "Ped.h"
#include "PedGroup.h"
#include "PedIntelligence.h"
#include "PedType.h"
#include "PlayerPed.h"
#include "../Animation/AnimManager.h"
#include "../Animation/RpAnimBlend.h"
#include "../Task/TaskCarUtils.h"
#include "../Core/General.h"
#include "../Core/Timer.h"
#include "../Core/player.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/PedModelInfo.h"
#include "../RwStuff/handy.h"
#include "../Core/Stats.h"
#include "../Vehicles/Vehicle.h"
#include "../Weapons/WeaponInfo.h"
#include "../Task/TaskSecondary.h"
#include "../Task/TaskAnims.h"
#include "../Task/TaskTypes.h"
#include "../Task/cover.h"
#include "../Core/World.h"
#include "../Objects/Object.h"
#include "../Renderer/Streaming.h"
#include "../FrontEnd/Radar.h"
#include "../Core/Pools.h"
#include "copped.h"
#include <rphanim.h>
#include "../RwStuff/VisibilityPlugins.h"

// Android's PedIntelligence.h declares it; no header here does yet
class CDecisionMakerTypes
{
public:
    enum
    {
        DEFAULT_DECISION_MAKER = -1,
        PLAYER_DECISION_MAKER = -2
    };
};

uint16 CPed::m_sGunFlashBlendStart = 10000;

// a CVector array has a static initialiser, which the build can't place yet: it's defined with Android's values there
extern CVector aStdBonePosisions[];

// CPedIK::m_flags (the DWARF's anonymous enum, PedIK.h:22): PedIK.cpp keeps its own copy
enum
{
    PEDIK_GUN_REACHED_TARGET = 1,
    PEDIK_TORSO_USED,
    PEDIK_USE_ARM = 4,
    PEDIK_SLOPE_PITCH = 8,
    PEDIK_EVERYTHING_USED = 16,
};

void CPed::Initialise()
{
    CPedType::Initialise();
    CCarEnterExit::SetAnimOffsetForEnterOrExitVehicle();
}

void CPed::SetPedStats(ePedStats nIndex)
{
    m_pPedStats = CPedStats::GetPedStatInfo(nIndex);
}

void CPed::Update()
{
}

void CPed::DeleteRwObject()
{
    CEntity::DeleteRwObject();
}

void CPed::SetMoveState(eMoveState MoveState)
{
    m_eMoveState = MoveState;
}

#ifdef NONMATCHING
// the original multiplies RandomSeed by 0.4 and then by 1/32767, as two fmuls; every way of writing it here either folds
// the two constants into one (0.4f * RandomSeed / 32767.0f) or multiplies by 1/32767 first (this one)
void CPed::SetMoveAnimSpeed(CAnimBlendAssociation *pAnim)
{
    if (CharCreatedBy == MISSION_CHAR)
    {
        pAnim->SetSpeed(1.0f + MAX(-0.3f, MIN(0.3f, m_ik.GetSlopeAngle())));
    }
    else
    {
        pAnim->SetSpeed(1.2f + MAX(-0.3f, MIN(0.3f, m_ik.GetSlopeAngle())) - 0.4f * (RandomSeed / 32767.0f));
    }
}
#endif

void CPed::StopNonPartialAnims()
{
    CAnimBlendAssociation *pAnim = RpAnimBlendClumpGetFirstAssociation((RpClump *)m_pRwObject);
    while (pAnim)
    {
        if (!pAnim->IsPartial())
            pAnim->ClearFlag(ABA_FLAG_ISPLAYING);
        pAnim = RpAnimBlendGetNextAssociation(pAnim);
    }
}

void CPed::RestartNonPartialAnims()
{
    CAnimBlendAssociation *pAnim = RpAnimBlendClumpGetFirstAssociation((RpClump *)m_pRwObject);
    while (pAnim)
    {
        if (!pAnim->IsPartial())
            pAnim->SetFlag(ABA_FLAG_ISPLAYING);
        pAnim = RpAnimBlendGetNextAssociation(pAnim);
    }
}

bool CPed::CanUseTorsoWhenLooking()
{
    if (m_nPedState == PED_DRIVING || m_nPedState == PED_DRAGGED_FROM_CAR || m_nPedFlags.bIsDucking)
        return false;
    return true;
}

void CPed::SetLookFlag(float fLookHeading, bool isPersistant, bool bOverride)
{
    if (m_nLookTimer < CTimer::GetTimeInMilliseconds() || bOverride)
    {
        m_nPedFlags.bIsLooking = true;
        m_nPedFlags.bIsRestoringLook = false;
        m_fLookHeading = fLookHeading;
        if (m_pEntLookEntity)
            m_pEntLookEntity->CleanUpOldReference(&m_pEntLookEntity);
        m_pEntLookEntity = NULL;
        m_nLookTimer = 0;

        if (CanUseTorsoWhenLooking())
            m_ik.ClearFlag(PEDIK_TORSO_USED);
    }
}

void CPed::SetLookFlag(CEntity *pLookEntity, bool bIsPersistant, bool bOverride)
{
    if (m_nLookTimer < CTimer::GetTimeInMilliseconds() || bOverride)
    {
        m_nPedFlags.bIsLooking = true;
        m_nPedFlags.bIsRestoringLook = false;
        if (m_pEntLookEntity)
            m_pEntLookEntity->CleanUpOldReference(&m_pEntLookEntity);
        m_pEntLookEntity = pLookEntity;
        m_pEntLookEntity->RegisterReference(&m_pEntLookEntity);
        m_fLookHeading = 999999.0f;
        m_nLookTimer = 0;

        if (CanUseTorsoWhenLooking())
            m_ik.ClearFlag(PEDIK_TORSO_USED);
    }
}

void CPed::SetAimFlag(CEntity *pLookEntity)
{
    m_nPedFlags.bIsAimingGun = true;
    m_nPedFlags.bIsRestoringGun = false;
    if (m_pEntLookEntity)
        m_pEntLookEntity->CleanUpOldReference(&m_pEntLookEntity);
    m_pEntLookEntity = pLookEntity;
    m_pEntLookEntity->RegisterReference(&m_pEntLookEntity);
    m_nLookTimer = 0;
}

void CPed::ClearAimFlag()
{
    if (m_nPedFlags.bIsAimingGun)
    {
        m_nPedFlags.bIsAimingGun = false;
        m_nPedFlags.bIsRestoringGun = true;
        m_ik.ClearFlag(PEDIK_USE_ARM);
        m_nLookTimer = 0;
    }

    if (GetPlayerData())
        GetPlayerData()->m_fLookPitch = 0.0f;
}

int32 CPed::GetLocalDirection(const CVector2D &dir)
{
    float theta, angle;
    int32 quadrant;

    theta = CMaths::ATan2(-dir.x, dir.y);

    angle = theta - m_fCurrentHeading;

    angle += PI / 4.0f;

    while (angle < 0.0f)
        angle += TWOPI;

    quadrant = angle / HALFPI;

    while (quadrant > 3)
        quadrant -= 4;

    return quadrant;
}

bool CPed::IsPedShootable()
{
    if (m_nPedState <= PED_STATES_CAN_SHOOT)
        return true;
    return false;
}

bool CPed::UseGroundColModel()
{
    if (m_nPedState == PED_FALL || m_nPedState == PED_EVADE_DIVE || m_nPedState == PED_DIE || m_nPedState == PED_DEAD)
        return true;
    return false;
}

bool CPed::CanSetPedState()
{
    if (m_nPedState == PED_DIE || m_nPedState == PED_DEAD || m_nPedState == PED_ARRESTED ||
        m_nPedState == PED_ENTER_CAR || m_nPedState == PED_CARJACK || m_nPedState == PED_STEAL_CAR)
        return false;
    return true;
}

bool CPed::CanStrafeOrMouseControl()
{
    if (m_nPedState == PED_IDLE || m_nPedState == PED_FLEE_ENTITY || m_nPedState == PED_FLEE_POSITION ||
        m_nPedState == PED_NONE || m_nPedState == PED_AIMGUN || m_nPedState == PED_ATTACK || m_nPedState == PED_FIGHT ||
        m_nPedState == PED_JUMP || m_nPedState == PED_ANSWER_MOBILE)
        return true;
    return false;
}

RwObject *SetAtomicVisibilityCB(RwObject *pObject, void *data)
{
    if (CVisibilityPlugins::GetAtomicId((RpAtomic *)pObject) == (int32)data)
        RpAtomicSetFlags((RpAtomic *)pObject, rpATOMICRENDER);
    else
        RpAtomicSetFlags((RpAtomic *)pObject, 0);

    return pObject;
}

// Android repeats CanBeDeletedEvenInVehicle's switch here as a Bool8 function; the original's code is that switch
// inlined from a bool function, as its last case falls through to the shared `return false`
bool CPed::CanBeDeleted()
{
    if (m_nPedFlags.bInVehicle)
        return false;

    if (CPedGroups::ms_groups[FindPlayerPed(-1)->GetPlayerData()->m_PlayerGroup].GetGroupMembership()->IsFollower(this))
        return false;

    return CanBeDeletedEvenInVehicle();
}

bool CPed::CanBeDeletedEvenInVehicle()
{
    switch (CharCreatedBy)
    {
    case RANDOM_CHAR:
        return true;
    case MISSION_CHAR:
        return false;
    case REPLAY_CHAR:
        return false;
    default:
        return true;
    }
}

void CPed::RemoveGogglesModel()
{
    if (m_pGogglesClump)
    {
        CClumpModelInfo *pModelInfo = CVisibilityPlugins::GetClumpModelInfo(m_pGogglesClump);
        pModelInfo->RemoveRef();

        if (IsClumpSkinned(m_pGogglesClump))
            RpClumpForAllAtomics(m_pGogglesClump, AtomicRemoveAnimFromSkinCB, NULL);

        RpClumpDestroy(m_pGogglesClump);
        m_pGogglesClump = NULL;

        if (m_pbGogglesEffect)
        {
            *m_pbGogglesEffect = false;
            m_pbGogglesEffect = NULL;
        }
    }
}

int32 CPed::GetWeaponSlot(eWeaponType weaponType)
{
    return CWeaponInfo::GetWeaponInfo(weaponType, 1)->m_nWeaponSlot;
}

void CPed::GrantAmmo(eWeaponType weaponType, UInt32 ammoQuantity)
{
    int32 slot = GetWeaponSlot(weaponType);

    if (slot != -1)
    {
        m_WeaponSlots[slot].m_nAmmoTotal += ammoQuantity;
        m_WeaponSlots[slot].m_nAmmoTotal = MIN(m_WeaponSlots[slot].m_nAmmoTotal, 99999);

        if (m_WeaponSlots[slot].m_eState == WEAPONSTATE_OUT_OF_AMMO && m_WeaponSlots[slot].m_nAmmoTotal > 0)
            m_WeaponSlots[slot].m_eState = WEAPONSTATE_READY;
    }
}

void CPed::SetAmmo(eWeaponType weaponType, UInt32 ammoQuantity)
{
    int32 slot = GetWeaponSlot(weaponType);

    if (slot != -1)
    {
        m_WeaponSlots[slot].m_nAmmoTotal = ammoQuantity;
        m_WeaponSlots[slot].m_nAmmoTotal = MIN(m_WeaponSlots[slot].m_nAmmoTotal, 99999);

        m_WeaponSlots[slot].m_nAmmoInClip = MIN(m_WeaponSlots[slot].m_nAmmoTotal, m_WeaponSlots[slot].m_nAmmoInClip);

        if (m_WeaponSlots[slot].m_eState == WEAPONSTATE_OUT_OF_AMMO && m_WeaponSlots[slot].m_nAmmoTotal > 0)
            m_WeaponSlots[slot].m_eState = WEAPONSTATE_READY;
    }
}

bool CPed::DoWeHaveWeaponAvailable(eWeaponType weaponType)
{
    int32 slot = GetWeaponSlot(weaponType);

    if (slot != -1 && m_WeaponSlots[slot].GetWeaponType() == weaponType)
        return true;

    return false;
}

bool CPed::DoGunFlash(int32 nDuration, bool bLHand)
{
    if (!m_pWeaponClump || !m_pWeaponFlashFrame)
        return false;

    if (bLHand)
    {
        m_nGunFlashBlendAmount2 = m_sGunFlashBlendStart;
        m_nGunFlashBlendOutRate2 = m_sGunFlashBlendStart / nDuration;
    }
    else
    {
        m_nGunFlashBlendAmount = m_sGunFlashBlendStart;
        m_nGunFlashBlendOutRate = m_sGunFlashBlendStart / nDuration;
    }

    {
        float fAngle = CGeneral::GetRandomNumberInRange(-360.0f, 360.0f);
        RwMatrix *pFlashMatrix = RwFrameGetMatrix(m_pWeaponFlashFrame);

        RwMatrixRotate(pFlashMatrix, &CPedIK::XaxisIK, fAngle, rwCOMBINEPRECONCAT);
    }

    return true;
}

void CPed::SetGunFlashAlpha(bool bLHand)
{
    int16 nBlend = bLHand ? m_nGunFlashBlendAmount2 : m_nGunFlashBlendAmount;

    if (m_pWeaponFlashFrame && (m_nGunFlashBlendAmount >= 0 || m_nGunFlashBlendAmount2 >= 0))
    {
        RpAtomic *pFlashAtomic = (RpAtomic *)GetFirstObject(m_pWeaponFlashFrame);
        if (pFlashAtomic)
        {
            static int32 FLASH_BLEND_MULT = 350;
            int32 nAlpha = CMaths::Min(255.0f, nBlend * FLASH_BLEND_MULT / m_sGunFlashBlendStart);

            if (nBlend <= 0)
                nAlpha = 0;

            CVehicle::SetComponentAtomicAlpha(pFlashAtomic, nAlpha);

            RpAtomicSetFlags(pFlashAtomic, rpATOMICRENDER);
        }

        if (!bLHand && m_nGunFlashBlendAmount == 0)
            m_nGunFlashBlendAmount = -1;
        else if (bLHand && m_nGunFlashBlendAmount2 == 0)
            m_nGunFlashBlendAmount2 = -1;
    }
}

void CPed::ResetGunFlashAlpha()
{
    if (m_pWeaponFlashFrame)
    {
        RpAtomic *pFlashAtomic = (RpAtomic *)GetFirstObject(m_pWeaponFlashFrame);
        if (pFlashAtomic)
        {
            RpAtomicSetFlags(pFlashAtomic, 0);
            CVehicle::SetComponentAtomicAlpha(pFlashAtomic, 0);
        }
    }
}

const float BIKE_RIDING_SKILL_LIMIT = 1000.0f;

float CPed::GetBikeRidingSkill()
{
    float fBikeSkill = 0.0f;
    if (GetPlayerData())
        fBikeSkill = CMaths::Min(1.0f, CStats::GetStatValue(BIKE_SKILL) / BIKE_RIDING_SKILL_LIMIT);
    else if (CharCreatedBy == MISSION_CHAR)
        fBikeSkill = 1.0f;
    return fBikeSkill;
}

void CPed::SetLookTimer(uint32 nTime)
{
    if (CTimer::GetTimeInMilliseconds() > m_nLookTimer)
        m_nLookTimer = CTimer::GetTimeInMilliseconds() + nTime;
}

bool CPed::IsPlayer() const
{
    if (GetPedType() == PEDTYPE_PLAYER1 || GetPedType() == PEDTYPE_PLAYER2)
        return true;
    return false;
}

void RemoveAnimsFromAnimationBlock(RpClump *pClump, const char *pAnimBlock)
{
    CAnimBlock *pBlock = CAnimManager::GetAnimationBlock(pAnimBlock);

    CAnimBlendAssociation *pAnim = RpAnimBlendClumpGetFirstAssociation(pClump);
    while (pAnim)
    {
        CAnimBlendHierarchy *pHier = pAnim->GetAnimHierarchy();
        int32 index = pHier - CAnimManager::ms_aAnimations;
        if (index >= pBlock->m_animIndex && index < pBlock->m_animIndex + pBlock->m_numAnims)
            pAnim->SetBlendDelta(-1000.0f);
        pAnim = RpAnimBlendGetNextAssociation(pAnim);
    }
}

void PlayRandomAnimationsFromAnimBlock(CPed *pPed, AssocGroupId grpId, uint32 animId, int32 numAnims)
{
}

void CPed::RestoreHeadingRate()
{
    m_fHeadingChangeRate = m_pPedStats->m_fMaxHeadingChange;
}

void CPed::RestoreHeadingRateCB(CAnimBlendAssociation *pAnim, void *pData)
{
    ((CPed *)pData)->m_fHeadingChangeRate = ((CPed *)pData)->m_pPedStats->m_fMaxHeadingChange;
}

void CPed::SetRadioStation()
{
    CPedModelInfo *pModelInfo = (CPedModelInfo *)CModelInfo::GetModelInfo(GetModelIndex());

    if (!IsPlayer() && m_pMyVehicle && m_pMyVehicle->pDriver == this)
    {
        if (CGeneral::GetRandomTrueFalse())
            m_pMyVehicle->m_VehicleAudioEntity.RadioStation = pModelInfo->GetFirstRadioStation();
        else
            m_pMyVehicle->m_VehicleAudioEntity.RadioStation = pModelInfo->GetSecondRadioStation();
    }
}

void CPed::Undress(char *ModelFilename)
{
    int32 modelId = GetModelIndex();

    DeleteRwObject();

    if (IsPlayer())
        modelId = 0;

    CStreaming::RequestSpecialModel(modelId, ModelFilename, STREAMING_MISSION_REQUIRED | STREAMING_KEEP_IN_MEMORY);

    CWorld::Remove(this);
}

void CPed::Dress()
{
    int32 modelId;

    modelId = m_nModelIndex;
    m_nModelIndex = -1;
    SetModelIndex(modelId);

    if (m_nPedState != PED_DRIVING)
        SetPedState(PED_IDLE);

    CWorld::Add(this);

    RestoreHeadingRate();
}

bool CPed::IsAlive() const
{
    return m_nPedState != PED_DIE && m_nPedState != PED_DEAD;
}

void CPed::UpdateStatEnteringVehicle()
{
}

void CPed::UpdateStatLeavingVehicle()
{
}

void CPed::GetTransformedBonePosition(RwV3d &posn, uint32 boneTag, bool bCalledFromCamera)
{
    RpHAnimHierarchy *pHierarchy;
    int32 bone;
    RwMatrix *pMatrix;

    if (bCalledFromCamera)
    {
        if (!m_nPedFlags.bCalledPreRender)
        {
            UpdateRpHAnim();
            m_nPedFlags.bCalledPreRender = true;
        }
    }
    else if (!m_nPedFlags.bCalledPreRender)
    {
        *(CVector *)&posn = GetMatrix() * aStdBonePosisions[boneTag];
        return;
    }

    pHierarchy = GetAnimHierarchyFromSkinClump((RpClump *)m_pRwObject);

    bone = RpHAnimIDGetIndex(pHierarchy, boneTag);

    pMatrix = &RpHAnimHierarchyGetMatrixArray(pHierarchy)[bone];

    RwV3dTransformPoints(&posn, &posn, 1, pMatrix);
}

void CPed::ReleaseCoverPoint()
{
    if (m_pCoverPoint)
    {
        m_pCoverPoint->ReleaseCoverPointForPed(this);
        m_pCoverPoint = NULL;
    }
}

CTaskSimpleHoldEntity *CPed::GetHoldingTask()
{
    CTaskSimpleHoldEntity *pTask =
        (CTaskSimpleHoldEntity *)GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_SIMPLE_HOLD_ENTITY);
    if (pTask == NULL)
    {
        pTask =
            (CTaskSimpleHoldEntity *)GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_SIMPLE_PICKUP_ENTITY);
        if (pTask == NULL)
            pTask = (CTaskSimpleHoldEntity *)GetPedIntelligence()->FindTaskActiveByType(
                CTaskTypes::TASK_SIMPLE_PUTDOWN_ENTITY);
    }
    return pTask;
}

CEntity *CPed::GetEntityThatThisPedIsHolding()
{
    CTask *pTask = GetHoldingTask();
    CEntity *pEntityBeingHeld = NULL;

    if (pTask)
    {
        pEntityBeingHeld = ((CTaskSimpleHoldEntity *)pTask)->GetEntityBeingHeld();
    }
    else
    {
        pTask = GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_GO_PICKUP_ENTITY);
        if (pTask)
            pEntityBeingHeld = ((CTaskComplexGoPickUpEntity *)pTask)->GetEntityBeingHeld();
    }

    return pEntityBeingHeld;
}

void CPed::DropEntityThatThisPedIsHolding(bool8 deleteObj)
{
    CTaskSimpleHoldEntity *pTaskHold = GetHoldingTask();
    CEntity *pEntityBeingHeld;

    if (pTaskHold)
    {
        pEntityBeingHeld = pTaskHold->GetEntityBeingHeld();
        pTaskHold->DropEntity(this, true);

        if (pEntityBeingHeld && deleteObj)
        {
            if (!(pEntityBeingHeld->GetIsTypeObject() &&
                  ((CObject *)pEntityBeingHeld)->ObjectCreatedBy == MISSION_OBJECT))
            {
                pEntityBeingHeld->DeleteRwObject();
                CWorld::Remove(pEntityBeingHeld);
                delete pEntityBeingHeld;
            }
        }
    }
}

bool8 CPed::CanThrowEntityThatThisPedIsHolding()
{
    CTaskSimpleHoldEntity *pTask = GetHoldingTask();

    if (pTask)
        return pTask->CanThrowEntity();

    return false;
}

bool8 CPed::IsPlayingHandSignal()
{
    CTaskComplexPlayHandSignalAnim *pTask =
        (CTaskComplexPlayHandSignalAnim *)GetPedIntelligence()->FindTaskActiveByType(
            CTaskTypes::TASK_COMPLEX_HANDSIGNAL_ANIM);
    if (pTask)
        return true;

    return false;
}

void CPed::StopPlayingHandSignal()
{
    CTaskComplexPlayHandSignalAnim *pTask =
        (CTaskComplexPlayHandSignalAnim *)GetPedIntelligence()->FindTaskActiveByType(
            CTaskTypes::TASK_COMPLEX_HANDSIGNAL_ANIM);
    if (pTask)
        pTask->MakeAbortable(this, ABORT_PRIORITY_URGENT, NULL);
}

// not matched yet (5e4500 is free in #23): Dress inlines it
void CPed::SetPedState(const ePedState pedState)
{
    if (pedState == PED_DEAD || pedState == PED_DIE)
    {
        ReleaseCoverPoint();

        if (m_nPedFlags.bClearRadarBlipOnDeath)
            CRadar::ClearBlipForEntity(BLIPTYPE_CHAR, CPools::GetPedPool().GetIndex(this));
    }

    m_nPedState = pedState;
}

float CPed::GetWalkAnimSpeed()
{
    CAnimBlendStaticAssociation *pAnim = CAnimManager::GetAnimAssociation(m_motionAnimGroup, ANIM_STD_WALK);
    CAnimBlendHierarchy *pAnimBlendHierarchy = pAnim->GetAnimHierarchy();
    CAnimBlendSequence *pAnimBlendSequence = pAnimBlendHierarchy->GetAnimSequence(0);
    CAnimBlendKeyFrame *pKF;

    CAnimManager::UncompressAnimation(pAnimBlendHierarchy);

    if (pAnimBlendSequence->GetNumKeyFrames() > 0)
    {
        float dist, time;

        pKF = &pAnimBlendSequence->GetKeyFrame(pAnimBlendSequence->GetNumKeyFrames() - 1);
        dist = pKF->m_vecTranslation.y;

        pKF = &pAnimBlendSequence->GetKeyFrame(0);
        dist -= pKF->m_vecTranslation.y;

        time = pAnimBlendHierarchy->GetTotalTime();

        return dist / time;
    }

    return 0.0f;
}

void CPed::SetPedDefaultDecisionMaker()
{
    // the DWARF records an inlined GetPedIntelligence only for the last call
    if (IsPlayer())
        m_pPedIntelligence->SetPedDecisionMakerType(CDecisionMakerTypes::PLAYER_DECISION_MAKER);
    else if (CharCreatedBy != MISSION_CHAR)
        m_pPedIntelligence->SetPedDecisionMakerType(m_pPedStats->m_iDefaultDecisionMaker);
    else
        GetPedIntelligence()->SetPedDecisionMakerType(CDecisionMakerTypes::DEFAULT_DECISION_MAKER);
}

bool CPed::CanSeeEntity(CEntity *pEntity, float viewAngle)
{
    float fViewAngle, fHeadingAngle, AngleDiff;

    fViewAngle = CGeneral::GetAngleBetweenPoints(pEntity->GetPosition().x, pEntity->GetPosition().y, GetPosition().x,
                                                 GetPosition().y) *
                 PI / 180.0f;
    if (fViewAngle > TWOPI)
    {
        fViewAngle -= TWOPI;
    }
    else if (fViewAngle < 0.0f)
    {
        fViewAngle += TWOPI;
    }

    fHeadingAngle = m_fCurrentHeading;
    if (fHeadingAngle > TWOPI)
    {
        fHeadingAngle -= TWOPI;
    }
    else if (fHeadingAngle < 0.0f)
    {
        fHeadingAngle += TWOPI;
    }

    AngleDiff = ABS(fViewAngle - fHeadingAngle);

    if (AngleDiff < viewAngle || AngleDiff > TWOPI - viewAngle)
        return true;
    return false;
}
