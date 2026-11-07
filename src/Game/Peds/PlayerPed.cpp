#include "PlayerPed.h"
#include "PedGroup.h"
#include "PedIntelligence.h"
#include "../Animation/AnimManager.h"
#include "../Animation/RpAnimBlend.h"
#include "../Collision/ColPoint.h"
#include "../Collision/Collision.h"
#include "../Control/cheat.h"
#include "../Control/gamelogic.h"
#include "../Control/tag.h"
#include "../Core/Camera.h"
#include "../Core/General.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "copped.h"
#include "../Core/Stats.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Event/EventTypes.h"
#include "../Maths/Maths.h"
#include "../Objects/Object.h"
#include "../Task/Task.h"
#include "../Task/TaskTypes.h"
#include "../Vehicles/Vehicle.h"
#include "../Weapons/WeaponEffects.h"

CPlayerPed::~CPlayerPed()
{
    if (GetPlayerData()->m_MeleeWeaponAnimReferenced)
    {
        CAnimBlock *pAnimBlock =
            CAnimManager::GetAnimBlendAssoc(GetPlayerData()->m_MeleeWeaponAnimReferenced)->GetAnimBlock();
        int32 blockIndex = pAnimBlock - CAnimManager::ms_aAnimBlocks;
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        GetPlayerData()->m_MeleeWeaponAnimReferenced = ANIM_STD_PED;
    }
    if (GetPlayerData()->m_MeleeWeaponAnimReferencedExtra)
    {
        CAnimBlock *pAnimBlock =
            CAnimManager::GetAnimBlendAssoc(GetPlayerData()->m_MeleeWeaponAnimReferencedExtra)->GetAnimBlock();
        int32 blockIndex = pAnimBlock - CAnimManager::ms_aAnimBlocks;
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        GetPlayerData()->m_MeleeWeaponAnimReferencedExtra = ANIM_STD_PED;
    }
    if (!m_nPedFlags.bUnknown117)
        CPedGroups::RemoveGroup(GetPlayerData()->m_PlayerGroup);
}

void CPlayerPed::RemovePlayerPed(int32 nPlayerNum)
{
    CPed *pPed = CWorld::Players[nPlayerNum].pPed;

    if (pPed == NULL)
        return;

    if (pPed->m_pMyVehicle && pPed->m_pMyVehicle->pDriver == pPed)
    {
        pPed->m_pMyVehicle->SetStatus(STATUS_PHYSICS);
        pPed->m_pMyVehicle->SetGasPedal(0.0f);
        pPed->m_pMyVehicle->SetBrakePedal(0.1f);
    }

    CWorld::Remove(CWorld::Players[nPlayerNum].pPed);
    delete CWorld::Players[nPlayerNum].pPed;
    CWorld::Players[nPlayerNum].pPed = NULL;
}

void CPlayerPed::DeactivatePlayerPed(int32 nPlayerNum)
{
    CWorld::Remove(CWorld::Players[nPlayerNum].pPed);
}

void CPlayerPed::ReactivatePlayerPed(int32 nPlayerNum)
{
    CWorld::Add(CWorld::Players[nPlayerNum].pPed);
}

CPad *CPlayerPed::GetPadFromPlayer()
{
    if (GetPedType() == PEDTYPE_PLAYER1)
        return CPad::GetPad(0);
    if (GetPedType() == PEDTYPE_PLAYER2)
        return CPad::GetPad(1);
    return NULL;
}

bool CPlayerPed::CanPlayerStartMission()
{
    if (CGameLogic::GameState == 0 && !CGameLogic::IsCoopGameGoingOn())
    {
        if (IsPedInControl() || GetPedState() == PED_DRIVING)
        {
            if (GetPedIntelligence()->GetNonTempTaskEventResponse() == NULL &&
                (GetPedIntelligence()->GetTaskPrimary() == NULL ||
                 GetPedIntelligence()->GetTaskPrimary()->GetTaskType() == CTaskTypes::TASK_SIMPLE_CAR_DRIVE) &&
                GetPedIntelligence()->GetTaskSecondaryAttack() == NULL && IsAlive())
            {
                if (GetPedIntelligence()->GetEventOfType(CEventTypes::EVENT_SCRIPT_COMMAND))
                    return false;
                return true;
            }
        }
    }
    return false;
}

bool CPlayerPed::IsHidden() const
{
    return !m_nPedFlags.bInVehicle && GetLightingTotal() <= 0.05f;
}

void CPlayerPed::ReApplyMoveAnims()
{
    AnimationId moveAnims[] = {ANIM_STD_WALK, ANIM_STD_RUN, ANIM_STD_RUNFAST, ANIM_STD_IDLE, ANIM_STD_STARTWALK};

    for (int32 i = 0; i < 5; i++)
    {
        CAnimBlendAssociation *pAnim = RpAnimBlendClumpGetAssociation((RpClump *)m_pRwObject, moveAnims[i]);
        if (pAnim)
        {
            CAnimBlendStaticAssociation *pNeededAnim =
                CAnimManager::GetAnimAssociation(m_motionAnimGroup, moveAnims[i]);
            if (pAnim->GetAnimHashKey() != pNeededAnim->GetAnimHashKey())
            {
                CAnimBlendAssociation *pNewAnim =
                    CAnimManager::AddAnimation((RpClump *)m_pRwObject, m_motionAnimGroup, moveAnims[i]);
                pNewAnim->SetBlendDelta(pAnim->GetBlendDelta());
                pNewAnim->SetBlendAmount(pAnim->GetBlendAmount());
                pAnim->SetBlendDelta(-1000.0f);
                pAnim->SetFlag(ASSOC_DELETEFADEDOUT);
            }
        }
    }
}

bool CPlayerPed::DoesPlayerWantNewWeapon(eWeaponType newWeapon, bool bInCar)
{
    CPad *pPad = GetPadFromPlayer();
    int32 slot = CWeaponInfo::GetWeaponInfo(newWeapon, 1)->m_nWeaponSlot;
    eWeaponType playersWeapon = m_WeaponSlots[slot].m_eWeaponType;

    if (playersWeapon == newWeapon || playersWeapon == WEAPONTYPE_UNARMED)
        return true;
    if (bInCar)
        return false;

    // tests the flag twice, the second time negated (lines 1754-1756, an && on each); dead as written
    if (GetPedIntelligence()->GetTaskJetPack() && m_nCurrentWeapon == slot &&
        CWeaponInfo::GetWeaponInfo(playersWeapon, GetWeaponSkill(playersWeapon))->GetAimWithArm() &&
        !CWeaponInfo::GetWeaponInfo(playersWeapon, GetWeaponSkill(playersWeapon))->GetAimWithArm())
        return false;

    if ((GetPedState() == PED_ATTACK || GetPedState() == PED_AIMGUN) && slot == m_nCurrentWeapon)
        return false;

    return true;
}

void CPlayerPed::ProcessPlayerWeapon(CPad *pPad)
{
}

void CPlayerPed::PickWeaponAllowedFor2Player()
{
    if (!m_WeaponSlots[GetPlayerData()->m_nChosenWeapon].CanBeUsedFor2Player())
        GetPlayerData()->m_nChosenWeapon = 0;
}

void CPlayerPed::UpdateCameraWeaponModes(CPad *pPad)
{
    switch (GetWeapon()->m_eWeaponType)
    {
    case WEAPONTYPE_ROCKETLAUNCHER:
        TheCamera.SetNewPlayerWeaponMode(CCam::MODE_ROCKETLAUNCHER, 0, 0);
        break;
    case WEAPONTYPE_ROCKETLAUNCHER_HS:
        TheCamera.SetNewPlayerWeaponMode(CCam::MODE_ROCKETLAUNCHER_HS, 0, 0);
        break;
    case WEAPONTYPE_SNIPERRIFLE:
        TheCamera.SetNewPlayerWeaponMode(CCam::MODE_SNIPER, 0, 0);
        break;
    case WEAPONTYPE_M4:
        TheCamera.SetNewPlayerWeaponMode(CCam::MODE_M16_1STPERSON, 0, 0);
        break;
    case WEAPONTYPE_CAMERA:
        TheCamera.SetNewPlayerWeaponMode(CCam::MODE_CAMERA, 0, 0);
        break;
    default:
        TheCamera.ClearPlayerWeaponMode();
        break;
    }
}

void CPlayerPed::ClearWeaponTarget()
{
    if (GetPedType() == PEDTYPE_PLAYER1 || GetPedType() == PEDTYPE_PLAYER2)
    {
        SetWeaponLockOnTarget(NULL);
        TheCamera.ClearPlayerWeaponMode();
        CWeaponEffects::ClearCrossHair(GetPedType());
    }
}

float CPlayerPed::GetWeaponRadiusOnScreen()
{
    eWeaponType weaponType = GetWeapon()->m_eWeaponType;
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(weaponType, GetWeaponSkill());
    float fScopeSizeMult = 0.5f / pWeaponInfo->GetAccuracy();

    if (pWeaponInfo->m_eFireType == FIRETYPE_MELEE)
        return 0.0f;

    if (weaponType == WEAPONTYPE_SHOTGUN || weaponType == WEAPONTYPE_SAWNOFF_SHOTGUN ||
        weaponType == WEAPONTYPE_SPAS12_SHOTGUN)
    {
        static float SCOPE_SHOTGUN_MULT = 1.0f;
        fScopeSizeMult *= SCOPE_SHOTGUN_MULT;
    }
    else
    {
        static float SCOPE_RANGE_BASE = 15.0f;
        static float SCOPE_BUTTON_COUNTER_MULT = 0.5f;
        fScopeSizeMult *= MIN(1.0f, SCOPE_RANGE_BASE / pWeaponInfo->GetWeaponRange());
        fScopeSizeMult *= 1.0f + SCOPE_BUTTON_COUNTER_MULT * GetPlayerData()->m_fAttackButtonCounter;
        if (m_nPedFlags.bIsDucking)
            fScopeSizeMult *= 0.5f;
    }

    return fScopeSizeMult < 0.2f ? 0.2f : fScopeSizeMult;
}

float TargetAngleCone = 90.0f;
float WiderTargetAngleCone = 140.0f;
float ConeShift = 3.0f;
int nTestPlayerWeaponAccuracy = 95;
float fTestPlayerWeaponReAimRate = 0.94f;
float PLAYER_SPRINT_TAPADD = 4.0f;
float PLAYER_SPRINT_HOLDSUB = 0.7f;
float PLAYER_SPRINT_RELEASESUB = 0.2f;
float PLAYER_SPRINT_THRESHOLD = 5.0f;

struct SprintControlData
{
    float fTapAdd;
    float fHoldSub;
    float fReleaseSub;
    float fThreshhold;
    float fMaxLimit;
    float fEnergyRateStd;
    float fEnergyRateBashing;
    float fResultMult;
};

SprintControlData PLAYER_SPRINT_SET[4] = {
    {4.0f, 0.7f, 0.2f, 5.0f, 10.0f, 1.0f, 0.5f, 0.3f},
    {4.0f, 0.7f, 0.2f, 5.0f, 10.0f, 0.0f, 0.4f, 1.0f},
    {4.0f, 0.7f, 0.2f, 5.0f, 10.0f, 1.0f, 0.3f, 0.3f},
    {4.0f, 0.7f, 0.2f, 5.0f, 10.0f, 0.0f, 0.0f, 1.0f},
};

bool abTempNeverLeavesGroup[8];

void CPlayerPed::MakeChangesForNewWeapon(int32 weaponSlot)
{
    if (weaponSlot != -1)
        MakeChangesForNewWeapon(m_WeaponSlots[weaponSlot].m_eWeaponType);
}

void CPlayerPed::MakeChangesForNewWeapon(eWeaponType NewWeaponType)
{
    CWeapon *pCurrWeapon = GetWeapon();
    if (pCurrWeapon)
        pCurrWeapon->StopWeaponEffect();

    if (GetPedState() == PED_SNIPER_MODE)
        TheCamera.ClearPlayerWeaponMode();

    SetCurrentWeapon(NewWeaponType);
    GetPlayerData()->m_nChosenWeapon = m_nCurrentWeapon;
    GetPlayerData()->m_fAttackButtonCounter = 0.0f;

    eWeaponType weaponType = GetWeapon()->m_eWeaponType;
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(weaponType, GetWeaponSkill());
    GetWeapon()->m_nAmmoInClip = MIN(GetWeapon()->m_nAmmoTotal, (int32)pWeaponInfo->GetWeaponAmmo());

    if (!pWeaponInfo->GetCanAim())
        ClearWeaponTarget();

    if (!pWeaponInfo->GetOnlyFreeAim())
        GetPlayerData()->m_bFreeAiming = false;

    CAnimBlendAssociation *pAnim = RpAnimBlendClumpGetAssociation((RpClump *)m_pRwObject, ANIM_WEAPON_ATTACK);
    if (pAnim)
    {
        pAnim->SetFlag(ASSOC_RUNNING);
        pAnim->SetFlag(ASSOC_FADEOUTWHENDONE);
    }

    TheCamera.ClearPlayerWeaponMode();
}

bool CPlayerPed::PedCanBeTargettedVehicleWise(CPed *pPed)
{
    if (!pPed->m_nPedFlags.bInVehicle)
        return true;
    if (pPed->m_pMyVehicle && (pPed->m_pMyVehicle->m_baseVehicleType == VEHICLE_TYPE_BIKE ||
                               pPed->m_pMyVehicle->m_nVehicleFlags.bVehicleCanBeTargetted))
        return true;
    return false;
}

void CPlayerPed::Clear3rdPersonMouseTarget()
{
    if (m_pMouseLockOnRecruitPed)
    {
        m_pMouseLockOnRecruitPed->CleanUpOldReference((CEntity **)&m_pMouseLockOnRecruitPed);
        m_pMouseLockOnRecruitPed = NULL;
    }
}

void CPlayerPed::Busted()
{
    GetPlayerWanted()->m_nWantedLevel = 0;
}

void CPlayerPed::SetWantedLevel(Int32 NewLevel)
{
    GetPlayerWanted()->SetWantedLevel(NewLevel);
}

void CPlayerPed::SetWantedLevelNoDrop(Int32 NewLevel)
{
    GetPlayerWanted()->SetWantedLevelNoDrop(NewLevel);
}

void CPlayerPed::CheatWantedLevel(Int32 NewLevel)
{
    GetPlayerWanted()->CheatWantedLevel(NewLevel);
}

bool CPlayerPed::CanIKReachThisTarget(CVector Target, CWeapon *pWeapon, bool bTestYaw)
{
    if (!CWeaponInfo::GetWeaponInfo(pWeapon->GetWeaponType(), GetWeaponSkill(pWeapon->GetWeaponType()))
             ->GetAimWithArm())
    {
        float FlatDist =
            CMaths::Sqrt((Target.x - GetMatrix().GetTranslate().x) * (Target.x - GetMatrix().GetTranslate().x) +
                         (Target.y - GetMatrix().GetTranslate().y) * (Target.y - GetMatrix().GetTranslate().y));
        if (GetMatrix().GetTranslate().z - Target.z > FlatDist)
            return false;
    }
    return true;
}

CPlayerInfo *CPlayerPed::GetPlayerInfoForThisPlayerPed()
{
    for (Int32 Loop = 0; Loop < 2; Loop++)
    {
        if (CWorld::Players[Loop].pPed == this)
            return &CWorld::Players[Loop];
    }
    return NULL;
}

void CPlayerPed::DoStuffToGoOnFire()
{
    if (GetPedState() == PED_SNIPER_MODE)
        TheCamera.ClearPlayerWeaponMode();
}

void CPlayerPed::AnnoyPlayerPed(bool bUsingVees)
{
    if (m_pPedStats->m_nTemper < 52)
        m_pPedStats->m_nTemper++;
    else if (bUsingVees)
    {
        if (m_pPedStats->m_nTemper < 55)
            m_pPedStats->m_nTemper++;
        else
            m_pPedStats->m_nTemper = 46;
    }
}

void CPlayerPed::ClearAdrenaline()
{
    if (GetPlayerData()->m_bAdrenaline && GetPlayerData()->m_AdrenalineEndTime != 0)
    {
        GetPlayerData()->m_AdrenalineEndTime = 0;
        CTimer::SetTimeScale(1.0f);
    }
}

void CPlayerPed::DisbandPlayerGroup()
{
    int NumMembers =
        CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->CountMembersExcludingLeader();

    if (NumMembers > 0)
    {
        if (NumMembers <= 1)
            Say(150, 0, 1.0f, false, false, false);
        else
            Say(149, 0, 1.0f, false, false, false);
    }

    CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->RemoveAllFollowers(true);
}

void CPlayerPed::MakePlayerGroupReappear()
{
    for (Int32 Member = 0; Member < 7; Member++)
    {
        CPed *pPed = CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->GetMember(Member);
        if (pPed && pPed->GetCharCreatedBy() != MISSION_CHAR)
        {
            pPed->SetIsVisible(true);
            if (!pPed->m_nPedFlags.bInVehicle)
                pPed->SetUsesCollision(true);
            pPed->m_nPedFlags.bNeverLeavesGroup = abTempNeverLeavesGroup[Member];
        }
    }
}

void CPlayerPed::ResetSprintEnergy()
{
    GetPlayerData()->m_fSprintEnergy = CStats::GetFatAndMuscleModifier(STAT_MODIFIER_SPRINT_ENERGY);
}

bool CPlayerPed::HandleSprintEnergy(bool bSprint, float fRate)
{
    if (bSprint)
    {
        if (CWorld::Players[CWorld::PlayerInFocus].DoesNotGetTired || GetPlayerData()->m_bAdrenaline || fRate == 0.0f)
            return true;

        if (GetPlayerData()->m_fSprintEnergy > -150.0f)
        {
            GetPlayerData()->m_fSprintEnergy =
                CMaths::Max(-150.0f, GetPlayerData()->m_fSprintEnergy - CTimer::GetTimeStep() * fRate);
            return true;
        }
        return false;
    }
    else if (GetPlayerData()->m_fSprintEnergy < CStats::GetFatAndMuscleModifier(STAT_MODIFIER_SPRINT_ENERGY))
    {
        GetPlayerData()->m_fSprintEnergy += CTimer::GetTimeStep() * fRate * 0.5f;
    }
    return false;
}

float CPlayerPed::GetButtonSprintResults(eSprintType nSprintType)
{
    if (GetPlayerData()->m_fSprintControlCounter > PLAYER_SPRINT_THRESHOLD)
        return 1.0f + MAX(0.0f, GetPlayerData()->m_fSprintControlCounter / PLAYER_SPRINT_THRESHOLD - 1.0f) *
                          PLAYER_SPRINT_SET[nSprintType].fResultMult;
    else if (GetPlayerData()->m_fSprintControlCounter > 0.0f)
        return 1.0f;
    return 0.0f;
}

void CPlayerPed::ResetPlayerBreath()
{
    GetPlayerData()->m_fBreath = CStats::GetFatAndMuscleModifier(STAT_MODIFIER_BREATH_UNDERWATER);
    GetPlayerData()->m_bRequireHandleBreath = false;
}

void CPlayerPed::HandlePlayerBreath(bool bUnderwater, float fRate)
{
    if (bUnderwater && !CCheat::IsCheatActive(CCheat::SCUBA_CHEAT))
    {
        float ts = CTimer::GetTimeStep() * fRate;
        if (GetPlayerData()->m_fBreath > 0.0f && m_nPedFlags.bDrownsInWater)
            GetPlayerData()->m_fBreath = MAX(0.0f, GetPlayerData()->m_fBreath - ts);
        else
            CWeapon::GenerateDamageEvent(this, this, WEAPONTYPE_DROWNING, (int32)(ts * 3.0f), PED_SPHERE_CHEST, 0);
    }
    else if (GetPlayerData()->m_fBreath < CStats::GetFatAndMuscleModifier(STAT_MODIFIER_BREATH_UNDERWATER))
    {
        GetPlayerData()->m_fBreath += 2.0f * fRate * CTimer::GetTimeStep();
    }
    GetPlayerData()->m_bRequireHandleBreath = false;
}

void CPlayerPed::SetPlayerMoveBlendRatio(CVector *pvecTarget)
{
    if (pvecTarget)
    {
        CVector2D vec2DDiff(pvecTarget->x - GetPosition().x, pvecTarget->y - GetPosition().y);
        GetPlayerData()->m_moveBlendRatio = vec2DDiff.Magnitude() * 2.0f;
        if (GetPlayerData()->m_moveBlendRatio > 2.0f)
            GetPlayerData()->m_moveBlendRatio = 2.0f;
    }
    else
    {
        switch (GetMoveState())
        {
        case PEDMOVE_WALK:
            GetPlayerData()->m_moveBlendRatio = 1.0f;
            break;
        case PEDMOVE_RUN:
            GetPlayerData()->m_moveBlendRatio = 1.8f;
            break;
        case PEDMOVE_SPRINT:
            GetPlayerData()->m_moveBlendRatio = 2.5f;
            break;
        default:
            GetPlayerData()->m_moveBlendRatio = 0.0f;
            break;
        }
    }
    SetRealMoveAnim();
}

void CPlayerPed::ForceGroupToAlwaysFollow(bool bOn)
{
    if (bOn)
    {
        GetPlayerData()->m_GroupAlwaysFollow = true;
        TellGroupToStartFollowingPlayer(true, false, true);
    }
    else
    {
        GetPlayerData()->m_GroupAlwaysFollow = false;
    }
}

void CPlayerPed::ForceGroupToNeverFollow(bool bOn)
{
    if (bOn)
    {
        GetPlayerData()->m_GroupNeverFollow = true;
        TellGroupToStartFollowingPlayer(false, false, true);
    }
    else
    {
        GetPlayerData()->m_GroupNeverFollow = false;
    }
}

void CPlayerPed::PlayerHasJustAttackedSomeone()
{
    PlayerWantsToAttack();
}

void CPlayerPed::PlayerWantsToAttack()
{
    if (CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->CountMembersExcludingLeader() >= 1 &&
        CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].m_followLeader)
    {
        CEntity *pTargetEnt;
        CPed *pTargetPed;
        CPedGroupIntelligence *pGroupIntelligence =
            CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupIntelligence();

        pGroupIntelligence->ReportAllBarScriptTasksFinished();

        pTargetEnt = m_pEntLockOnTarget;
        if (CCamera::m_bUseMouse3rdPerson && pTargetEnt == NULL)
            pTargetEnt = m_pMouseLockOnRecruitPed;

        if (pTargetEnt)
        {
            if (pTargetEnt->GetIsTypePed())
            {
                pTargetPed = (CPed *)pTargetEnt;
            }
            else
            {
                if (CTagManager::IsTag(pTargetEnt))
                    return;
                if (pTargetEnt->GetIsTypeObject() && ((CObject *)pTargetEnt)->CanBeTargetted())
                    return;
                pTargetPed = FindPedToAttack();
            }
        }
        else
        {
            pTargetPed = FindPedToAttack();
        }

        if (pTargetPed)
            CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].PlayerGaveCommand_Attack(this, pTargetPed);
    }
}

CPed *CPlayerPed::FindPedToAttack()
{
    CPedPool &pool = CPools::GetPedPool();
    CPed *pTargetPed = NULL;
    float TargetDist = 99999.9f;
    int32 i = pool.GetSize();
    CVector CoorsPoint;
    CVector Point1 = FindPlayerCoors(-1);
    CVector Point2 = Point1 + TheCamera.m_cameraMatrix.GetForward() * 100.0f;
    Point2.z = 0.0f;
    Point1.z = 0.0f;

    while (i--)
    {
        CPed *pPed = pool.GetSlot(i);
        if (pPed && !pPed->IsPlayer() && pPed->IsAlive() &&
            !CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->IsMember(pPed) &&
            pPed->GetPedType() != PEDTYPE_GANG2)
        {
            CoorsPoint = pPed->GetPosition();
            CoorsPoint.z = 0.0f;

            float Dist = CCollision::DistToLine(&Point1, &Point2, &CoorsPoint);
            float RealDist = (CoorsPoint - Point1).Magnitude2D();
            if (RealDist > 20.0f)
                Dist += (RealDist - 20.0f) * 0.2f;

            if (pPed->GetPedType() >= PEDTYPE_GANG1 && pPed->GetPedType() <= PEDTYPE_GANG10)
                Dist = MAX(Dist * 0.5f - 2.0f, 0.0f);

            if (Dist < TargetDist)
            {
                TargetDist = Dist;
                pTargetPed = pPed;
            }
        }
    }
    return pTargetPed;
}

bool LOSBlockedBetweenPeds(CEntity *pPed1, CEntity *pPed2)
{
    CVector VecPos1;
    CVector VecPos2;

    if (pPed1->GetIsTypePed())
    {
        ((CPed *)pPed1)->GetBonePosition(VecPos1, 4 /* BONETAG_NECK */, false);
        if (((CPed *)pPed1)->m_nPedFlags.bIsDucking)
            VecPos1.z += 0.35f;
    }
    else
    {
        VecPos1 = pPed1->GetPosition();
    }

    if (pPed2->GetIsTypePed())
        ((CPed *)pPed2)->GetBonePosition(VecPos2, 4 /* BONETAG_NECK */, false);
    else
        VecPos2 = pPed2->GetPosition();

    CColPoint colPoint;
    CEntity *pHitEntity;
    if (!CWorld::ProcessLineOfSight(VecPos1, VecPos2, colPoint, pHitEntity, true, false, false, true, false, false,
                                    false, true))
        return false;
    // FAKEMATCH (#833): the local only gets the setne without a zeroed eax
    bool bBlocked = pHitEntity != pPed2;
    return bBlocked;
}

#ifdef NONMATCHING
// the blocks are all there, but the original puts the end of the switch's `fld fPriority` after the vehicle case, where the
// compiler here keeps it ahead of the ped case, and the ped case's return shares its tail. Tried: other orders of the cases, a
// default, a separate local for the ped's result and returning from the ped case in both orders.
float CPlayerPed::FindTargetPriority(CEntity *pTarget)
{
    float fPriority = 0.1f;

    switch (pTarget->GetType())
    {
    case ENTITY_TYPE_OBJECT:
    {
        CObject *pObject = (CObject *)pTarget;
        if (pObject->ObjectCreatedBy != MISSION_OBJECT && pObject->ObjectCreatedBy != 6)
            return 0.0f;
        break;
    }
    case ENTITY_TYPE_PED:
    {
        CPed *pPed = (CPed *)pTarget;
        if (pPed->GetCharCreatedBy() == MISSION_CHAR)
            fPriority = 0.25f;
        if (pPed->GetPedType() == PEDTYPE_GANG2)
            fPriority = 0.06f;
        if (CPedGroups::AreInSameGroup(this, pPed))
            fPriority = 0.05f;
        float fResult = pPed->GetPedIntelligence()->FindTaskActiveByType(1000) ||
                                pPed->GetPedIntelligence()->FindTaskActiveByType(1101)
                            ? 0.8f
                            : fPriority;
        if (!pPed->m_nPedFlags.bThisPedIsATargetPriority)
            return fResult;
        return 1.0f;
    }
    case ENTITY_TYPE_VEHICLE:
        return 0.03f;
    default:
        break;
    }
    return fPriority;
}
#endif

bool CPlayerPed::DoesTargetHaveToBeBroken(CEntity *pTargetEnt, CWeapon *pWeapon)
{
    if (!pTargetEnt->m_nFlags.bIsVisible)
        return true;

    float fRangeMult = CWeapon::TargetWeaponRangeMultiplier(pTargetEnt, this);
    CVector vecDiff = pTargetEnt->GetPosition() - GetPosition();
    eWeaponType weaponType = pWeapon->m_eWeaponType;
    if (vecDiff.Magnitude() >
        fRangeMult * CWeaponInfo::GetWeaponInfo(weaponType, GetWeaponSkill(weaponType))->GetTargetRange())
        return true;

    if (pWeapon->m_eWeaponType == WEAPONTYPE_SPRAYCAN && pTargetEnt->GetIsTypeBuilding() &&
        CTagManager::IsTag(pTargetEnt) && CTagManager::GetAlpha(pTargetEnt) == 255)
        return true;

    if (!CanIKReachThisTarget(pTargetEnt->GetPosition(), pWeapon, false))
        return true;

    return false;
}

void CPlayerPed::EvaluateTarget(CEntity *pTarget, CEntity **ppOldTarget, float *pOldTargetValue, float fWeaponRange,
                                float fLookOrientation, bool bTargetMustBeOnScreen)
{
    float fPedDistance = (pTarget->GetPosition() - GetPosition()).Magnitude();
    if (!(fPedDistance <= fWeaponRange))
        return;

    if (DoesTargetHaveToBeBroken(pTarget, GetWeapon()))
        return;

    float fOrientationDiff = CGeneral::GetATanOfXY(pTarget->GetPosition().x - GetPosition().x,
                                                   pTarget->GetPosition().y - GetPosition().y) -
                             fLookOrientation;
    while (fOrientationDiff > PI)
        fOrientationDiff -= TWOPI;
    while (fOrientationDiff < -PI)
        fOrientationDiff += TWOPI;

    float fTestTargetValue = 1.0f - ABS(fOrientationDiff * RADTODEG) / WiderTargetAngleCone;

    if (fPedDistance > 1.0f)
        fTestTargetValue = fTestTargetValue / CMaths::Sqrt(CMaths::Sqrt(fPedDistance));

    fTestTargetValue = FindTargetPriority(pTarget) * fTestTargetValue;

    if (fTestTargetValue > *pOldTargetValue)
    {
        if (!LOSBlockedBetweenPeds(this, pTarget))
        {
            *ppOldTarget = pTarget;
            *pOldTargetValue = fTestTargetValue;
        }
    }
}

void CPlayerPed::EvaluateNeighbouringTarget(CEntity *pTarget, CEntity **ppOldTarget, float *pOldTargetValue,
                                            float fWeaponRange, float OrientationToTarget, bool bDirection)
{
    float fPedDistance, TestTargetValue;
    float OrientationToPed, OrientationDiff;

    fPedDistance = (pTarget->GetPosition() - GetPosition()).Magnitude();
    if (!(fPedDistance <= fWeaponRange))
        return;
    if (DoesTargetHaveToBeBroken(pTarget, GetWeapon()))
        return;

    OrientationToPed = CGeneral::GetATanOfXY(pTarget->GetPosition().x - TheCamera.GetPosition().x,
                                             pTarget->GetPosition().y - TheCamera.GetPosition().y);
    OrientationDiff = OrientationToPed - OrientationToTarget;
    while (OrientationDiff > PI)
        OrientationDiff -= TWOPI;
    while (OrientationDiff < -PI)
        OrientationDiff += TWOPI;

    if (ABS(OrientationDiff) < 50.0f * PI / 180.0f)
    {
        // FAKEMATCH (#834): Android negates an Abs in both; only these give the original's lone fchs, with no second compare
        if (bDirection)
        {
            if (OrientationDiff <= 0.0f)
                TestTargetValue = -100000.0f;
            else
                TestTargetValue = -OrientationDiff;
        }
        else
        {
            if (OrientationDiff >= 0.0f)
                TestTargetValue = -100000.0f;
            else
                TestTargetValue = -(-OrientationDiff);
        }

        if (TestTargetValue > *pOldTargetValue)
        {
            *ppOldTarget = pTarget;
            *pOldTargetValue = TestTargetValue;
        }
    }
}
