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
#include "../RwStuff/VisibilityPlugins.h"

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
