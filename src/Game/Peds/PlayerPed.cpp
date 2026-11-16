#include "PlayerPed.h"
#include "PedGroup.h"
#include "PedIntelligence.h"
#include "../Animation/AnimManager.h"
#include "../Audio/PC/GlobalSpeechContexts.h"
#include "../Animation/RpAnimBlend.h"
#include "../Clothes/clothes.h"
#include "../Collision/ColPoint.h"
#include "../Collision/Collision.h"
#include "../Control/carctrl.h"
#include "../Control/darkel.h"
#include "../Control/cheat.h"
#include "../Control/gamelogic.h"
#include "../Control/tag.h"
#include "../Core/Camera.h"
#include "../Core/Fire.h"
#include "../Core/General.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "copped.h"
#include "../Core/Stats.h"
#include "../FrontEnd/Radar.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Event/EventTypes.h"
#include "../Event/Events.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/PedModelInfo.h"
#include "../ModelInfo/WeaponModelInfo.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Renderer/mblur.h"
#include "../Renderer/Sprite.h"
#include "../Renderer/Streaming.h"
#include "../RwStuff/VisibilityPlugins.h"
#include "../Task/Task.h"
#include "../Task/TaskAttack.h"
#include "../Task/TaskFlee.h"
#include "../Task/TaskSecondary.h"
#include "../Task/TaskTypes.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"
#include "../Weapons/WeaponEffects.h"
#include "../Audio/AudioEngine.h"
#include "../Audio/PC/GameAudioEvents.h"
#include "../Control/entryexits.h"
#include "../Core/Game.h"
#include "../Vehicles/WaterLevel.h"

// Android's is in TaskPlayer.h, and only this much is needed here
class CTaskSimplePlayerOnFoot : public CTaskSimple
{
    uint8 _pad08[0x1c - 0x8];  // 0x08: not declared yet
public:
    CTaskSimplePlayerOnFoot();
    virtual ~CTaskSimplePlayerOnFoot();
    virtual CTask *Clone() const;
    virtual int GetTaskType() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual bool ProcessPed(CPed *pPed);
};

// Android's is in TaskBasic.h, and only this much is needed here
class CTaskComplexBeInGroup : public CTaskComplex
{
    uint8 _pad0c[0x28 - 0xc];  // 0x0c: not declared yet
public:
    CTaskComplexBeInGroup(const int iGroupID, const bool bIsLeader);
    virtual ~CTaskComplexBeInGroup();
    virtual CTask *Clone() const;
    virtual bool MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent);
    virtual int GetTaskType() const;
    virtual CTask *CreateNextSubTask(CPed *pPed);
    virtual CTask *CreateFirstSubTask(CPed *pPed);
    virtual CTask *ControlSubTask(CPed *pPed);
};

extern UInt8 gaGangColoursR[];
extern UInt8 gaGangColoursG[];
extern UInt8 gaGangColoursB[];

// only written, in the constructor
int unk_c0bc10;

CPlayerPed::CPlayerPed(int32 nPlayerInfoIndex, bool bForReplay)
    : CPed(PEDTYPE_PLAYER1)
{
    m_pPlayerData = &CWorld::Players[nPlayerInfoIndex].PlayerPedData;

    m_pPlayerData->AllocateData();

    SetModelIndex(0);
    SetInitialState(bForReplay);

    SetWeaponLockOnTarget(NULL);

    SetPedState(PED_IDLE);

    // makes sure the idle anims are in memory
    unk_c0bc10 = CAnimManager::GetAnimationBlockIndex("playidles");

    if (!bForReplay)
    {
        GetPlayerData()->m_PlayerGroup = CPedGroups::AddGroup();
        CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupIntelligence()->SetDefaultTaskAllocatorType(5);
        CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].SetGroupCreatedBy(1);
        CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->SetLeader(this);
        CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].Process();
        GetPlayerData()->m_GroupStuffDisabled = false;
        GetPlayerData()->m_GroupAlwaysFollow = false;
        GetPlayerData()->m_GroupNeverFollow = false;
    }

    m_nHealth = m_nMaxHealth = CStats::GetFatAndMuscleModifier(STAT_MODIFIER_MAX_HEALTH);
    m_nExtraMeleeCombo = 15;
    m_nExtraMeleeComboFlags = 15;

    m_pMouseLockOnRecruitPed = NULL;
    m_iMouseLockOnRecruitTimer = 0;

    m_PedSpeechAudioEntity.Initialise(this);
    GetPedIntelligence()->SetInformRespectedFriends(30.0f, 2);
    m_nPedFlags.bUnknown117 = bForReplay;
}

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

void CPlayerPed::SetupPlayerPed(int32 nPlayerNum)
{
    CWorld::Players[nPlayerNum].pPed = new CPlayerPed(nPlayerNum, false);

    // A switch where Android has `if (nPlayerNum == 1)`: the original tests a copy with `mov ecx, edi; dec ecx; jne`,
    // which is cl's switch dispatch; no if gives it (`== 1` is a cmp, `nPlayerNum - 1 == 0` is 3 bytes off)
    switch (nPlayerNum)
    {
    case 1:
        CWorld::Players[nPlayerNum].pPed->SetPedType(PEDTYPE_PLAYER2);
        break;
    }

    CWorld::Players[nPlayerNum].pPed->SetOrientation(0.0f, 0.0f, 0.0f);

    CWorld::Add(CWorld::Players[nPlayerNum].pPed);
    CWorld::Players[nPlayerNum].pPed->SetShootingAccuracy(100);
    CWorld::Players[nPlayerNum].PlayerState = 0;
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

void CPlayerPed::SetInitialState(bool bReplay)
{
    CMBlur::ClearDrunkBlur();
    CTimer::SetTimeScale(1.0f);

    SetUsesCollision(true);
    m_nPhysicalFlags.bDoGravity = true;

    ClearAimFlag();
    ClearLookFlag();

    m_nPedFlags.bRenderPedInCar = true;

    if (m_pFire)
        m_pFire->Extinguish();

    SetPedState(PED_IDLE);
    SetMoveState(PEDMOVE_STILL);

    m_nPedFlags.bIsDucking = false;
    m_nPedFlags.bDontRender = false;
    m_nPedFlags.bIsBeingArrested = false;
    m_nPedFlags.bCanExitCar = true;

    GetPedIntelligence()->FlushIntelligence();

    RpAnimBlendClumpRemoveAllAssociations((RpClump *)m_pRwObject);

    GetPedIntelligence()->AddTaskDefault(new CTaskSimplePlayerOnFoot(), false);

    m_motionAnimGroup = ANIM_PLAYER_PED;
    m_nPedFlags.bIsPedDieAnimPlaying = false;
    if (GetPlayerData())
        GetPlayerData()->m_bAdrenaline = false;
    SetRealMoveAnim();
    m_pPedStats->m_nTemper = 50;

    if (m_pAttachToEntity && !m_nFlags.bUsesCollision)
        m_nFlags.bUsesCollision = true;
    m_pAttachToEntity = NULL;
    m_nOriginalWeaponAmmo = 0;

    GetPedIntelligence()->AddTaskSecondaryFacialComplex(new CTaskComplexFacial());

    if (!bReplay)
        TellGroupToStartFollowingPlayer(true, false, true);

    if (GetPlayerData())
        GetPlayerData()->SetInitialState();
}

CPad *CPlayerPed::GetPadFromPlayer()
{
    if (GetPedType() == PEDTYPE_PLAYER1)
        return CPad::GetPad(0);
    if (GetPedType() == PEDTYPE_PLAYER2)
        return CPad::GetPad(1);
    return NULL;
}

Bool8 CPlayerPed::CanPlayerStartMission()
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

void CPlayerPed::SetRealMoveAnim()
{
    CAnimBlendAssociation *pWalk = RpAnimBlendClumpGetAssociation((RpClump *)m_pRwObject, ANIM_STD_WALK);
    CAnimBlendAssociation *pRun = RpAnimBlendClumpGetAssociation((RpClump *)m_pRwObject, ANIM_STD_RUN);
    CAnimBlendAssociation *pSprint = RpAnimBlendClumpGetAssociation((RpClump *)m_pRwObject, ANIM_STD_RUNFAST);
    CAnimBlendAssociation *pStartWalk = RpAnimBlendClumpGetAssociation((RpClump *)m_pRwObject, ANIM_STD_STARTWALK);
    CAnimBlendAssociation *pIdle = RpAnimBlendClumpGetAssociation((RpClump *)m_pRwObject, ANIM_STD_IDLE);
    CAnimBlendAssociation *pRunStop1 = RpAnimBlendClumpGetAssociation((RpClump *)m_pRwObject, ANIM_STD_RUNSTOP1);
    CAnimBlendAssociation *pRunStop2 = RpAnimBlendClumpGetAssociation((RpClump *)m_pRwObject, ANIM_STD_RUNSTOP2);
    CAnimBlendAssociation *pLeft = RpAnimBlendClumpGetAssociation((RpClump *)m_pRwObject, ANIM_STD_TURN_L);
    CAnimBlendAssociation *pRight = RpAnimBlendClumpGetAssociation((RpClump *)m_pRwObject, ANIM_STD_TURN_R);

    CAnimBlendAssociation *pIdleTired = RpAnimBlendClumpGetAssociation((RpClump *)m_pRwObject, ANIM_STD_IDLE_TIRED);

    if (m_nPedFlags.bResetWalkAnims)
    {
        if (pWalk)
            pWalk->SetCurrentTime(0.0f);
        if (pRun)
            pRun->SetCurrentTime(0.0f);
        if (pSprint)
            pSprint->SetCurrentTime(0.0f);
        m_nPedFlags.bResetWalkAnims = false;
    }

    // the original stores m_eMoveState itself throughout, where Android calls SetMoveState (0x5dec00)
    if ((pRunStop1 && pRunStop1->IsFlagSet(ABA_FLAG_ISPLAYING)) ||
        (pRunStop2 && pRunStop2->IsFlagSet(ABA_FLAG_ISPLAYING)))
    {
        m_eMoveState = PEDMOVE_RUN;
        if (pRunStop1 && !pRunStop1->IsFlagSet(ABA_FLAG_ISPLAYING) &&
            pRunStop1->GetCurrentTime() < pRunStop1->GetTotalTime())
            pRunStop1->SetFlag(ABA_FLAG_ISPLAYING);
    }
    else if ((pRunStop1 && pRunStop1->GetBlendDelta() >= 0.0f) || (pRunStop2 && pRunStop2->GetBlendDelta() >= 0.0f))
    {
        if (pRunStop1)
        {
            pRunStop1->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
            pRunStop1->SetBlendAmount(1.0f);
            pRunStop1->SetBlendDelta(-8.0f);
        }
        else if (pRunStop2)
        {
            pRunStop2->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
            pRunStop2->SetBlendAmount(1.0f);
            pRunStop2->SetBlendDelta(-8.0f);
        }
        RestoreHeadingRate();

        if (pIdle == NULL)
            pIdle = CAnimManager::BlendAnimation((RpClump *)m_pRwObject, m_motionAnimGroup, ANIM_STD_IDLE, 8.0f);
        pIdle->SetBlendAmount(0.0f);
        pIdle->SetBlendDelta(8.0f);
    }
    else if (GetPlayerData()->m_moveBlendRatio == 0.0f && pSprint == NULL)
    {
        if (GetPadFromPlayer()->ForceCameraBehindPlayer() && GetPadFromPlayer()->AimWeaponLeftRight(NULL) &&
            TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_FOLLOWPED)
        {
            static float PLAYER_TURN_ON_SPOT_ANIM_SPEED_MULT = 1.0f;
            if (GetPadFromPlayer()->AimWeaponLeftRight(NULL) < 0.0)
            {
                if (pLeft == NULL || pLeft->GetBlendDelta() < 0.0f ||
                    (pLeft->GetBlendAmount() < 1.0f && pLeft->GetBlendDelta() <= 0.0f))
                    pLeft = CAnimManager::BlendAnimation((RpClump *)m_pRwObject, ANIM_STD_PED, ANIM_STD_TURN_L, 16.0f);
                pLeft->SetSpeed(fabsf(GetPadFromPlayer()->AimWeaponLeftRight(NULL)) *
                                PLAYER_TURN_ON_SPOT_ANIM_SPEED_MULT / 128.0f);
            }
            else
            {
                if (pRight == NULL || pRight->GetBlendDelta() < 0.0f ||
                    (pRight->GetBlendAmount() < 1.0f && pRight->GetBlendDelta() <= 0.0f))
                    pRight = CAnimManager::BlendAnimation((RpClump *)m_pRwObject, ANIM_STD_PED, ANIM_STD_TURN_R, 16.0f);
                pRight->SetSpeed(fabsf(GetPadFromPlayer()->AimWeaponLeftRight(NULL)) *
                                 PLAYER_TURN_ON_SPOT_ANIM_SPEED_MULT / 128.0f);
            }

            if (pIdle && pIdle->GetBlendAmount() <= 0.01f)
                delete pIdle;
        }
        else if (pIdle == NULL)
            CAnimManager::BlendAnimation((RpClump *)m_pRwObject, m_motionAnimGroup, ANIM_STD_IDLE, 4.0f);

        if (GetPlayerData()->m_fSprintEnergy < 0.0f && !GetPedIntelligence()->GetTaskFighting() &&
            !GetPedIntelligence()->GetTaskUseGun() && !GetPedIntelligence()->GetTaskDuck(true) &&
            !GetPedIntelligence()->GetTaskThrow() && !GetPedIntelligence()->GetTaskJetPack() &&
            !CWorld::TestSphereAgainstWorld(GetPosition(), 0.5f, NULL, true, false, false, false, false, false))
        {
            if (pIdleTired == NULL)
            {
                if (CClothes::GetDefaultPlayerMotionGroup() == ANIM_PLAYER_FAT_PED)
                    pIdleTired = CAnimManager::BlendAnimation((RpClump *)m_pRwObject, ANIM_PLAYER_FAT_TIRED_PED,
                                                              ANIM_STD_IDLE_TIRED, 4.0f);
                else
                    pIdleTired =
                        CAnimManager::BlendAnimation((RpClump *)m_pRwObject, ANIM_STD_PED, ANIM_STD_IDLE_TIRED, 4.0f);
                pIdleTired->SetFlag(ABA_FLAG_ISPLAYING);
            }
        }
        else if (pIdleTired && pIdleTired->GetBlendAmount() > 0.0f && pIdleTired->GetBlendDelta() >= 0.0f)
        {
            pIdleTired->ClearFlag(ABA_FLAG_ISPLAYING);
            pIdleTired->SetBlendDelta(-2.0f);
        }

        m_eMoveState = PEDMOVE_STILL;
    }
    else
    {
        if (pIdle)
        {
            if (!pStartWalk)
            {
                pStartWalk = CAnimManager::AddAnimation((RpClump *)m_pRwObject, m_motionAnimGroup, ANIM_STD_STARTWALK);
            }
            else
            {
                pStartWalk->SetBlendAmount(1.0f);
                pStartWalk->SetBlendDelta(0.0f);
            }
            if (pWalk)
                pWalk->SetCurrentTime(0.0f);
            if (pRun)
                pRun->SetCurrentTime(0.0f);
            delete pIdle;
            if (pIdleTired)
                pIdleTired->SetBlendDelta(-4.0f);
            delete pSprint;
            pSprint = NULL;
            m_eMoveState = PEDMOVE_WALK;
        }

        if (pRunStop1)
        {
            delete pRunStop1;
            RestoreHeadingRate();
        }
        if (pRunStop2)
        {
            delete pRunStop2;
            RestoreHeadingRate();
        }
        if (pLeft)
            delete pLeft;
        if (pRight)
            delete pRight;

        if (pWalk == NULL)
        {
            pWalk = CAnimManager::AddAnimation((RpClump *)m_pRwObject, m_motionAnimGroup, ANIM_STD_WALK);
            pWalk->SetBlendAmount(0.0f);
        }
        if (pRun == NULL)
        {
            pRun = CAnimManager::AddAnimation((RpClump *)m_pRwObject, m_motionAnimGroup, ANIM_STD_RUN);
            pRun->SetBlendAmount(0.0f);
        }

        if (pStartWalk && (!pStartWalk->IsFlagSet(ABA_FLAG_ISPLAYING) ||
                           pStartWalk->GetCurrentTime() + pStartWalk->GetTimeStep() >= pStartWalk->GetTotalTime()))
        {
            delete pStartWalk;
            pWalk->SetFlag(ABA_FLAG_ISPLAYING);
            pRun->SetFlag(ABA_FLAG_ISPLAYING);
            pStartWalk = NULL;
        }

        if (GetMoveState() == PEDMOVE_SPRINT)
        {
            if (pStartWalk)
                m_eMoveState = PEDMOVE_STILL;
        }

        if (pSprint && (GetMoveState() != PEDMOVE_SPRINT || GetPlayerData()->m_moveBlendRatio < 0.4f))
        {
            if (pSprint->GetBlendAmount() == 0.0f)
            {
                pSprint->SetBlendDelta(-1000.0f);
                pSprint->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
            }
            else if (pSprint->GetBlendDelta() < 0.0f && pSprint->GetBlendAmount() < 0.8f)
            {
                if (GetPlayerData()->m_moveBlendRatio < 1.0f)
                {
                    pSprint->SetBlendDelta(-8.0f);
                    pRun->SetBlendDelta(8.0f);
                }
            }
            else if (GetPlayerData()->m_moveBlendRatio < 0.4f)
            {
                if (pSprint->GetCurrentTime() / pSprint->GetTotalTime() < 0.5)
                {
                    pRunStop1 = CAnimManager::AddAnimation((RpClump *)m_pRwObject, ANIM_STD_PED, ANIM_STD_RUNSTOP1);
                    pRunStop1->SetBlendAmount(1.0f);
                    pRunStop1->SetDeleteCallback(RestoreHeadingRateCB, this);
                }
                else
                {
                    pRunStop2 = CAnimManager::AddAnimation((RpClump *)m_pRwObject, ANIM_STD_PED, ANIM_STD_RUNSTOP2);
                    pRunStop2->SetBlendAmount(1.0f);
                    pRunStop2->SetDeleteCallback(RestoreHeadingRateCB, this);
                }
                SetHeadingRate(0.0f);
                pSprint->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
                pSprint->SetBlendDelta(-1000.0f);
                pWalk->ClearFlag(ABA_FLAG_ISPLAYING);
                pRun->ClearFlag(ABA_FLAG_ISPLAYING);
                pWalk->SetBlendAmount(0.0f);
                pRun->SetBlendAmount(0.0f);
                pWalk->SetBlendDelta(0.0f);
                pRun->SetBlendDelta(0.0f);
            }
            else if (pSprint->GetBlendDelta() >= 0.0f)
            {
                pSprint->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
                pSprint->SetBlendDelta(-1.0f);
                pRun->SetBlendDelta(1.0f);
            }

            if (GetPlayerData()->m_moveBlendRatio > 1.0f)
                m_eMoveState = PEDMOVE_RUN;
            else
                m_eMoveState = PEDMOVE_WALK;
        }
        else if (pStartWalk)
        {
            pWalk->ClearFlag(ABA_FLAG_ISPLAYING);
            pRun->ClearFlag(ABA_FLAG_ISPLAYING);
            pWalk->SetBlendAmount(0.0f);
            pRun->SetBlendAmount(0.0f);
        }
        else if (GetMoveState() == PEDMOVE_SPRINT)
        {
            if (!pSprint)
            {
                if (pRun->GetBlendAmount() < 1.0f)
                {
                    if (pWalk->GetBlendAmount() == 0.0f && pRun->GetBlendAmount() == 0.0f)
                        pWalk->SetBlendAmount(1.0f);

                    if (pRun->GetBlendDelta() <= 0.0f)
                        pRun =
                            CAnimManager::BlendAnimation((RpClump *)m_pRwObject, m_motionAnimGroup, ANIM_STD_RUN, 4.0f);

                    GetPlayerData()->m_moveBlendRatio = 1.0f + pRun->GetBlendDelta();
                }
                else
                {
                    pSprint =
                        CAnimManager::BlendAnimation((RpClump *)m_pRwObject, m_motionAnimGroup, ANIM_STD_RUNFAST, 2.0f);
                }
            }
            else if (pSprint->GetBlendDelta() < 0.0f)
            {
                pSprint->SetBlendDelta(2.0f);
                pRun->SetBlendDelta(-2.0f);
            }

            if (pSprint)
                CStats::UpdateStatsWhenSprinting();
        }
        else if (GetPlayerData()->m_moveBlendRatio < 1.0f)
        {
            pWalk->SetBlendAmount(1.0f);
            pRun->SetBlendAmount(0.0f);
            pWalk->SetBlendDelta(0.0f);
            pRun->SetBlendDelta(0.0f);
            m_eMoveState = PEDMOVE_WALK;
        }
        else if (GetPlayerData()->m_moveBlendRatio < 2.0f)
        {
            pWalk->SetBlendAmount(2.0f - GetPlayerData()->m_moveBlendRatio);
            pRun->SetBlendAmount(GetPlayerData()->m_moveBlendRatio - 1.0f);
            pWalk->SetBlendDelta(0.0f);
            pRun->SetBlendDelta(0.0f);
            m_eMoveState = PEDMOVE_RUN;
        }
        else
        {
            pWalk->SetBlendAmount(0.0f);
            pRun->SetBlendAmount(1.0f);
            pWalk->SetBlendDelta(0.0f);
            pRun->SetBlendDelta(0.0f);
            m_eMoveState = PEDMOVE_RUN;
            CStats::UpdateStatsWhenRunning();
        }
    }

    if (GetPlayerData()->m_bAdrenaline)
    {
        if (CTimer::GetTimeInMilliseconds() > GetPlayerData()->m_AdrenalineEndTime &&
            !CCheat::IsCheatActive(CCheat::ADRENALINE_CHEAT))
        {
            GetPlayerData()->m_bAdrenaline = false;
            CTimer::ms_fTimeScale = 1.0f;
            if (pStartWalk)
                pStartWalk->SetSpeed(1.0f);
            if (pWalk)
                pWalk->SetSpeed(1.0f);
            if (pRun)
                pRun->SetSpeed(1.0f);
            if (pSprint)
                pSprint->SetSpeed(1.0f);
        }
        else
        {
            CTimer::ms_fTimeScale = 1.0f / 3.0f;
            if (pStartWalk)
                pStartWalk->SetSpeed(2.0f);
            if (pWalk)
                pWalk->SetSpeed(2.0f);
            if (pRun)
                pRun->SetSpeed(2.0f);
            if (pSprint)
                pSprint->SetSpeed(2.0f);
        }
    }

    if (pSprint)
    {
        if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_FIXED)
            pSprint->SetSpeed(0.7f);
        else
            pSprint->SetSpeed(CMaths::Max(1.0f, GetButtonSprintResults(SPRINT_ON_FOOT)));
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

    // tests the flag twice, the second time negated (lines 1754-1756, an && on each); dead as written. FAKEMATCH (#2625):
    // Android tests `m_nFlags & WEAPONINFO_AIMWITHARM` both times, and libGTASA's rows agree (no WeaponInfo.h row), but
    // PC's shr/test needs a bool, and that form tests the dword
    if (GetPedIntelligence()->GetTaskJetPack() && m_nCurrentWeapon == slot &&
        CWeaponInfo::GetWeaponInfo(playersWeapon, GetWeaponSkill(playersWeapon))->IsWeaponFlagSet(WEAPONINFO_AIMWITHARM) &&
        !CWeaponInfo::GetWeaponInfo(playersWeapon, GetWeaponSkill(playersWeapon))->IsWeaponFlagSet(WEAPONINFO_AIMWITHARM))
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
    switch (GetWeapon()->GetWeaponType())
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

// FAKEMATCH (#2356): motionGroup is set at the top and the sum sits under a second, always-true bMotionHasFatAnims
// test. Written as Android does, the call's result is forwarded into the sum and a call always sorts first in an add
// (major rank 803 against the sub's 102), so it becomes the lea's base (`[eax + edi - 36h]`). The repeated test keeps
// the result a symbol, and two symbols sort by number: nGroupChoice comes first only when motionGroup is used before it.
void CPlayerPed::ProcessAnimGroups()
{
    AssocGroupId nGroupChoice;
    AssocGroupId requiredMotionGroup = m_motionAnimGroup;
    bool bMotionHasFatAnims = true;
    int32 motionGroup = 0;

    if ((!(GetPlayerData()->m_fFPSMoveHeading > -(50.0f * PI / 180.0f)) ||
         !(GetPlayerData()->m_fFPSMoveHeading < 50.0f * PI / 180.0f)) &&
        TheCamera.Cams[TheCamera.ActiveCam].Using3rdPersonMouseCam() && CanStrafeOrMouseControl())
    {
        nGroupChoice = requiredMotionGroup;
    }
    else
    {
        int32 weaponType = WEAPONTYPE_UNARMED;
        if (m_pWeaponClump)
        {
            CClumpModelInfo *pModelInfo = CVisibilityPlugins::GetClumpModelInfo(m_pWeaponClump);
            if (pModelInfo && pModelInfo->GetModelType() == MI_TYPE_WEAPON)
                weaponType = ((CWeaponModelInfo *)pModelInfo)->GetWeaponInfo();
        }

        if (weaponType == WEAPONTYPE_ROCKETLAUNCHER || weaponType == WEAPONTYPE_ROCKETLAUNCHER_HS)
        {
            nGroupChoice = ANIM_PLAYER_ROCKET_PED;
        }
        else if (GetPedIntelligence()->GetTaskJetPack())
        {
            requiredMotionGroup = ANIM_PLAYER_JETPACK_PED;
            bMotionHasFatAnims = false;
        }
        else if (weaponType == WEAPONTYPE_BASEBALLBAT || weaponType == WEAPONTYPE_SHOVEL ||
                 weaponType == WEAPONTYPE_POOL_CUE)
        {
            nGroupChoice = ANIM_PLAYER_BBBAT_PED;
        }
        else if (weaponType == WEAPONTYPE_CHAINSAW || weaponType == WEAPONTYPE_FLAMETHROWER ||
                 weaponType == WEAPONTYPE_MINIGUN)
        {
            nGroupChoice = ANIM_PLAYER_CHAINSAW_PED;
        }
        else if (weaponType == WEAPONTYPE_M4 || weaponType == WEAPONTYPE_AK47 ||
                 weaponType == WEAPONTYPE_SPAS12_SHOTGUN || weaponType == WEAPONTYPE_SHOTGUN ||
                 weaponType == WEAPONTYPE_SNIPERRIFLE || weaponType == WEAPONTYPE_COUNTRYRIFLE)
        {
            nGroupChoice = ANIM_PLAYER_2ARMED_PED;
        }
        else if (GetPlayerData()->m_pClothes->GetIsWearingBalaclava())
        {
            requiredMotionGroup = ANIM_PLAYER_SNEAK_PED;
            bMotionHasFatAnims = false;
        }
        else
            nGroupChoice = ANIM_PLAYER_PED;
    }

    if (bMotionHasFatAnims)
    {
        if (nGroupChoice == ANIM_PLAYER_PED && GetPedType() == PEDTYPE_PLAYER2 &&
            ((CPedModelInfo *)CModelInfo::GetModelInfo(GetModelIndex()))->GetMotionAnimGroup() != ANIM_PLAYER_PED)
        {
            requiredMotionGroup = ((CPedModelInfo *)CModelInfo::GetModelInfo(GetModelIndex()))->GetMotionAnimGroup();
        }
        else
        {
            motionGroup = CClothes::GetDefaultPlayerMotionGroup();
            if (bMotionHasFatAnims)
                requiredMotionGroup = (AssocGroupId)(motionGroup + nGroupChoice - ANIM_PLAYER_PED);
        }
    }

    if (m_motionAnimGroup != requiredMotionGroup)
    {
        m_motionAnimGroup = requiredMotionGroup;
        ReApplyMoveAnims();
    }

    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(GetWeapon()->GetWeaponType(), GetWeaponSkill());
    bool bRemoveStdMeleeCombo = false;
    bool bRemoveExtraMeleeCombo = false;
    AssocGroupId nAnimGrp = ANIM_STD_PED;

    if (pWeaponInfo->GetWeaponFireType() == FIRETYPE_MELEE && !m_nPedFlags.bInVehicle)
    {
        if (pWeaponInfo->GetMeleeCombo() != MCOMBO_UNARMED_1)
        {
            nAnimGrp = CTaskSimpleFight::m_aComboData[pWeaponInfo->GetMeleeCombo() - MCOMBO_UNARMED_1].nAnimGroup;
            if (nAnimGrp != GetPlayerData()->m_MeleeWeaponAnimReferenced)
            {
                if (GetPlayerData()->m_MeleeWeaponAnimReferenced != ANIM_STD_PED)
                    bRemoveStdMeleeCombo = true;

                CAnimBlock *pAnimBlock = CAnimManager::GetAnimBlendAssoc(nAnimGrp)->GetAnimBlock();
                if (pAnimBlock == NULL)
                    pAnimBlock = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(nAnimGrp));

                int32 blockIndex = pAnimBlock - CAnimManager::ms_aAnimBlocks;
                if (pAnimBlock->m_loaded != true)
                    CStreaming::RequestAnimations(blockIndex, STREAMING_KEEP_IN_MEMORY);
                else if (GetPlayerData()->m_MeleeWeaponAnimReferenced == ANIM_STD_PED)
                {
                    CAnimManager::AddAnimBlockRef(blockIndex);
                    GetPlayerData()->m_MeleeWeaponAnimReferenced = nAnimGrp;
                }
            }
        }
        else if (GetPlayerData()->m_MeleeWeaponAnimReferenced != ANIM_STD_PED)
            bRemoveStdMeleeCombo = true;

        if (m_nExtraMeleeCombo != MCOMBO_UNARMED_1)
        {
            nAnimGrp = CTaskSimpleFight::m_aComboData[m_nExtraMeleeCombo - MCOMBO_UNARMED_1].nAnimGroup;
            if (nAnimGrp != GetPlayerData()->m_MeleeWeaponAnimReferencedExtra)
            {
                if (GetPlayerData()->m_MeleeWeaponAnimReferencedExtra != ANIM_STD_PED)
                    bRemoveExtraMeleeCombo = true;

                CAnimBlock *pAnimBlock = CAnimManager::GetAnimBlendAssoc(nAnimGrp)->GetAnimBlock();
                if (pAnimBlock == NULL)
                    pAnimBlock = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(nAnimGrp));

                int32 blockIndex = pAnimBlock - CAnimManager::ms_aAnimBlocks;
                if (pAnimBlock->m_loaded != true)
                    CStreaming::RequestAnimations(blockIndex, STREAMING_KEEP_IN_MEMORY);
                else if (GetPlayerData()->m_MeleeWeaponAnimReferencedExtra == ANIM_STD_PED)
                {
                    CAnimManager::AddAnimBlockRef(blockIndex);
                    GetPlayerData()->m_MeleeWeaponAnimReferencedExtra = nAnimGrp;
                }
            }
        }
        else if (GetPlayerData()->m_MeleeWeaponAnimReferencedExtra != ANIM_STD_PED)
            bRemoveExtraMeleeCombo = true;
    }
    else
    {
        bRemoveStdMeleeCombo = true;
        bRemoveExtraMeleeCombo = true;
    }

    if (bRemoveStdMeleeCombo && GetPlayerData()->m_MeleeWeaponAnimReferenced)
    {
        CAnimBlock *pAnimBlock =
            CAnimManager::GetAnimBlendAssoc(GetPlayerData()->m_MeleeWeaponAnimReferenced)->GetAnimBlock();
        int32 blockIndex = pAnimBlock - CAnimManager::ms_aAnimBlocks;
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        GetPlayerData()->m_MeleeWeaponAnimReferenced = ANIM_STD_PED;
    }

    if (bRemoveExtraMeleeCombo && GetPlayerData()->m_MeleeWeaponAnimReferencedExtra)
    {
        CAnimBlock *pAnimBlock =
            CAnimManager::GetAnimBlendAssoc(GetPlayerData()->m_MeleeWeaponAnimReferencedExtra)->GetAnimBlock();
        int32 blockIndex = pAnimBlock - CAnimManager::ms_aAnimBlocks;
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        GetPlayerData()->m_MeleeWeaponAnimReferencedExtra = ANIM_STD_PED;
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
    eWeaponType weaponType = GetWeapon()->GetWeaponType();
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(weaponType, GetWeaponSkill());
    float fScopeSizeMult = 0.5f / pWeaponInfo->GetAccuracy();

    if (pWeaponInfo->GetWeaponFireType() == FIRETYPE_MELEE)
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

    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(GetWeapon()->GetWeaponType(), GetWeaponSkill());
    GetWeapon()->m_nAmmoInClip = MIN(GetWeapon()->m_nAmmoTotal, (int32)pWeaponInfo->GetWeaponAmmo());

    if (!pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_CANAIM))
        ClearWeaponTarget();

    // IsWeaponFlagSet as Android's TaskPlayer.cpp writes it: Android's `!(m_nFlags & ...)` here swaps two registers above
    if (!pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_ONLYFREEAIM))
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

bool CPlayerPed::MovementDisabledBecauseOfTargeting()
{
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
    // FAKEMATCH (#2625): Android tests `m_nFlags & WEAPONINFO_AIMWITHARM` here, and libGTASA's rows agree (no WeaponInfo.h
    // row), but PC's shr/test needs a bool, and that form tests the dword
    if (!CWeaponInfo::GetWeaponInfo(pWeapon->GetWeaponType(), GetWeaponSkill(pWeapon->GetWeaponType()))
             ->IsWeaponFlagSet(WEAPONINFO_AIMWITHARM))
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

void CPlayerPed::MakePlayerGroupDisappear()
{
    for (Int32 Member = 0; Member < 7; Member++)
    {
        CPed *pPed = CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->GetMember(Member);
        if (pPed && pPed->GetCharCreatedBy() != MISSION_CHAR)
        {
            pPed->SetIsVisible(false);
            pPed->SetUsesCollision(false);
            abTempNeverLeavesGroup[Member] = pPed->m_nPedFlags.bNeverLeavesGroup;
            pPed->m_nPedFlags.bNeverLeavesGroup = true;
        }
    }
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

float CPlayerPed::ControlButtonSprint(eSprintType nSprintType)
{
    if (GetPlayerData() == NULL)
        return 0.0f;

    CPad *pPad = GetPadFromPlayer();
    bool bCanSprint = false;

    if (!GetPlayerData()->m_bPlayerSprintDisabled &&
        (GetPlayerData()->m_fSprintControlCounter > 0.0f || GetPlayerData()->m_fSprintEnergy > 0.0f))
        bCanSprint = true;

    if (pPad->SprintJustDown() && bCanSprint)
    {
        GetPlayerData()->m_fSprintControlCounter =
            CMaths::Min(PLAYER_SPRINT_SET[nSprintType].fMaxLimit,
                        GetPlayerData()->m_fSprintControlCounter + PLAYER_SPRINT_SET[nSprintType].fTapAdd);
    }
    else if (pPad->GetSprint() && bCanSprint)
    {
        GetPlayerData()->m_fSprintControlCounter = MAX(
            1.0f,
            GetPlayerData()->m_fSprintControlCounter - PLAYER_SPRINT_SET[nSprintType].fHoldSub * CTimer::GetTimeStep());
    }
    else if (GetPlayerData()->m_fSprintControlCounter > 0.0f)
    {
        GetPlayerData()->m_fSprintControlCounter =
            MAX(0.0f, GetPlayerData()->m_fSprintControlCounter -
                          PLAYER_SPRINT_SET[nSprintType].fReleaseSub * CTimer::GetTimeStep());
    }

    float fSprintMult = 0.0f;
    float fUseEnergyMult = 1.0f;

    if (GetPlayerData()->m_fSprintControlCounter > PLAYER_SPRINT_SET[nSprintType].fThreshhold)
    {
        fSprintMult = GetPlayerData()->m_fSprintControlCounter / PLAYER_SPRINT_SET[nSprintType].fThreshhold;
        fUseEnergyMult = PLAYER_SPRINT_SET[nSprintType].fEnergyRateBashing;
    }
    else if (GetPlayerData()->m_fSprintControlCounter > 0.0f && bCanSprint)
    {
        fSprintMult = 1.0f;
        fUseEnergyMult = PLAYER_SPRINT_SET[nSprintType].fEnergyRateStd;
    }

    if (fSprintMult > 0.0f)
    {
        if (HandleSprintEnergy(true, fUseEnergyMult))
            return 1.0f + PLAYER_SPRINT_SET[nSprintType].fResultMult * CMaths::Max(0.0f, fSprintMult - 1.0f);
        GetPlayerData()->m_fSprintControlCounter = 0.0f;
    }
    return 0.0f;
}

float CPlayerPed::GetButtonSprintResults(eSprintType nSprintType)
{
    if (GetPlayerData()->m_fSprintControlCounter > PLAYER_SPRINT_THRESHOLD)
        return 1.0f + PLAYER_SPRINT_SET[nSprintType].fResultMult *
                          CMaths::Max(0.0f, GetPlayerData()->m_fSprintControlCounter / PLAYER_SPRINT_THRESHOLD - 1.0f);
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
            GetPlayerData()->m_fBreath = CMaths::Max(0.0f, GetPlayerData()->m_fBreath - ts);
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

        pTargetEnt = GetWeaponLockOnTarget();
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

// FAKEMATCH (#2887): nullsub_409 is written as a free function with IDA's placeholder name: nothing in the exe says
// whose it is, or that it belongs in this file beyond its address.
void nullsub_409()
{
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
    if (pHitEntity != pPed2)
        return true;
    return false;
}

float CPlayerPed::FindTargetPriority(CEntity *pTarget)
{
    float fPriority = 0.1f;

    switch (pTarget->GetType())
    {
    case ENTITY_TYPE_PED:
    {
        CPed *pPed = (CPed *)pTarget;
        if (pPed->GetCharCreatedBy() == MISSION_CHAR)
            fPriority = 0.25f;
        if (pPed->GetPedType() == PEDTYPE_GANG2)
            fPriority = 0.06f;
        if (CPedGroups::AreInSameGroup(this, pPed))
            fPriority = 0.05f;
        if (pPed->GetPedIntelligence()->FindTaskActiveByType(1000) ||
            pPed->GetPedIntelligence()->FindTaskActiveByType(1101))
            fPriority = 0.8f;
        if (pPed->m_nPedFlags.bThisPedIsATargetPriority)
            fPriority = 1.0f;
        break;
    }
    case ENTITY_TYPE_VEHICLE:
        // Android's is 0.03f
        fPriority = 0.1f;
        break;
    case ENTITY_TYPE_OBJECT:
    {
        CObject *pObject = (CObject *)pTarget;
        if (pObject->ObjectCreatedBy != MISSION_OBJECT && pObject->ObjectCreatedBy != 6)
            fPriority = 0.0f;
        break;
    }
    }
    return fPriority;
}

void CPlayerPed::Compute3rdPersonMouseTarget(bool bUseCrosshair)
{
    CPed *pTarget = NULL;

    if (CCamera::m_bUseMouse3rdPerson)
    {
        const float fRange =
            CWeaponInfo::GetWeaponInfo(GetWeapon()->GetWeaponType(), GetWeaponSkill())->GetTargetRange();
        CVector vecGunMuzzle = GetPosition();
        CVector vecSource;
        CVector vecTarget;

        if (bUseCrosshair)
        {
            TheCamera.Find3rdPersonCamTargetVector(fRange, vecGunMuzzle, vecSource, vecTarget);
        }
        else
        {
            vecSource = TheCamera.Cams[TheCamera.ActiveCam].Source;
            vecTarget = TheCamera.Cams[TheCamera.ActiveCam].Front;

            CVector vecSourceOffset = vecSource - vecGunMuzzle;
            if (DotProduct(vecSourceOffset, vecTarget) < 0.0f)
                vecSource -= vecTarget * DotProduct(vecSourceOffset, vecTarget);

            vecTarget *= fRange;
            vecTarget += vecSource;
        }

        {
            CColPoint colPoint;
            CEntity *pHitEntity = NULL;
            CWorld::pIgnoreEntity = this;
            CWorld::bIncludeBikers = true;
            if (CWorld::ProcessLineOfSight(vecSource, vecTarget, colPoint, pHitEntity, false, false, true, false, false,
                                           false, false, false))
            {
                CPed *pHitPed = (CPed *)pHitEntity;
                if (pHitEntity != this && pHitPed->IsAlive())
                    pTarget = pHitPed;
            }
            CWorld::ResetLineTestOptions();
        }
    }

    if (pTarget)
    {
        if (pTarget != m_pMouseLockOnRecruitPed)
        {
            if (m_pMouseLockOnRecruitPed)
                m_pMouseLockOnRecruitPed->CleanUpOldReference((CEntity **)&m_pMouseLockOnRecruitPed);
            m_pMouseLockOnRecruitPed = pTarget;
            pTarget->RegisterReference((CEntity **)&m_pMouseLockOnRecruitPed);
        }
        m_iMouseLockOnRecruitTimer = CTimer::GetTimeInMilliseconds() + 1000;

        if (CWeaponInfo::GetWeaponInfo(GetWeapon()->GetWeaponType(), WEAPONSKILL_STD)->GetWeaponFireType() !=
                FIRETYPE_MELEE &&
            (CWeaponInfo::GetWeaponInfo(GetWeapon()->GetWeaponType(), GetWeaponSkill())->m_nFlags &
             WEAPONINFO_CANAIM) &&
            pTarget->GetPedIntelligence()->IsInSeeingRange(GetPosition()))
        {
            CTask *task = pTarget->GetPedIntelligence()->GetTaskEventResponse();
            if (task == NULL || task->GetTaskType() != CTaskTypes::TASK_COMPLEX_REACT_TO_GUN_AIMED_AT)
            {
                if (GetWeapon()->GetWeaponType() != WEAPONTYPE_PISTOL_SILENCED)
                    Say(CONTEXT_GLOBAL_PULL_GUN, 0, 1.0f, false, false, false);

                CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(pTarget);
                if (pPedGroup)
                {
                    if (!CPedGroups::AreInSameGroup(pTarget, this))
                    {
                        CEventGroupEvent groupEvent(pTarget, new CEventGunAimedAt(this));
                        pPedGroup->GetGroupIntelligence()->AddEvent(groupEvent);
                    }
                }
                else
                {
                    CEventGunAimedAt event(this);
                    pTarget->GetPedIntelligence()->AddEvent(event, false);
                }
            }
        }
    }
    else if (m_pMouseLockOnRecruitPed && m_iMouseLockOnRecruitTimer < CTimer::GetTimeInMilliseconds())
    {
        m_pMouseLockOnRecruitPed = NULL;
    }
}

void CPlayerPed::DrawTriangleForMouseRecruitPed() const
{
    if (m_pMouseLockOnRecruitPed == NULL)
        return;

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTION, (void *)rwALPHATESTFUNCTIONALWAYS);

    UInt8 Red, Green, Blue;
    float targetHealth = m_pMouseLockOnRecruitPed->m_nHealth / m_pMouseLockOnRecruitPed->m_nMaxHealth;
    if (targetHealth > 1.0f)
        targetHealth = 1.0f;
    if (targetHealth > 0.0f)
    {
        Red = targetHealth * 0.0f + (1.0f - targetHealth) * 255.0f;
        Green = targetHealth * 255.0f + (1.0f - targetHealth) * 0.0f;
        Blue = targetHealth * 0.0f + (1.0f - targetHealth) * 0.0f;
    }
    else
        Red = Green = Blue = 0;
    UInt8 Alpha = 255;

    const float minScale = 0.175f;
    const float maxScale = 1.0f;
    const float distance = (m_pMouseLockOnRecruitPed->GetPosition() - GetPosition()).Magnitude();
    const float minDistance = 10.0f;
    const float beta = 0.02f;
    const float scale =
        minScale + CMaths::Min(1.0f, beta * CMaths::Max(distance - minDistance, 0.0f)) * (maxScale - minScale);

    CVector right = TheCamera.GetRight();
    right *= scale;
    CVector up(0.0f, 0.0f, 1.0f);
    up *= scale;

    CVector pos;
    CVector pos0, pos1, pos2;
    if (m_pMouseLockOnRecruitPed->GetPedType() == PEDTYPE_GANG1)
    {
        pos = m_pMouseLockOnRecruitPed->GetPosition() + CVector(0.0f, 0.0f, 1.0f);
        pos0 = pos;
        pos1 = pos - right;
        pos1 += up;
        pos2 = pos + right;
        pos2 += up;
    }
    else
    {
        pos = m_pMouseLockOnRecruitPed->GetPosition() + CVector(0.0f, 0.0f, 1.0f);
        pos0 = pos + up;
        pos1 = pos + right;
        pos2 = pos - right;
    }

    CVector ptToCam = TheCamera.GetPosition() - pos0;
    ptToCam.Normalise();
    pos0 += ptToCam;
    ptToCam = TheCamera.GetPosition() - pos1;
    ptToCam.Normalise();
    pos1 += ptToCam;
    ptToCam = TheCamera.GetPosition() - pos2;
    ptToCam.Normalise();
    pos2 += ptToCam;

    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[0], pos0.x, pos0.y, pos0.z);
    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[0], Red, Green, Blue, Alpha);
    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[1], pos1.x, pos1.y, pos1.z);
    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[1], Red, Green, Blue, 0);
    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[2], pos2.x, pos2.y, pos2.z);
    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[2], Red, Green, Blue, 0);

    TempBufferRenderIndexList[0] = 0;
    TempBufferRenderIndexList[1] = 1;
    TempBufferRenderIndexList[2] = 2;

    if (RwIm3DTransform(TempVertexBuffer.m_3d, 3, NULL, rwIM3D_VERTEXXYZ | rwIM3D_VERTEXRGBA))
    {
        RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, TempBufferRenderIndexList, 3);
        RwIm3DEnd();
    }

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTION, (void *)rwALPHATESTFUNCTIONGREATER);
}

bool CPlayerPed::DoesTargetHaveToBeBroken(CEntity *pTargetEnt, CWeapon *pWeapon)
{
    if (!pTargetEnt->m_nFlags.bIsVisible)
        return true;

    float fRangeMult = CWeapon::TargetWeaponRangeMultiplier(pTargetEnt, this);
    float fLength = (pTargetEnt->GetPosition() - GetPosition()).Magnitude();
    if (fLength >
        fRangeMult * CWeaponInfo::GetWeaponInfo(pWeapon->GetWeaponType(), GetWeaponSkill(pWeapon->GetWeaponType()))
                         ->GetTargetRange())
        return true;

    if (pWeapon->GetWeaponType() == WEAPONTYPE_SPRAYCAN && pTargetEnt->GetIsTypeBuilding() &&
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
    if (fPedDistance <= fWeaponRange)
    {
        if (!DoesTargetHaveToBeBroken(pTarget, GetWeapon()))
        {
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

            fTestTargetValue *= FindTargetPriority(pTarget);

            if (fTestTargetValue > *pOldTargetValue)
            {
                if (!LOSBlockedBetweenPeds(this, pTarget))
                {
                    *ppOldTarget = pTarget;
                    *pOldTargetValue = fTestTargetValue;
                }
            }
        }
    }
}

void CPlayerPed::EvaluateNeighbouringTarget(CEntity *pTarget, CEntity **ppOldTarget, float *pOldTargetValue,
                                            float fWeaponRange, float OrientationToTarget, bool bDirection)
{
    float fPedDistance, TestTargetValue;
    float OrientationToPed, OrientationDiff;

    fPedDistance = (pTarget->GetPosition() - GetPosition()).Magnitude();
    if (fPedDistance <= fWeaponRange)
    {
        if (!DoesTargetHaveToBeBroken(pTarget, GetWeapon()))
        {

            OrientationToPed = CGeneral::GetATanOfXY(pTarget->GetPosition().x - TheCamera.GetPosition().x,
                                                     pTarget->GetPosition().y - TheCamera.GetPosition().y);
            OrientationDiff = OrientationToPed - OrientationToTarget;
            while (OrientationDiff > PI)
                OrientationDiff -= TWOPI;
            while (OrientationDiff < -PI)
                OrientationDiff += TWOPI;

            if (ABS(OrientationDiff) < 50.0f * PI / 180.0f)
            {
                if (bDirection)
                {
                    if (OrientationDiff <= 0.0f)
                        TestTargetValue = -100000.0f;
                    else
                        TestTargetValue = -ABS(OrientationDiff);
                }
                else
                {
                    if (OrientationDiff >= 0.0f)
                        TestTargetValue = -100000.0f;
                    else
                        TestTargetValue = -ABS(OrientationDiff);
                }

                if (TestTargetValue > *pOldTargetValue)
                {
                    *ppOldTarget = pTarget;
                    *pOldTargetValue = TestTargetValue;
                }
            }
        }
    }
}

void CPlayerPed::KeepAreaAroundPlayerClear()
{
    CEntity **ppNearbyPeds = GetPedIntelligence()->GetNearbyPeds();
    const int N = CEntityScanner::MAX_NUM_ENTITIES;
    int i;

    for (i = 0; i < N; i++)
    {
        CEntity *pNearbyEntity = ppNearbyPeds[i];
        if (pNearbyEntity)
        {
            CPed *pNearbyPed = (CPed *)pNearbyEntity;
            if (pNearbyPed->GetCharCreatedBy() == RANDOM_CHAR && !pNearbyPed->m_nPedFlags.bInVehicle &&
                pNearbyPed->IsAlive() && !CPedGroups::ms_groups[0].GetGroupMembership()->IsMember(pNearbyPed))
            {
                if (pNearbyPed->GetIsOnScreen() && !pNearbyPed->m_nPedFlags.bKeepTasksAfterCleanUp)
                {
                    bool bHasAddedEvent = false;

                    CTask *pTask =
                        pNearbyPed->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_COMPLEX_SMART_FLEE_ENTITY);
                    if (pTask)
                    {
                        CTaskComplexSmartFleeEntity *pTaskFlee = (CTaskComplexSmartFleeEntity *)pTask;
                        if (pTaskFlee->GetFleeEntity() == this)
                            bHasAddedEvent = true;
                    }

                    if (!bHasAddedEvent)
                    {
                        CEvent *pEvent =
                            pNearbyPed->GetPedIntelligence()->GetEventOfType(CEventTypes::EVENT_SCRIPT_COMMAND);
                        if (pEvent)
                        {
                            CEventScriptCommand *pEventScriptCommand = (CEventScriptCommand *)pEvent;
                            if (pEventScriptCommand->GetTask() && pEventScriptCommand->GetTask()->GetTaskType() ==
                                                                      CTaskTypes::TASK_COMPLEX_SMART_FLEE_ENTITY)
                                bHasAddedEvent = true;
                        }
                    }

                    if (!bHasAddedEvent)
                    {
                        const float fSafeDistance = 1000.0f;
                        const int iFleeTime = 100000;
                        CTaskComplexSmartFleeEntity *pTask =
                            new CTaskComplexSmartFleeEntity(this, false, fSafeDistance, iFleeTime,
                                                            CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod,
                                                            CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
                        pTask->SetMoveState(PEDMOVE_WALK);
                        CEventScriptCommand event(TASK_PRIMARY_PRIMARY, pTask, false);
                        pNearbyPed->GetPedIntelligence()->AddEvent(event, false);
                    }
                }
                else
                {
                    pNearbyPed->FlagToDestroyWhenNextProcessed();
                }
            }
        }
    }

    CEntity *ppResults[8];
    CVehicle *pVehicle;
    int16 Num;
    CVector vecDistance, vecPosition;

    if (m_nPedFlags.bInVehicle && m_pMyVehicle)
        vecPosition = m_pMyVehicle->GetPosition();
    else
        vecPosition = GetPosition();

    // the original copies the position into a temporary
    CWorld::FindObjectsInRange(CVector(GetPosition()), 15.0f, true, &Num, 6, ppResults, false, true, false, false,
                               false);

    for (i = 0; i < Num; i++)
    {
        pVehicle = (CVehicle *)ppResults[i];
        if (pVehicle->GetVehicleCreatedBy() != MISSION_VEHICLE && pVehicle->GetStatus() != STATUS_PLAYER &&
            pVehicle->GetStatus() != STATUS_PLAYER_DISABLED)
        {
            vecDistance = pVehicle->GetPosition() - vecPosition;
            if (vecDistance.MagnitudeSqr() > 25.0f)
            {
                // far enough away: let it wait
                pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_WAIT;
                pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 5000;
            }
            else if ((pVehicle->m_pMat->GetForward().x * (vecPosition.x - pVehicle->GetPosition().x)) +
                         (pVehicle->m_pMat->GetForward().y * (vecPosition.y - pVehicle->GetPosition().y)) >
                     0.0f)
            {
                // close and facing the player: back off
                pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_REVERSE;
                pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 2000;
            }
            else
            {
                // close with the player behind it: drive on
                pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_GOFORWARD;
                pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 2000;
            }
            CCarCtrl::PossiblyRemoveVehicle(pVehicle);
        }
    }
}

void CPlayerPed::MakeGroupRespondToPlayerTakingDamage(const CEventDamage &eventDamage)
{
    CPed *pCulprit = (CPed *)eventDamage.GetInflictor();
    if (pCulprit &&
        CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->CountMembersExcludingLeader() >= 1 &&
        CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].m_followLeader)
    {
        CPedGroupIntelligence *pGroupIntelligence =
            CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupIntelligence();
        CEventGroupEvent groupEvent(this, eventDamage.Clone());
        pGroupIntelligence->AddEvent(groupEvent);
    }
}

void CPlayerPed::TellGroupToStartFollowingPlayer(bool bFollow, bool bPlaySound, bool bChangeFollowEvenWhenEmpty)
{
    if (GetPlayerData()->m_GroupAlwaysFollow && !bFollow)
        return;
    if (GetPlayerData()->m_GroupNeverFollow && bFollow)
        return;

    if (!bChangeFollowEvenWhenEmpty &&
        CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->CountMembersExcludingLeader() == 0)
        return;

    CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].m_followLeader = bFollow;
    CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupIntelligence()->SetDefaultTaskAllocatorType(5);

    if (bFollow)
    {
        CEventPlayerCommandToGroupAttack event(NULL);
        event.ComputeResponseTaskType(&CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup]);
        if (event.WillRespond())
        {
            CEventPlayerCommandToGroupGather *pEvent = new CEventPlayerCommandToGroupGather(NULL);
            pEvent->SetResponseTaskType(event.GetResponseTaskType());
            CEventGroupEvent eventGroupEvent(this, pEvent);
            CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupIntelligence()->AddEvent(eventGroupEvent);
        }
    }

    if (bPlaySound)
    {
        int NumInGroup =
            CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->CountMembersExcludingLeader();
        if (NumInGroup > 0)
        {
            float FurthestDistance =
                CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].FindDistanceToFurthestMember();
            if (bFollow)
            {
                if (NumInGroup <= 1)
                {
                    if (FurthestDistance < 3.0f)
                        Say(156, 0, 1.0f, false, false, false);
                    else if (FurthestDistance < 10.0f)
                        Say(154, 0, 1.0f, false, false, false);
                    else
                        Say(152, 0, 1.0f, false, false, false);
                }
                else
                {
                    if (FurthestDistance < 3.0f)
                        Say(155, 0, 1.0f, false, false, false);
                    else if (FurthestDistance < 10.0f)
                        Say(153, 0, 1.0f, false, false, false);
                    else
                        Say(151, 0, 1.0f, false, false, false);
                }
            }
            else
            {
                if (NumInGroup <= 1)
                    Say(160, 0, 1.0f, false, false, false);
                else
                    Say(159, 0, 1.0f, false, false, false);
            }
        }
    }
}

void CPlayerPed::ProcessGroupBehaviour(CPad *pPad)
{
    CEntity *pTargetEnt = GetWeaponLockOnTarget();
    if (CCamera::m_bUseMouse3rdPerson && pTargetEnt == NULL)
        pTargetEnt = m_pMouseLockOnRecruitPed;

    if (FindPlayerVehicle(-1, false) == NULL)
    {
        if (pPad->GetGroupControlForward())
        {
            GetPlayerData()->m_DPadUpPressedInMilliseconds += CTimer::GetTimeElapsedInMillisecondsNonClipped();
            if (GetPlayerData()->m_DPadUpPressedInMilliseconds == 1200 && !GetPlayerData()->m_GroupStuffDisabled)
                DisbandPlayerGroup();
        }
        else
        {
            if (GetPlayerData()->m_DPadUpPressedInMilliseconds != 0 &&
                GetPlayerData()->m_DPadUpPressedInMilliseconds < 1200)
            {
                if (pTargetEnt && pTargetEnt->GetIsTypePed() &&
                    (((CPed *)pTargetEnt)->GetPedType() == PEDTYPE_GANG2 || CCheat::IsRecruitCheatActive()))
                {
                    if (!GetPlayerData()->m_GroupStuffDisabled)
                        MakeThisPedJoinOurGroup((CPed *)pTargetEnt);
                }
                else
                    TellGroupToStartFollowingPlayer(true, true, false);
            }
            GetPlayerData()->m_DPadUpPressedInMilliseconds = 0;
        }
    }

    if (GetPlayerData()->m_GroupStuffDisabled)
        return;

    if (FindPlayerVehicle(-1, false) == NULL)
    {
        if (pPad->GetGroupControlBack())
        {
            GetPlayerData()->m_DPadDownPressedInMilliseconds += CTimer::GetTimeElapsedInMillisecondsNonClipped();
            if (GetPlayerData()->m_DPadDownPressedInMilliseconds >= 1200)
                DisbandPlayerGroup();
        }
        else
        {
            if (GetPlayerData()->m_DPadDownPressedInMilliseconds != 0 &&
                GetPlayerData()->m_DPadDownPressedInMilliseconds < 1200)
            {
                if (pTargetEnt && pTargetEnt->GetIsTypePed() && ((CPed *)pTargetEnt)->GetPedType() == PEDTYPE_GANG2)
                    MakeThisPedJoinOurGroup((CPed *)pTargetEnt);
                else
                    TellGroupToStartFollowingPlayer(false, true, false);
            }
            GetPlayerData()->m_DPadDownPressedInMilliseconds = 0;
        }
    }

    if ((CTimer::m_FrameCounter & 31) == 6)
    {
        CPedPool &pool = CPools::GetPedPool();
        CPed *pPed;
        int32 i;

        for (i = pool.GetSize(); i--;)
        {
            if ((pPed = pool.GetSlot(i)) != NULL && pPed->GetPedType() == PEDTYPE_GANG2)
            {
                if (FindPlayerPed(-1)->GetPlayerWanted()->GetWantedLevel() > 0)
                    pPed->m_acquaintances.SetAsAcquaintance(ACQUAINTANCE_TYPE_PED_HATE,
                                                            CPedType::GetPedFlag(PEDTYPE_COP));
                else
                    pPed->m_acquaintances.ClearAsAcquaintance(ACQUAINTANCE_TYPE_PED_HATE,
                                                              CPedType::GetPedFlag(PEDTYPE_COP));
            }
        }
    }
}

void CPlayerPed::MakeThisPedJoinOurGroup(CPed *pCandidate)
{
    if (pCandidate->m_nPedFlags.bDruggedUp)
    {
        Say(82, 0, 1.0f, false, false, false);
        return;
    }

    CTask *pActiveTask =
        pCandidate->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT);
    if (pActiveTask)
        return;

    if ((pCandidate->GetPedType() == PEDTYPE_GANG2 || CCheat::IsRecruitCheatActive()) &&
        !CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->IsMember(pCandidate))
    {
        CAEPedSpeechAudioEntity::SetCJMood(-1, 10000, 1, -1, -1);
        Say(127, 0, 1.0f, true, false, false);

        Int32 NumThatCanJoin = CStats::FindMaxNumberOfGroupMembers();
        NumThatCanJoin = MIN(NumThatCanJoin, GetPlayerData()->m_nScriptLimitToGangSize);
        if (CStats::GetStatValue(181) == 1.0f || CStats::GetStatValue(181) == 2.0f)
            NumThatCanJoin = 0;

        if ((CCheat::IsRecruitCheatActive() &&
             CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->CountMembersExcludingLeader() <
                 7) ||
            (CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->CountMembersExcludingLeader() <
                 NumThatCanJoin &&
             CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->CountMembersExcludingLeader() <
                 NumThatCanJoin))
        {
            CPedGroup *pCandidatesGroup = CPedGroups::GetPedsGroup(pCandidate);
            if (pCandidatesGroup)
                pCandidatesGroup->GetGroupMembership()->RemoveMember(pCandidate);

            CEventScriptCommand event(
                TASK_PRIMARY_PRIMARY,
                new CTaskComplexBeInGroup(FindPlayerPed(-1)->GetPlayerData()->m_PlayerGroup, false), false);
            pCandidate->GetPedIntelligence()->AddEvent(event, false);

            CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->AddFollower(pCandidate);
            CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].Process();

            pCandidate->GiveWeaponWhenJoiningGang();

            CEventNewGangMember *pNewGangMemberEvent = new CEventNewGangMember(pCandidate);
            CEventGroupEvent groupEvent(this, pNewGangMemberEvent);
            CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupIntelligence()->AddEvent(groupEvent);

            pCandidate->m_nPedFlags.bDrownsInWater = false;

            CStats::IncrementStat(238, 1.0f);
            CStats::DisplayScriptStatUpdateMessage(true, 336, 1.0f);

            UInt32 Colour = (gaGangColoursR[1] << 24) | (gaGangColoursG[1] << 16) | (gaGangColoursB[1] << 8) | 255;
            Int32 Blip = CRadar::SetEntityBlip(BLIPTYPE_CHAR, CPools::GetPedPool().GetIndex(pCandidate), Colour,
                                               BLIPDISPLAY_BLIPONLY, (Char *)"CODEPLR");
            CRadar::ChangeBlipScale(Blip, 2);
            CRadar::ChangeBlipColour(Blip, Colour);
            CRadar::SetBlipFriendly(Blip, true);
            pCandidate->m_nPedFlags.bClearRadarBlipOnDeath = true;

            CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->SetMaxSeparation(
                CPedGroupMembership::ms_fPlayerGroupMaxSeparation);

            pCandidate->Say(126, 2500, 1.0f, true, false, false);
        }
        else
        {
            pCandidate->Say(125, 2500, 1.0f, true, false, false);
            CEventDontJoinPlayerGroup event(this);
            pCandidate->GetPedIntelligence()->AddEvent(event, false);
        }
    }
}

void CPlayerPed::ProcessWeaponSwitch(CPad *pPad)
{
    if (!CDarkel::FrenzyOnGoing() && m_pAttachToEntity == NULL && !GetPedIntelligence()->GetTaskJetPack())
    {
        if (GetWeaponLockOnTarget() == NULL && !GetPlayerData()->m_bFreeAiming &&
            !GetPlayerData()->m_bDontAllowWeaponChange && !GetPlayerData()->m_bInVehicleDontAllowWeaponChange)
        {
            if (pPad->CycleWeaponRightJustDown())
            {
                if (TheCamera.PlayerWeaponMode.Mode != CCam::MODE_M16_1STPERSON &&
                    TheCamera.PlayerWeaponMode.Mode != CCam::MODE_M16_1STPERSON_RUNABOUT &&
                    TheCamera.PlayerWeaponMode.Mode != CCam::MODE_SNIPER &&
                    TheCamera.PlayerWeaponMode.Mode != CCam::MODE_SNIPER_RUNABOUT &&
                    TheCamera.PlayerWeaponMode.Mode != CCam::MODE_ROCKETLAUNCHER &&
                    TheCamera.PlayerWeaponMode.Mode != CCam::MODE_ROCKETLAUNCHER_RUNABOUT &&
                    TheCamera.PlayerWeaponMode.Mode != CCam::MODE_ROCKETLAUNCHER_HS &&
                    TheCamera.PlayerWeaponMode.Mode != CCam::MODE_ROCKETLAUNCHER_RUNABOUT_HS &&
                    TheCamera.PlayerWeaponMode.Mode != CCam::MODE_CAMERA)
                {
                    GetPlayerData()->m_nChosenWeapon = m_nCurrentWeapon + 1;
                    while (true)
                    {
                        // past the last slot: back to the fists
                        if (GetPlayerData()->m_nChosenWeapon >= WEAPONSLOP_TYPE_DETONATOR + 1)
                        {
                            GetPlayerData()->m_nChosenWeapon = WEAPONSLOT_TYPE_UNARMED;
                            break;
                        }

                        if (m_WeaponSlots[GetPlayerData()->m_nChosenWeapon].m_eWeaponType != WEAPONTYPE_UNARMED &&
                            m_WeaponSlots[GetPlayerData()->m_nChosenWeapon].HasWeaponAmmoToBeUsed() &&
                            (!CGameLogic::IsCoopGameGoingOn() ||
                             m_WeaponSlots[GetPlayerData()->m_nChosenWeapon].CanBeUsedFor2Player()))
                            break;

                        GetPlayerData()->m_nChosenWeapon++;
                    }
                }
            }
            else if (pPad->CycleWeaponLeftJustDown())
            {
                if (TheCamera.PlayerWeaponMode.Mode != CCam::MODE_M16_1STPERSON &&
                    TheCamera.PlayerWeaponMode.Mode != CCam::MODE_SNIPER &&
                    TheCamera.PlayerWeaponMode.Mode != CCam::MODE_ROCKETLAUNCHER &&
                    TheCamera.PlayerWeaponMode.Mode != CCam::MODE_ROCKETLAUNCHER_HS &&
                    TheCamera.PlayerWeaponMode.Mode != CCam::MODE_CAMERA)
                {
                    GetPlayerData()->m_nChosenWeapon = m_nCurrentWeapon - 1;
                    while (true)
                    {
                        if (GetPlayerData()->m_nChosenWeapon < WEAPONSLOT_TYPE_UNARMED)
                            GetPlayerData()->m_nChosenWeapon = WEAPONSLOP_TYPE_DETONATOR;

                        if (GetPlayerData()->m_nChosenWeapon == WEAPONSLOT_TYPE_UNARMED)
                            break;

                        if (m_WeaponSlots[GetPlayerData()->m_nChosenWeapon].m_eWeaponType != WEAPONTYPE_UNARMED &&
                            m_WeaponSlots[GetPlayerData()->m_nChosenWeapon].HasWeaponAmmoToBeUsed() &&
                            (!CGameLogic::IsCoopGameGoingOn() ||
                             m_WeaponSlots[GetPlayerData()->m_nChosenWeapon].CanBeUsedFor2Player()))
                            break;

                        GetPlayerData()->m_nChosenWeapon--;
                    }
                }
            }
        }

        if (CWeaponInfo::GetWeaponInfo(GetWeapon()->GetWeaponType(), WEAPONSKILL_STD)->GetWeaponFireType() !=
                FIRETYPE_MELEE &&
            !(pPad->GetWeapon(this) && GetWeapon()->GetWeaponType() == WEAPONTYPE_MINIGUN) &&
            GetWeapon()->m_nAmmoTotal <= 0)
        {
            if (TheCamera.PlayerWeaponMode.Mode == CCam::MODE_M16_1STPERSON ||
                TheCamera.PlayerWeaponMode.Mode == CCam::MODE_SNIPER ||
                TheCamera.PlayerWeaponMode.Mode == CCam::MODE_ROCKETLAUNCHER ||
                TheCamera.PlayerWeaponMode.Mode == CCam::MODE_ROCKETLAUNCHER_HS)
                return;

            // out of ammo: pick another weapon, the slots below tried first
            if (GetWeapon()->GetWeaponType() == WEAPONTYPE_DETONATOR &&
                m_WeaponSlots[WEAPONSLOT_TYPE_THROWN].m_eWeaponType == WEAPONTYPE_REMOTE_SATCHEL_CHARGE)
                GetPlayerData()->m_nChosenWeapon = WEAPONSLOT_TYPE_THROWN;
            else
                GetPlayerData()->m_nChosenWeapon = m_nCurrentWeapon - 1;

            while (true)
            {
                if (GetPlayerData()->m_nChosenWeapon < 0)
                {
                    GetPlayerData()->m_nChosenWeapon = 0;
                    break;
                }
                if (GetPlayerData()->m_nChosenWeapon == WEAPONSLOT_TYPE_RIFLE &&
                    m_WeaponSlots[GetPlayerData()->m_nChosenWeapon].m_eWeaponType == WEAPONTYPE_BASEBALLBAT)
                    break;
                if (m_WeaponSlots[GetPlayerData()->m_nChosenWeapon].m_nAmmoTotal > 0 &&
                    GetPlayerData()->m_nChosenWeapon != WEAPONTYPE_MOLOTOV &&
                    GetPlayerData()->m_nChosenWeapon != WEAPONTYPE_TEARGAS &&
                    GetPlayerData()->m_nChosenWeapon != WEAPONTYPE_GRENADE)
                    break;
                GetPlayerData()->m_nChosenWeapon--;
            }
        }
    }

    if (GetPlayerData()->m_nChosenWeapon != m_nCurrentWeapon &&
        (GetPedIntelligence()->GetTaskUseGun() == NULL ||
         (!GetPedIntelligence()->GetTaskUseGun()->GetIsFiring() &&
          !GetPedIntelligence()->GetTaskUseGun()->GetIsReloading())))
    {
        RemoveWeaponAnims(m_nCurrentWeapon, -1000.0f);
        MakeChangesForNewWeapon(GetPlayerData()->m_nChosenWeapon);
    }
}

#ifdef NONMATCHING
// PC's own (Android's is the mobile one): the spray can's tag search, the walk stick turning the search, and the two cones.
// (asm27, 2026-11-16) With registers AND esp slots masked: 32 lines, and none is a statement difference. They are the five
// `false`s pushed from a zero register, the tag's square sum (x*x then z*z in the original, z*z then x*x here: asm9's
// numbering), and the last m_bDontAllowWeaponChange store after the pops. The latch's swapped slots don't show once
// slots are masked.
// (asm9, 2026-11-16) A dead `bool bDebug = false; if (bDebug) fBestAngle = vecDiff.y + vecDiff.z;` right after vecDiff's
// declaration fixes the tag's square sum (z is $820 there, x $24 and y $23; 20 -> 16 masked), and every other order of
// one to three member reads leaves 19-20. Not applied: the zero pushes and the latch pieces below are still open.
// (asm13, 2026-11-16) The latch tie through pool's lifetime: for pool to take fWeaponRange's slot and the offset
// fHeading's, pool would have to be live with fHeading and not with fWeaponRange, which their shared loop rules out.
// With asm9's dead read: pool declared at the top (66 masked) or ahead of the spray test (52), `nPoolSize` assigned
// apart from its declaration (16) and pool as a pointer (16).
// (asm10, 2026-11-16) Read with that dead read in place (16 masked). THE LATCH is a frame tie, not colouring: its two
// reloads already take the original's registers (the slot offset tv1617 ecx, pool edx); only their slots are swapped.
// frame-model.py's list has pool and tv1617 tied (4 bytes, 3 references), pool first, so pool takes fHeading's slot
// ([esp+18h]) and tv1617 fWeaponRange's ([esp+24h]); the original has them the other way round and reloads the offset
// first. By docs/symptoms/2026-11-15-1233-* the tie follows the split order of the first colouring's dropped ranges:
// pool is dropped at prio -176 and tv1617 at -182, so the original's tv1617 ranked higher. THE ZERO PUSHES: the zero
// (constant id 1, 53 references) is dropped in the first colouring, the five `false`s come out as immediates and
// pBestTag's NULL is a later tv0 piece (esi), so the piece the original has from its `xor esi, esi` through the call
// to the NULL is cut at FindObjectsInRange here. Tried (16-18 masked, none better): the counter and pBestTag set in the
// for's first clause, the NULL after `i = 0`, a dead flag block storing NULL into ppResults[0] ahead of the call or
// reading pBestTag after it, a bool local for the `false`s, `(CEntity *)false`, and dead blocks reading
// pool.GetSize() or pool.GetSlot(nPoolSize) at the ped loop's top, after the loop and ahead of the coop test.
// CURRENT (stalecom, 2026-11-15): 93 bytes, 20 masked instructions off (rank-drafts on 0233fa941), registers only: the
// code and its order are the original's. Rule: cl 13's register choice (scratch picker and colouring,
// docs/symptoms/2026-11-15-0912-cl-13-hands-out-scratch-registers-*). Two gaps are left. (1) FindObjectsInRange's five
// `false`s: the original zeroes esi just before the pushes and pushes them from it, a constant temporary (pBestTag's
// NULL then stays in esi); here they're `push 0` and esi is zeroed after the call. (2) The ped loop's latch reloads
// `pool` and the slot offset, split pieces that the colourer gives edx/ecx where the original has ecx/edx; no scratch
// pick touches them. Requirement: a form that keeps a zero in a register ahead of the pushes, and a colouring change
// for the latch's two pieces. Evidence: the pad's zero (ch25: pPad's NULL as an `else`) and the scratch turn (scratch13:
// Android's `GetMatrix().GetForward()`, #2612) are fixed with forms Android backs. Nothing backed or invented has been
// found for (1) or (2): probe stores, pBestTag's NULL in other places and an initialiser all fail (notes below).
// History, oldest first:
// (base note; 125 bytes then, 126 before #2612) All registers, slots and scheduling: the pad's `if`s compare the type
// with esi and push esi for GetPad(0),
// where this gives `test eax, eax` and `push eax`; FindObjectsInRange's five `false`s are pushed from esi, the zero that also
// starts pBestTag; the ped loop keeps the pool and the slot offset in each other's spill slots ([esp+24h]/[esp+18h]); the
// forward vector's copy and the CVector operator calls use other registers; and the last `m_bDontAllowWeaponChange = true`
// goes after the pops. The tag's MagnitudeSqr also squares x, z, y where this squares z, x, y (written out as y, z, x it
// matches). Tried: pPad and pBestTag declared in other places, a switch and GetPadFromPlayer for the pad, the pools'
// variables declared at the top, and the end as an early return or an else.
// Also tried (2026-11-11): parenthesis searches, valued-locals probes, the lock-on's range test inverted, and the end as
// one SetWeaponLockOnTarget or an early return (no change or worse)
// Also tried (2026-11-11, DEGTORAD sweep): each cone test as DEGTORAD(cone * 0.5f), DEGTORAD(cone / 2), DEGTORAD(cone) / 2
// and bracketed whole, in every pair: none better (the DEGTORAD forms add instructions).
// (ch14, 2026-11-13) The pad's zero isn't a reference short: a probe store of an integer zero (a file static) ahead of
// the type tests, inside the first one's branch or after them leaves `test eax, eax` / `push eax`, and is itself
// written as an immediate (or from eax in the branch), so no zero is kept in esi there at all, though pPad's NULL is
// in it. pPad set to NULL after the first or the second statement, or declared at the top and set where it is now,
// the type in a local passed to GetPad, and GetPad(0)'s index as a local give the same bytes. The ped loop's two
// spill slots aren't the frame's: frame-model.py's table has only `pool` and the slot offset's temporary swapped,
// one store and one load each, and they follow the scratch registers, which are one turn off (eax, ecx, edx for
// ecx, edx, eax) from the cone's copy of the forward vector to the range multiplier's call. So one difference ahead
// of the ped loop (the pad's zero or the tag search's) probably accounts for the loop's too
// (ch25, 2026-11-13) The pad's zero is found: pPad's NULL is an `else` after the two type tests, not its initialiser.
// The original keeps the function's zero in esi from the top down to GetPad(0)'s argument (cmp eax, esi; jne; push
// esi) and only then puts the pad in esi. With `CPad *pPad = NULL;` ahead of the tests the zero's last use is that
// copy, esi is pPad from there, and the test and the push fall back to eax; with the NULL assigned last the zero is
// still live at both. 47 differing instructions of a sequence diff to 45 (the pad's two were all of that hunk).
// The tag search's is the same picture and isn't found: the original zeroes esi ahead of FindObjectsInRange's five
// `false`s, pushes them from it and leaves pBestTag's NULL in it; here they're immediates and esi is zeroed after the
// call. `CEntity *pBestTag = NULL;` at its declaration is worse (62: pBestTag takes ebp from the loop's counter).
// ch23's vector variant (vecForward member by member, 60 to 36) isn't the form, as its note says: the original
// copies through one pointer (mov eax, [edi+14h]; add eax, 10h; mov ecx, [eax]; ...). What differs there is which
// scratch register the copy starts with, eax in the original and ecx here, one turn that carries on to the range
// multiplier's call; it isn't moved by the pad's form.
// (u45, 2026-11-13) Fourth pass's U5: pBestTag's NULL written before FindObjectsInRange (as its initialiser or a
// statement) gives the zero a register from there (ebp, 184 bytes), but the five `false`s are still pushed as
// immediates; the original's zero (esi) is set just before the pushes, so it's a constant temporary, not pBestTag.
// (ch27, 2026-11-13) The tag search's zero isn't a reference short either: a `gProbe = 0;` store ahead of the
// search, after pBestTag's NULL or in the found arm leaves the five `false`s as `push 0` (the probe after the NULL is
// stored from esi, the pointer's zero, and nothing earlier). pBestTag's NULL ahead of the call gives pBestTag ebp and
// the loop counter another register (62 differing); `CEntity *pBestTag = NULL;` at the loop is this draft's bytes.
// (turn, 2026-11-15) Scratch-register scan (#2578's lever): 34 renamed instructions in three spans. The first is
// FindObjectsInRange's pushes (with the five `false`s from esi above). The other two, the cone's vecForward copy and
// its CVector operator calls (60e17e-60e1ca) and TargetWeaponRangeMultiplier/EvaluateTarget's arguments (60e2a3-60e309),
// are the same turn (the original's eax, ecx, edx where this has ecx, edx, eax), and the GetPosition() selects between
// them, whose registers come from colouring, match. From the ped loop's top to the copy the code is the same
// instruction for instruction (x87 and those selects only), so no integer move is missing ahead of the turn: the copy's
// pointer comes in already turned (eax in the original, ecx here). `CVector vecForward(...)`, `CVector vecForward;
// vecForward = ...;`, and vecForward declared ahead of the cone test and assigned in it give the same bytes.
// (scratch13, 2026-11-15) cl 13's scratch picker (docs/symptoms/2026-11-15-0912-*) showed the original takes one
// round-robin pick fewer from the pool's flags load to the copy: the flags load takes eax with ecx and edx busy from
// any start, so the copy itself had to have one turn fewer. `GetMatrix().GetForward()` (Android's accessor, also used
// for fOrientationOfPlayer as Android does) gives the copy's address an `lea` off the matrix pointer, which takes that
// pointer's register by preference with no turn: the copy, the CVector calls and TargetWeaponRangeMultiplier's and
// EvaluateTarget's arguments are now the original's (126 -> 93 bytes). Left: FindObjectsInRange's `false`s from esi
// (above), and the loop latch's two reloads (pool and the slot offset), split pieces the colourer gives edx/ecx where
// the original has ecx/edx, which no scratch pick touches.
// (asm24, 2026-11-16) A greedy search over 127 volatile-read, KeepIt and dead-read probes of the locals and members:
// nothing below 20 masked (the best single probes 21-25).
// (asm5, 2026-11-15) Tails shared by gotos (2026-11-15-2120's lever), each alone: the final `return true` reached from
// the ped arm, the lock-on's `return false` jumping to the last one, 20 masked as before; the ped arm jumping to the
// other arm's store (40) or to its SetWeaponLockOnTarget (59); the spray can's lock-on jumping to the last return
// true (32).
// (dA, 2026-11-16) pair2's lead (the latch tie follows the dropped ranges' first-pass ids, as in 51b850) doesn't hold
// here: 1 to 12 unused `int32 nPadN = 0;` ahead of the ped pool, and 1 to 16 at the function's top, each with asm9's
// dead read in place, give the dead read's own bytes exactly (the latch's slots still swapped). As asm10 found, the two
// pieces are ordered by their drop prios (pool -176, tv1617 -182), and pads move neither.
bool CPlayerPed::FindWeaponLockOnTarget()
{
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(GetWeapon()->GetWeaponType(), GetWeaponSkill());
    float fWeaponRange = pWeaponInfo->GetTargetRange();

    if (m_pEntLockOnTarget)
    {
        float dx = m_pEntLockOnTarget->GetPosition().x - GetPosition().x;
        float dy = m_pEntLockOnTarget->GetPosition().y - GetPosition().y;
        float fPedDistance = CMaths::Sqrt(dx * dx + dy * dy);
        if (fPedDistance <= pWeaponInfo->GetTargetRange() * CWeapon::TargetWeaponRangeMultiplier(m_pEntLockOnTarget, this))
            return true;
        SetWeaponLockOnTarget(NULL);
        return false;
    }

    CEntity *pTargetEntity = NULL;
    float fTargetValue = -10000.0f;
    float fOrientationOfPlayer = CGeneral::GetATanOfXY(GetMatrix().GetForward().x, GetMatrix().GetForward().y);

    CPad *pPad;
    if (GetPedType() == PEDTYPE_PLAYER1)
        pPad = CPad::GetPad(0);
    else if (GetPedType() == PEDTYPE_PLAYER2)
        pPad = CPad::GetPad(1);
    else
        pPad = NULL;
    if (CMaths::Abs(pPad->GetPedWalkLeftRight()) > 60.0f || CMaths::Abs(pPad->GetPedWalkUpDown()) > 60.0f)
    {
        fOrientationOfPlayer = CGeneral::GetRadianAngleBetweenPoints(0.0f, 0.0f, -pPad->GetPedWalkLeftRight(),
                                                                     pPad->GetPedWalkUpDown()) -
                               TheCamera.Orientation + HALFPI;
        fOrientationOfPlayer = CGeneral::LimitRadianAngle(fOrientationOfPlayer);
    }

    if (GetWeapon()->GetWeaponType() == WEAPONTYPE_SPRAYCAN)
    {
        float fHeading = GetHeading();
        float fBestAngle = PI;
        CEntity *pBestTag;
        CEntity *ppResults[16];
        int16 Num;
        CWorld::FindObjectsInRange(GetPosition() + m_pMat->GetForward() * 8.0f, 8.0f, false, &Num, 15, ppResults,
                                   true, false, false, false, false);
        pBestTag = NULL;
        for (int32 i = 0; i < Num; i++)
        {
            if (CTagManager::IsTag(ppResults[i]) && CTagManager::GetAlpha(ppResults[i]) < 255)
            {
                CVector vecDiff = ppResults[i]->GetPosition() - GetPosition();
                if (vecDiff.MagnitudeSqr() < fWeaponRange * fWeaponRange)
                {
                    float fAngle = CMaths::ATan2(-vecDiff.x, vecDiff.y) - fHeading;
                    if (fAngle < -PI)
                        fAngle += TWOPI;
                    else if (fAngle > PI)
                        fAngle -= TWOPI;
                    if (fAngle < fBestAngle || pBestTag == NULL)
                    {
                        fBestAngle = fAngle;
                        pBestTag = ppResults[i];
                    }
                }
            }
        }
        if (pBestTag && !LOSBlockedBetweenPeds(this, pBestTag))
        {
            SetWeaponLockOnTarget(pBestTag);
            GetPlayerData()->m_bDontAllowWeaponChange = true;
            return true;
        }
    }

    CPedPool &pool = CPools::GetPedPool();
    int32 nPoolSize = pool.GetSize();
    while (nPoolSize--)
    {
        CPed *pPed = pool.GetSlot(nPoolSize);
        if (pPed && pPed != this && pPed->GetPedState() != PED_DIE && pPed->GetPedState() != PED_DEAD &&
            PedCanBeTargettedVehicleWise(pPed) && !pPed->m_nPedFlags.bNeverEverTargetThisPed &&
            ((pPed->GetPedType() != PEDTYPE_PLAYER1 && pPed->GetPedType() != PEDTYPE_PLAYER2) ||
             !CGameLogic::bPlayersCannotTargetEachother) &&
            !CPedGroups::AreInSameGroup(pPed, this))
        {
            float fAngle = CGeneral::GetATanOfXY(pPed->GetPosition().x - GetPosition().x,
                                                 pPed->GetPosition().y - GetPosition().y) -
                           fOrientationOfPlayer;
            while (fAngle > PI)
                fAngle -= TWOPI;
            while (fAngle < -PI)
                fAngle += TWOPI;
            if (ABS(fAngle) < WiderTargetAngleCone * (PI / 360.0f))
            {
                CVector vecForward = GetMatrix().GetForward();
                vecForward.Normalise();
                CVector vecConePos = GetPosition() - vecForward * ConeShift;
                fAngle = CGeneral::GetATanOfXY(pPed->GetPosition().x - vecConePos.x,
                                               pPed->GetPosition().y - vecConePos.y) -
                         fOrientationOfPlayer;
                while (fAngle > PI)
                    fAngle -= TWOPI;
                while (fAngle < -PI)
                    fAngle += TWOPI;
                if (ABS(fAngle) < TargetAngleCone * (PI / 360.0f))
                {
                    float fPedDistance = (pPed->GetPosition() - GetPosition()).Magnitude();
                    float fRange = pWeaponInfo->GetTargetRange() * CWeapon::TargetWeaponRangeMultiplier(pPed, this);
                    if (fPedDistance < fRange)
                        EvaluateTarget(pPed, &pTargetEntity, &fTargetValue, fRange, fOrientationOfPlayer, false);
                }
            }
        }
    }

    CObjectPool &object_pool = CPools::GetObjectPool();
    CObject *pObject;
    nPoolSize = object_pool.GetSize();
    while (nPoolSize--)
    {
        pObject = object_pool.GetSlot(nPoolSize);
        if (pObject && pObject->CanBeTargetted() && !pObject->m_nObjectFlags.bHasExploded && pObject->GetRwObject() &&
            CanIKReachThisTarget(pObject->GetPosition(), GetWeapon(), true))
        {
            EvaluateTarget(pObject, &pTargetEntity, &fTargetValue, pWeaponInfo->GetTargetRange(),
                           fOrientationOfPlayer, true);
        }
    }

    if (CGameLogic::IsCoopGameGoingOn())
    {
        CVehiclePool &vehicle_pool = CPools::GetVehiclePool();
        CVehicle *pVehicle;
        nPoolSize = vehicle_pool.GetSize();
        while (nPoolSize--)
        {
            pVehicle = vehicle_pool.GetSlot(nPoolSize);
            if (pVehicle && !pVehicle->m_nPhysicalFlags.bRenderScorched &&
                pVehicle->GetVehicleType() != VEHICLE_TYPE_BMX &&
                CanIKReachThisTarget(pVehicle->GetPosition(), GetWeapon(), true))
            {
                EvaluateTarget(pVehicle, &pTargetEntity, &fTargetValue, pWeaponInfo->GetTargetRange(),
                               fOrientationOfPlayer, true);
            }
        }
    }

    if (pTargetEntity)
    {
        if (pTargetEntity->GetIsTypePed())
        {
            SetWeaponLockOnTarget(pTargetEntity);
            GetPlayerData()->m_bDontAllowWeaponChange = true;
            return true;
        }
        SetWeaponLockOnTarget(pTargetEntity);
        GetPlayerData()->m_bDontAllowWeaponChange = true;
        return true;
    }
    return false;
}

#endif

// FAKEMATCH (#2887): sub_6096F0 and sub_609700 are written as free functions with placeholder names. Nothing in
// the exe refers to either, so their class, names and parameter are unknown, and only their address puts them here.
float sub_6096F0()
{
    return -1.0f;
}

void __stdcall sub_609700(int unused)
{
}

bool CPlayerPed::FindNextWeaponLockOnTarget(CEntity *pOldTarget, bool bDirection)
{
    float fWeaponRange;
    float TargetValue;
    CEntity *pTargetEntity;
    float OrientationOfPed;
    float OrientationToTarget;

    fWeaponRange = CWeaponInfo::GetWeaponInfo(GetWeapon()->GetWeaponType(), GetWeaponSkill())->GetTargetRange();
    pTargetEntity = NULL;
    TargetValue = -10000.0f;
    OrientationOfPed = CGeneral::GetATanOfXY(GetMatrix().GetForward().x, GetMatrix().GetForward().y);

    if (pOldTarget)
    {
        OrientationToTarget = CGeneral::GetATanOfXY(pOldTarget->GetPosition().x - TheCamera.GetPosition().x,
                                                    pOldTarget->GetPosition().y - TheCamera.GetPosition().y);
    }
    else
    {
        OrientationToTarget =
            CGeneral::GetATanOfXY(TheCamera.m_cameraMatrix.GetForward().x, TheCamera.m_cameraMatrix.GetForward().y);
    }

    CPedPool &pool = CPools::GetPedPool();
    // not initialised, where Android's is NULL: with an empty ped pool the original passes pOldTarget, which shares its
    // register, to the object and vehicle loops' TargetWeaponRangeMultiplier
    CPed *pPed;
    int32 i = pool.GetSize();
    while (i--)
    {
        pPed = pool.GetSlot(i);
        if (pPed && pPed != this && pPed != pOldTarget && pPed->GetPedState() != PED_DIE &&
            pPed->GetPedState() != PED_DEAD && PedCanBeTargettedVehicleWise(pPed) &&
            !pPed->m_nPedFlags.bNeverEverTargetThisPed && !CPedGroups::AreInSameGroup(pPed, this) &&
            ((pPed->GetPedType() != PEDTYPE_PLAYER1 && pPed->GetPedType() != PEDTYPE_PLAYER2) ||
             !CGameLogic::bPlayersCannotTargetEachother) &&
            !LOSBlockedBetweenPeds(this, pPed) && CanIKReachThisTarget(pPed->GetPosition(), GetWeapon(), true))
        {
            EvaluateNeighbouringTarget(pPed, &pTargetEntity, &TargetValue,
                                       fWeaponRange * CWeapon::TargetWeaponRangeMultiplier(pPed, this),
                                       OrientationToTarget, bDirection);
        }
    }

    CObjectPool &object_pool = CPools::GetObjectPool();
    CObject *pObj;
    int32 j = object_pool.GetSize();
    while (j--)
    {
        pObj = object_pool.GetSlot(j);
        if (pObj && pObj->CanBeTargetted() && !pObj->m_nObjectFlags.bHasExploded && pObj->GetRwObject() &&
            CanIKReachThisTarget(pObj->GetPosition(), GetWeapon(), true))
        {
            // the original multiplies by the range multiplier of the last ped of the loop above
            EvaluateNeighbouringTarget(pObj, &pTargetEntity, &TargetValue,
                                       fWeaponRange * CWeapon::TargetWeaponRangeMultiplier(pPed, this),
                                       OrientationToTarget, bDirection);
        }
    }

    if (CGameLogic::IsCoopGameGoingOn())
    {
        CVehiclePool &vehicle_pool = CPools::GetVehiclePool();
        CVehicle *pVeh;
        int32 j = vehicle_pool.GetSize();
        while (j--)
        {
            pVeh = vehicle_pool.GetSlot(j);
            if (pVeh && !pVeh->m_nPhysicalFlags.bRenderScorched && pVeh->GetVehicleType() != VEHICLE_TYPE_BMX &&
                CanIKReachThisTarget(pVeh->GetPosition(), GetWeapon(), true))
            {
                EvaluateNeighbouringTarget(pVeh, &pTargetEntity, &TargetValue,
                                           fWeaponRange * CWeapon::TargetWeaponRangeMultiplier(pPed, this),
                                           OrientationToTarget, bDirection);
            }
        }
    }

    if (pTargetEntity)
    {
        if (pTargetEntity->GetIsTypePed())
        {
            CPed *pPed = (CPed *)pTargetEntity;
            if (CWeaponInfo::GetWeaponInfo(GetWeapon()->GetWeaponType(), WEAPONSKILL_STD)->GetWeaponFireType() !=
                FIRETYPE_MELEE)
            {
                CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(pPed);
                if (pPedGroup)
                {
                    if (!CPedGroups::AreInSameGroup(pPed, this))
                    {
                        CEventGroupEvent groupEvent(pPed, new CEventGunAimedAt(this));
                        pPedGroup->GetGroupIntelligence()->AddEvent(groupEvent);
                    }
                }
                else
                {
                    CEventGunAimedAt event(this);
                    pPed->GetPedIntelligence()->AddEvent(event, false);
                }
            }
        }

        SetWeaponLockOnTarget(pTargetEntity);
        GetPlayerData()->m_bDontAllowWeaponChange = true;
        return true;
    }
    return false;
}

static const float CHAINGUN_SPINUP_RATE = 0.025f;
static const float CHAINGUN_SPINDOWN_RATE = 0.003f;
static const float CHAINGUN_SPIN_MAXSPEED = 0.45f;

void CPlayerPed::ProcessControl()
{
    if (GetPlayerData()->m_nCarDangerCounter > 0)
        GetPlayerData()->m_nCarDangerCounter--;

    if (GetPlayerData()->m_nCarDangerCounter == 0)
        GetPlayerData()->m_pDangerCar = NULL;

    if (GetPlayerData()->m_bFadeDrunkenness)
    {
        if (GetPlayerData()->m_nDrunkenness - 1 <= 0)
        {
            GetPlayerData()->m_nDrunkenness = 0;
            CMBlur::ClearDrunkBlur();
            GetPlayerData()->m_bFadeDrunkenness = false;
        }
        else
            GetPlayerData()->m_nDrunkenness -= 1;
    }

    if (GetPlayerData()->m_nDrunkenness)
        CMBlur::SetDrunkBlur(GetPlayerData()->m_nDrunkenness / 255.0f);

    if (GetPlayerData()->m_bRequireHandleBreath)
        HandlePlayerBreath(false, 1.0f);
    GetPlayerData()->m_bRequireHandleBreath = true;

    CPed::ProcessControl();

    m_nPedFlags.bCheckColAboveHead = true;

    if (GetWasPostponed())
        return;

    CPad *pPad = GetPadFromPlayer();

    GetPlayerWanted()->Update();

    PruneReferences();

    if (GetWeapon()->GetWeaponType() == WEAPONTYPE_MINIGUN)
    {
        CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(WEAPONTYPE_MINIGUN, WEAPONSKILL_STD);
        CAnimBlendAssociation *pAnim;
        if (GetPedIntelligence()->GetTaskUseGun() &&
            (pAnim = GetPedIntelligence()->GetTaskUseGun()->GetAnim()) != NULL &&
            pAnim->GetCurrentTime() - pAnim->GetTimeStep() < pWeaponInfo->m_animLoopEnd)
        {
            if (GetPlayerData()->m_fGunSpinSpeed < CHAINGUN_SPIN_MAXSPEED)
            {
                GetPlayerData()->m_fGunSpinSpeed += CTimer::GetTimeStep() * CHAINGUN_SPINUP_RATE;
                if (GetPlayerData()->m_fGunSpinSpeed > CHAINGUN_SPIN_MAXSPEED)
                    GetPlayerData()->m_fGunSpinSpeed = CHAINGUN_SPIN_MAXSPEED;
            }

            if (pPad->GetWeapon(this) && GetWeapon()->m_nAmmoTotal > 0 &&
                pAnim->GetCurrentTime() >= pWeaponInfo->m_animLoopStart)
                m_PedWeaponAudioEntity.AddAudioEvent(AUDIO_EVENT_WEAPON_FIRE_MINIGUN_AMMO);
            else
                m_PedWeaponAudioEntity.AddAudioEvent(AUDIO_EVENT_WEAPON_FIRE_MINIGUN_NO_AMMO);
        }
        else if (GetPlayerData()->m_fGunSpinSpeed > 0.0f)
        {
            GetPlayerData()->m_fGunSpinSpeed -= CTimer::GetTimeStep() * CHAINGUN_SPINDOWN_RATE;
            if (GetPlayerData()->m_fGunSpinSpeed < 0.0f)
                GetPlayerData()->m_fGunSpinSpeed = 0.0f;
        }
    }

    // the original calls GetTaskSwim here and does nothing with the result: the block's body isn't in this build
    if (GetWeapon()->GetWeaponType() == WEAPONTYPE_CHAINSAW && GetPedState() != PED_ATTACK &&
        !m_nPedFlags.bInVehicle && GetPedIntelligence()->GetTaskSwim())
    {
    }

    if (GetWeaponLockOnTarget())
    {
        Clear3rdPersonMouseTarget();

        CVector vecDrawTargetPos(0.0f, 0.0f, 0.0f);
        float targetHealth = 1.0f;
        if (GetWeaponLockOnTarget()->GetIsTypePed())
        {
            CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(GetWeapon()->GetWeaponType(), GetWeaponSkill());
            CPed *pTargetPed = (CPed *)GetWeaponLockOnTarget();

            targetHealth = pTargetPed->m_nHealth / pTargetPed->m_nMaxHealth;
            float fTargetHeadRange = pWeaponInfo->GetTargetHeadRange();

            if (pTargetPed->IsAlive() &&
                CWeaponInfo::GetWeaponInfo(GetWeapon()->GetWeaponType(), WEAPONSKILL_STD)->GetWeaponFireType() ==
                    FIRETYPE_INSTANT_HIT &&
                (pTargetPed->GetPosition() - GetPosition()).MagnitudeSqr() < fTargetHeadRange * fTargetHeadRange)
            {
                GetPlayerData()->m_nTargetBone = BONETAG_HEAD;
                GetPlayerData()->m_vecTargetBoneOffset.x = 0.05f;
            }
            else
            {
                GetPlayerData()->m_nTargetBone = BONETAG_SPINE1;
                GetPlayerData()->m_vecTargetBoneOffset.x = 0.2f;
            }

            vecDrawTargetPos = GetPlayerData()->m_vecTargetBoneOffset;
            pTargetPed->GetTransformedBonePosition(vecDrawTargetPos, GetPlayerData()->m_nTargetBone, false);

            if (targetHealth > 0.0f && !pTargetPed->m_nPedFlags.bInVehicle &&
                pTargetPed->GetMoveState() != PEDMOVE_STILL)
                vecDrawTargetPos += pTargetPed->m_vecMoveSpeed * CTimer::GetTimeStep();
            else if (pTargetPed->m_nPedFlags.bInVehicle && pTargetPed->m_pMyVehicle)
                vecDrawTargetPos +=
                    (pTargetPed->m_pMyVehicle->m_vecMoveSpeed + pTargetPed->m_pMyVehicle->m_vecTurnSpeed) *
                    CTimer::GetTimeStep();
        }
        else if (GetWeaponLockOnTarget()->GetIsTypeVehicle())
        {
            CVehicle *pTargetVehicle = (CVehicle *)GetWeaponLockOnTarget();
            targetHealth = pTargetVehicle->m_nHealth / 1000.0f;
            vecDrawTargetPos =
                pTargetVehicle->GetPosition() +
                (pTargetVehicle->m_vecMoveSpeed + pTargetVehicle->m_vecTurnSpeed) * CTimer::GetTimeStep();
        }
        else if (GetWeaponLockOnTarget()->GetIsTypeObject())
        {
            CObject *pTargetObj = (CObject *)GetWeaponLockOnTarget();
            targetHealth = pTargetObj->m_fHealth / 1000.0f;
            vecDrawTargetPos = pTargetObj->GetPosition() + pTargetObj->m_vecMoveSpeed * CTimer::GetTimeStep();
        }
        else
        {
            vecDrawTargetPos = GetWeaponLockOnTarget()->GetPosition();
        }

        uint8 Red, Green, Blue;
        if (targetHealth > 0.0f)
        {
            if (targetHealth > 1.0f)
                targetHealth = 1.0f;
            Red = targetHealth * 0.0f + (1.0f - targetHealth) * 255.0f;
            Green = targetHealth * 255.0f + (1.0f - targetHealth) * 0.0f;
            Blue = targetHealth * 0.0f + (1.0f - targetHealth) * 0.0f;
        }
        else
            Red = Green = Blue = 0;

        const float dist = 1.0f - (vecDrawTargetPos - GetPosition()).Magnitude() / 50.0f;

        CWeaponEffects::MarkTarget(GetPedType(), vecDrawTargetPos, Red, Green, Blue, 255, dist, 0);
    }

    // FAKEMATCH (#1208): the default-first switch and the always-true `!= PEDMOVE_SPRINT` are what keep the default's
    // call out of line (inlined at weighted=72 otherwise) and merge it with the NONE case's, as the original has them
    switch (GetMoveState())
    {
    default:
        if (GetMoveState() == PEDMOVE_RUN || GetMoveState() == PEDMOVE_SPRINT)
        {
            if (GetMoveState() == PEDMOVE_RUN)
                HandleSprintEnergy(false, 0.3f);
        }
        else if (GetMoveState() != PEDMOVE_SPRINT)
            HandleSprintEnergy(false, 1.0f);
        break;
    case PEDMOVE_NONE:
        if (m_nPedFlags.bInVehicle && m_pMyVehicle && m_pMyVehicle->GetVehicleType() != VEHICLE_TYPE_BMX)
            HandleSprintEnergy(false, 1.0f);
        break;
    }

    GetWeapon()->Update(this);

    if (GetPedState() == PED_DEAD)
    {
        ClearWeaponTarget();
        return;
    }
    if (GetPedState() == PED_DIE)
    {
        ClearWeaponTarget();
        return;
    }

    {
        if (pPad && pPad->WeaponJustDown(this))
        {
            eWeaponType WepType = GetWeapon()->GetWeaponType();

            if ((!TheCamera.Using1stPersonWeaponMode() || GetWeapon()->m_eState == WEAPONSTATE_OUT_OF_AMMO) &&
                !GetPedIntelligence()->GetTaskSwim())
            {
                if (WepType == WEAPONTYPE_SNIPERRIFLE)
                {
                    AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_FIRE_FAIL_SNIPERRIFFLE, 0.0f, 1.0f);
                }
                else if (WepType == WEAPONTYPE_ROCKETLAUNCHER || WepType == WEAPONTYPE_ROCKETLAUNCHER_HS)
                {
                    AudioEngine.ReportFrontendAudioEvent(AUDIO_EVENT_FRONTEND_FIRE_FAIL_ROCKET, 0.0f, 1.0f);
                }
            }
        }

        if (pPad && IsPedShootable() && GetPedState() != PED_ANSWER_MOBILE &&
            CWorld::Players[CWorld::FindPlayerSlotWithPedPointer(this)].pRemoteVehicle == NULL)
            ProcessWeaponSwitch(pPad);

        ProcessAnimGroups();

        if (pPad && TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_FOLLOWPED &&
            TheCamera.Cams[TheCamera.ActiveCam].DirectionWasLooking == LOOKING_BEHIND)
        {
            m_nLookTimer = 0;
            float fCamHeading = CMaths::ATan2(-TheCamera.Cams[TheCamera.ActiveCam].Front.x,
                                              TheCamera.Cams[TheCamera.ActiveCam].Front.y);
            fCamHeading = CGeneral::LimitRadianAngle(fCamHeading);

            float fAbsDiff = CMaths::Abs(fCamHeading - m_fCurrentHeading);

            if (GetPedState() != PED_ATTACK && fAbsDiff > (PI / 6.0f) && fAbsDiff < (PI * 11.0f / 6.0f))
            {
                if (fAbsDiff > (PI * 5.0f / 6.0f) && fAbsDiff < (PI * 7.0f / 6.0f))
                {
                    float fLimitAngle1 = CGeneral::LimitRadianAngle(m_fCurrentHeading - (PI * 5.0f / 6.0f));
                    float fLimitAngle2 = CGeneral::LimitRadianAngle(m_fCurrentHeading + (PI * 5.0f / 6.0f));

                    if (m_fLookHeading == 999999.0f || m_nPedFlags.bIsDucking)
                        fCamHeading = fLimitAngle1;
                    else if (CMaths::Abs(fLimitAngle1 - m_fLookHeading) < CMaths::Abs(fLimitAngle2 - m_fLookHeading))
                        fCamHeading = fLimitAngle1;
                    else
                        fCamHeading = fLimitAngle2;
                }

                SetLookFlag(fCamHeading, true, false);
                SetLookTimer(5.0f * CTimer::GetTimeElapsedInMilliseconds());
            }
            else
                ClearLookFlag();
        }

        if (GetMoveState() == PEDMOVE_SPRINT && m_nPedFlags.bIsLooking)
        {
            ClearLookFlag();
            SetLookTimer(250);
        }

        CVector2D vec2DMoveSpeed = m_vecMoveSpeed;
        if (vec2DMoveSpeed.Magnitude() < 0.1f)
        {
            if (GetPlayerData()->m_nStandStillTimer == 0)
                GetPlayerData()->m_nStandStillTimer = CTimer::GetTimeInMilliseconds() + 500;
            else if (CTimer::GetTimeInMilliseconds() > (UInt32)GetPlayerData()->m_nStandStillTimer)
                GetPlayerData()->m_bStoppedMoving = true;
        }
        else
        {
            GetPlayerData()->m_nStandStillTimer = 0;
            GetPlayerData()->m_bStoppedMoving = false;
        }
    }

    if (GetPlayerData()->m_bDontAllowWeaponChange && IsPlayer())
    {
        if (!CPad::GetPad(0)->GetTarget())
            GetPlayerData()->m_bDontAllowWeaponChange = false;
    }

    if (GetPedState() != PED_SNIPER_MODE && GetWeapon()->m_eState == WEAPONSTATE_FIRING)
        GetPlayerData()->m_LastTimeFiring = CTimer::GetTimeInMilliseconds();

    ProcessGroupBehaviour(pPad);

    if (m_nPedFlags.bInVehicle)
        CCarCtrl::RegisterVehicleOfInterest(m_pMyVehicle);

    if (!m_nFlags.bIsVisible)
        UpdateRpHAnim();

    if (m_nPedFlags.bInVehicle)
    {
        if (CPad::GetPad(0)->DPadDownJustDown())
            GetPlayerData()->m_playersGangActive = false;
        else if (CPad::GetPad(0)->DPadUpJustDown())
            GetPlayerData()->m_playersGangActive = true;
    }

    if (m_nPhysicalFlags.bIsInWater)
    {
        CVector pedPos = GetPosition();
        if (CWaterLevel::GetWaterLevel(pedPos.x, pedPos.y, pedPos.z + 1.5f, &GetPlayerData()->m_waterHeight, true,
                                       NULL))
        {
            float playerHeightMin = pedPos.z + GetColModel().GetBoundBoxMin().z;
            float playerHeightMax = pedPos.z + GetColModel().GetBoundBoxMax().z;

            if (GetPlayerData()->m_waterHeight >= playerHeightMax)
                GetPlayerData()->m_waterCoverPerc = 100;
            else if (GetPlayerData()->m_waterHeight <= playerHeightMin)
                GetPlayerData()->m_waterCoverPerc = 0;
            else
                GetPlayerData()->m_waterCoverPerc =
                    100 * ((GetPlayerData()->m_waterHeight - playerHeightMin) / (playerHeightMax - playerHeightMin));
        }
        else
            m_nPhysicalFlags.bIsInWater = false;
    }
    else
        GetPlayerData()->m_waterCoverPerc = 0;

    if ((CTimer::m_FrameCounter & 127) == 0 && FindPlayerVehicle(-1, false) == NULL &&
        CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].m_followLeader)
    {
        Int32 NumMembers =
            CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->CountMembersExcludingLeader();

        if (NumMembers > 0 &&
            CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].FindDistanceToNearestMember(NULL) > 20.0f &&
            CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].FindDistanceToNearestMember(NULL) < 100.0f &&
            CGame::currArea == AREA_MAIN_MAP)
        {
            if (NumMembers == 1)
                Say(CONTEXT_GLOBAL_ORDER_KEEP_UP_ONE, 0, 1.0f, false, false, false);
            else
                Say(CONTEXT_GLOBAL_ORDER_KEEP_UP_MANY, 0, 1.0f, false, false, false);

            for (Int32 M = 0; M < CPedGroupMembership::LEADER; M++)
            {
                CPed *pPed = CPedGroups::ms_groups[GetPlayerData()->m_PlayerGroup].GetGroupMembership()->GetMember(M);
                if (pPed && CGeneral::GetRandomNumberInRange(0.0f, 1.0f) < 0.5f)
                    pPed->Say(CONTEXT_GLOBAL_FOLLOW_REPLY, CGeneral::GetRandomNumberInRange(3000, 4500), 1.0f, false,
                              false, false);
            }
        }
    }

    if (IsHidden() && !CEntryExitManager::WeAreInInteriorTransition())
        Say(CONTEXT_GLOBAL_BREATHING, 0, 1.0f, false, false, false);
}

// FAKEMATCH (#2887): nullsub_224 is written as a free function with its placeholder name: nothing in the exe refers to
// it, so its class, name and parameters are unknown, and only its address puts it here.
void nullsub_224()
{
}
