#include "TaskAttack.h"
#include <float.h>
#include "../Animation/AnimBlendAssocGroup.h"
#include "../Animation/AnimBlendClumpData.h"
#include "../Animation/AnimManager.h"
#include "../Animation/RpAnimBlend.h"
#include "../Audio/AudioEngine.h"
#include "../Audio/PC/GameAudioEvents.h"
#include "../Audio/PC/GlobalSpeechContexts.h"
#include "../Collision/ColModel.h"
#include "../Collision/ColPoint.h"
#include "../Collision/Collision.h"
#include "../Control/gamelogic.h"
#include "../Core/Camera.h"
#include "../Core/Crime.h"
#include "../Core/Game.h"
#include "../Core/General.h"
#include "../Core/LoadMonitor.h"
#include "../Core/Pad.h"
#include "../Core/Stats.h"
#include "../Core/Timer.h"
#include "../Core/Wanted.h"
#include "../Core/World.h"
#include "../Core/localisation.h"
#include "../Core/player.h"
#include "../Effects/fx.h"
#include "../Event/Events.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Objects/Object.h"
#include "../Objects/ObjectData.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGeometryAnalyser.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PedType.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/copped.h"
#include "../Ragdoll/IKChain.h"
#include "../Renderer/HierarchyIds.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/glass.h"
#include "../Renderer/zonecull.h"
#include "../RwStuff/handy.h"
#include "../Vehicles/Bike.h"
#include "../Vehicles/Vehicle.h"
#include "../Weapons/Weapon.h"
#include "TaskAnims.h"
#include "TaskBasic.h"
#include "TaskCar.h"
#include "TaskCarUtils.h"
#include "TaskGangs.h"
#include "TaskGoTo.h"
#include "TaskJumpFall.h"
#include "TaskSecondary.h"
#include "TaskSeekEntity.h"
#include "cover.h"

// CTaskSimpleGunControl's firing tasks (Android's eFiringTasks of TaskAttack.h): here rather than in the header while
// TaskGoTo.cpp has a copy of its own
enum eFiringTasks
{
    FTASK_AIM,
    FTASK_FIRE_1_BURST,
    FTASK_FIRE_1_THEN_AIM,
    FTASK_FIRE_RANDOM_BURSTS,
    FTASK_FIRE_CLIP,
    FTASK_FIRE_CONTINUOUS,
    FTASK_END,
};

CColModel CTaskSimpleFight::m_sStrikeColModel;
CCollisionData CTaskSimpleFight::m_sStrikeColData;

// In .data here (8d2e3c), so not const as in Android
static uint32 AE_DOUBLE_HIT_DELAYS_MS[3] = {300, 400, 500};

// FAKEMATCH (#2103): this file emits PC's copies of both (61c170, 61c1e0). Android and the DWARF declare them in the
// class with no body; the bodies are here, behind those declarations, because a header body costs more symbols in
// every count-fragile unit that reads WeaponInfo.h or TaskAttack.h (hdrcopy)
inline float CWeaponInfo::GetAnim2FireTime()
{
    return m_anim2FireTime;
}

inline float CTaskSimpleFight::GetBaseAttackRange()
{
    return m_aComboData[MCOMBO_UNARMED_1 - MCOMBO_UNARMED_1].fGroupRange;
}

inline CBoundingBox &CBaseModelInfo::GetBoundingBox()
{
    return *m_pColModel;
}

inline float CEntity::GetBoundRadius() const
{
    return CModelInfo::GetBoundingBox(m_nModelIndex).GetBoundRadius();
}

CTaskSimpleFight::CTaskSimpleFight(CEntity *pTargetEntity, int nCommand, uint32 nIdlePeriod)
    : CTaskSimple(),
      m_bIsFinished(false),
      m_bIsInControl(true),
      m_bAnimsReferenced(false),
      m_nRequiredAnimGroup(ANIM_MELEE_UNARMED_1),
      m_nIdleCounter(0),
      m_nContinueStrike(0),
      m_nChainCounter(0),
      m_pTargetEntity(pTargetEntity),
      m_pAnim(NULL),
      m_pIdleAnim(NULL),
      m_nComboSet(-1),
      m_nCurrentMove(-1),
      m_nNextCommand(nCommand),
      m_nLastCommand(MCOMMAND_IDLE)
{
    if (m_pTargetEntity)
        m_pTargetEntity->RegisterReference(&m_pTargetEntity);
    m_nIdlePeriod = nIdlePeriod > 60000 ? 60000 : nIdlePeriod;
}

int CTaskSimpleFight::GetTaskType() const
{
    return CTaskTypes::TASK_SIMPLE_FIGHT;
}

CTaskSimpleFight::~CTaskSimpleFight()
{
    if (m_pTargetEntity)
        m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
    if (m_pAnim)
        m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
    if (m_pIdleAnim)
        m_pIdleAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
    if (m_bAnimsReferenced && m_nRequiredAnimGroup != ANIM_MELEE_UNARMED_1)
    {
        CAnimBlock *pAnimBlock = CAnimManager::GetAnimBlendAssoc(m_nRequiredAnimGroup)->GetAnimBlock();
        int32 blockIndex = pAnimBlock - CAnimManager::ms_aAnimBlocks;
        CAnimManager::RemoveAnimBlockRef(blockIndex);
        m_bAnimsReferenced = false;
    }
}

bool CTaskSimpleFight::ControlFight(CEntity *pTargetEntity, int8 nCommand)
{
    m_bIsInControl = true;
    if (pTargetEntity != m_pTargetEntity)
    {
        if (m_pTargetEntity)
            m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
        m_pTargetEntity = pTargetEntity;
        if (m_pTargetEntity)
            m_pTargetEntity->RegisterReference(&m_pTargetEntity);
    }
    if (nCommand > m_nNextCommand)
        m_nNextCommand = nCommand;
    return true;
}

float CTaskSimpleFight::GetRange() const
{
    return GetAttackRange();
}

bool CTaskSimpleFight::BeHitWhileBlocking(CPed *pPed, CPed *pAttacker, int8 nAttackCombo, int8 nAttackMove)
{
    if (m_nLastCommand == MCOMMAND_BLOCK && m_pAnim && !m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING) &&
        m_pAnim->GetCurrentTime() < m_pAnim->GetTotalTime())
    {
        bool bBreakBlock = false;
        if (DotProduct(pAttacker->GetPosition() - pPed->GetPosition(), pPed->m_pMat->GetForward()) < 0.3f)
            bBreakBlock = true;
        if (nAttackCombo == MCOMBO_BBALLBAT || nAttackCombo == MCOMBO_GOLFCLUB || nAttackCombo == MCOMBO_SWORD ||
            nAttackCombo == MCOMBO_CHAINSAW)
        {
            if (m_nComboSet < MCOMBO_BBALLBAT || m_nComboSet > MCOMBO_CHAINSAW || m_nComboSet == MCOMBO_KNIFE)
                return false;
        }
        if (nAttackCombo == MCOMBO_KNIFE)
        {
            if (m_nComboSet < MCOMBO_BBALLBAT || m_nComboSet > MCOMBO_CHAINSAW)
                bBreakBlock = true;
        }
        else if (nAttackCombo == MCOMBO_UNARMED_4 && nAttackMove == MATTACK_2)
            bBreakBlock = true;
        if (!bBreakBlock)
        {
            m_pAnim->SetFlag(ABA_FLAG_ISPLAYING);
            return true;
        }
    }
    return false;
}

float CTaskSimpleFight::GetStrikeDamage(CPed *pPed)
{
    float fStrikeDamage = m_aComboData[m_nComboSet - MCOMBO_UNARMED_1].aDamage[m_nCurrentMove];
    if (pPed->IsPlayer())
    {
        if (pPed->GetPlayerData()->m_bAdrenaline)
            fStrikeDamage = 50.0f;
        else
            fStrikeDamage *= CStats::GetFatAndMuscleModifier(STAT_MODIFIER_FIGHT_DAMAGE);
    }
    else
    {
        if (pPed->GetWeapon()->GetWeaponType() == WEAPONTYPE_BRASSKNUCKLE)
            fStrikeDamage *= 1.5f;
        else if (pPed->GetWeapon()->GetWeaponType() == WEAPONTYPE_UNARMED)
            fStrikeDamage *= pPed->m_pPedStats->m_fAttackMult;
    }
    return fStrikeDamage;
}

int8 CTaskSimpleFight::GetAvailableComboSet(CPed *pPed, int8 nNextCommand)
{
    int32 blockIndex;
    CAnimBlock *pAnimBlock;
    if (nNextCommand < MCOMMAND_IDLE)
    {
        if (m_nRequiredAnimGroup != ANIM_MELEE_UNARMED_1 && !m_bAnimsReferenced)
        {
            pAnimBlock = CAnimManager::GetAnimBlendAssoc(m_nRequiredAnimGroup)->GetAnimBlock();
            if (pAnimBlock == NULL)
                pAnimBlock = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(m_nRequiredAnimGroup));
            blockIndex = pAnimBlock - CAnimManager::ms_aAnimBlocks;
            if (pAnimBlock->m_loaded)
            {
                CAnimManager::AddAnimBlockRef(blockIndex);
                m_bAnimsReferenced = true;
            }
        }
        return MCOMBO_IDLE;
    }
    if (nNextCommand != MCOMMAND_BLOCK && nNextCommand != MCOMMAND_IDLE &&
        (nNextCommand < MCOMMAND_ATTACK_1 || nNextCommand > MCOMMAND_ATTACK_4))
        return MCOMBO_IDLE;

    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), WEAPONSKILL_STD);
    int8 nComboSet = pWeaponInfo->GetMeleeCombo();
    if (nNextCommand == MCOMMAND_ATTACK_2)
        nComboSet = pPed->m_nExtraMeleeCombo;
    if (nNextCommand != MCOMMAND_ATTACK_2 && nComboSet == MCOMBO_UNARMED_1 &&
        (nNextCommand == MCOMMAND_BLOCK || nNextCommand == MCOMMAND_IDLE))
        nComboSet = pPed->m_nExtraMeleeCombo;
    if (nNextCommand == MCOMMAND_IDLE && !(m_aComboData[nComboSet - MCOMBO_UNARMED_1].nFlags & MCOMBO_FLAG_IDLE))
        return MCOMBO_UNARMED_1;
    if (m_aComboData[nComboSet - MCOMBO_UNARMED_1].nAnimGroup != ANIM_MELEE_UNARMED_1)
    {
        if (m_aComboData[nComboSet - MCOMBO_UNARMED_1].nAnimGroup != m_nRequiredAnimGroup)
        {
            if (m_bAnimsReferenced)
            {
                CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimBlendAssoc(m_nRequiredAnimGroup)->GetAnimBlock() -
                                                 CAnimManager::ms_aAnimBlocks);
                m_bAnimsReferenced = false;
            }
            m_nRequiredAnimGroup = m_aComboData[nComboSet - MCOMBO_UNARMED_1].nAnimGroup;
        }
        else if (m_bAnimsReferenced)
            return nComboSet;
        pAnimBlock = CAnimManager::GetAnimBlendAssoc(m_nRequiredAnimGroup)->GetAnimBlock();
        if (pAnimBlock == NULL)
            pAnimBlock = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(m_nRequiredAnimGroup));
        blockIndex = pAnimBlock - CAnimManager::ms_aAnimBlocks;
        if (pAnimBlock->m_loaded)
        {
            CAnimManager::AddAnimBlockRef(blockIndex);
            m_bAnimsReferenced = true;
        }
        else
        {
            CStreaming::RequestAnimations(blockIndex, STREAMING_KEEP_IN_MEMORY);
            if (m_nNextCommand >= MCOMMAND_ATTACK_1 && m_nNextCommand <= MCOMMAND_ATTACK_4)
                m_nNextCommand = MCOMMAND_ATTACK_1;
            return MCOMBO_UNARMED_1;
        }
    }
    return nComboSet;
}

void CTaskSimpleFight::SetPlayerMoveAnim(CPlayerPed *pPlayerPed)
{
    CAnimBlendAssociation *pAnimFwd =
        RpAnimBlendClumpGetAssociation((RpClump *)pPlayerPed->m_pRwObject, ANIM_STD_MELEE_FWD);
    CAnimBlendAssociation *pAnimLeft =
        RpAnimBlendClumpGetAssociation((RpClump *)pPlayerPed->m_pRwObject, ANIM_STD_MELEE_LEFT);
    CAnimBlendAssociation *pAnimBack =
        RpAnimBlendClumpGetAssociation((RpClump *)pPlayerPed->m_pRwObject, ANIM_STD_MELEE_BACK);
    CAnimBlendAssociation *pAnimRight =
        RpAnimBlendClumpGetAssociation((RpClump *)pPlayerPed->m_pRwObject, ANIM_STD_MELEE_RIGHT);
    if ((m_nNextCommand == MCOMMAND_IDLE && m_nComboSet == MCOMBO_IDLE) ||
        pPlayerPed->GetPlayerData()->m_vecFightMovement.Magnitude() < 0.1f)
    {
        if (pAnimFwd)
            pAnimFwd->SetBlendDelta(-8.0f);
        if (pAnimLeft)
            pAnimLeft->SetBlendDelta(-8.0f);
        if (pAnimBack)
            pAnimBack->SetBlendDelta(-8.0f);
        if (pAnimRight)
            pAnimRight->SetBlendDelta(-8.0f);
        m_nComboSet = MCOMBO_IDLE;
        m_nLastCommand = m_nNextCommand = MCOMMAND_IDLE;
        return;
    }
    float fBlendLength = CMaths::Abs(pPlayerPed->GetPlayerData()->m_vecFightMovement.x) +
                         CMaths::Abs(pPlayerPed->GetPlayerData()->m_vecFightMovement.y);
    float fBlendX = pPlayerPed->GetPlayerData()->m_vecFightMovement.x / fBlendLength;
    float fBlendY = pPlayerPed->GetPlayerData()->m_vecFightMovement.y / fBlendLength;
    if (fBlendX > 0.0f)
    {
        if (pAnimLeft)
            pAnimLeft->SetBlendAmount(0.0f);
        if (pAnimRight == NULL)
            pAnimRight =
                CAnimManager::AddAnimation((RpClump *)pPlayerPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_MELEE_RIGHT);
        pAnimRight->SetBlendAmount(fBlendX);
    }
    else if (fBlendX < 0.0f)
    {
        if (pAnimRight)
            pAnimRight->SetBlendAmount(0.0f);
        if (pAnimLeft == NULL)
            pAnimLeft =
                CAnimManager::AddAnimation((RpClump *)pPlayerPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_MELEE_LEFT);
        pAnimLeft->SetBlendAmount(-fBlendX);
    }
    if (fBlendY < 0.0f)
    {
        if (pAnimBack)
            pAnimBack->SetBlendAmount(0.0f);
        if (pAnimFwd == NULL)
            pAnimFwd = CAnimManager::AddAnimation((RpClump *)pPlayerPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_MELEE_FWD);
        pAnimFwd->SetBlendAmount(-fBlendY);
    }
    else if (fBlendY > 0.0f)
    {
        if (pAnimFwd)
            pAnimFwd->SetBlendAmount(0.0f);
        if (pAnimBack == NULL)
            pAnimBack =
                CAnimManager::AddAnimation((RpClump *)pPlayerPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_MELEE_BACK);
        pAnimBack->SetBlendAmount(fBlendY);
    }
    m_nComboSet = MCOMBO_MOVE;
    m_nLastCommand = m_nNextCommand;
    m_nNextCommand = MCOMMAND_IDLE;
}

uint32 CTaskSimpleFightingControl::DEFAULT_FIGHT_ATTACK_PERIOD = 2000;

float FIGHT_CONTROL_TIME_TO_IDLE = 60000.0f;
float FIGHT_CONTROL_BLOCK_CHANCE = 2.0f;
int FIGHT_CONTROL_BLOCK_MINTIME = 500;
int FIGHT_CONTROL_BLOCK_MAXTIME = 2000;

CTaskSimpleFightingControl::CTaskSimpleFightingControl(CEntity *pTargetEntity, float fAngle, float fRange)
    : CTaskSimple(),
      m_bIsFinished(false),
      m_nComboSet(0),
      m_pTargetEntity(pTargetEntity)
{
    if (m_pTargetEntity)
        m_pTargetEntity->RegisterReference(&m_pTargetEntity);
    m_fAttackAngle = fAngle;
    m_fAttackRange = fRange;
    m_fAttackFreq = 1.0f;
    m_nNextAttackTime = 0;
    m_nBlockCounter = 0;
}

CTaskSimpleFightingControl::~CTaskSimpleFightingControl()
{
    if (m_pTargetEntity)
        m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
}

// The collision block is written out for each of the three event types, each reading its own class's normal (all at
// the same offset), where Android has one `if` with the tests joined by `||` and one body that casts to
// CEventVehicleCollision. With one body `this` is referenced once after entry, the allocator colours it last (-5
// against pPed's 12) and it gets ebp; the original has it in edi, iPriority in ebp and pPed in ebx, which three bodies
// give (three times the references: `this` 7, pPed 2, iPriority -43 in the allocator's log), and cross-jumping merges
// the copies into the one the original has. Two bodies (1+2 or 2+1) are 37 bytes off, so the bytes decide the split.
// One body with Android's pEventVeh/vNorm locals is 36 bytes off, a switch on the type 195 (fmy, #2219).
// Not Android's either, and not tagged: the dot product negated and compared with 0.707 (`fchs`, then the compare).
bool CTaskSimpleFightingControl::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_LEISURE)
        return false;
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
        return true;
    if (iPriority == ABORT_PRIORITY_URGENT && pEvent)
    {
        if (pEvent->GetEventPriority() < 22)
            return false;
        if (pEvent->GetEventType() == CEventTypes::EVENT_PED_COLLISION_WITH_PED ||
            pEvent->GetEventType() == CEventTypes::EVENT_PED_COLLISION_WITH_PLAYER ||
            pEvent->GetEventType() == CEventTypes::EVENT_PLAYER_COLLISION_WITH_PED)
            return false;
        else if (pEvent->GetEventType() == CEventTypes::EVENT_VEHICLE_COLLISION)
        {
            if (m_pTargetEntity == NULL)
                return true;
            CVector vDiff;
            vDiff.FromSubtract(m_pTargetEntity->GetPosition(), pPed->GetPosition());
            vDiff.Normalise();
            const float fDot = -DotProduct(((CEventVehicleCollision *)pEvent)->GetNormal(), vDiff);
            if (fDot < 0.707f)
                return false;
        }
        else if (pEvent->GetEventType() == CEventTypes::EVENT_OBJECT_COLLISION)
        {
            if (m_pTargetEntity == NULL)
                return true;
            CVector vDiff;
            vDiff.FromSubtract(m_pTargetEntity->GetPosition(), pPed->GetPosition());
            vDiff.Normalise();
            const float fDot = -DotProduct(((CEventObjectCollision *)pEvent)->GetNormal(), vDiff);
            if (fDot < 0.707f)
                return false;
        }
        else if (pEvent->GetEventType() == CEventTypes::EVENT_BUILDING_COLLISION)
        {
            if (m_pTargetEntity == NULL)
                return true;
            CVector vDiff;
            vDiff.FromSubtract(m_pTargetEntity->GetPosition(), pPed->GetPosition());
            vDiff.Normalise();
            const float fDot = -DotProduct(((CEventBuildingCollision *)pEvent)->GetNormal(), vDiff);
            if (fDot < 0.707f)
                return false;
        }
    }
    if (pPed->GetPedIntelligence()->GetTaskFighting())
        return pPed->GetPedIntelligence()->GetTaskSecondaryAttack()->MakeAbortable(pPed, iPriority, pEvent);
    return true;
}

bool CTaskSimpleFightingControl::ProcessPed(CPed *pPed)
{
    if (m_pTargetEntity == NULL)
        return true;
    CTaskSimpleFight *pTaskFight;
    eMeleeCommand nCommand = MCOMMAND_IDLE;
    if (m_bIsFinished)
        return true;
    float fShootRate = pPed->m_nShootRate;
    if (pPed->GetCharCreatedBy() != MISSION_CHAR && pPed->GetPedType() != PEDTYPE_COP && pPed->m_nShootRate == 40)
        fShootRate = pPed->m_pPedStats->m_nStatFlags;
    pPed->GiveWeaponAtStartOfFight();
    if (pPed->GetPedIntelligence()->GetTaskSecondaryAttack() == NULL)
    {
        pPed->GetPedIntelligence()->AddTaskSecondaryAttack(
            new CTaskSimpleFight(m_pTargetEntity, MCOMMAND_IDLE, FIGHT_CONTROL_TIME_TO_IDLE));
        m_nNextAttackTime = 0;
    }
    else if (pPed->GetPedIntelligence()->GetTaskSecondaryAttack()->GetTaskType() != CTaskTypes::TASK_SIMPLE_FIGHT)
    {
        pPed->GetPedIntelligence()->GetTaskSecondaryAttack()->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
        return false;
    }
    else if (m_nNextAttackTime <= CTimer::GetTimeInMilliseconds())
    {
        m_nNextAttackTime = 0;
        nCommand = MCOMMAND_ATTACK_1;
        if (pPed->m_nExtraMeleeCombo != MCOMBO_UNARMED_1 && pPed->GetWeapon()->GetWeaponType() == WEAPONTYPE_UNARMED)
            nCommand = MCOMMAND_ATTACK_2;
    }
    else if (m_pTargetEntity->GetIsTypePed() && m_nBlockCounter == 0 &&
             CGeneral::GetRandomNumberInRange(0.0f, 100.0f) < fShootRate * FIGHT_CONTROL_BLOCK_CHANCE / 40.0f)
    {
        m_nBlockCounter =
            CGeneral::GetRandomNumberInRange((int32)FIGHT_CONTROL_BLOCK_MINTIME, (int32)FIGHT_CONTROL_BLOCK_MAXTIME);
        nCommand = MCOMMAND_BLOCK;
    }
    else if (m_nBlockCounter > 0)
    {
        if (m_nBlockCounter > CTimer::GetTimeElapsedInMilliseconds())
            m_nBlockCounter -= CTimer::GetTimeElapsedInMilliseconds();
        else
            m_nBlockCounter = 0;
        nCommand = MCOMMAND_BLOCK;
    }
    pTaskFight = (CTaskSimpleFight *)pPed->GetPedIntelligence()->GetTaskSecondaryAttack();
    m_fAttackRange = pTaskFight->GetRange();
    if (m_nNextAttackTime == 0)
    {
        float fAttackTimeMult =
            CGeneral::GetRandomNumberInRange(0.25f, 1.25f) / (0.3f + 0.7f * (fShootRate * m_fAttackFreq / 40.0f));
        m_nNextAttackTime = DEFAULT_FIGHT_ATTACK_PERIOD;
        m_nNextAttackTime *= fAttackTimeMult;
        m_nNextAttackTime += CTimer::GetTimeInMilliseconds();
    }
    if (pTaskFight->GetCurrentCombo() <= MCOMBO_MOVE)
    {
        int16 nMoveCommand = CalcMoveCommand(pPed);
        if (nMoveCommand > -1)
            nCommand = (eMeleeCommand)nMoveCommand;
    }
    pTaskFight->ControlFight(m_pTargetEntity, nCommand);
    return false;
}

float FIGHTING_MAX_HEADING_DIFF = PI / 12.0f;

int16 CTaskSimpleFightingControl::CalcMoveCommand(CPed *pPed)
{
    if (m_pTargetEntity == NULL)
        return -1;
    CVector vecDiff = m_pTargetEntity->GetPosition() - pPed->GetPosition();
    float fRangeDiff = vecDiff.Magnitude();
    float fAngleDiff = CMaths::ATan2(-vecDiff.x, vecDiff.y) - pPed->GetCurrentHeading();
    if (fAngleDiff > PI)
        fAngleDiff -= 2.0f * PI;
    else if (fAngleDiff < -PI)
        fAngleDiff += 2.0f * PI;
    float fHeadingDiff = CMaths::Abs(fAngleDiff);
    if (fHeadingDiff > FIGHTING_MAX_HEADING_DIFF)
    {
        m_nNextAttackTime += CTimer::GetTimeElapsedInMilliseconds();
        return MCOMMAND_IDLE;
    }
    else if (m_pTargetEntity->GetIsTypePed())
    {
        bool bNecessaryMoveFwd = (CGeneral::GetRandomNumber() & 15) == 0;
        if (fRangeDiff - m_fAttackRange > 0.1f)
            return MCOMMAND_MOVE_FWD;
        else if (fRangeDiff - m_fAttackRange > -0.1f)
        {
            if (bNecessaryMoveFwd)
                return MCOMMAND_SHUFFLE_FWD;
        }
        else if (fRangeDiff < 0.8f)
        {
            if (bNecessaryMoveFwd)
                return MCOMMAND_SHUFFLE_BACK;
        }
        else if ((CGeneral::GetRandomNumber() & 63) == 0)
            return MCOMMAND_SHUFFLE_LEFT;
        else if ((CGeneral::GetRandomNumber() & 63) == 0)
            return MCOMMAND_SHUFFLE_RIGHT;
    }
    else if (m_pTargetEntity->GetIsTypeVehicle())
    {
        CVector normals[4];
        float dists[4];
        CPedGeometryAnalyser::ComputeEntityBoundingBoxPlanes(m_pTargetEntity->GetPosition().z, *m_pTargetEntity,
                                                             normals, dists);
        int iSide = CPedGeometryAnalyser::ComputeEntityHitSide(pPed->GetPosition(), *m_pTargetEntity);
        float fDist = DotProduct(normals[iSide], pPed->GetPosition());
        fDist += dists[iSide];
        if (fDist > 0.7f)
            return MCOMMAND_MOVE_FWD;
    }
    else
    {
        if (fRangeDiff - m_fAttackRange > 0.3f)
            return MCOMMAND_MOVE_FWD;
    }
    return -1;
}

CPed *CTaskSimpleFight::FightHitPed(CPed *pPed, CPed *pHitPed, CVector &vecHitPoint, CVector &vecDelta,
                                    int16 nColPieceType)
{
    if (pHitPed->IsPlayer() &&
        pHitPed->GetPedIntelligence()->GetTaskActive()->GetTaskType() == CTaskTypes::TASK_SIMPLE_GET_UP)
        return NULL;

    if (pHitPed->GetPedIntelligence()->GetTaskFighting() &&
        pHitPed->GetPedIntelligence()->GetTaskFighting()->BeHitWhileBlocking(pHitPed, pPed, m_nComboSet,
                                                                             m_nCurrentMove))
    {
        tMeleeComboSet &currentCombo = m_aComboData[m_nComboSet - MCOMBO_UNARMED_1];
        pPed->m_PedAudioEntity.AddAudioEvent(currentCombo.aAltHitSound[m_nCurrentMove], -9.0f, 1.0f, pHitPed, 0, 0, 0);
        if (m_nComboSet == MCOMBO_UNARMED_2 && m_nCurrentMove >= MATTACK_1 && m_nCurrentMove <= MATTACK_3)
            pPed->m_PedAudioEntity.AddAudioEvent(currentCombo.aAltHitSound[m_nCurrentMove], -9.0f, 1.0f, pHitPed, 0, 0,
                                                 AE_DOUBLE_HIT_DELAYS_MS[m_nCurrentMove]);
        return NULL;
    }

    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), WEAPONSKILL_STD);
    tMeleeComboSet &currentCombo = m_aComboData[m_nComboSet - MCOMBO_UNARMED_1];
    int32 nStrikeDamage = GetStrikeDamage(pPed);
    // Android's (its DWARF has it with no location): unused, but it reads vecDelta, so FightStrike keeps vecDelta's
    // stores and its frame (cl records how a function in the file uses each pointer or reference parameter)
    CVector vecStrikePos = vecHitPoint + vecDelta;
    m_nContinueStrike = -1;

    int nDirn = CPedGeometryAnalyser::ComputePedShotSide(*pHitPed, pPed->GetPosition());
    bool bHitPed = CWeapon::GenerateDamageEvent(pHitPed, pPed, pPed->GetWeapon()->GetWeaponType(), nStrikeDamage,
                                                (ePedPieceTypes)nColPieceType, nDirn);

    if (pPed->GetWeapon()->GetWeaponType() == WEAPONTYPE_CHAINSAW)
        pPed->m_PedWeaponAudioEntity.AddAudioEvent(AUDIO_EVENT_WEAPON_CHAINSAW_CUTTING);

    // nDirn: the side hit, 0 the front (then 1 left, 2 back, 3 right)
    if (nDirn == 0)
    {
        if (m_nComboSet == MCOMBO_UNARMED_2 && m_nCurrentMove >= MATTACK_1 && m_nCurrentMove <= MATTACK_3)
        {
            pPed->m_PedAudioEntity.AddAudioEvent(currentCombo.aHitSound[m_nCurrentMove], 0.0f, 1.0f, pHitPed, 0, 0, 0);
            pPed->m_PedAudioEntity.AddAudioEvent(currentCombo.aHitSound[m_nCurrentMove], 0.0f, 1.0f, pHitPed, 0, 0,
                                                 AE_DOUBLE_HIT_DELAYS_MS[m_nCurrentMove]);
        }
        else if (m_nComboSet == MCOMBO_UNARMED_4 && m_nCurrentMove == MATTACK_2)
        {
            pPed->m_PedAudioEntity.AddAudioEvent(currentCombo.aHitSound[m_nCurrentMove], 0.0f, 1.0f, pHitPed, 0, 0,
                                                 AE_DOUBLE_HIT_DELAYS_MS[m_nCurrentMove]);
            pPed->m_PedAudioEntity.AddAudioEvent(currentCombo.aHitSound[m_nCurrentMove], 0.0f, 1.0f, pHitPed, 0, 0,
                                                 AE_DOUBLE_HIT_DELAYS_MS[m_nCurrentMove] * 2.8f);
        }
        else
            pPed->m_PedAudioEntity.AddAudioEvent(currentCombo.aHitSound[m_nCurrentMove], 0.0f, 1.0f, pHitPed, 0, 0, 0);
    }
    else
    {
        pPed->m_PedAudioEntity.AddAudioEvent(currentCombo.aAltHitSound[m_nCurrentMove], 0.0f, 1.0f, pHitPed, 0, 0, 0);
        if (m_nComboSet == MCOMBO_UNARMED_2 && m_nCurrentMove >= MATTACK_1 && m_nCurrentMove <= MATTACK_3)
            pPed->m_PedAudioEntity.AddAudioEvent(currentCombo.aAltHitSound[m_nCurrentMove], 0.0f, 1.0f, pHitPed, 0, 0,
                                                 AE_DOUBLE_HIT_DELAYS_MS[m_nCurrentMove]);
    }

    if (pPed->IsPlayer())
        pPed->Say(CONTEXT_GLOBAL_FIGHT, 0, 1.0f, 0, 0, 0);

    CEventSoundQuiet eventNoise(pPed, 55.0f, -1, CVector(0.0f, 0.0f, 0.0f));
    GetEventGlobalGroup()->Add(eventNoise, false);

    int32 bloodChance;
    if (m_nComboSet == MCOMBO_BBALLBAT || m_nComboSet == MCOMBO_KNIFE || m_nComboSet == MCOMBO_GOLFCLUB ||
        m_nComboSet == MCOMBO_SWORD || m_nComboSet == MCOMBO_CHAINSAW)
        bloodChance = 100;
    else if (m_nComboSet == MCOMBO_UNARMED_1 && m_nCurrentMove == MATTACK_MOVING)
        bloodChance = -1;
    else
        bloodChance = 100.0f - pHitPed->GetHealth();

    if (CGeneral::GetRandomNumberInRange(0, 100) < bloodChance)
    {
        CVector bloodPos = vecHitPoint;
        CVector bloodDir = pPed->GetPosition() - pHitPed->GetPosition();
        bloodDir.Normalise();
        if (!pHitPed->IsAlive())
        {
            bloodDir.x = 0.0f;
            bloodDir.y = 0.0f;
            bloodDir.z = 2.0f;
        }
        int32 numBlood = 8;
        if (m_nComboSet == MCOMBO_BBALLBAT || m_nComboSet == MCOMBO_KNIFE || m_nComboSet == MCOMBO_GOLFCLUB ||
            m_nComboSet == MCOMBO_SWORD || m_nComboSet == MCOMBO_CHAINSAW)
        {
            numBlood = 16;
            if (pHitPed->IsAlive())
                bloodDir *= 1.5f;
        }
        g_fx.AddBlood(bloodPos, bloodDir, numBlood, pHitPed->m_lightingFromCollision);
    }

    if (bHitPed)
        return pHitPed;
    return NULL;
}

void CTaskSimpleFight::FightHitCar(CPed *pPed, CVehicle *pHitCar, CVector &vecHitPoint, CVector &vecDelta,
                                   int16 nColPieceType, uint8 nColSurfaceType)
{
    float HealthBefore = pHitCar->m_nHealth, HealthAfter;
    float fStrikeDamage = GetStrikeDamage(pPed);
    eWeaponType weaponType = pPed->GetWeapon()->GetWeaponType();
    if (weaponType == WEAPONTYPE_CHAINSAW)
    {
        CVector vecMoveSpeed(0.0f, 0.0f, 0.0f);
        RpHAnimHierarchy *pHierarchy = GetAnimHierarchyFromSkinClump((RpClump *)pPed->m_pRwObject);
        // bone 24: the right hand
        RwMatrix *boneMat = &RpHAnimHierarchyGetMatrixArray(pHierarchy)[RpHAnimIDGetIndex(pHierarchy, BONETAG_R_HAND)];
        CVector sparkDir(boneMat->at);
        float sparkSpeed = 5.0f;
        g_fx.AddSparks(vecHitPoint, sparkDir, sparkSpeed, 32, vecMoveSpeed, true, 0.3f, 1.0f);
        // The original's operands, in its order: libGTASA's rows for both calls (TaskAttack.cpp:1164 and 1168) are the
        // columns of `.00075f * pHitCar->pHandling->fMass * fStrikeDamage` and `.01f * ...` at two tabs, the constant
        // first; cl moves it last.
        // FAKEMATCH (#2055): the parentheses round the mass (here and below) put it first, as the original loads it;
        // a bare member through a pointer always comes after the fStrikeDamage local, the original's order included
        // (opx, 2026-11-13) The commute log shows it is the float lowering's swap (`mul lower [pHandling+4]
        // fStrikeDamage -> fStrikeDamage [...]`), which goes by kind, not by symbol number, so no numbering replaces the
        // brackets; Android's `fStrikeDamage * (fMass * 0.00075f)` folds the constant first (20 bytes off)
        pHitCar->VehicleDamage(.00075f * (pHitCar->pHandling->fMass) * fStrikeDamage, nColPieceType, pPed,
                               &vecHitPoint, &vecDelta, WEAPONTYPE_CHAINSAW);
    }
    else
        pHitCar->VehicleDamage(.01f * (pHitCar->pHandling->fMass) * fStrikeDamage, nColPieceType, pPed, &vecHitPoint,
                               &vecDelta, weaponType);
    CCrime::ReportCrime(CRIME_DAMAGE_TO_PROPERTY, pHitCar, pPed);
    if (pHitCar->pDriver)
    {
        CEventVehicleDamageWeapon eventVehicleDamage(pHitCar, pPed, WEAPONTYPE_BASEBALLBAT);
        pHitCar->pDriver->GetPedIntelligence()->AddEvent(eventVehicleDamage, false);
    }
    int i;
    for (i = 0; i < pHitCar->m_nMaxPassengers; i++)
    {
        CPed *pPassenger = pHitCar->pPassengers[i];
        if (pPassenger)
        {
            CEventVehicleDamageWeapon eventVehicleDamage(pHitCar, pPed, WEAPONTYPE_BASEBALLBAT);
            pPassenger->GetPedIntelligence()->AddEvent(eventVehicleDamage, false);
        }
    }
    HealthAfter = pHitCar->m_nHealth;
    if (HealthAfter < HealthBefore)
    {
        pHitCar->LastDamagedWeaponType = weaponType;
        pHitCar->pLastDamageEntity = pPed;
        pPed->RegisterReference(&pHitCar->pLastDamageEntity);
    }
    if (pPed->GetWeapon()->GetWeaponType() == WEAPONTYPE_CHAINSAW)
        pPed->m_PedWeaponAudioEntity.AddAudioEvent(AUDIO_EVENT_WEAPON_CHAINSAW_CUTTING);
    tMeleeComboSet &currentCombo = m_aComboData[m_nComboSet - MCOMBO_UNARMED_1];
    pPed->m_PedAudioEntity.AddAudioEvent(currentCombo.aHitSound[m_nCurrentMove], 0.0f, 1.0f, pHitCar, nColSurfaceType,
                                         0, 0);
    g_fx.AddPunchImpact(vecHitPoint, vecDelta, 4);
}

void CTaskSimpleFight::FightHitObj(CPed *pPed, CObject *pHitObj, CVector &vecHitPoint, CVector &vecDelta,
                                   int16 nColPieceType, uint8 nColSurfaceType)
{
    CVector vecNormal = vecDelta;
    float fStrikeDamage = GetStrikeDamage(pPed);
    if (pHitObj->m_nCollisionDamageEffect >= D_EFFECT_BREAKABLE)
    {
        pHitObj->ObjectDamage(fStrikeDamage * 10.0f, &vecHitPoint, &vecNormal, pPed,
                              pPed->GetWeapon()->GetWeaponType());
    }
    else if (!pHitObj->m_nPhysicalFlags.bInfiniteMass && pHitObj->m_pObjectInfo->m_fCollisionDamageMultiplier < 99.9f)
    {
        if (pHitObj->GetIsStatic() && pHitObj->m_pObjectInfo->m_fUprootLimit <= 0.0f)
        {
            pHitObj->SetIsStatic(false);
            pHitObj->AddToMovingList();
        }
        if (!pHitObj->GetIsStatic())
        {
            float fShootForce = -0.5f;
            if (pHitObj->m_nPhysicalFlags.bPoolBallPhysics)
                fShootForce = -0.1f;
            pHitObj->ApplyForce(fShootForce * vecNormal, vecHitPoint - pHitObj->GetPosition(), true);
        }
        pHitObj->ObjectDamage(fStrikeDamage * 10.0f, &vecHitPoint, &vecNormal, pPed,
                              pPed->GetWeapon()->GetWeaponType());
    }
    else
    {
        pHitObj->ObjectDamage(fStrikeDamage * 10.0f, &vecHitPoint, &vecNormal, pPed,
                              pPed->GetWeapon()->GetWeaponType());
    }
    if (pPed->GetWeapon()->GetWeaponType() == WEAPONTYPE_CHAINSAW)
        pPed->m_PedWeaponAudioEntity.AddAudioEvent(AUDIO_EVENT_WEAPON_CHAINSAW_CUTTING);
    tMeleeComboSet &currentCombo = m_aComboData[m_nComboSet - MCOMBO_UNARMED_1];
    pPed->m_PedAudioEntity.AddAudioEvent(currentCombo.aHitSound[m_nCurrentMove], 0.0f, 1.0f, pHitObj, nColSurfaceType,
                                         0, 0);
    g_fx.AddPunchImpact(vecHitPoint, vecNormal, 4);
}

void CTaskSimpleFight::FightSetUpCol(float fRadius)
{
    if (m_sStrikeColModel.m_pColData == NULL)
    {
        m_sStrikeColModel.m_pColData = &m_sStrikeColData;
        m_sStrikeColData.m_pSphereArray = m_sStrikeSpheres;
        m_sStrikeColData.m_nNoOfSpheres = 1;
    }
    m_sStrikeColData.m_pSphereArray[0].Set(fRadius, CVector(0.0f, 0.0f, 0.0f), 0, 0, 255);
    m_sStrikeColModel.SetBoundRadius(fRadius);
    m_sStrikeColModel.SetBoundOffset(CVector(0.0f, 0.0f, 0.0f));
    m_sStrikeColModel.SetBoundBoxMin(CVector(-fRadius, -fRadius, -fRadius));
    m_sStrikeColModel.SetBoundBoxMax(CVector(fRadius, fRadius, fRadius));
}

bool CTaskSimpleFight::FindTargetOnGround(CPed *pPed)
{
    if (!CLocalisation::KickingWhenDown())
        return false;

    CVector vecTorsoPos(0.0f, 0.0f, 0.0f);
    float fGroundRangeFwd =
        m_aHitOffset[MHIT_LEVEL_GROUND].y + m_aComboData[m_nComboSet - MCOMBO_UNARMED_1].aRadius[MATTACK_GROUND];
    float fGroundRangeSide = fGroundRangeFwd + 0.2f;
    fGroundRangeFwd += 0.4f;

    if (m_pTargetEntity)
    {
        if (m_pTargetEntity->GetIsTypePed())
        {
            ((CPed *)m_pTargetEntity)->GetBonePosition((RwV3d &)vecTorsoPos, BONETAG_SPINE1, false);

            bool bPedOnGround = false;
            if (((CPed *)m_pTargetEntity)->IsAlive() == false || vecTorsoPos.z < pPed->GetPosition().z - 0.2f)
                bPedOnGround = true;
            else if (((CPed *)m_pTargetEntity)->m_nPedFlags.bIsDucking)
            {
                bPedOnGround = true;
                fGroundRangeFwd -= 0.4f;
            }

            if (bPedOnGround)
            {
                CTask *pTaskSimplest = ((CPed *)m_pTargetEntity)->GetPedIntelligence()->GetTaskActiveSimplest();
                if (pTaskSimplest && pTaskSimplest->GetTaskType() == CTaskTypes::TASK_SIMPLE_FALL &&
                    ((CTaskSimpleFall *)pTaskSimplest)->GetAnim() &&
                    ((CTaskSimpleFall *)pTaskSimplest)->GetAnim()->GetCurrentTime() <
                        ((CTaskSimpleFall *)pTaskSimplest)->GetAnim()->GetTotalTime())
                    return false;

                if (CMaths::Abs(DotProduct(m_pTargetEntity->GetPosition() - pPed->GetPosition(),
                                           m_pTargetEntity->GetMatrix().GetForward())) < fGroundRangeFwd &&
                    CMaths::Abs(DotProduct(m_pTargetEntity->GetPosition() - pPed->GetPosition(),
                                           m_pTargetEntity->GetMatrix().GetRight())) < fGroundRangeSide)
                    return true;
            }
        }
        else if (m_pTargetEntity == pPed->m_pGroundPhysical)
            return true;
    }

    if (m_pTargetEntity == NULL && pPed->IsPlayer())
    {
        float fHeading;
        float fHeadingDiff;
        CVector vecDelta;
        CPed *pTestPed;
        CPed *pStoredPed = NULL;
        float fStoredHeading = 0.0f;
        float fStoredHeadingDiff = PI;
        CEntity **ppClosePeds = pPed->GetPedIntelligence()->GetNearbyPeds();
        for (int32 i = 0; i < 16; i++)
        {
            pTestPed = (CPed *)ppClosePeds[i];
            if (pTestPed == NULL)
                continue;

            pTestPed->GetBonePosition((RwV3d &)vecTorsoPos, BONETAG_SPINE1, false);
            if (pTestPed->GetPedState() == PED_DEAD || vecTorsoPos.z < pPed->GetPosition().z - 0.2f)
            {
                vecDelta = pTestPed->GetPosition() - pPed->GetPosition();
                if (CMaths::Abs(DotProduct(vecDelta, pTestPed->m_pMat->GetForward())) < fGroundRangeFwd &&
                    CMaths::Abs(DotProduct(vecDelta, pTestPed->m_pMat->GetRight())) < fGroundRangeSide)
                {
                    fHeading = CMaths::ATan2(-vecDelta.x, vecDelta.y);
                    fHeadingDiff = fHeading - pPed->GetCurrentHeading();
                    if (fHeadingDiff < -PI)
                        fHeadingDiff += TWOPI;
                    else if (fHeadingDiff > PI)
                        fHeadingDiff -= TWOPI;
                    if (fHeadingDiff < 0.0f)
                        fHeadingDiff *= -1.0f;

                    if (fHeadingDiff < PI / 3.0f)
                    {
                        if (pStoredPed == NULL || (pStoredPed->m_nHealth <= 0.0f && pTestPed->m_nHealth > 0.0) ||
                            fHeadingDiff < fStoredHeadingDiff)
                        {
                            pStoredPed = pTestPed;
                            fStoredHeading = fHeading;
                            fStoredHeadingDiff = fHeadingDiff;
                        }
                    }
                }
            }
        }

        if (pStoredPed)
        {
            pPed->SetDesiredHeading(fStoredHeading);
            return true;
        }
        if (pPed->m_pGroundPhysical && pPed->m_pGroundPhysical->GetIsTypeVehicle() &&
            ((CVehicle *)pPed->m_pGroundPhysical)->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
            return true;
    }
    return false;
}

void CTaskSimpleFight::FinishMeleeAnimCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleFight *pFightTask = (CTaskSimpleFight *)pData;
    if (pFightTask->m_pAnim == pAnim)
        pFightTask->m_pAnim = NULL;
    else if (pFightTask->m_pIdleAnim == pAnim)
        pFightTask->m_pIdleAnim = NULL;
    if (pAnim->GetAnimId() == ANIM_STD_FIGHT_2IDLE)
        pFightTask->m_bIsFinished = true;
    if (pFightTask->m_pIdleAnim == NULL &&
        (pFightTask->m_nLastCommand == MCOMMAND_END_RUNAWAY || pFightTask->m_nLastCommand == MCOMMAND_END_SPRINTAWAY ||
         pFightTask->m_nLastCommand == MCOMMAND_END_QUICK || pFightTask->m_nLastCommand == MCOMMAND_END_SLOW))
        pFightTask->m_bIsFinished = true;
}

eMeleeCombo CTaskSimpleFight::GetComboType(char *pComboName)
{
    if (!strcmp(pComboName, "UNARMED"))
        return MCOMBO_UNARMED_1;
    if (!strcmp(pComboName, "BBALLBAT"))
        return MCOMBO_BBALLBAT;
    if (!strcmp(pComboName, "KNIFE"))
        return MCOMBO_KNIFE;
    if (!strcmp(pComboName, "GOLFCLUB"))
        return MCOMBO_GOLFCLUB;
    if (!strcmp(pComboName, "SWORD"))
        return MCOMBO_SWORD;
    if (!strcmp(pComboName, "CHAINSAW"))
        return MCOMBO_CHAINSAW;
    if (!strcmp(pComboName, "DILDO"))
        return MCOMBO_DILDO;
    if (!strcmp(pComboName, "FLOWERS"))
        return MCOMBO_FLOWERS;
    return MCOMBO_UNARMED_1;
}

CTask *CTaskSimpleFight::Clone() const
{
    return new CTaskSimpleFight(m_pTargetEntity, m_nLastCommand, m_nIdlePeriod);
}

bool CTaskSimpleFight::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (pEvent && (pEvent->GetEventPriority() <= 31 || pEvent->GetEventPriority() == 60))
            return false;
        if (m_pAnim)
        {
            if (iPriority == ABORT_PRIORITY_IMMEDIATE)
                m_pAnim->SetBlendDelta(-1000.0f);
            m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        if (m_pIdleAnim)
        {
            m_pIdleAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            if (m_pIdleAnim->GetBlendAmount() > 0.0f && m_pIdleAnim->GetBlendDelta() >= 0.0f)
            {
                if (iPriority == ABORT_PRIORITY_IMMEDIATE)
                    CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_IDLE,
                                                 1000.0f);
                else
                    CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_IDLE,
                                                 16.0f);
            }
            m_pIdleAnim = NULL;
        }
        if (pPed && pPed->IsPlayer())
        {
            pPed->GetPlayerData()->m_vecFightMovement = CVector2D(0.0f, 0.0f);
            SetPlayerMoveAnim((CPlayerPed *)pPed);
        }
        m_bIsFinished = true;
        return true;
    }
    m_nNextCommand = MCOMMAND_END_SLOW;
    return false;
}

int CHAIN_COUNT_LIMIT = 2;

void CTaskSimpleFight::StartAnim(CPed *pPed, int nNewMove)
{
    if (nNewMove < 0)
    {
        m_nNextCommand = MCOMMAND_IDLE;
        return;
    }

    if (m_pAnim)
    {
        m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
        m_pAnim = NULL;
    }

    switch (m_nNextCommand)
    {
    case MCOMMAND_ATTACK_1:
    case MCOMMAND_ATTACK_2:
    case MCOMMAND_ATTACK_3:
    case MCOMMAND_ATTACK_4:
        m_nCurrentMove = nNewMove;
        m_nContinueStrike = 1;
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject,
                                               m_aComboData[m_nComboSet - MCOMBO_UNARMED_1].nAnimGroup,
                                               (AnimationId)(ANIM_MELEE_ATTACK_1 + m_nCurrentMove), 8.0f);
        m_pAnim->SetFinishCallback(FinishMeleeAnimCB, this);
        if (m_nCurrentMove == MATTACK_GROUND && m_pAnim->GetCurrentTime() != 0.0f)
            m_pAnim->SetCurrentTime(m_aComboData[m_nComboSet - MCOMBO_UNARMED_1].aGroundLoopStart);
        if (pPed->GetPlayerData())
        {
            m_pAnim->SetSpeed(CStats::GetFatAndMuscleModifier(STAT_MODIFIER_FIGHT_SPEED));
            if (m_nCurrentMove < MATTACK_MOVING)
                pPed->SetMoveState(PEDMOVE_STILL);
        }
        break;
    case MCOMMAND_IDLE:
        m_nComboSet = MCOMBO_IDLE;
        m_nCurrentMove = 0;
        m_nContinueStrike = 0;
        if (pPed->GetMoveState() < PEDMOVE_WALK || !pPed->IsPlayer())
        {
            m_nComboSet = GetAvailableComboSet(pPed, MCOMMAND_IDLE);
            if (m_pIdleAnim == NULL)
            {
                m_pIdleAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject,
                                                           m_aComboData[m_nComboSet - MCOMBO_UNARMED_1].nAnimGroup,
                                                           ANIM_MELEE_IDLE, 8.0f);
                m_pIdleAnim->SetDeleteCallback(FinishMeleeAnimCB, this);
            }
            else if (m_pIdleAnim->GetBlendAmount() < 1.0f && m_pIdleAnim->GetBlendDelta() <= 0.0f)
            {
                m_pIdleAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject,
                                                           m_aComboData[m_nComboSet - MCOMBO_UNARMED_1].nAnimGroup,
                                                           ANIM_MELEE_IDLE, 8.0f);
            }
            if (pPed->IsPlayer())
            {
                pPed->GetPlayerData()->m_vecFightMovement = CVector2D(0.0f, 0.0f);
                SetPlayerMoveAnim((CPlayerPed *)pPed);
            }
            m_nComboSet = MCOMBO_IDLE;
        }
        else
            m_bIsFinished = true;
        break;
    case MCOMMAND_MOVE_FWD:
    case MCOMMAND_MOVE_LEFT:
    case MCOMMAND_MOVE_BACK:
    case MCOMMAND_MOVE_RIGHT:
    case MCOMMAND_SHUFFLE_FWD:
    case MCOMMAND_SHUFFLE_LEFT:
    case MCOMMAND_SHUFFLE_BACK:
    case MCOMMAND_SHUFFLE_RIGHT:
        if (!pPed->IsPlayer())
        {
            m_nContinueStrike = 0;
            m_nComboSet = MCOMBO_MOVE;
            // m_nCurrentMove indexes the step anims here: 0 forward, 1 left, 2 back, 3 right (ANIM_STD_MELEE_FWD + n).
            // A right shuffle gets 2, the back step (original bug, probably: right would be 3)
            if (m_nNextCommand == MCOMMAND_SHUFFLE_FWD)
            {
                m_nCurrentMove = 0;
                m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED,
                                                       ANIM_STD_FIGHT_SHUFFLE_F, 8.0f);
            }
            else if (m_nNextCommand == MCOMMAND_SHUFFLE_BACK)
            {
                m_nCurrentMove = 2;
                m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED,
                                                       ANIM_STD_FIGHT_SHUFFLE_B, 8.0f);
            }
            else
            {
                if (m_nNextCommand == MCOMMAND_SHUFFLE_LEFT)
                    m_nCurrentMove = 1;
                else if (m_nNextCommand == MCOMMAND_SHUFFLE_RIGHT)
                    m_nCurrentMove = 2;
                else
                    m_nCurrentMove = m_nNextCommand - MCOMMAND_MOVE_FWD;
                m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED,
                                                       (AnimationId)(ANIM_STD_MELEE_FWD + m_nCurrentMove), 8.0f);
            }
            if (m_nNextCommand == MCOMMAND_MOVE_FWD)
            {
                m_pAnim->SetDeleteCallback(FinishMeleeAnimCB, this);
                m_pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
            }
            else
            {
                m_pAnim->ClearFlag(ABA_FLAG_ISLOOPED);
                m_pAnim->ClearFlag(ABA_FLAG_ISSYNCRONISED);
                m_pAnim->SetFlag(ABA_FLAG_ISFINISHAUTOREMOVE);
                m_pAnim->SetFinishCallback(FinishMeleeAnimCB, this);
            }
        }
        break;
    case MCOMMAND_BLOCK:
        m_nCurrentMove = 0;
        m_nContinueStrike = 0;
        if (!(m_aComboData[m_nComboSet - MCOMBO_UNARMED_1].nFlags & MCOMBO_FLAG_BLOCK))
            m_nComboSet = MCOMBO_UNARMED_1;
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject,
                                               m_aComboData[m_nComboSet - MCOMBO_UNARMED_1].nAnimGroup,
                                               ANIM_MELEE_BLOCK, 8.0f);
        m_pAnim->SetFinishCallback(FinishMeleeAnimCB, this);
        break;
    case MCOMMAND_END_SLOW:
    case MCOMMAND_END_QUICK:
    case MCOMMAND_END_RUNAWAY:
    case MCOMMAND_END_SPRINTAWAY:
    case MCOMMAND_END_DUCK:
    {
        int8 nStoredCommand = m_nNextCommand;
        if (pPed->GetPlayerData())
        {
            pPed->GetPlayerData()->m_vecFightMovement = CVector2D(0.0f, 0.0f);
            SetPlayerMoveAnim((CPlayerPed *)pPed);
            if (nStoredCommand == MCOMMAND_END_SPRINTAWAY)
                pPed->GetPlayerData()->m_moveBlendRatio = 2.0f;
            else if (nStoredCommand == MCOMMAND_END_RUNAWAY)
                pPed->GetPlayerData()->m_moveBlendRatio = 1.0f;
        }
        else
        {
            if (nStoredCommand == MCOMMAND_END_SPRINTAWAY)
                pPed->SetMoveState(PEDMOVE_RUN);
            else if (nStoredCommand == MCOMMAND_END_RUNAWAY)
                pPed->SetMoveState(PEDMOVE_WALK);
            else
                pPed->SetMoveState(PEDMOVE_STILL);
            pPed->m_eMoveStateAnim = pPed->GetMoveState();
        }
        if (nStoredCommand == MCOMMAND_END_SPRINTAWAY)
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_RUN, 8.0f);
        else if (nStoredCommand == MCOMMAND_END_RUNAWAY)
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_WALK, 8.0f);
        else if (nStoredCommand == MCOMMAND_END_QUICK)
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_IDLE, 4.0f);
        else if (nStoredCommand == MCOMMAND_END_DUCK && pPed->m_nPedFlags.bIsDucking &&
                 pPed->GetPedIntelligence()->GetTaskDuck(true))
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_WEAPON_CROUCH, 4.0f);
        else
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_IDLE, 2.0f);
        if (m_pIdleAnim)
            m_pIdleAnim->ClearFlag(ABA_FLAG_ISPLAYING);
        else
            m_bIsFinished = true;
        m_nNextCommand = MCOMMAND_END_RUNAWAY;
        break;
    }
    }
    m_nLastCommand = m_nNextCommand;
    m_nNextCommand = MCOMMAND_IDLE;
}

// The sphere loop's vecDelta is stored (through a temporary, copied with integer moves) and the two GetBoundCentre
// temporaries get slots of their own only because FightHitPed above reads vecDelta (its vecStrikePos, Android's): with
// FightHitPed leaving that parameter unused, cl drops vecDelta's stores here and the frame is 0x18 bytes smaller.
uint8 CTaskSimpleFight::FightStrike(CPed *pPed, CVector &vec)
{
    CVector vecDelta;
    CVector vecPed2HitPed, vecTemp;
    float fTempDist;
    uint8 nHit = false;
    uint8 nColPieceType = 0;
    uint8 nSwingMissed = true;
    float fSphereDist = 0.0f, fBoundCentreDist = 0.0f;
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), WEAPONSKILL_STD);
    tMeleeComboSet &currentCombo = m_aComboData[m_nComboSet - MCOMBO_UNARMED_1];

    CMatrix matTestPoint;

    if (pPed == FindPlayerPed(-1) && pPed->GetWeapon()->GetWeaponType() != WEAPONTYPE_UNARMED)
        CGlass::BreakGlassPhysically(vec, currentCombo.aRadius[m_nCurrentMove]);

    CEntity **ppClosePeds = pPed->GetPedIntelligence()->GetNearbyPeds();
    CEntity **ppCloseCars = pPed->GetPedIntelligence()->GetNearbyVehicles();
    CEntity *ppCloseObjects[16];
    int16 nNumObj = 0;
    CPed *pConnectWithPed = NULL;
    if (pPed->IsPlayer())
        CWorld::FindObjectsInRange(vec, 5.0f, true, &nNumObj, 16, ppCloseObjects, false, false, false, true, false);

    FightSetUpCol(currentCombo.aRadius[m_nCurrentMove]);
    CMatrix matTestStrike(pPed->GetMatrix());
    matTestStrike.SetTranslateOnly(vec);

    for (int i = 0; i < 2 * CEntityScanner::MAX_NUM_ENTITIES + nNumObj; i++)
    {
        CEntity *pCloseEntity;
        CPed *pHitPed = NULL;
        CVehicle *pHitCar = NULL;
        CObject *pHitObj = NULL;
        if (i < CEntityScanner::MAX_NUM_ENTITIES)
        {
            pCloseEntity = ppClosePeds[i];
            pHitPed = (CPed *)pCloseEntity;
        }
        else if (i < 2 * CEntityScanner::MAX_NUM_ENTITIES)
        {
            pCloseEntity = ppCloseCars[i - CEntityScanner::MAX_NUM_ENTITIES];
            pHitCar = (CVehicle *)pCloseEntity;
        }
        else
        {
            pCloseEntity = ppCloseObjects[i - 2 * CEntityScanner::MAX_NUM_ENTITIES];
            pHitObj = (CObject *)pCloseEntity;
        }

        if (pCloseEntity == NULL)
            continue;

        fSphereDist = currentCombo.aRadius[m_nCurrentMove] + pCloseEntity->GetBoundRadius();
        if (pHitPed && currentCombo.aHitLevel[m_nCurrentMove] >= MHIT_LEVEL_HIGH_LONG)
            fSphereDist += currentCombo.aRadius[m_nCurrentMove] * 0.5f;

        if ((pHitPed && (pHitPed->GetUsesCollision() || pHitPed->IsAlive() == false ||
                         (pHitPed->m_nPedFlags.bInVehicle && pHitPed->m_pMyVehicle &&
                          pHitPed->m_pMyVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE))) ||
            (pHitCar && pHitCar->GetBaseVehicleType() == VEHICLE_TYPE_CAR) || (pHitObj && pHitObj->GetUsesCollision()))
        {
            if (pHitPed)
                fBoundCentreDist = (pCloseEntity->GetBoundCentre() - vec).Magnitude2DSqr();
            else
                fBoundCentreDist = (pCloseEntity->GetBoundCentre() - vec).MagnitudeSqr();

            if (fBoundCentreDist < fSphereDist * fSphereDist)
            {
                if (pHitPed)
                {
                    int nCountLoops = 0;
                    CColModel *pColModel = ((CPedModelInfo *)CModelInfo::GetModelInfo(pHitPed->m_nModelIndex))
                                               ->AnimatePedColModelSkinnedWorld((RpClump *)pHitPed->m_pRwObject);
                    CCollisionData *pColData = pColModel->GetCollisionData();
                    nHit = false;
                    while (nCountLoops < 2)
                    {
                        for (int j = 0; j < pColData->m_nNoOfSpheres; j++)
                        {
                            vecDelta = pColData->m_pSphereArray[j].m_vecCentre - vec;
                            fTempDist = vecDelta.MagnitudeSqr();
                            fSphereDist = pColData->m_pSphereArray[j].m_fRadius + currentCombo.aRadius[m_nCurrentMove];
                            fSphereDist *= fSphereDist;
                            if (fTempDist < fSphereDist)
                            {
                                nColPieceType = PED_SPHERE_CHEST;
                                CPed *pTempPed = FightHitPed(pPed, pHitPed, vec, vecDelta, nColPieceType);
                                if (pTempPed)
                                    pConnectWithPed = pTempPed;
                                nSwingMissed = false;
                                nHit = true;
                                break;
                            }
                        }
                        if (!nHit && currentCombo.aHitLevel[m_nCurrentMove] >= MHIT_LEVEL_HIGH_LONG)
                        {
                            vec += pPed->GetMatrix().GetForward() * 1.5f * currentCombo.aRadius[m_nCurrentMove];
                            nCountLoops++;
                        }
                        else
                            nCountLoops = 10;
                    }
                }
                else
                {
                    int32 nNumCols = CCollision::ProcessColModels(
                        matTestStrike, m_sStrikeColModel, pCloseEntity->GetMatrix(), pCloseEntity->GetColModel(),
                        CWorld::m_aTempColPts, NULL, NULL, false);
                    if (nNumCols > 0)
                    {
                        if (pHitCar)
                            FightHitCar(pPed, pHitCar, CWorld::m_aTempColPts[0].GetPosition(),
                                        CWorld::m_aTempColPts[0].GetNormal(), CWorld::m_aTempColPts[0].GetPieceTypeB(),
                                        CWorld::m_aTempColPts[0].GetSurfaceTypeB());
                        else if (pHitObj)
                            FightHitObj(pPed, pHitObj, CWorld::m_aTempColPts[0].GetPosition(),
                                        CWorld::m_aTempColPts[0].GetNormal(), CWorld::m_aTempColPts[0].GetPieceTypeB(),
                                        CWorld::m_aTempColPts[0].GetSurfaceTypeB());
                    }
                }
            }
        }
    }

    if (nSwingMissed)
    {
        if (pPed->IsPlayer())
        {
            CEventSoundQuiet eventNoise(pPed, 40.0f, -1, CVector(0.0f, 0.0f, 0.0f));
            GetEventGlobalGroup()->Add(eventNoise, false);
        }
    }

    if (m_nComboSet == MCOMBO_UNARMED_4 && m_nCurrentMove == MATTACK_2 && m_pAnim)
    {
        CAnimBlendAssociation *pBeKneedAnim = NULL;
        if (pConnectWithPed)
            pBeKneedAnim = RpAnimBlendClumpGetAssociation((RpClump *)pConnectWithPed->m_pRwObject, ANIM_MELEE_HIT_2);
        if (pBeKneedAnim == NULL)
        {
            m_pAnim->SetBlendDelta(-4.0f);
            m_pAnim->ClearFlag(ABA_FLAG_ISPLAYING);
            m_pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
        }
    }

    pPed->m_vecWeaponPrevPos = vec;
    return false;
}

int16 CTaskSimpleFight::ChooseAttackPlayer(CPed *pPed)
{
    int16 nChosenMove = -1;
    bool bLookForTarget = true;
    if (m_pTargetEntity)
        bLookForTarget = false;
    if (m_nNextCommand < MCOMMAND_ATTACK_1 || m_nNextCommand > MCOMMAND_ATTACK_4 || m_nComboSet < MCOMBO_UNARMED_1)
        nChosenMove = MATTACK_2;

    uint8 nCurrentComboFlags = m_aComboData[m_nComboSet - MCOMBO_UNARMED_1].nFlags;
    if (m_nComboSet > MCOMBO_UNARMED_1 && m_nComboSet <= MCOMBO_UNARMED_4)
        nCurrentComboFlags &= pPed->m_nExtraMeleeComboFlags;

    if (nChosenMove < 0)
    {
        if (m_pAnim && m_nCurrentMove != MATTACK_GROUND && m_nCurrentMove != MATTACK_MOVING)
        {
            pPed->SetMoveState(PEDMOVE_STILL);
            int16 nMaxMove = 0;
            if (nCurrentComboFlags & MCOMBO_FLAG_ATTACK_3)
                nMaxMove = MATTACK_3;
            else if (nCurrentComboFlags & MCOMBO_FLAG_ATTACK_2)
                nMaxMove = MATTACK_2;
            if (FindTargetOnGround(pPed))
                nChosenMove = -1;
            else if (m_nNextCommand == m_nLastCommand || m_nChainCounter > CHAIN_COUNT_LIMIT)
            {
                nChosenMove = m_nCurrentMove + 1;
                if (nChosenMove > nMaxMove)
                    nChosenMove = -1;
            }
            else
            {
                m_nChainCounter++;
                int nSumStuff = m_nNextCommand - m_nLastCommand + m_nCurrentMove;
                if (nSumStuff & 1)
                    nChosenMove = MATTACK_1;
                else if (nSumStuff & 2)
                    nChosenMove = MATTACK_2;
                else
                    nChosenMove = MATTACK_3;
                if (nChosenMove > nMaxMove)
                    nChosenMove = MATTACK_1;
            }
        }
        else
        {
            if (pPed->GetMoveState() > PEDMOVE_WALK)
            {
                if (!(nCurrentComboFlags & MCOMBO_FLAG_MOVING_ATTACK))
                    m_nComboSet = MCOMBO_UNARMED_1;
                nChosenMove = MATTACK_MOVING;
            }
            else if (FindTargetOnGround(pPed))
            {
                if (m_pAnim && m_nNextCommand != m_nLastCommand)
                    nChosenMove = -1;
                else
                {
                    if (nCurrentComboFlags & MCOMBO_FLAG_GROUND_ATTACK)
                    {
                        if (m_pTargetEntity && m_pTargetEntity->GetIsTypePed() &&
                            ((CPed *)m_pTargetEntity)->m_nPedFlags.bIsDucking)
                            m_nComboSet = MCOMBO_UNARMED_1;
                        nChosenMove = MATTACK_GROUND;
                    }
                    else
                    {
                        m_nComboSet = MCOMBO_UNARMED_1;
                        nChosenMove = MATTACK_GROUND;
                    }
                }
                return nChosenMove;
            }
            else
            {
                nChosenMove = MATTACK_1;
                m_nChainCounter = 0;
            }
        }
    }

    static float PLAYER_MELEE_SNAP_DISTANCE = 2.0f;
    if (bLookForTarget)
    {
        float fBestHeading = -1000.0f, fHeading;
        float fBestHeadingDiff = 1000.0f, fHeadingDiff;
        CEntity **ppClosePeds = pPed->GetPedIntelligence()->GetNearbyPeds();
        for (int32 i = 0; i < 16; i++)
        {
            if (ppClosePeds[i] && ((CPed *)ppClosePeds[i])->IsAlive() &&
                (ppClosePeds[i]->GetPosition() - pPed->GetPosition()).MagnitudeSqr() <
                    PLAYER_MELEE_SNAP_DISTANCE * PLAYER_MELEE_SNAP_DISTANCE)
            {
                fHeading = CMaths::ATan2(-(ppClosePeds[i]->GetPosition() - pPed->GetPosition()).x,
                                         (ppClosePeds[i]->GetPosition() - pPed->GetPosition()).y);
                fHeadingDiff = fHeading - pPed->GetCurrentHeading();
                if (fHeadingDiff > PI)
                    fHeadingDiff -= TWOPI;
                else if (fHeadingDiff < -PI)
                    fHeadingDiff += TWOPI;
                if (CMaths::Abs(fHeadingDiff) < fBestHeadingDiff)
                {
                    fBestHeadingDiff = CMaths::Abs(fHeadingDiff);
                    fBestHeading = fHeading;
                }
            }
        }
        // a return in the store's branch and one after it: the original sets ax before the test and gives the store
        // its own epilogue
        if (fBestHeading > -10.0f)
        {
            pPed->m_fDesiredHeading = fBestHeading;
            return nChosenMove;
        }
        return nChosenMove;
    }
    return nChosenMove;
}

int16 CTaskSimpleFight::ChooseAttackAI(CPed *pPed)
{
    uint8 nCurrentComboFlags = m_aComboData[m_nComboSet - MCOMBO_UNARMED_1].nFlags;
    if (m_nComboSet > MCOMBO_UNARMED_1 && m_nComboSet <= MCOMBO_UNARMED_4)
        nCurrentComboFlags &= pPed->m_nExtraMeleeComboFlags;
    float fRandAttack = CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
    if (fRandAttack > 0.8f && (nCurrentComboFlags & MCOMBO_FLAG_ATTACK_3))
    {
        // an attack 3 that knocks down isn't used on a wanted player with health left
        if (nCurrentComboFlags & (MCOMBO_FLAG_HIT_FALL << MATTACK_3))
        {
            CPed *pTargetPed = (CPed *)m_pTargetEntity;
            if (pTargetPed && pTargetPed->GetIsTypePed() && pTargetPed->GetPlayerData() &&
                pTargetPed->GetWantedLevel() > 0 && pTargetPed->m_nHealth > 20.0f)
            {
                if (fRandAttack > 0.5f && (nCurrentComboFlags & MCOMBO_FLAG_ATTACK_2))
                    return MATTACK_2;
                return MATTACK_1;
            }
        }
        return MATTACK_3;
    }
    else if (FindTargetOnGround(pPed) && (nCurrentComboFlags & MCOMBO_FLAG_GROUND_ATTACK))
        return MATTACK_GROUND;
    if (fRandAttack > 0.5f && (nCurrentComboFlags & MCOMBO_FLAG_ATTACK_2))
        return MATTACK_2;
    return MATTACK_1;
}

#ifdef NONMATCHING
// (asm24, 2026-11-16) Located by a greedy probe search (302 volatile-read, KeepIt and dead-read probes of pPed and the
// members), with currentCombo declared ahead of the chainsaw test (97 masked): ONE volatile read of pPed, in the idle
// arm's test (`VRead(pPed)->GetMoveState() <= PEDMOVE_WALK`), gives 2 masked, the whole function the original's but for
// that one load (`mov eax, [esp+2Ch]; cmp [eax+534h], 4` where the original has `cmp [ebx+534h], 4`). The colour log
// shows why: pPed 44 -> 38, tied with tv1007 (38, order 424 > 73), so tv1007 takes edx, pPed ebx and the zero keeps ebp,
// x62's requirement met exactly. So the 6 points are worth exactly pPed's reference in that test's block; the original
// has the reference (pPed in ebx there), so they come from somewhere else, and nothing else in the search (every other
// single probe 19 or more, none added to this one below 2) gives them. Not that block's own forms: Android's `<
// PEDMOVE_JOG` (98), IsPlayer first (99), the member m_eMoveState (97), m_pAnim tested first (97), the two stores
// swapped (97), the test nested in the arm (97), or the whole chain under one `if (m_pIdleAnim == NULL)` (114).
// libGTASA's rows for line 312 have Android's text (the compare's and the call's columns).
// (asm5, 2026-11-15) With currentCombo declared ahead of the chainsaw test, `do { } while (0);` round the second SWING
// call and KeepIt (#2676) round its index leave pPed at 44 and tv1182 at 41: neither moves a block's weight.
// (steamdr, 2026-11-15) Steam's VC10 copy is 64ab10 (by hand). VC10 is 1494 bytes (123 masked instructions) off it,
// largely where Steam leaves the function for code elsewhere (`jmp 64b265`) and drops a call this text makes, so the
// re-release changed this code; no form tested.
// (fresh2, 2026-11-15) The 7 masked instructions are one source difference. The original works out currentCombo (`movsx
// edi, byte [esi+24h]; sub edi, 4; imul edi, 88h; add edi, m_aComboData`) in the SAME block as the chainsaw test's
// weapon-type load, and reads m_nComboSet again for `cmp byte [esi+24h], 4` after the audio call. cl never moves a load
// above a call, so the original's reference was assigned BEFORE the chainsaw `if`. The DWARF's currentCombo is a block
// local of the BLOCK arm (line 383), so this is PC's own text. Declared there, it gives that shape. But by #2451's
// colouring the zero register's ebp moves away, and the inlined GetAvailableComboSet's layout changes (97 masked). The
// colour log shows why: pPed's prio rises from 31 to 44 (with currentCombo referenced in the chainsaw block, n goes up
// in pPed's blocks), so pPed is coloured ahead of tv1182 (41), takes ebp, and leaves ebx to tv1182. The original has
// pPed in ebx, so there its prio stays at 41 or below with currentCombo assigned that early.
// (dupetail, 2026-11-15) Per-block breakdown with currentCombo declared first (kit pb.py): tv1182 lives in two
// islands, the SWING blocks (97: +32, n=8; the two UNARMED_2 tests -3, -2; 100: +14) and the end's target/mouse arms
// (127-138), and pPed is referenced or spanned in every one of those with the same sign, so a written-out join in
// the end arms moves both alike (ch20's end forms: 44/48). The 3 points have to come from the 101-126 stretch or
// ahead of blk97, where pPed lives unreferenced and tv1182 is dead: one more range in a block there lowers pPed
// only, but the zero constant spans the same blocks. No join there has a natural written-out form
// with the original's code (the BLOCK arm's `if (m_nNextCommand == MCOMMAND_BLOCK)` tail drops a test if written
// into the arms).
// (orret, 2026-11-12) Unchanged at 58 normalised instructions by: the `!m_bIsInControl && (...)` early return nested
// and split; GetAvailableComboSet's `&&`/`||` early returns nested or split (command range, idle-flag return, the
// extra-combo test), every combination, which leave both its own copy and this one as they are; and greedy rounds of
// gen.py's generators.
// Two differences left. The inlined GetAvailableComboSet(pPed, MCOMMAND_IDLE): the original keeps its
// RequestAnimations block in line and shares one `mov al, 4` between both MCOMBO_UNARMED_1 returns, where cl moves
// that block past the m_pAnim == NULL code and gives the idle-flag return a `mov al, 4; jmp` of its own (an early
// return in the loaded case, the else first and a nested idle test, which match out of line, don't change it). And the
// original works out currentCombo (edi) before the chainsaw test; declared there, cl loses the zero register (ebp)
// the original keeps for the whole function, so it's declared after the test here, which keeps everything else.
// (ch20, 2026-11-13) 1278 bytes to 905, 12 lines of an aligned diff from 55: the mouse-aim arm at the end has its own
// `m_bIsInControl = false; return false;` (Android has the one store after the if). Registers are allocated before
// cross-jumping (docs/symptoms/2026-11-13-1204-a-register-priority-*), and the second store is merged away, but with
// it the inlined GetAvailableComboSet's block stays in line, the two `mov al, 4` are shared and the target's position
// loads have the original's ecx and edx: the first of orret's two differences above is gone. The store in all three
// arms (an else added) gives 20 lines, with ecx and edx swapped at the target's position. Not kept: the mouse-aim
// test nested in an else, the move-anim test as two ifs with StartAnim in both, FightStrike in both arms of the
// moving test (1290-1596 bytes with or without this).
// What's left is currentCombo alone: the original works it out ahead of the chainsaw test (`movsx edi, [esi+24h]`,
// `sub`, `imul`, `add` round the weapon type's load), and declared there the allocator's log has pPed at 44, over
// one of C2's temporaries near the end (tv1182, 41), so pPed takes ebp where the original has ebx and the zero
// register goes. Declared after the test, as here, pPed is at 31 and everything else is the original's. Four end
// forms with the declaration first (the store and return in the target arm too, or in every arm with an else) leave
// pPed at 44 or 48.
// (ch23, 2026-11-13) Generated variants, one change each, on this form (12 differing instructions of a sequence
// diff) and on the one with currentCombo declared ahead of the chainsaw test (118, the zero register in edi and
// pPed in ebp): 63 comparisons turned round, 8 if/else with the arms swapped, 8 float literals as doubles, the
// 6 getter and member swaps that compile (pPed->m_pRwObject as GetRwObject() moves both, 19 and 124), and ch20's
// 7 splits again on the second form. Nothing comes under 12 on this one; the second form's best is the block
// loop test's `||` as an else-if chain (100), which leaves pPed in ebp.
// (solo29, 2026-11-14) The original's DWARF has two currentCombo references, one in the block arm (line 383) and one in
// the attack arm (414), as Android's text does, none ahead of the chainsaw test. Written that way here (one declaration
// at the top of each arm) it's 138 differing instructions: the zero register moves to edi and pPed to ebp, as with
// the early declaration, and currentCombo is worked out in each arm, not ahead of the chainsaw test as the original
// does. So the original's early `movsx edi, [esi + 24h]` isn't Android's two declarations, and the PC text differs here.
// (solo51, 2026-11-14) With currentCombo declared ahead of the chainsaw test, the code is the original's but for the
// allocation (97 masked), and the colour log has pPed at prio 44 against tv1182, the two SWING calls' shared
// `&pPed->m_PedAudioEntity` (ebp in the original), at 41, so pPed is coloured first and takes ebp. Under the priority
// rule (docs/symptoms/2026-11-14-1113-*) one more range referenced in the second SWING call's block is +2 for tv1182
// and -1 for pPed, which lives through it: a probe (`gProbe++;` inside that `if`) gives 43 and 43, and at the tie the
// higher order goes first (tv1182 461, pPed 73; 2026-11-14-1112), so pPed gets ebx as in the original. But the same
// range takes one off the zero constant, which spans that block, and the zero loses ebp (79 masked). A probe ahead of
// the second call's test, in the first call's block, gives tv1182 45 and pPed 46. Unchanged at 44 and 41: MCOMBO_END
// for the first test, GetWeaponType() as the member, the second call's tests as nested ifs. So the original's text has
// one more range than this in the second SWING block, or three fewer of pPed's points elsewhere, and the zero keeps its
// register either way; no natural form found.
// (x62, 2026-11-16) The pPed/tv1182 tie isn't the requirement: at the probe's 43/43, tv1182 is taken first as it should
// be, so the pair is already right. The zero is lost by the PICK ORDER. With currentCombo declared first, pPed (44, then
// 43 with the probe, 40 with GetAvailableComboSet's weapon read as the member) is coloured AHEAD of tv1007 (m_pAnim, 38,
// order 423). With ebx then pPed's, tv1167's second piece has only edx left, its 100x-weight penalty (edx=1800) sends
// tv1007 to ebp instead of edx, and the zero's split piece (base: id 2, weight 2, ebp) finds ebp taken and stays in
// memory. In this text pPed is at 31, coloured after tv1007, which takes edx. Measured: with one pPed store removed
// from the idle block (pPed 30), the zero is back in ebp with currentCombo first. So the exact requirement is pPed's
// prio <= 38 (tv1007 wins a tie at 38 on order) with currentCombo declared first, i.e. 6 points off pPed (or onto
// tv1007) with no code change; the probe's 3 aren't enough. Each lever below changes code or nothing: a named local
// for the delay, the sound or the audio entity in the second SWING call, ElapsedInMilliseconds through a local, the
// idle anim through a local, and the target position as a reference all leave pPed at 44 (97 masked); vecDir built
// with -= gives 117; GetWeaponType() as the member in GetAvailableComboSet drops its GetWeapon this-$T (-4, pPed 40),
// but changes that inline's code (64 masked even with currentCombo declared late) and the DWARF has GetWeapon there.
// In GetAvailableComboSet, the weapon type, the CWeapon pointer or the block name through a local, or GetWeaponInfo's
// result used directly, leave pPed at 44 or change code. Raising tv1007 alone doesn't do: pPed must also come after
// tv1182 (41), or it avoids ebx (ebx=3100 from the ranges left with only ebx) and takes ebp.
// (dA, 2026-11-16) The 6 points are ONE RANGE in one block. With currentCombo declared first, x62's per-block log has
// pPed's largest share in the idle arm's block after the inlined GetAvailableComboSet (from `movsx ecx, al` to the two
// zero stores): n = 7 ranges (pPed, this, the constants 0, 1 and 4, the index temporary and the inline's return), and
// pPed referenced 3 times, so +42. With one range fewer there pPed is 38, exactly the requirement. Two probes show it,
// each taking one constant out of that block and nothing else: the stores `m_nComboSet = 77; m_nLastCommand = 99;`
// (no zero there), or `SetMoveState((eMoveState)55)` and `m_eMoveStateAnim = (eMoveState)56` (no 1 there). Either
// gives the original's code byte for byte but for its own two immediates (masked diff: those two lines and relocations
// only), with tv1007 in edx, pPed in ebx, tv1182 in ebp and the zero back in ebp. Only one of the zero stores changed
// leaves the zero in the block (102). So the original's idle arm references one range fewer than this text's at
// colouring time, with the same code. Not found: chained stores (`m_nComboSet = m_nLastCommand = MCOMMAND_IDLE;`, both
// orders) leave pPed at 44, and constants are bucketed by value only (one bucket for the byte and dword 0), so no
// spelling of a 0 or a 1 is a range of its own; Android's `m_nComboSet <= MCOMBO_END` is 103. The other new levers have
// no site: libGTASA's inlined getters and operators (GetMoveState, GetWeapon/GetWeaponType, the CVector operators at
// 434/437/483) are this text's, and its no-location locals (SHUFFLE_SIDE_END_TIME, vecDir, vecCamFwd, currentCombo)
// are declared here. Kit: the worktree's build/dA (x62's hooks; v.py has the probes).
// (f62, 2026-11-16) None of the seven can be missing from the original's IL with its bytes. A block's n counts the
// ranges with a reference in it, at any cost: `push 1` (SetMoveState's argument) and the index's `sub ecx, 4` flag their
// constants at cost 0, and a constant is a range only with 2 or more costed uses in the function (a value used once,
// like a probe's 77, isn't one). The original's block (629b44-629b9b, no jump into it) has the return in al, the index
// in ecx, this in esi and pPed in ebx, so those four are its own ranges; the 0 (two byte stores), the 1 (push and dword
// store) and the 4 (the sub) are each used by an instruction it has. A third probe (`- 77` for the index's 4) also gives
// the original's code but its own immediate (5 masked), so any one of the three constants out of the block is enough.
// Measured with currentCombo first (n, pPed): the call's result through an int8 local (7, 44); `(m_aComboData -
// MCOMBO_UNARMED_1)[m_nComboSet]` and `+ -MCOMBO_UNARMED_1` (cl makes both `- 4`: 7, 44); the pointer sum (7, 44); an
// int32 index local (8, 50); a tMeleeComboSet pointer local (9, 60); the call assigned inside the index (7, 44);
// GetRwObject() for the clump (an extra this-$T: 8, 50); only the store's 1 or only the push's 1 changed (7, 44).
// Android's `GetMoveState() < PEDMOVE_JOG` compiles to `cmp 5; jl`, not the original's `cmp 4; jle`, so this text's
// `<= PEDMOVE_WALK` stays. So the 6 points most likely come from outside this block (or from more ranges in blocks where
// pPed lives unreferenced: each is -1), and the block-44 probes stand in for them. Kit: the worktree's build/f62
// (blk.py prints pPed's large blocks with their referenced ranges; vf.py has these variants).
// (p62c, 2026-11-16) Four of the 6 points are this text's own: the mouse-aim arm's `m_bIsInControl = false; return
// false;` (ch20's written-out tail, kept for the late currentCombo) isn't Android's. With currentCombo declared first
// and Android's arm (the one store after the if), the arm's last block references 1 range, not 3 (this and the zero
// go with the store), so pPed is 40 (-4), and is now coloured after tv1182 (41): pPed in ebx and tv1182 in ebp, as in
// the original (81 masked, all from tv1007 taking ebp and the zero staying in memory). The exact requirement is now
// pPed <= 38 (2 points), or tv1007 +2 (to 40: it wins a tie on order), with no code change; dA's and f62's block-44
// probes on top give the original's code but for their own immediates (6), so <= 38 is enough. Per range (kit eff.py:
// pPed's change if that range had no references): pPed's GetPosition return $T (-3), the inlined GetAvailableComboSet's
// return $T (-2), the hit level's zero-extended index (-2), the inline's nComboSet (-3) and the constant 1 (-3), each
// with tv1182 and tv1007 unchanged. Neutral or worse with Android's arm (count 81, or code changes): the written-out
// store in the target arm instead (pPed 44) or in both (48); `GetTarget() == true` (Android's) and `IsPlayer() ==
// true` (+2 each: a call's bool compared to true adds the constant 1); `GetWeapon()->m_eWeaponType` in
// GetAvailableComboSet (-4, but its weapon type loads into ecx, 36); the per-arm currentCombo declarations as copies
// of one taken first; a local for the store or its address in the mouse arm; TheCamera.m_bUseMouse3rdPerson;
// `*pPed->m_pMat`; Android's `nComboSet = MCOMBO_UNARMED_1;` and command-test order in GetAvailableComboSet (both
// change its own copy, 23 and 3); and 46 generated NULL-test, operand-order and bracket forms (all 81). Kit: the
// worktree's build/p62c (w.py has the variants, allblk.py and eff.py the block and per-range tables).
// (p62d, 2026-11-17) The requirement, measured on p62c's form (currentCombo first, Android's mouse-aim arm): ONE more
// referenced range in the block of the combo-time test (`else if (m_pAnim->GetCurrentTime() >= currentCombo.aComboTime
// [m_nCurrentMove] && ...`, where tv1007, m_pAnim's piece in edx, is referenced and pPed only lives) is enough. A probe
// that adds exactly that, `aComboTime[m_nCurrentMove & 11]` (11 is already a constant range, so the AND is done in
// place on the index and references it), gives tv1007 40 and pPed 39 and the original's code byte for byte apart from
// its own `and ecx, 0Bh` (count 5 with relocation noise); `& 14`, `& 16` and `& 3` the same. A constant that isn't a
// range (`& 7`) changes nothing. pPed -2 anywhere also does: the block arm's trailing `if (m_nNextCommand ==
// MCOMMAND_BLOCK) m_nNextCommand = MCOMMAND_IDLE;` written again at the end of either inner arm gives pPed 36 and
// every register the original's, but cl doesn't merge the two copies (7: the extra test). So the original's text has
// one more range referenced in one of the m_pAnim test blocks of the attack arm (the 0.9f test, the two fire-time
// tests, the combo-time test), or two more in blocks where pPed lives unreferenced, with no code. cl folds every
// other form tried before colouring (count 81, prios unchanged): KeepIt round m_pAnim, m_nIdleCounter or the mouse
// flag; (int16)/(int32) casts on the index; a named pointer, int8 or int32 local for m_pAnim or m_nCurrentMove (in
// the arm or in an else block round the combo-time test); a bool or float local for the compare there (computed at
// the arm's head it's the original's registers, but the compare moves: 14); `== true` or `!= false` round the float
// compares; the compares turned round (84 for the first fire-time and the combo-time ones); brackets round the 0.9f
// test's terms, the time difference and the shuffle quotient; GetAnimHierarchy()->GetTotalTime(); vec, vecDir and
// vecCamFwd declared then assigned (vec: 141) or direct-initialised; the hit-level test turned round; the second
// SWING test nested; currentCombo as a pointer (also at function scope, with or without NULL) or a const reference;
// and GetAvailableComboSet's Android forms (nComboSet = MCOMBO_UNARMED_1, the command-test order: ProcessPed 85/81,
// prios unchanged). libGTASA's rows don't back any `== true`: its `cmp r0, #1` after IsPlayer (lines 329, 337, 456,
// 487) sits on the `&&` columns, so it's clang's code for a plain test. Kit: the worktree's build/p62d (tv.py: counts
// per variant; lv.py: counts and pPed/tv1182/tv1007 prios), also in helpers/p62d.
bool CTaskSimpleFight::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
    {
        if (m_pIdleAnim)
        {
            m_pIdleAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            if (m_pIdleAnim->GetBlendAmount() > 0.0f && m_pIdleAnim->GetBlendDelta() >= 0.0f)
                CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_IDLE,
                                             8.0f);
            m_pIdleAnim = NULL;
        }
        return true;
    }

    if (m_nComboSet == MCOMBO_IDLE || !m_bIsInControl)
        m_nIdleCounter += CTimer::GetTimeElapsedInMilliseconds();
    else
        m_nIdleCounter = 0;

    if (!m_bIsInControl &&
        (m_nNextCommand < MCOMMAND_END_SLOW || (m_pAnim && m_pAnim->GetAnimId() == ANIM_STD_FIGHT_2IDLE)))
        return false;

    if (m_pIdleAnim == NULL && (m_nLastCommand == MCOMMAND_END_SLOW || m_nLastCommand == MCOMMAND_END_QUICK ||
                                m_nLastCommand == MCOMMAND_END_RUNAWAY || m_nLastCommand == MCOMMAND_END_SPRINTAWAY))
    {
        m_bIsFinished = true;
    }
    else if (m_pIdleAnim == NULL && m_pAnim == NULL && (pPed->GetMoveState() <= PEDMOVE_WALK || !pPed->IsPlayer()))
    {
        m_nComboSet = GetAvailableComboSet(pPed, MCOMMAND_IDLE);
        m_pIdleAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject,
                                                   m_aComboData[m_nComboSet - MCOMBO_UNARMED_1].nAnimGroup,
                                                   ANIM_MELEE_IDLE, 4.0f);
        m_pIdleAnim->SetDeleteCallback(FinishMeleeAnimCB, this);
        pPed->SetMoveState(PEDMOVE_STILL);
        pPed->m_eMoveStateAnim = PEDMOVE_STILL;
        m_nComboSet = MCOMBO_IDLE;
        m_nLastCommand = MCOMMAND_IDLE;
    }

    if (m_nRequiredAnimGroup != ANIM_MELEE_UNARMED_1 && !m_bAnimsReferenced)
        GetAvailableComboSet(pPed, -1);

    if (m_pAnim == NULL)
    {
        if (pPed->IsPlayer() && m_nIdleCounter > m_nIdlePeriod && m_nNextCommand == MCOMMAND_IDLE &&
            m_nComboSet == MCOMBO_IDLE)
            m_nNextCommand = MCOMMAND_END_SLOW;

        if ((m_nNextCommand != MCOMMAND_IDLE || m_nComboSet != MCOMBO_IDLE) && m_nLastCommand != MCOMMAND_END_RUNAWAY)
        {
            m_nComboSet = GetAvailableComboSet(pPed, m_nNextCommand);
            if (pPed->IsPlayer())
            {
                if (m_nNextCommand >= MCOMMAND_MOVE_FWD && m_nNextCommand <= MCOMMAND_MOVE_RIGHT)
                    SetPlayerMoveAnim((CPlayerPed *)pPed);
                else
                    StartAnim(pPed, ChooseAttackPlayer(pPed));
            }
            else
                StartAnim(pPed, ChooseAttackAI(pPed));
        }
    }
    else
    {
        if (pPed->GetWeapon()->GetWeaponType() == WEAPONTYPE_CHAINSAW)
            pPed->m_PedWeaponAudioEntity.AddAudioEvent(AUDIO_EVENT_WEAPON_CHAINSAW_ACTIVE);
        tMeleeComboSet &currentCombo = m_aComboData[m_nComboSet - MCOMBO_UNARMED_1];

        if (m_nComboSet < MCOMBO_UNARMED_1)
        {
            static float SHUFFLE_SIDE_END_TIME = 0.4f;
            if ((m_nLastCommand == MCOMMAND_SHUFFLE_LEFT || m_nLastCommand == MCOMMAND_SHUFFLE_RIGHT) &&
                m_pAnim->GetCurrentTime() / m_pAnim->GetTotalTime() > SHUFFLE_SIDE_END_TIME &&
                m_pAnim->GetBlendDelta() > -4.0f)
                m_pAnim->SetBlendDelta(-4.0f);
            else if (m_nLastCommand == MCOMMAND_MOVE_FWD)
            {
                if (m_nNextCommand == MCOMMAND_MOVE_FWD)
                    m_nNextCommand = MCOMMAND_IDLE;
                else if (m_pAnim->GetBlendDelta() > -4.0f)
                    m_pAnim->SetBlendDelta(-4.0f);
            }
        }
        else if (m_nLastCommand == MCOMMAND_BLOCK)
        {
            if (m_nNextCommand == MCOMMAND_BLOCK && m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING))
            {
                if ((m_pAnim->GetCurrentTime() < currentCombo.aBlockLoopStart &&
                     m_pAnim->GetCurrentTime() + m_pAnim->GetTimeStep() >= currentCombo.aBlockLoopStart) ||
                    (m_pAnim->GetCurrentTime() < currentCombo.aBlockLoopEnd &&
                     m_pAnim->GetCurrentTime() + m_pAnim->GetTimeStep() >= currentCombo.aBlockLoopEnd))
                {
                    m_pAnim->ClearFlag(ABA_FLAG_ISPLAYING);
                    m_pAnim->SetCurrentTime(currentCombo.aBlockLoopStart);
                }
            }
            else if (m_nNextCommand != MCOMMAND_BLOCK)
            {
                if (!m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING))
                {
                    if (m_pAnim->GetBlendAmount() > 0.0f && m_pAnim->GetBlendDelta() >= 0.0f)
                        m_pAnim->SetBlendDelta(-4.0f);
                }

                if (m_nNextCommand >= MCOMMAND_ATTACK_1)
                {
                    m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
                    m_pAnim = NULL;
                }
            }

            if (m_nNextCommand == MCOMMAND_BLOCK)
                m_nNextCommand = MCOMMAND_IDLE;
        }
        else if (m_pAnim->GetBlendAmount() > 0.9f && m_pAnim->GetBlendDelta() >= 0.0f)
        {
            if (m_pAnim->GetCurrentTime() > currentCombo.aFireTime[m_nCurrentMove] &&
                m_pAnim->GetCurrentTime() - m_pAnim->GetTimeStep() < currentCombo.aFireTime[m_nCurrentMove])
            {
                pPed->m_PedAudioEntity.AddAudioEvent(AUDIO_EVENT_PED_SWING, 0.0f, 1.0f, NULL, 0,
                                                     currentCombo.aHitSound[m_nCurrentMove], 0);
                if (m_nComboSet == MCOMBO_UNARMED_2 && m_nCurrentMove >= MATTACK_1 && m_nCurrentMove <= MATTACK_3)
                    pPed->m_PedAudioEntity.AddAudioEvent(AUDIO_EVENT_PED_SWING, 0.0f, 1.0f, NULL, 0,
                                                         currentCombo.aHitSound[m_nCurrentMove],
                                                         AE_DOUBLE_HIT_DELAYS_MS[m_nCurrentMove]);

                if (m_nNextCommand >= MCOMMAND_ATTACK_1 && m_nNextCommand <= MCOMMAND_ATTACK_4)
                    m_nNextCommand = MCOMMAND_IDLE;

                // MHIT_LEVEL_NUM: a move that doesn't strike
                if (currentCombo.aHitLevel[m_nCurrentMove] != MHIT_LEVEL_NUM)
                {
                    CVector vec = pPed->GetMatrix() * m_aHitOffset[currentCombo.aHitLevel[m_nCurrentMove]];
                    if (m_nCurrentMove == MATTACK_MOVING)
                        vec += pPed->m_vecMoveSpeed * CTimer::GetTimeStep();
                    FightStrike(pPed, vec);
                }
            }
            else if (m_pAnim->GetCurrentTime() >= currentCombo.aComboTime[m_nCurrentMove] &&
                     m_nNextCommand >= MCOMMAND_ATTACK_1 && m_nNextCommand <= MCOMMAND_ATTACK_4)
            {
                if (m_nCurrentMove == MATTACK_1 || m_nCurrentMove == MATTACK_2)
                {
                    m_nComboSet = GetAvailableComboSet(pPed, m_nNextCommand);
                    if (pPed->IsPlayer())
                        StartAnim(pPed, ChooseAttackPlayer(pPed));
                    else
                        StartAnim(pPed, m_nCurrentMove + 1);
                }
                else if (m_nCurrentMove == MATTACK_GROUND)
                {
                    if (pPed->IsPlayer() && ChooseAttackPlayer(pPed) == MATTACK_GROUND)
                        StartAnim(pPed, MATTACK_GROUND);
                }
                else if (m_nCurrentMove == MATTACK_MOVING)
                {
                    if (m_nComboSet == MCOMBO_CHAINSAW && pPed->IsPlayer())
                        m_pAnim->SetCurrentTime(currentCombo.aFireTime[m_nCurrentMove] - 0.01f);
                    else
                    {
                        m_nComboSet = GetAvailableComboSet(pPed, m_nNextCommand);
                        if (pPed->IsPlayer())
                            StartAnim(pPed, ChooseAttackPlayer(pPed));
                        else
                            StartAnim(pPed, m_nCurrentMove + 1);
                    }
                }
            }
        }
    }

    if (m_pTargetEntity)
    {
        CVector vecDir = m_pTargetEntity->GetPosition() - pPed->GetPosition();
        pPed->m_fDesiredHeading = CMaths::ATan2(-vecDir.x, vecDir.y);
    }
    else if (pPed->IsPlayer() && CCamera::m_bUseMouse3rdPerson &&
             ((CPlayerPed *)pPed)->GetPadFromPlayer()->GetTarget())
    {
        CVector vecCamFwd = TheCamera.Cams[0].Front;
        pPed->m_fDesiredHeading = CMaths::ATan2(-vecCamFwd.x, vecCamFwd.y);
        m_bIsInControl = false;
        return false;
    }

    m_bIsInControl = false;
    return false;
}
#endif

float CTaskSimpleUseGun::WEAPON_RE_AIM_RATE = 0.96f;

CTaskSimpleUseGun::CTaskSimpleUseGun(CEntity *pTargetEntity, CVector vecTarget, int8 nCommand, int16 nBurstLength,
                                     bool8 bAimImmediate)
    : CTaskSimple()
{
    m_bIsFinished = false;
    m_bIsInControl = true;
    m_bMoveControl = false;
    m_bFiredGun = false;
    m_bBlockedLOS = false;
    m_nFireGunThisFrame = 0;
    m_bSkipAim = false;
    m_nNextCommand = nCommand;
    m_nLastCommand = -1;
    m_vecMoveCommand = CVector2D(0.0f, 0.0f);
    m_pTargetEntity = pTargetEntity;
    if (m_pTargetEntity)
        m_pTargetEntity->RegisterReference(&m_pTargetEntity);
    m_vecCoords = vecTarget;
    m_pAnim = NULL;
    m_pWeaponInfo = NULL;
    m_nBurstLength = nBurstLength;
    m_nBurstShots = 0;
    m_nCountDownFrames = 0xff;
    m_armIkInUse = false;
    m_lookIkInUse = false;
    m_bAimImmediate = bAimImmediate;
}

int CTaskSimpleUseGun::GetTaskType() const
{
    return CTaskTypes::TASK_SIMPLE_USE_GUN;
}

CTaskSimpleUseGun::~CTaskSimpleUseGun()
{
    if (m_pTargetEntity)
        m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
    if (m_pAnim)
        m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

void CTaskSimpleUseGun::AbortIK(CPed *pPed)
{
    if (m_armIkInUse)
    {
        if (g_ikChainMan.IsArmPointing(0, pPed))
            g_ikChainMan.AbortPointArm(0, pPed, 250);
        if (g_ikChainMan.IsArmPointing(1, pPed))
            g_ikChainMan.AbortPointArm(1, pPed, 250);
        m_armIkInUse = false;
    }
    if (m_lookIkInUse)
    {
        if (g_ikChainMan.IsLooking(pPed))
            g_ikChainMan.AbortLookAt(pPed, 250);
        m_lookIkInUse = false;
    }
    pPed->m_ik.ClearFlag(PEDIK_EVERYTHING_USED);
}

bool CTaskSimpleUseGun::ControlGun(CPed *pPed, CEntity *pTargetEntity, int8 nCommand)
{
    m_bIsInControl = true;
    if (pTargetEntity != m_pTargetEntity)
    {
        if (m_pTargetEntity)
            m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
        m_pTargetEntity = pTargetEntity;
        if (m_pTargetEntity)
            m_pTargetEntity->RegisterReference(&m_pTargetEntity);
        AbortIK(pPed);
        m_armIkInUse = false;
        m_lookIkInUse = false;
    }
    if (nCommand > m_nNextCommand)
        m_nNextCommand = nCommand;
    return true;
}

bool CTaskSimpleUseGun::PlayerPassiveControlGun()
{
    m_bIsInControl = true;
    if (m_nLastCommand < GCOMMAND_FIRE && m_nNextCommand < GCOMMAND_FIRE)
    {
        m_nNextCommand = GCOMMAND_END_LEISURE;
        return true;
    }
    return false;
}

bool CTaskSimpleUseGun::ControlGunMove(CVector2D *pMoveVec)
{
    float maxAccel = 0.07f * CTimer::GetTimeStep();
    float diff = pMoveVec->y - m_vecMoveCommand.y;
    if (diff > maxAccel)
        m_vecMoveCommand.y += maxAccel;
    else if (diff < -maxAccel)
        m_vecMoveCommand.y -= maxAccel;
    else
        m_vecMoveCommand.y = pMoveVec->y;
    diff = pMoveVec->x - m_vecMoveCommand.x;
    if (diff > maxAccel)
        m_vecMoveCommand.x += maxAccel;
    else if (diff < -maxAccel)
        m_vecMoveCommand.x -= maxAccel;
    else
        m_vecMoveCommand.x = pMoveVec->x;
    m_bMoveControl = true;
    return true;
}

// CTaskSimpleUseGun's StartCountDown (sub_61E160): CTaskSimpleGunControl inlines it, so its body comes first
void CTaskSimpleUseGun::StartCountDown(uint8 nNumIdleFrames, bool bMax)
{
    if (bMax)
        m_nCountDownFrames = m_nCountDownFrames < nNumIdleFrames ? m_nCountDownFrames : nNumIdleFrames;
    else
        m_nCountDownFrames = nNumIdleFrames;
    m_bFiredGun = false;
}

void CTaskSimpleUseGun::ClearAnim(CPed *pPed)
{
    if (m_pAnim && m_pAnim->GetBlendAmount() > 0.0f && m_pAnim->GetBlendDelta() >= 0.0f)
        m_pAnim->SetBlendDelta(-8.0f);
    if (m_pAnim)
        m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
    m_pAnim = NULL;
    if (m_nLastCommand < GCOMMAND_END_LEISURE)
        m_nLastCommand = GCOMMAND_NONE;
    AbortIK(pPed);
}

float USE_GUN_REQ_PISTOL_WHIP_RANGE = 1.0f;
float USE_GUN_REQ_PISTOL_WHIP_ANGLE_TAN = 0.5773f;

bool CTaskSimpleUseGun::RequirePistolWhip(CPed *pPed, CEntity *pTargetEnt)
{
    CPed *pTestPed = NULL;
    CEntity **ppClosePeds = pPed->GetPedIntelligence()->GetNearbyPeds();
    int i = 0;
    if (pTargetEnt && pTargetEnt->GetIsTypePed())
    {
        // only the given target: one pass of the loop
        pTestPed = (CPed *)pTargetEnt;
        i = 16 - 1;
    }

    CTaskSimpleUseGun *pTaskUseGun = pPed->GetPedIntelligence()->GetTaskUseGun();
    if (pTaskUseGun && pTaskUseGun->GetCurrentCommand() == GCOMMAND_PISTOLWHIP)
        return false;

    for (; i < 16; i++)
    {
        if (pTestPed == NULL && ppClosePeds[i])
            pTestPed = (CPed *)ppClosePeds[i];
        if (pTestPed)
        {
            CVector vecHeadPos;
            pTestPed->GetBonePosition(vecHeadPos, BONETAG_HEAD, false);
            if (pTestPed->IsAlive() && vecHeadPos.z > pPed->GetPosition().z &&
                vecHeadPos.z < pPed->GetPosition().z + 1.5f &&
                (!pTestPed->m_nPedFlags.bFallenDown ||
                 pPed->GetPedIntelligence()->GetTaskActiveSimplest()->GetTaskType() == CTaskTypes::TASK_SIMPLE_GET_UP))
            {
                // the target must be in front (fFwd) and within the whip's range and angle
                float fFwd = DotProduct(pTestPed->GetPosition() - pPed->GetPosition(), pPed->m_pMat->GetForward());
                if (fFwd > 0.0f &&
                    (pTestPed->GetPosition() - pPed->GetPosition()).Magnitude2D() < USE_GUN_REQ_PISTOL_WHIP_RANGE)
                {
                    float fRight = DotProduct(pTestPed->GetPosition() - pPed->GetPosition(), pPed->m_pMat->GetRight());
                    if (CMaths::Abs(fRight) / fFwd < USE_GUN_REQ_PISTOL_WHIP_ANGLE_TAN)
                        return true;
                }
            }
        }
        pTestPed = NULL;
    }
    return false;
}

// Android's code with PC's differences (the duck test's three commands, the 0.16 and 0.02 multiplies, the reciprocal
// of fMoveLength). The blend amount's clamp is the MAX macro: CMaths::Max stays a call, and across it cl spills
// fMoveLength, which the original keeps on the FP stack.
void CTaskSimpleUseGun::SetMoveAnim(CPed *pPed)
{
    float fMoveLength, fRealMoveLength;
    CAnimBlendAssociation *pAnimStance =
        RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_WEAPON_STANCE);
    CAnimBlendAssociation *pAnimFwd = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_WEAPON_FWD);
    CAnimBlendAssociation *pAnimLeft =
        RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_WEAPON_LEFT);
    CAnimBlendAssociation *pAnimBack =
        RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_WEAPON_BACK);
    CAnimBlendAssociation *pAnimRight =
        RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_WEAPON_RIGHT);

    if (pPed->m_nPedFlags.bIsDucking)
    {
        CTaskSimpleDuck *pDuck = pPed->GetPedIntelligence()->GetTaskDuck(true);
        if (pDuck && (m_nLastCommand == GCOMMAND_FIRE || m_nLastCommand == GCOMMAND_FIREBURST ||
                      m_nLastCommand == GCOMMAND_RELOAD))
            pDuck->ForceStopMove();
        m_vecMoveCommand = CVector2D(0.0f, 0.0f);
        m_bMoveControl = false;
        return;
    }
    if (m_bMoveControl && (m_nLastCommand != GCOMMAND_FIRE || m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_MOVEFIRE)))
    {
        fMoveLength = CMaths::Abs(m_vecMoveCommand.x) + CMaths::Abs(m_vecMoveCommand.y);
        fRealMoveLength = m_vecMoveCommand.Magnitude();
    }
    else
    {
        fMoveLength = 0.0f;
        fRealMoveLength = 0.0f;
    }

    float fBlendAmountForMovement = 1.0f;
    if (fMoveLength < 0.1f)
    {
        if (m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_AIMWITHARM))
        {
            pPed->SetMoveState(PEDMOVE_STILL);
            if ((pPed->GetPedType() >= PEDTYPE_GANG1 && pPed->GetPedType() <= PEDTYPE_GANG9) ||
                pPed->GetPedType() == PEDTYPE_COP)
                pAnimStance = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED,
                                                           ANIM_STD_GANG_WEAPON_IDLE, 4.0f);
            else
                pAnimStance = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup,
                                                           ANIM_STD_IDLE, 8.0f);
        }
        else
            pAnimStance =
                CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_WEAPON_STANCE, 8.0f);

        if (pAnimFwd)
            pAnimFwd->ClearFlag(ABA_FLAG_ISPLAYING);
        if (pAnimLeft)
            pAnimLeft->ClearFlag(ABA_FLAG_ISPLAYING);
        if (pAnimBack)
            pAnimBack->ClearFlag(ABA_FLAG_ISPLAYING);
        if (pAnimRight)
            pAnimRight->ClearFlag(ABA_FLAG_ISPLAYING);

        if (pAnimStance && pAnimStance->GetBlendAmount() > 0.95f)
        {
            if (pAnimFwd)
                pAnimFwd->SetCurrentTime(0.0f);
            if (pAnimLeft)
                pAnimLeft->SetCurrentTime(0.0f);
            if (pAnimBack)
                pAnimBack->SetCurrentTime(0.0f);
            if (pAnimRight)
                pAnimRight->SetCurrentTime(0.0f);
        }
        m_vecMoveCommand = CVector2D(0.0f, 0.0f);
        m_bMoveControl = false;
        return;
    }
    else if (m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_AIMWITHARM))
    {
        // pAnimFwd holds whichever move anim is blended in (its location list and the line table's columns)
        if (m_vecMoveCommand.x > 0.75f)
            pAnimFwd =
                CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_WEAPON_RIGHT, 8.0f);
        else if (m_vecMoveCommand.x < -0.75f)
            pAnimFwd =
                CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_WEAPON_LEFT, 8.0f);
        else if (m_vecMoveCommand.y > 0.0f)
            pAnimFwd =
                CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_WEAPON_BACK, 8.0f);
        else
            pAnimFwd =
                CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_WEAPON_FWD, 8.0f);
        pAnimFwd->SetFlag(ABA_FLAG_ISPLAYING);
        pPed->SetMoveState(PEDMOVE_NONE);
        return;
    }
    if (pAnimStance)
    {
        if (pAnimStance->GetBlendDelta() >= 0.0f)
        {
            pAnimStance->SetBlendDelta(0.0f);
            pAnimStance->SetBlendAmount(
                MAX(0.0f, pAnimStance->GetBlendAmount() + -8.0f * CTimer::GetTimeStep() / 50.0f));
        }
        fBlendAmountForMovement =
            1.0f - MAX(0.0f, MIN(1.0f, pAnimStance->GetBlendAmount() +
                                           pAnimStance->GetBlendDelta() * CTimer::GetTimeStep() / 50.0f));
    }

    float fBlendX = fBlendAmountForMovement * m_vecMoveCommand.x / fMoveLength;
    float fBlendY = fBlendAmountForMovement * m_vecMoveCommand.y / fMoveLength;

    if (fBlendX > 0.0f)
    {
        if (pAnimLeft)
        {
            pAnimLeft->SetBlendAmount(0.0f);
            pAnimLeft->SetBlendDelta(0.0f);
        }
        if (pAnimRight == NULL)
            pAnimRight = CAnimManager::AddAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_WEAPON_RIGHT);
        pAnimRight->SetBlendAmount(fBlendX);
        pAnimRight->SetBlendDelta(0.0f);
        pAnimRight->SetSpeed(m_pWeaponInfo->GetMoveSpeed() * fRealMoveLength);
        pAnimRight->SetFlag(ABA_FLAG_ISPLAYING);
    }
    else if (fBlendX < 0.0f)
    {
        if (pAnimRight)
        {
            pAnimRight->SetBlendAmount(0.0f);
            pAnimRight->SetBlendDelta(0.0f);
        }
        if (pAnimLeft == NULL)
            pAnimLeft = CAnimManager::AddAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_WEAPON_LEFT);
        pAnimLeft->SetBlendAmount(-fBlendX);
        pAnimLeft->SetBlendDelta(0.0f);
        pAnimLeft->SetSpeed(m_pWeaponInfo->GetMoveSpeed() * fRealMoveLength);
        pAnimLeft->SetFlag(ABA_FLAG_ISPLAYING);
    }

    if (fBlendY < 0.0f)
    {
        if (pAnimBack)
        {
            pAnimBack->SetBlendAmount(0.0f);
            pAnimBack->SetBlendDelta(0.0f);
        }
        if (pAnimFwd == NULL)
            pAnimFwd = CAnimManager::AddAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_WEAPON_FWD);
        pAnimFwd->SetBlendAmount(-fBlendY);
        pAnimFwd->SetBlendDelta(0.0f);
        pAnimFwd->SetSpeed(m_pWeaponInfo->GetMoveSpeed() * fRealMoveLength);
        pAnimFwd->SetFlag(ABA_FLAG_ISPLAYING);
    }
    else if (fBlendY > 0.0f)
    {
        if (pAnimFwd)
        {
            pAnimFwd->SetBlendAmount(0.0f);
            pAnimFwd->SetBlendDelta(0.0f);
        }
        if (pAnimBack == NULL)
            pAnimBack = CAnimManager::AddAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_WEAPON_BACK);
        pAnimBack->SetBlendAmount(fBlendY);
        pAnimBack->SetBlendDelta(0.0f);
        pAnimBack->SetSpeed(m_pWeaponInfo->GetMoveSpeed() * fRealMoveLength);
        pAnimBack->SetFlag(ABA_FLAG_ISPLAYING);
    }

    if (m_nLastCommand == GCOMMAND_AIM && m_pAnim && m_pAnim->GetBlendAmount() > 0.0f &&
        m_pAnim->GetBlendDelta() >= 0.0f && !m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_MOVEAIM))
        m_pAnim->SetBlendDelta(-4.0f);
    m_bMoveControl = false;
}

void CTaskSimpleUseGun::RemoveStanceAnims(CPed *pPed, float fBlendDelta)
{
    if (m_pAnim && !m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING) && m_pAnim->GetCurrentTime() < m_pAnim->GetTotalTime())
    {
        if (m_pWeaponInfo && m_pWeaponInfo->m_animLoopStart == m_pAnim->GetCurrentTime())
            m_pAnim->SetCurrentTime(m_pWeaponInfo->m_animLoopEnd);
        m_pAnim->SetFlag(ABA_FLAG_ISPLAYING);
    }

    bool bFoundAnim = false;
    CAnimBlendAssociation *pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_WEAPON_STANCE);
    if (pAnim)
    {
        pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
        bFoundAnim = true;
    }
    pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_WEAPON_FWD);
    if (pAnim)
    {
        pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
        bFoundAnim = true;
    }
    pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_WEAPON_LEFT);
    if (pAnim)
    {
        pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
        bFoundAnim = true;
    }
    pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_WEAPON_BACK);
    if (pAnim)
    {
        pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
        bFoundAnim = true;
    }
    pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_WEAPON_RIGHT);
    if (pAnim)
    {
        pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
        bFoundAnim = true;
    }
    pPed->SetMoveState(PEDMOVE_STILL);
    pPed->m_eMoveStateAnim = PEDMOVE_STILL;

    if (bFoundAnim)
    {
        CPad *pPad;
        if (pPed->IsPlayer() && (pPad = ((CPlayerPed *)pPed)->GetPadFromPlayer()) &&
            (pPad->GetPedWalkUpDown() > 50.0f || pPad->GetPedWalkUpDown() < -50.0f ||
             pPad->GetPedWalkLeftRight() > 50.0f || pPad->GetPedWalkLeftRight() < -50.0f))
        {
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_WALK, 8.0f)
                ->SetFlag(ABA_FLAG_ISPLAYING);
            pPed->SetMoveState(PEDMOVE_WALK);
            pPed->m_eMoveStateAnim = PEDMOVE_WALK;
            if (pPed->GetPlayerData())
                pPed->GetPlayerData()->m_moveBlendRatio = 1.0f;
        }
        else
        {
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_IDLE, 8.0f)
                ->SetFlag(ABA_FLAG_ISPLAYING);
            if (m_nNextCommand == GCOMMAND_END_LEISURE && pPed->m_motionAnimGroup != ANIM_PLAYER_ROCKET_PED &&
                pPed->m_motionAnimGroup != ANIM_PLAYER_FAT_ROCKET_PED &&
                pPed->m_motionAnimGroup != ANIM_PLAYER_MUSCLE_ROCKET_PED)
                CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_WEAPON_2IDLE, 8.0f);
        }
    }
}

// .rdata, among this file's vtables: Android's is a TweakFloat
static const float FIRE_GUN_TWEAK_SHOTPOS_Z = 0.15f;

void CTaskSimpleUseGun::FireGun(CPed *pPed, bool bLHand)
{
    CVector vecShotPos(0.0f, 0.0f, 0.0f);
    CVector vecBarrelPos = m_pWeaponInfo->GetWeaponFireOffset();
    if (!pPed->m_nPedFlags.bCalledPreRender)
    {
        vecShotPos = pPed->GetPosition();
        vecShotPos.z += 0.7f;
        vecBarrelPos = vecShotPos;
        if (pPed->m_ik.IsFlagSet(PEDIK_USE_ARM))
            pPed->m_ik.SetFlag(PEDIK_GUN_REACHED_TARGET);
    }
    else
    {
        if (bLHand)
        {
            pPed->GetBonePosition(vecShotPos, BONETAG_L_HAND, false);
            vecShotPos.z += vecBarrelPos.z + FIRE_GUN_TWEAK_SHOTPOS_Z;
            pPed->GetTransformedBonePosition(vecBarrelPos, BONETAG_L_HAND, false);

            if (pPed->m_ik.IsFlagSet(PEDIK_USE_ARM))
            {
                if (g_ikChainMan.IsFacingTarget(pPed, 2))
                    pPed->m_ik.SetFlag(PEDIK_GUN_REACHED_TARGET);
                else
                    pPed->m_ik.ClearFlag(PEDIK_GUN_REACHED_TARGET);
            }
        }
        else
        {
            pPed->GetBonePosition(vecShotPos, BONETAG_R_HAND, false);
            vecShotPos.z += vecBarrelPos.z + FIRE_GUN_TWEAK_SHOTPOS_Z;
            pPed->GetTransformedBonePosition(vecBarrelPos, BONETAG_R_HAND, false);

            if (pPed->m_ik.IsFlagSet(PEDIK_USE_ARM))
            {
                if (g_ikChainMan.IsFacingTarget(pPed, 1))
                    pPed->m_ik.SetFlag(PEDIK_GUN_REACHED_TARGET);
                else
                    pPed->m_ik.ClearFlag(PEDIK_GUN_REACHED_TARGET);
            }
        }
    }

    if (m_vecCoords.x != 0.0f && m_vecCoords.y != 0.0f)
        pPed->GetWeapon()->Fire(pPed, &vecShotPos, &vecBarrelPos, m_pTargetEntity, &m_vecCoords, NULL);
    else
        pPed->GetWeapon()->Fire(pPed, &vecShotPos, &vecBarrelPos, m_pTargetEntity, NULL, NULL);

    if (pPed->GetWeapon()->GetWeaponState() != WEAPONSTATE_FIRING)
        return;
    // in .data here (8d2e88)
    static uint16 nDuration = 250;
    pPed->DoGunFlash(nDuration, bLHand);
}

void CTaskSimpleUseGun::StartAnim(CPed *pPed)
{
    CTaskSimpleDuck *pDuck = NULL;
    if (pPed->m_nPedFlags.bIsDucking)
        pDuck = pPed->GetPedIntelligence()->GetTaskDuck(true);

    if (m_pAnim)
    {
        if (m_nNextCommand == GCOMMAND_END_NOW && m_pAnim->GetBlendDelta() > -8.0f &&
            m_pAnim->GetBlendAmount() > 0.0f && m_nLastCommand < GCOMMAND_RELOAD)
            m_pAnim->SetBlendDelta(-8.0f);
        m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
        m_pAnim = NULL;
    }

    switch (m_nNextCommand)
    {
    case GCOMMAND_AIM:
    case GCOMMAND_FIRE:
    case GCOMMAND_FIREBURST:
        if (m_nNextCommand == GCOMMAND_AIM)
        {
            if (((m_vecMoveCommand.x != 0.0f || m_vecMoveCommand.y != 0.0f) &&
                 !m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_MOVEFIRE)) ||
                (pDuck && pDuck->StopAimGun()))
            {
                if (m_nLastCommand == GCOMMAND_FIRE || m_nLastCommand == GCOMMAND_FIREBURST)
                    m_nLastCommand = GCOMMAND_AIM;
                return;
            }
        }
        else
        {
            if (pDuck && pDuck->StopFireGun())
                return;
        }
        if (m_nNextCommand == GCOMMAND_FIREBURST)
            m_nBurstShots = m_nBurstLength;
        if (pPed->m_nPedFlags.bIsDucking && m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_CROUCHFIRE))
            m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_pWeaponInfo->GetAnimGroup(),
                                                   ANIM_WEAPON_ATTACK_CROUCH, 8.0f);
        else
            m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_pWeaponInfo->GetAnimGroup(),
                                                   ANIM_WEAPON_ATTACK, 8.0f);
        if (m_nLastCommand == GCOMMAND_RELOAD && m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_RELOAD2START))
        {
            m_pAnim->SetCurrentTime(m_pWeaponInfo->GetAnimLoopStart(pPed->m_nPedFlags.bIsDucking));
            m_pAnim->ClearFlag(ABA_FLAG_ISPLAYING);
        }
        m_pAnim->SetFinishCallback(FinishGunAnimCB, this);
        break;
    case GCOMMAND_RELOAD:
        if (pDuck && pDuck->StopFireGun())
            return;
        if (m_nLastCommand != GCOMMAND_RELOAD)
            m_nBurstShots = m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_TWIN_PISTOL) ? 2 : 1;
        if (m_nBurstShots > 0)
        {
            if (pPed->m_nPedFlags.bIsDucking && m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_CROUCHFIRE))
                m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_pWeaponInfo->GetAnimGroup(),
                                                       ANIM_WEAPON_RELOAD_CROUCH, 8.0f);
            else
                m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_pWeaponInfo->GetAnimGroup(),
                                                       ANIM_WEAPON_RELOAD, 8.0f);
            m_pAnim->Start(0.0f);
            m_pAnim->SetFinishCallback(FinishGunAnimCB, this);
            m_nBurstShots--;
        }
        else
            m_nNextCommand = GCOMMAND_NONE;
        break;
    case GCOMMAND_PISTOLWHIP:
    {
        if (pDuck && pDuck->StopAimGun())
            return;
        tMeleeComboSet &currentCombo = CTaskSimpleFight::m_aComboData[MCOMBO_PISTOL_WHIP - MCOMBO_UNARMED_1];
        AnimationId animId = pPed->m_nPedFlags.bIsDucking ? ANIM_MELEE_ATTACK_2 : ANIM_MELEE_ATTACK_1;
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, currentCombo.nAnimGroup, animId, 8.0f);
        m_pAnim->SetFinishCallback(FinishGunAnimCB, this);
    }
    break;
    case GCOMMAND_NONE:
    case GCOMMAND_END_LEISURE:
        RemoveStanceAnims(pPed, 4.0f);
        m_bIsFinished = true;
        break;
    case GCOMMAND_END_NOW:
        RemoveStanceAnims(pPed, 8.0f);
        m_bIsFinished = true;
        break;
    }
    m_nLastCommand = m_nNextCommand;
    m_nNextCommand = GCOMMAND_NONE;
}

float ARM_IK_AIM_RATE = 0.5f;
int32 ARM_IK_AIM_BLEND_TIME = 250;

void CTaskSimpleUseGun::AimGun(CPed *pPed)
{
    float armIKAimRate = ARM_IK_AIM_RATE;
    int32 armIKBlendTime = ARM_IK_AIM_BLEND_TIME;
    if (m_bAimImmediate)
    {
        armIKAimRate = 1.0f;
        armIKBlendTime = 0;
        m_bAimImmediate = false;
    }
    if (pPed->m_nPedFlags.bIsDucking || !m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_AIMWITHARM))
    {
        if (!pPed->m_ik.IsFlagSet(PEDIK_EVERYTHING_USED))
            AbortIK(pPed);
        pPed->m_ik.ClearFlag(PEDIK_USE_ARM);
        pPed->m_ik.SetFlag(PEDIK_EVERYTHING_USED);
    }
    else
    {
        pPed->m_ik.SetFlag(PEDIK_USE_ARM);
        pPed->m_ik.ClearFlag(PEDIK_EVERYTHING_USED);
    }
    if (m_pTargetEntity)
    {
        CVector posn;
        if (m_pTargetEntity->GetIsTypePed())
        {
            if (pPed->GetPlayerData())
            {
                posn = pPed->GetPlayerData()->m_vecTargetBoneOffset;
                ((CPed *)m_pTargetEntity)
                    ->GetTransformedBonePosition((RwV3d &)posn, pPed->GetPlayerData()->m_nTargetBone, false);
            }
            else
                ((CPed *)m_pTargetEntity)->GetBonePosition((RwV3d &)posn, BONETAG_SPINE1, false);
        }
        else
            posn = m_pTargetEntity->GetPosition();
        if (!pPed->IsPlayer())
            pPed->Say(CONTEXT_GLOBAL_TARGET, 0, 1.0f, false, false, false);
        if (pPed->m_ik.IsFlagSet(PEDIK_USE_ARM))
        {
            if (!m_armIkInUse || !m_lookIkInUse)
            {
                int32 offsetBoneTag = -1;
                if (m_pTargetEntity->GetIsTypePed())
                {
                    if (pPed->IsPlayer())
                        offsetBoneTag = pPed->GetPlayerData()->m_nTargetBone;
                    else
                        offsetBoneTag = BONETAG_SPINE1;
                }
                if (!m_lookIkInUse && m_pAnim->GetBlendAmount() > 0.98f)
                {
                    g_ikChainMan.LookAt("TaskUseGun", pPed, m_pTargetEntity, 9999999, offsetBoneTag, NULL, true, 0.25f,
                                        250, 3, false);
                    m_lookIkInUse = true;
                }
                if (!m_armIkInUse)
                {
                    g_ikChainMan.PointArm("CTaskSimpleUseGun", 0, pPed, m_pTargetEntity, offsetBoneTag, NULL,
                                          armIKAimRate, armIKBlendTime, 100.0f);
                    if (m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_TWIN_PISTOL) && !pPed->m_nPedFlags.bLeftArmBlocked)
                        g_ikChainMan.PointArm("CTaskSimpleUseGun", 1, pPed, m_pTargetEntity, offsetBoneTag, NULL,
                                              armIKAimRate, armIKBlendTime, 100.0f);
                    m_armIkInUse = true;
                }
            }
            pPed->m_ik.RotateTorsoForArm(m_pTargetEntity->GetPosition());
        }
        else
            pPed->m_ik.PointGunAtPosition(posn, m_pAnim->GetBlendAmount());
    }
    else if (pPed->m_ik.IsFlagSet(PEDIK_USE_ARM))
    {
        if (pPed->GetPlayerData() && pPed->GetPlayerData()->m_bFreeAiming && m_vecCoords.x == 0.0f &&
            m_vecCoords.y == 0.0f &&
            (TheCamera.Cams[0].Mode == CCam::MODE_AIMWEAPON || TheCamera.Cams[0].Mode == CCam::MODE_AIMWEAPON_ATTACHED))
        {
            CVector vecStart, vecTarget;
            TheCamera.Find3rdPersonCamTargetVector(20.0f, pPed->GetPosition() + CVector(0.0f, 0.0f, 0.7f), vecStart,
                                                   vecTarget);
            if (m_pAnim->GetBlendAmount() > 0.98f)
            {
                g_ikChainMan.LookAt("TaskUseGun", pPed, NULL, 9999999, -1, (RwV3d *)&vecTarget, true, 0.25f, 250, 3,
                                    false);
                m_lookIkInUse = true;
            }
            g_ikChainMan.PointArm("CTaskSimpleUseGun", 0, pPed, NULL, -1, (RwV3d *)&vecTarget, armIKAimRate,
                                  armIKBlendTime, 100.0f);
            if (m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_TWIN_PISTOL) && !pPed->m_nPedFlags.bLeftArmBlocked)
                g_ikChainMan.PointArm("CTaskSimpleUseGun", 1, pPed, NULL, -1, (RwV3d *)&vecTarget, armIKAimRate,
                                      armIKBlendTime, 100.0f);
            m_armIkInUse = true;
            pPed->m_ik.RotateTorsoForArm(vecTarget);
        }
        else if (!m_armIkInUse || !m_lookIkInUse)
        {
            if (m_vecCoords.x != 0.0f && m_vecCoords.y != 0.0f)
            {
                if (m_pAnim->GetBlendAmount() > 0.98f)
                    g_ikChainMan.LookAt("TaskUseGun", pPed, NULL, 9999999, -1, (RwV3d *)&m_vecCoords, true, 0.25f, 250,
                                        3, false);
                g_ikChainMan.PointArm("CTaskSimpleUseGun", 0, pPed, NULL, -1, (RwV3d *)&m_vecCoords, armIKAimRate,
                                      armIKBlendTime, 100.0f);
                if (m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_TWIN_PISTOL) && !pPed->m_nPedFlags.bLeftArmBlocked)
                    g_ikChainMan.PointArm("CTaskSimpleUseGun", 1, pPed, NULL, -1, (RwV3d *)&m_vecCoords, armIKAimRate,
                                          armIKBlendTime, 100.0f);
            }
            else
            {
                RwV3d offset = {0.0f, 2.0f, 0.0f};
                if (m_pAnim->GetBlendAmount() > 0.98f && !m_lookIkInUse)
                {
                    g_ikChainMan.LookAt("TaskUseGun", pPed, pPed, 9999999, BONETAG_R_UPPERARM, &offset, true, 0.25f,
                                        250, 3, false);
                    m_lookIkInUse = true;
                }
                g_ikChainMan.PointArm("CTaskSimpleUseGun", 0, pPed, pPed, BONETAG_R_UPPERARM, &offset, armIKAimRate,
                                      armIKBlendTime, 100.0f);
                if (m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_TWIN_PISTOL) && !pPed->m_nPedFlags.bLeftArmBlocked)
                    g_ikChainMan.PointArm("CTaskSimpleUseGun", 1, pPed, pPed, BONETAG_R_UPPERARM, &offset, armIKAimRate,
                                          armIKBlendTime, 100.0f);
            }
            m_armIkInUse = true;
        }
    }
    else if (m_vecCoords.x != 0.0f && m_vecCoords.y != 0.0f)
        pPed->m_ik.PointGunAtPosition(m_vecCoords, m_pAnim->GetBlendAmount());
    else if (pPed->IsPlayer())
        pPed->m_ik.PointGunInDirection(pPed->m_fCurrentHeading, pPed->GetPlayerData()->m_fLookPitch, false,
                                       m_pAnim->GetBlendAmount());
    else
        pPed->m_ik.PointGunInDirection(pPed->m_fLookHeading, 0.0f, false, m_pAnim->GetBlendAmount());
    if (m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_TWIN_PISTOL) && pPed->m_nPedFlags.bLeftArmBlocked &&
        g_ikChainMan.IsArmPointing(1, pPed))
        g_ikChainMan.AbortPointArm(1, pPed, 250);
}

void CTaskSimpleUseGun::FinishGunAnimCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleUseGun *pFightTask = (CTaskSimpleUseGun *)pData;
    if (pFightTask->m_nBurstShots > 0 &&
        (pAnim->GetAnimId() == ANIM_WEAPON_RELOAD || pAnim->GetAnimId() == ANIM_WEAPON_RELOAD_CROUCH) &&
        pFightTask->m_nLastCommand == GCOMMAND_RELOAD)
    {
        if (pFightTask->m_nNextCommand < GCOMMAND_END_LEISURE)
            pFightTask->m_nNextCommand = GCOMMAND_RELOAD;
    }
    if (pFightTask->m_pAnim == pAnim)
        pFightTask->m_pAnim = NULL;
}

CTask *CTaskSimpleUseGun::Clone() const
{
    return new CTaskSimpleUseGun(m_pTargetEntity, m_vecCoords, m_nLastCommand, m_nBurstLength, m_bAimImmediate);
}

void CTaskSimpleUseGun::Reset(CPed *pPed, CEntity *pTargetEntity, CVector vecTarget, int8 nCommand, int16 nBurstLength)
{
    m_vecCoords = vecTarget;
    m_nBurstLength = nBurstLength;
    m_nBurstShots = 0;
    m_nCountDownFrames = 0xff;
    m_bBlockedLOS = false;
    AbortIK(pPed);
    m_armIkInUse = false;
    m_lookIkInUse = false;
    if (pTargetEntity != m_pTargetEntity)
    {
        if (m_pTargetEntity)
            m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
        m_pTargetEntity = pTargetEntity;
        if (m_pTargetEntity)
            m_pTargetEntity->RegisterReference(&m_pTargetEntity);
    }
}

bool CTaskSimpleUseGun::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        RemoveStanceAnims(pPed, -4.0f);
        if (iPriority == ABORT_PRIORITY_IMMEDIATE)
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_IDLE, 1000.0f);
        if (m_pAnim)
        {
            if (iPriority == ABORT_PRIORITY_IMMEDIATE)
                m_pAnim->SetBlendDelta(-1000.0f);
            m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        m_bIsFinished = true;
        AbortIK(pPed);
        if (pPed->GetPlayerData())
            pPed->GetPlayerData()->m_fAttackButtonCounter = 0.0f;
        return true;
    }
    m_nNextCommand = GCOMMAND_END_LEISURE;
    return false;
}

bool CTaskSimpleUseGun::SetPedPosition(CPed *pPed)
{
    if (m_pWeaponInfo == CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill()))
    {
        if (m_nFireGunThisFrame & 1)
            FireGun(pPed, false);
        if (m_nFireGunThisFrame & 2)
            FireGun(pPed, true);
        m_nFireGunThisFrame = 0;
    }
    return false;
}

#define DEGTORAD(x) ((x) * PI / 180.0f)
static const float PISTOL_AIM_LEFT_LIMIT = DEGTORAD(115.0f);
static const float PISTOL_AIM_RIGHT_LIMIT = -DEGTORAD(130.0f);
static const float PISTOL_AIM_DEAD_TARGET = DEGTORAD(40.0f);

// CWeaponInfo::GetAnimLoopEnd for fLoopEnd is the original's out-of-line call to its copy (608f20, as
// GetAnimLoopStart's 608f00)
bool CTaskSimpleUseGun::ProcessPed(CPed *pPed)
{
    if (m_lookIkInUse)
    {
        if (!g_ikChainMan.IsLooking(pPed))
            m_lookIkInUse = false;
    }
    if (m_armIkInUse)
    {
        if (!g_ikChainMan.IsArmPointing(0, pPed))
            m_armIkInUse = false;
    }

    m_nFireGunThisFrame = 0;

    if (m_pWeaponInfo == NULL)
    {
        if (pPed->GetPlayerData() && pPed->GetPlayerData()->m_nChosenWeapon != pPed->m_nCurrentWeapon)
            return false;
        m_pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
        if (m_pWeaponInfo->GetWeaponFireType() == FIRETYPE_MELEE || m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_THROW))
        {
            m_bIsFinished = true;
            m_pWeaponInfo = NULL;
            AbortIK(pPed);
            if (pPed->GetPlayerData())
                pPed->GetPlayerData()->m_fAttackButtonCounter = 0.0f;
            return true;
        }
        m_vecMoveCommand = CVector2D(0.0f, 0.0f);
    }
    else if (m_pWeaponInfo != CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill()))
        MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);

    if (!m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_FIRSTPERSON) || !pPed->GetPlayerData())
        pPed->m_nPedFlags.bTestForBlockedPositions = true;

    if (m_bIsFinished)
    {
        RemoveStanceAnims(pPed, -4.0f);
        AbortIK(pPed);
        if (pPed->GetPlayerData())
            pPed->GetPlayerData()->m_fAttackButtonCounter = 0.0f;
        return true;
    }

    if (pPed->GetPlayerData() && pPed->GetPlayerData()->m_fAttackButtonCounter > 0.0)
        pPed->GetPlayerData()->m_fAttackButtonCounter *= CMaths::Pow(WEAPON_RE_AIM_RATE, CTimer::GetTimeStep());

    if (m_bIsInControl)
    {
        m_nCountDownFrames = 0xff;
    }
    else
    {
        m_bFiredGun = false;
        m_vecMoveCommand = CVector2D(0.0f, 0.0f);
        if (m_nCountDownFrames-- == 0)
        {
            m_bIsFinished = true;
            RemoveStanceAnims(pPed, -4.0f);
            AbortIK(pPed);
            if (pPed->GetPlayerData())
                pPed->GetPlayerData()->m_fAttackButtonCounter = 0.0f;
            return true;
        }
        return false;
    }

    // the flag starts false, is set on the blocked path and cleared for a pistol whip: the original's DWARF location list
    // has it const 0, then const 1 (#2145, #2436)
    bool bPositionBlocked = false;

    if ((pPed->m_nPedFlags.bIsDucking && pPed->m_nPedFlags.bDuckRightArmBlocked) ||
        (!pPed->m_nPedFlags.bIsDucking && pPed->m_nPedFlags.bRightArmBlocked &&
         !m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_AIMWITHARM)))
    {
        bPositionBlocked = true;
        if (m_nLastCommand == GCOMMAND_PISTOLWHIP || (m_nNextCommand == GCOMMAND_PISTOLWHIP && m_pAnim == NULL))
            bPositionBlocked = false;
    }
    else if (m_nNextCommand == GCOMMAND_PISTOLWHIP && m_nLastCommand <= GCOMMAND_FIREBURST)
    {
        if (m_pAnim)
            m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
        m_pAnim = NULL;
        AbortIK(pPed);
    }

    if (bPositionBlocked == true &&
        (m_pAnim != NULL || (m_nNextCommand >= GCOMMAND_AIM && m_nNextCommand <= GCOMMAND_FIREBURST)))
    {
        if (m_pAnim)
        {
            m_pAnim->SetBlendDelta(-4.0f);
            m_pAnim->ClearFlag(ABA_FLAG_ISPLAYING);
            m_pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
        }
        AbortIK(pPed);
        m_bBlockedLOS = true;
        if (m_nLastCommand == GCOMMAND_FIREBURST)
            m_nLastCommand = GCOMMAND_AIM;
    }
    else if (m_pAnim == NULL)
    {
        StartAnim(pPed);
        if (m_pAnim == NULL)
            AbortIK(pPed);
    }
    else
    {
        if (m_nLastCommand == GCOMMAND_RELOAD)
        {
            if (m_pAnim->GetAnimId() != ANIM_WEAPON_RELOAD && m_pAnim->GetAnimId() != ANIM_WEAPON_RELOAD_CROUCH &&
                m_pAnim->GetBlendDelta() >= 0.0f)
                m_pAnim->SetBlendDelta(-4.0f);
        }
        else if (m_nLastCommand == GCOMMAND_PISTOLWHIP)
        {
            tMeleeComboSet &currentCombo = CTaskSimpleFight::m_aComboData[MCOMBO_PISTOL_WHIP - MCOMBO_UNARMED_1];
            int32 nAttack = pPed->m_nPedFlags.bIsDucking;

            if (m_pAnim->GetBlendAmount() > 0.9f && m_pAnim->GetBlendDelta() >= 0.0f &&
                m_pAnim->GetCurrentTime() > currentCombo.aFireTime[nAttack] &&
                m_pAnim->GetCurrentTime() - m_pAnim->GetTimeStep() < currentCombo.aFireTime[nAttack])
            {
                CVector vec = pPed->GetMatrix() * CTaskSimpleFight::m_aHitOffset[currentCombo.aHitLevel[nAttack]];

                CTaskSimpleFight tempFightTask(m_pTargetEntity, MCOMMAND_ATTACK_1, 20000);
                tempFightTask.m_nComboSet = MCOMBO_PISTOL_WHIP;
                tempFightTask.m_nCurrentMove = nAttack;
                tempFightTask.m_nLastCommand = MCOMMAND_ATTACK_1;
                tempFightTask.m_pAnim = m_pAnim;
                tempFightTask.FightStrike(pPed, vec);

                tempFightTask.m_pAnim = NULL;
            }

            CVector vecDir;
            if (m_pTargetEntity)
            {
                vecDir = m_pTargetEntity->GetPosition() - pPed->GetPosition();
                pPed->m_fDesiredHeading = CMaths::ATan2(-vecDir.x, vecDir.y);
            }
        }
        else if (m_nLastCommand > GCOMMAND_NONE && m_nLastCommand < GCOMMAND_RELOAD &&
                 m_pAnim->GetBlendDelta() >= 0.0f)
        {
            float fLoopStart = m_pWeaponInfo->GetAnimLoopStart(pPed->m_nPedFlags.bIsDucking);
            float fLoopEnd = m_pWeaponInfo->GetAnimLoopEnd(pPed->m_nPedFlags.bIsDucking);
            float fLoopFire = m_pWeaponInfo->GetAnimFireTime(pPed->m_nPedFlags.bIsDucking);
            float fLoopFire2 = fLoopFire + 0.5f * (fLoopEnd - fLoopStart);

            if (m_nLastCommand == GCOMMAND_FIRE || m_nLastCommand == GCOMMAND_FIREBURST)
            {
                if (m_pAnim->GetBlendAmount() < 0.99f || pPed->GetWeapon()->GetWeaponState() == WEAPONSTATE_RELOADING)
                {
                    if (m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING) && m_pAnim->GetCurrentTime() >= fLoopStart &&
                        m_pAnim->GetCurrentTime() - m_pAnim->GetTimeStep() < fLoopStart)
                    {
                        m_pAnim->ClearFlag(ABA_FLAG_ISPLAYING);
                        m_pAnim->SetCurrentTime(fLoopStart);
                    }
                }
                else if (!m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING) && m_pAnim->GetCurrentTime() == fLoopStart)
                    m_pAnim->SetFlag(ABA_FLAG_ISPLAYING);
            }

            if (m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_CONTINUOUSFIRE))
            {
                if ((m_nLastCommand == GCOMMAND_FIRE || m_nLastCommand == GCOMMAND_FIREBURST) &&
                    m_pAnim->GetCurrentTime() > fLoopStart && m_pAnim->GetCurrentTime() < fLoopEnd &&
                    m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING))
                {
                    if (!m_bFiredGun || (m_nLastCommand == GCOMMAND_FIREBURST && m_nBurstShots > 0) ||
                        m_nNextCommand == GCOMMAND_FIRE || m_nNextCommand == GCOMMAND_FIREBURST)
                    {
                        m_nFireGunThisFrame |= 1;
                        m_bFiredGun = true;

                        if (m_nNextCommand > m_nLastCommand)
                            m_nLastCommand = m_nNextCommand;

                        m_nNextCommand = GCOMMAND_NONE;

                        if (m_nLastCommand == GCOMMAND_FIREBURST && m_nBurstShots > 0)
                            m_nBurstShots -= 1;
                        else
                            m_nBurstShots = 0;
                    }
                    else
                    {
                        m_pAnim->ClearFlag(ABA_FLAG_ISPLAYING);
                        m_pAnim->SetBlendDelta(-4.0f);
                    }
                }
            }
            else
            {
                if (m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING) && m_pAnim->GetCurrentTime() > fLoopFire &&
                    m_pAnim->GetCurrentTime() - m_pAnim->GetTimeStep() <= fLoopFire &&
                    (m_nLastCommand == GCOMMAND_FIRE || m_nLastCommand == GCOMMAND_FIREBURST))
                {
                    m_nFireGunThisFrame |= 1;
                    m_bFiredGun = true;
                    if (m_nBurstShots > 0)
                        m_nBurstShots -= 1;
                }

                if (m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_TWIN_PISTOL) && !pPed->m_nPedFlags.bLeftArmBlocked &&
                    m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING) && m_pAnim->GetCurrentTime() > fLoopFire2 &&
                    m_pAnim->GetCurrentTime() - m_pAnim->GetTimeStep() <= fLoopFire2 &&
                    (m_nLastCommand == GCOMMAND_FIRE || m_nLastCommand == GCOMMAND_FIREBURST))
                {
                    m_nFireGunThisFrame |= 2;
                    m_bFiredGun = true;
                    if (m_nBurstShots > 0)
                        m_nBurstShots -= 1;
                }
            }

            if (!m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING) &&
                (m_nLastCommand != GCOMMAND_AIM || m_nNextCommand > GCOMMAND_AIM) &&
                (m_pAnim->GetCurrentTime() < m_pAnim->GetTotalTime() || m_pAnim->GetBlendDelta() >= 0.0f))
            {
                if (m_nLastCommand > GCOMMAND_RELOAD || m_nNextCommand > GCOMMAND_RELOAD)
                {
                    // 0x40000: not named in the header
                    if (!m_pWeaponInfo->IsWeaponFlagSet(0x40000))
                        m_pAnim->SetBlendDelta(-4.0f);
                    else
                    {
                        m_pAnim->SetFlag(ABA_FLAG_ISPLAYING);
                        if (m_pAnim->GetCurrentTime() <= fLoopStart)
                            m_pAnim->SetCurrentTime(fLoopEnd);
                    }
                }
                else if (m_pAnim->GetBlendAmount() > 0.0f && m_pAnim->GetBlendDelta() >= 0.0f &&
                         pPed->GetWeapon()->GetWeaponState() != WEAPONSTATE_RELOADING)
                    m_pAnim->SetFlag(ABA_FLAG_ISPLAYING);

                if (m_nNextCommand == GCOMMAND_FIRE || m_nNextCommand == GCOMMAND_FIREBURST)
                {
                    m_nLastCommand = m_nNextCommand;
                    m_nNextCommand = GCOMMAND_NONE;
                    if (m_nLastCommand == GCOMMAND_FIREBURST)
                        m_nBurstShots = m_nBurstLength;
                }
                else if (m_nLastCommand == GCOMMAND_AIM && m_nNextCommand != GCOMMAND_AIM)
                    m_nLastCommand = GCOMMAND_NONE;
            }
            else if (m_nLastCommand == GCOMMAND_AIM && m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING) &&
                     ((m_pAnim->GetCurrentTime() >= fLoopStart &&
                       m_pAnim->GetCurrentTime() - m_pAnim->GetTimeStep() < fLoopStart) ||
                      m_pAnim->GetCurrentTime() + m_pAnim->GetTimeStep() >= fLoopStart))
            {
                m_pAnim->ClearFlag(ABA_FLAG_ISPLAYING);
                m_pAnim->SetCurrentTime(fLoopStart);
            }

            if (m_pAnim->GetCurrentTime() > fLoopEnd && m_pAnim->GetCurrentTime() - m_pAnim->GetTimeStep() <= fLoopEnd)
            {
                if (m_nNextCommand == GCOMMAND_FIRE || m_nNextCommand == GCOMMAND_FIREBURST ||
                    (m_nLastCommand == GCOMMAND_FIREBURST && m_nBurstShots > 0 && m_nNextCommand != GCOMMAND_RELOAD))
                {
                    m_pAnim->SetCurrentTime(fLoopStart);
                    if (pPed->GetWeapon()->GetWeaponState() == WEAPONSTATE_RELOADING)
                        m_pAnim->ClearFlag(ABA_FLAG_ISPLAYING);
                    else
                        m_pAnim->SetFlag(ABA_FLAG_ISPLAYING);

                    if (m_nNextCommand == GCOMMAND_FIRE || m_nNextCommand == GCOMMAND_FIREBURST)
                    {
                        if (m_nNextCommand > m_nLastCommand)
                            m_nLastCommand = m_nNextCommand;
                        if (m_nNextCommand == GCOMMAND_FIREBURST && m_nBurstShots == 0)
                            m_nBurstShots = m_nBurstLength;
                        m_nNextCommand = GCOMMAND_NONE;
                    }
                }
                else if (m_nNextCommand == GCOMMAND_AIM)
                {
                    m_pAnim->SetCurrentTime(fLoopStart);
                    m_pAnim->ClearFlag(ABA_FLAG_ISPLAYING);
                    m_nLastCommand = GCOMMAND_AIM;
                    m_nNextCommand = GCOMMAND_NONE;
                }
            }

            if (m_pAnim->GetCurrentTime() > m_pWeaponInfo->m_animBreakoutTime && m_nNextCommand == GCOMMAND_END_NOW)
            {
                m_bIsFinished = true;
                if (!m_pAnim->IsFlagSet(ABA_FLAG_USER3))
                    m_pAnim->SetBlendDelta(-4.0f);
                else
                    m_pAnim->SetBlendDelta(-1.0f);
            }
        }
        else if (m_nLastCommand == GCOMMAND_NONE && m_pAnim->GetBlendAmount() > 0.0f &&
                 m_pAnim->GetBlendDelta() >= 0.0f)
            m_pAnim->SetBlendDelta(-4.0f);

        bool targetDead = false;
        m_bSkipAim = false;
        if (pPed->m_ik.IsFlagSet(PEDIK_USE_ARM))
        {
            CVector vecTempTarget, vecTempStart;
            if (m_pTargetEntity)
            {
                if (m_pTargetEntity->GetIsTypePed())
                {
                    ((CPed *)m_pTargetEntity)->GetBonePosition((RwV3d &)vecTempTarget, BONETAG_SPINE1, false);
                    if (((CPed *)m_pTargetEntity)->m_nHealth <= 0.0f)
                        targetDead = true;
                }
                else
                    vecTempTarget = m_pTargetEntity->GetPosition();
            }
            else if (pPed->IsPlayer() && TheCamera.Cams[0].Mode == CCam::MODE_AIMWEAPON)
                TheCamera.Find3rdPersonCamTargetVector(20.0f, pPed->GetPosition() + CVector(0.0f, 0.0f, 0.7f),
                                                       vecTempStart, vecTempTarget);
            else
                vecTempTarget = m_vecCoords;

            if (vecTempTarget.x != 0.0f || vecTempTarget.y != 0.0f)
            {
                vecTempTarget -= pPed->GetPosition();
                vecTempTarget.Normalise();

                float fTargetHeading = CMaths::ATan2(-vecTempTarget.x, vecTempTarget.y);
                fTargetHeading -= pPed->GetCurrentHeading();
                if (fTargetHeading > PI)
                    fTargetHeading -= TWOPI;
                else if (fTargetHeading < -PI)
                    fTargetHeading += TWOPI;

                // too far round to the left or right (a dead target narrows the arc): don't aim
                if (fTargetHeading > PISTOL_AIM_LEFT_LIMIT - targetDead * PISTOL_AIM_DEAD_TARGET ||
                    fTargetHeading < PISTOL_AIM_RIGHT_LIMIT + targetDead * PISTOL_AIM_DEAD_TARGET)
                    m_bSkipAim = true;

                float dotProd = DotProduct(pPed->GetUp(), vecTempTarget);
                if (targetDead && dotProd < -0.8f)
                    m_bSkipAim = true;
            }

            if (!pPed->m_nPedFlags.bIsDucking && pPed->m_nPedFlags.bRightArmBlocked)
                m_bSkipAim = true;
        }

        if (m_nLastCommand != GCOMMAND_NONE && m_nLastCommand < GCOMMAND_RELOAD && !m_bSkipAim)
            AimGun(pPed);
        else
            AbortIK(pPed);
    }

    if (!m_pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_AIMWITHARM) || pPed->m_nPedFlags.bIsDucking || m_bMoveControl)
        SetMoveAnim(pPed);

    if (m_nNextCommand < GCOMMAND_END_LEISURE &&
        !(m_nNextCommand == GCOMMAND_RELOAD &&
          (m_nLastCommand == GCOMMAND_FIRE || m_nLastCommand == GCOMMAND_FIREBURST)))
        m_nNextCommand = GCOMMAND_NONE;

    m_bIsInControl = false;
    return false;
}

uint32 CTaskSimpleGunControl::DEFAULT_GUN_ATTACK_PERIOD = 2000;

CTaskSimpleGunControl::CTaskSimpleGunControl(CEntity *pTargetEntity, const CVector *pTargetPos,
                                             const CVector *pMoveTarget, int8 nFiringTask, int16 nBurstLength,
                                             int32 nDuration)
    : CTaskSimple(),
      m_pTargetEntity(NULL),
      m_vecTargetPos(0.0f, 0.0f, 0.0f),
      m_vecMoveTarget(0.0f, 0.0f, 0.0f)
{
    m_bIsFinished = false;
    m_pTargetEntity = pTargetEntity;
    if (m_pTargetEntity)
        m_pTargetEntity->RegisterReference(&m_pTargetEntity);
    if (pTargetPos)
        m_vecTargetPos = *pTargetPos;
    if (pMoveTarget)
        m_vecMoveTarget = *pMoveTarget;
    m_nFiringTask = nFiringTask;
    m_nBurstLength = nBurstLength;
    m_fAttackFreq = 1.0f;
    m_nNextAttackTime = 0;
    m_nDuration = nDuration;
    m_bFirstTime = true;
    m_bBlockedLOS = false;
}

CTaskSimpleGunControl::~CTaskSimpleGunControl()
{
    if (m_pTargetEntity)
        m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
}

bool CTaskSimpleGunControl::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_URGENT && pEvent &&
        (pEvent->GetEventPriority() < 22 || (pEvent->GetEventType() >= CEventTypes::EVENT_VEHICLE_COLLISION &&
                                             pEvent->GetEventType() <= CEventTypes::EVENT_BUILDING_COLLISION)))
        return false;
    if (pPed->GetPedIntelligence()->GetTaskUseGun())
    {
        uint8 nFrames = 10;
        if (iPriority == ABORT_PRIORITY_URGENT)
            nFrames = 2;
        ((CTaskSimpleUseGun *)pPed->GetPedIntelligence()->GetTaskSecondaryAttack())->StartCountDown(nFrames, false);
    }
    if (pPed->m_nPedFlags.bIsDucking && pPed->GetPedIntelligence()->GetTaskDuck(true))
        pPed->GetPedIntelligence()->GetTaskDuck(true)->ForceStopMove();
    return true;
}

bool CTaskSimpleGunControl::ProcessPed(CPed *pPed)
{
    CTaskSimpleUseGun *pTaskUseGun;
    if (m_bIsFinished)
    {
        if (pTaskUseGun = pPed->GetPedIntelligence()->GetTaskUseGun())
            pTaskUseGun->StartCountDown(4, true);
        if (pPed->m_nPedFlags.bIsDucking && pPed->GetPedIntelligence()->GetTaskDuck(true))
            pPed->GetPedIntelligence()->GetTaskDuck(true)->ForceStopMove();
        return true;
    }
    pPed->SetMoveState(PEDMOVE_STILL);
    int16 nCommand = GCOMMAND_NONE;
    bool bMonitorFiring = false;
    if (m_nFiringTask < FTASK_END)
    {
        if (pPed->GetPedIntelligence()->GetTaskSecondaryAttack() == NULL)
        {
            pPed->GetPedIntelligence()->AddTaskSecondaryAttack(
                new CTaskSimpleUseGun(m_pTargetEntity, m_vecTargetPos, GCOMMAND_AIM, m_nBurstLength, m_bAimImmediate));
            m_nNextAttackTime = 0;
            m_bFirstTime = false;
            m_bAimImmediate = false;
        }
        else if (pPed->GetPedIntelligence()->GetTaskSecondaryAttack()->GetTaskType() != CTaskTypes::TASK_SIMPLE_USE_GUN)
        {
            pPed->GetPedIntelligence()->GetTaskSecondaryAttack()->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
            return false;
        }
        else if (m_bFirstTime)
        {
            m_nNextAttackTime = 0;
            m_bFirstTime = false;
            CTaskSimpleUseGun *pTaskUseGun = (CTaskSimpleUseGun *)pPed->GetPedIntelligence()->GetTaskSecondaryAttack();
            pTaskUseGun->Reset(pPed, m_pTargetEntity, m_vecTargetPos, GCOMMAND_AIM, m_nBurstLength);
        }
    }
    pTaskUseGun = pPed->GetPedIntelligence()->GetTaskUseGun();
    if ((pPed->GetPedType() >= PEDTYPE_GANG1 && pPed->GetPedType() <= PEDTYPE_GANG9) ||
        (pPed->GetPedType() == PEDTYPE_COP && pPed->GetMoveState() == PEDMOVE_STILL &&
         pPed->m_eMoveStateAnim == PEDMOVE_STILL && pTaskUseGun && pTaskUseGun->GetWeaponInfo() &&
         pTaskUseGun->GetWeaponInfo()->IsWeaponFlagSet(WEAPONINFO_AIMWITHARM)))
    {
        CAnimBlendAssociation *pSpecialIdle =
            RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_GANG_WEAPON_IDLE);
        if (pSpecialIdle == NULL || (pSpecialIdle->GetBlendAmount() < 1.0f && pSpecialIdle->GetBlendDelta() <= 0.0f))
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_GANG_WEAPON_IDLE, 4.0f);
    }
    if (pTaskUseGun)
        m_bBlockedLOS = pTaskUseGun->IsLineOfSightBlocked();
    CWeaponInfo *pWeaponInfo;
    if (pTaskUseGun && pTaskUseGun->GetWeaponInfo())
        pWeaponInfo = pTaskUseGun->GetWeaponInfo();
    else
        pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
    // FAKEMATCH (#2814): m_eState where Android and libGTASA (GetWeaponState inlined at 3743) call the getter;
    // GetWeaponState() here is 6 bytes off, and with Android's `m_nFlags & WEAPONINFO_RELOAD` too, more
    if (pPed->GetWeapon()->m_eState == WEAPONSTATE_RELOADING && pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_RELOAD))
        nCommand = GCOMMAND_RELOAD;
    else
    {
        switch (m_nFiringTask)
        {
        case FTASK_AIM:
            nCommand = GCOMMAND_AIM;
            break;
        case FTASK_FIRE_1_BURST:
        case FTASK_FIRE_1_THEN_AIM:
            if (m_nNextAttackTime == 0)
                nCommand = GCOMMAND_FIREBURST;
            else
            {
                nCommand = GCOMMAND_AIM;
                if (m_nFiringTask == FTASK_FIRE_1_BURST)
                    bMonitorFiring = true;
            }
            break;
        case FTASK_FIRE_RANDOM_BURSTS:
            if (CTimer::GetTimeInMilliseconds() >= m_nNextAttackTime)
            {
                nCommand = GCOMMAND_FIREBURST;
                m_nNextAttackTime = 0xffffffff;
                m_nBurstLength = pWeaponInfo->GetWeaponAmmo();
                if (m_nBurstLength > 1 && pPed->m_nShootRate < 100)
                {
                    m_nBurstLength = MIN(m_nBurstLength, pPed->m_nShootRate * 4 / 30);
                    m_nBurstLength = MAX(1, m_nBurstLength - CGeneral::GetRandomNumberInRange(0, 2));
                }
                if (pTaskUseGun)
                    pTaskUseGun->SetBurstLength(m_nBurstLength);
            }
            else
            {
                if (m_nNextAttackTime == 0xffffffff && pTaskUseGun &&
                    pTaskUseGun->GetCurrentCommand() != GCOMMAND_FIREBURST)
                    m_nNextAttackTime = 0;
                nCommand = GCOMMAND_AIM;
            }
            break;
        case FTASK_FIRE_CLIP:
            if (pTaskUseGun && pTaskUseGun->GetCurrentCommand() == GCOMMAND_RELOAD)
            {
                nCommand = GCOMMAND_END_LEISURE;
                m_nFiringTask = FTASK_END;
            }
            else
                nCommand = GCOMMAND_FIREBURST;
            break;
        case FTASK_FIRE_CONTINUOUS:
            nCommand = GCOMMAND_FIREBURST;
            break;
        case FTASK_END:
            nCommand = GCOMMAND_END_LEISURE;
            bMonitorFiring = true;
            break;
        }
    }
    if (m_nDuration > -1)
        m_nDuration = MAX(0, m_nDuration - (int32)CTimer::GetTimeElapsedInMilliseconds());
    if (bMonitorFiring || m_nDuration == 0)
    {
        if (pTaskUseGun == NULL)
            m_bIsFinished = true;
        else if (m_nFiringTask == FTASK_END && pTaskUseGun->GetIsFinished())
            m_bIsFinished = true;
        else if (pTaskUseGun->GetDoneFiring())
        {
            pTaskUseGun->StartCountDown(2, false);
            m_bIsFinished = true;
        }
        if (m_bIsFinished)
        {
            if (pPed->m_nPedFlags.bIsDucking && pPed->GetPedIntelligence()->GetTaskDuck(true))
                pPed->GetPedIntelligence()->GetTaskDuck(true)->ForceStopMove();
            return true;
        }
        if (m_nDuration == 0 && pTaskUseGun)
        {
            m_nFiringTask = FTASK_END;
            pTaskUseGun->ControlGun(pPed, m_pTargetEntity, GCOMMAND_END_LEISURE);
        }
    }
    if (m_nNextAttackTime == 0)
    {
        m_nNextAttackTime = DEFAULT_GUN_ATTACK_PERIOD;
        if (pWeaponInfo->GetWeaponFireType() == FIRETYPE_PROJECTILE)
            m_nNextAttackTime *= 2;
        m_nNextAttackTime = m_nNextAttackTime * CGeneral::GetRandomNumberInRange(0.75f, 1.25f) /
                            (m_fAttackFreq * pPed->m_nShootRate / 25.0f);
        m_nNextAttackTime += CTimer::GetTimeInMilliseconds();
    }
    bool bMoveBackBecauseOfBlockedPoint = false;
    if (nCommand == GCOMMAND_FIREBURST && CTaskSimpleUseGun::RequirePistolWhip(pPed, m_pTargetEntity))
        nCommand = GCOMMAND_PISTOLWHIP;
    else if ((pPed->m_nPedFlags.bIsDucking && pPed->m_nPedFlags.bDuckRightArmBlocked) ||
             (!pPed->m_nPedFlags.bIsDucking && pPed->m_nPedFlags.bRightArmBlocked))
    {
        nCommand = GCOMMAND_AIM;
        bMoveBackBecauseOfBlockedPoint = true;
    }
    if (pTaskUseGun)
        pTaskUseGun->ControlGun(pPed, m_pTargetEntity, nCommand);
    if (m_pTargetEntity || m_vecTargetPos.x != 0.0f || m_vecTargetPos.y != 0.0f)
    {
        CVector vecDir;
        if (m_pTargetEntity)
            vecDir = m_pTargetEntity->GetPosition() - pPed->GetPosition();
        else
            vecDir = m_vecTargetPos - pPed->GetPosition();
        pPed->m_fDesiredHeading = CMaths::ATan2(-vecDir.x, vecDir.y);
        float fDistSqr = vecDir.MagnitudeSqr();
        if (pTaskUseGun &&
            ((fDistSqr < 6.0f && (pTaskUseGun->GetCurrentCommand() != GCOMMAND_FIREBURST ||
                                  pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_MOVEFIRE))) ||
             bMoveBackBecauseOfBlockedPoint) &&
            !pPed->m_nPedFlags.bStayInSamePlace)
        {
            CVector2D vecMove(0.0f, 1.0f);
            pTaskUseGun->ControlGunMove(&vecMove);
        }
        else if (m_pTargetEntity && !pPed->m_nPedFlags.bIgnoreWeaponRange &&
                 fDistSqr > pWeaponInfo->GetWeaponRange() * pWeaponInfo->GetWeaponRange())
            m_nDuration = 0;
    }
    return false;
}

void CTaskSimpleGunControl::ChangeFiringTask(int8 nFiringTask, CEntity *pTargetEntity, CVector *pTargetPos,
                                             CVector *pMoveTarget)
{
    if (nFiringTask != m_nFiringTask)
    {
        m_nFiringTask = nFiringTask;
        m_nNextAttackTime = 0;
    }
    if (pTargetEntity)
    {
        if (m_pTargetEntity && m_pTargetEntity != pTargetEntity)
            m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
        m_pTargetEntity = pTargetEntity;
        m_pTargetEntity->RegisterReference(&m_pTargetEntity);
    }
    if (pTargetPos)
        m_vecTargetPos = *pTargetPos;
    if (pMoveTarget)
        m_vecMoveTarget = *pMoveTarget;
}

CTaskSimpleThrowProjectile::CTaskSimpleThrowProjectile(CEntity *pTargetEntity, CVector vecTargetPos)
    : CTaskSimple(),
      m_bIsFinished(false),
      m_bStartThrowFinished(false),
      m_bButtonReleased(false),
      m_pAnim(NULL),
      m_pTargetEntity(pTargetEntity),
      m_vecTargetPos(vecTargetPos)
{
    if (m_pTargetEntity)
        m_pTargetEntity->RegisterReference(&m_pTargetEntity);
    m_nButtonCounter = CTimer::GetTimeInMilliseconds();
}

CTaskSimpleThrowProjectile::~CTaskSimpleThrowProjectile()
{
    if (m_pAnim)
    {
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
        m_pAnim = NULL;
    }
    if (m_pTargetEntity)
        m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
}

bool CTaskSimpleThrowProjectile::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
        {
            m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim->SetBlendDelta(-1000.0f);
            m_pAnim = NULL;
        }
        return true;
    }
    if (pEvent && pEvent->GetEventType() == CEventTypes::EVENT_DAMAGE)
    {
        if (((CEventDamage *)pEvent)->HasKilledPed() || ((CEventDamage *)pEvent)->GetFallDown())
        {
            if (m_pAnim)
            {
                m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
                m_pAnim->SetBlendDelta(-4.0f);
                m_pAnim = NULL;
            }
            m_bIsFinished = true;
        }
    }
    return true;
}

bool CTaskSimpleThrowProjectile::ProcessPed(CPed *pPed)
{
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), WEAPONSKILL_STD);
    if (m_bIsFinished)
        return true;

    if (!pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_THROW))
        return true;

    if (m_pAnim == NULL)
        StartAnim(pPed);
    else if (m_pAnim->GetAnimId() == ANIM_WEAPON_THROW_LO || m_pAnim->GetAnimId() == ANIM_WEAPON_THROW_HI)
    {
        {
            // the original loads the first set's time and then replaces it (fld, then fstp st(0) and fld), where Android
            // passes the test to GetAnimFireTime; the second set's time is read through GetAnim2FireTime, whose copy
            // this file emits (61c170)
            float fFireTime = pWeaponInfo->GetAnimFireTime(false);
            if (m_pAnim->GetAnimId() == ANIM_WEAPON_THROW_HI)
                fFireTime = pWeaponInfo->GetAnim2FireTime();
            if (m_pAnim->GetCurrentTime() > fFireTime &&
                m_pAnim->GetCurrentTime() - m_pAnim->GetTimeStep() <= fFireTime &&
                m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING))
            {
                if (pPed->IsPlayer())
                {
                    if (!m_bButtonReleased)
                        m_nButtonCounter = CTimer::GetTimeInMilliseconds() - m_nButtonCounter;
                    if (m_nButtonCounter > 533)
                        m_nButtonCounter = 533;
                    pPed->GetPlayerData()->m_fAttackButtonCounter = m_nButtonCounter * 50.0f / 1000.0f;
                }

                if (m_pTargetEntity)
                    m_vecTargetPos = m_pTargetEntity->GetPosition();

                CVector vec = pWeaponInfo->GetWeaponFireOffset();
                RpHAnimHierarchy *pHierarchy = GetAnimHierarchyFromSkinClump((RpClump *)pPed->m_pRwObject);
                int32 nBone = RpHAnimIDGetIndex(pHierarchy, pPed->m_aPedFrames[PED_HANDR]->boneTag);
                RwMatrix *pMatrix = RpHAnimHierarchyGetMatrixArray(pHierarchy) + nBone;
                RwV3dTransformPoints(&vec, &vec, 1, pMatrix);

                if (m_vecTargetPos != CVector(0.0f, 0.0f, 0.0f))
                    pPed->GetWeapon()->Fire(pPed, &vec, &vec, NULL, &m_vecTargetPos, NULL);
                else
                    pPed->GetWeapon()->Fire(pPed, &vec, &vec, NULL, NULL, NULL);
            }
        }
    }
    return false;
}

bool CTaskSimpleThrowProjectile::ControlThrow(bool bButtonReleased, CEntity *pEntity, CVector *pVecCoords)
{
    if (m_bIsFinished)
        return true;
    if (bButtonReleased && !m_bButtonReleased)
    {
        m_nButtonCounter = CTimer::GetTimeInMilliseconds() - m_nButtonCounter;
        m_bButtonReleased = true;
    }
    if (pEntity && pEntity != m_pTargetEntity)
    {
        if (m_pTargetEntity)
            m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
        m_pTargetEntity = pEntity;
        m_pTargetEntity->RegisterReference(&m_pTargetEntity);
    }
    if (pVecCoords)
        m_vecTargetPos = *pVecCoords;
    return false;
}

void CTaskSimpleThrowProjectile::StartAnim(CPed *pPed)
{
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), WEAPONSKILL_STD);

    if (!m_bStartThrowFinished)
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pWeaponInfo->GetAnimGroup(),
                                               ANIM_WEAPON_THROW_START, 16.0f);
    else if ((m_pTargetEntity && (m_pTargetEntity->GetPosition() - pPed->GetPosition()).MagnitudeSqr() > 100.0f) ||
             (m_vecTargetPos != CVector(0.0f, 0.0f, 0.0f) &&
              (m_vecTargetPos - pPed->GetPosition()).MagnitudeSqr() > 100.0f) ||
             (!m_bButtonReleased && pPed->GetWeapon()->GetWeaponType() != WEAPONTYPE_REMOTE_SATCHEL_CHARGE))
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pWeaponInfo->GetAnimGroup(),
                                               ANIM_WEAPON_THROW_HI, 1000.0f);
    else
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pWeaponInfo->GetAnimGroup(),
                                               ANIM_WEAPON_THROW_LO, 1000.0f);

    m_pAnim->SetFinishCallback(FinishAnimThrowProjectileCB, this);
}

void CTaskSimpleThrowProjectile::FinishAnimThrowProjectileCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleThrowProjectile *pTask = (CTaskSimpleThrowProjectile *)pData;
    if (!pTask->m_bStartThrowFinished)
        pTask->m_bStartThrowFinished = true;
    else
        pTask->m_bIsFinished = true;
    pTask->m_pAnim = NULL;
}

CTaskSimpleThrowControl::CTaskSimpleThrowControl(CEntity *pTargetEntity, const CVector *pTargetPos)
    : CTaskSimple(),
      m_pTargetEntity(pTargetEntity),
      m_vecTargetPos(0.0f, 0.0f, 0.0f)
{
    m_bIsFinished = false;
    m_bStartedThrowTask = false;

    if (m_pTargetEntity)
        m_pTargetEntity->RegisterReference(&m_pTargetEntity);
    if (pTargetPos)
        m_vecTargetPos = *pTargetPos;
}

CTaskSimpleThrowControl::~CTaskSimpleThrowControl()
{
    if (m_pTargetEntity)
        m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
}

bool CTaskSimpleThrowControl::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (pPed->GetPedIntelligence()->GetTaskThrow())
        return pPed->GetPedIntelligence()->GetTaskSecondaryAttack()->MakeAbortable(pPed, iPriority, pEvent);
    return true;
}

bool CTaskSimpleThrowControl::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;
    pPed->SetMoveState(PEDMOVE_STILL);

    if (pPed->GetPedIntelligence()->GetTaskSecondaryAttack() == NULL)
    {
        if (m_bStartedThrowTask)
            return true;

        pPed->GetPedIntelligence()->AddTaskSecondaryAttack(
            new CTaskSimpleThrowProjectile(m_pTargetEntity, m_vecTargetPos));
        m_bStartedThrowTask = true;
    }
    else if (pPed->GetPedIntelligence()->GetTaskSecondaryAttack()->GetTaskType() != CTaskTypes::TASK_SIMPLE_THROW)
    {
        pPed->GetPedIntelligence()->GetTaskSecondaryAttack()->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
        return false;
    }

    CTaskSimpleThrowProjectile *pTaskThrow = pPed->GetPedIntelligence()->GetTaskThrow();
    CVector *pVecTarget = NULL;
    if (m_vecTargetPos != CVector(0.0f, 0.0f, 0.0f))
        pVecTarget = &m_vecTargetPos;

    CVector vecDir;
    if (m_pTargetEntity || pVecTarget)
    {
        if (m_pTargetEntity)
            vecDir = m_pTargetEntity->GetPosition() - pPed->GetPosition();
        else
            vecDir = m_vecTargetPos - pPed->GetPosition();
        pPed->m_fDesiredHeading = CMaths::ATan2(-vecDir.x, vecDir.y);
    }

    // Android returns ControlThrow's result; the original's shared return true comes after its epilogue
    if (m_bStartedThrowTask && pTaskThrow->ControlThrow(false, NULL, pVecTarget))
        return true;
    return false;
}

CTaskSimpleBeKickedOnGround::CTaskSimpleBeKickedOnGround()
    : CTaskSimple(),
      m_bIsFinished(false),
      m_pAnim(NULL)
{
}

CTaskSimpleBeKickedOnGround::~CTaskSimpleBeKickedOnGround()
{
    if (m_pAnim)
    {
        m_pAnim->SetBlendDelta(-4.0f);
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
    }
}

bool CTaskSimpleBeKickedOnGround::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
        {
            m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        return true;
    }
    if (m_pAnim)
    {
        m_pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
        m_pAnim->SetBlendDelta(-4.0f);
    }
    return false;
}

void CTaskSimpleBeKickedOnGround::FinishAnimBeKickedOnGroundCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleBeKickedOnGround *pTask = (CTaskSimpleBeKickedOnGround *)pData;
    pTask->m_pAnim = NULL;
    pTask->m_bIsFinished = true;
}

void CTaskSimpleBeKickedOnGround::StartAnim(CPed *pPed)
{
    int iCurrentAnimId;
    if (!CLocalisation::KickingWhenDown())
    {
        m_bIsFinished = true;
        return;
    }
    iCurrentAnimId = RpAnimBlendClumpGetFirstAssociation((RpClump *)pPed->m_pRwObject, ABA_FLAG_USER4) == NULL
                         ? ANIM_STD_HIT_FLOOR
                         : ANIM_STD_HIT_FLOOR_FRONT;
    m_pAnim =
        CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, (AnimationId)iCurrentAnimId, 8.0f);
    m_pAnim->SetCurrentTime(0.0f);
    m_pAnim->SetFlag(ABA_FLAG_ISPLAYING);
    m_pAnim->ClearFlag(ABA_FLAG_ISFINISHAUTOREMOVE);
    // the head's position is computed and not used
    if (CLocalisation::KickingWhenDown())
    {
        CVector vec(0.0f, 0.0f, 0.0f);
        RpHAnimHierarchy *pHierarchy = GetAnimHierarchyFromSkinClump((RpClump *)pPed->m_pRwObject);
        int32 nBone = RpHAnimIDGetIndex(pHierarchy, pPed->m_aPedFrames[PED_HEAD]->boneTag);
        RwMatrix *pMatrix = &RpHAnimHierarchyGetMatrixArray(pHierarchy)[nBone];
        RwV3dTransformPoints(&vec, &vec, 1, pMatrix);
    }
    m_pAnim->SetFinishCallback(FinishAnimBeKickedOnGroundCB, this);
}

bool CTaskSimpleBeKickedOnGround::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;
    if (m_pAnim)
        return false;
    StartAnim(pPed);
    return false;
}

CTaskSimpleBeHitWhileMoving::CTaskSimpleBeHitWhileMoving(int nHitLevel, int nDir)
    : CTaskSimple(),
      m_bIsFinished(false),
      m_nHitLevel(nHitLevel),
      m_nDirn(nDir),
      m_pAnim(NULL)
{
}

CTaskSimpleBeHitWhileMoving::~CTaskSimpleBeHitWhileMoving()
{
    if (m_pAnim)
    {
        m_pAnim->SetBlendDelta(-4.0f);
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
    }
}

bool CTaskSimpleBeHitWhileMoving::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
        {
            m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        return true;
    }
    if (m_pAnim)
    {
        m_pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
        m_pAnim->SetBlendDelta(-4.0f);
    }
    return false;
}

void CTaskSimpleBeHitWhileMoving::FinishAnimBeHitWhileMovingCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleBeHitWhileMoving *pTask = (CTaskSimpleBeHitWhileMoving *)pData;
    pTask->m_pAnim = NULL;
    pTask->m_bIsFinished = true;
}

void CTaskSimpleBeHitWhileMoving::StartAnim(CPed *pPed)
{
    AnimationId nAnim;
    int iCurrentAnimId;
    if ((m_nHitLevel == MHIT_LEVEL_HIGH_LONG || m_nHitLevel == MHIT_LEVEL_GROUND) &&
        ((!pPed->IsPlayer() && (CGeneral::GetRandomNumber() & 1)) || (CGeneral::GetRandomNumber() & 7) == 0))
    {
        bool bFall = true;
        switch (m_nDirn)
        {
        case 1:
            nAnim = ANIM_STD_HIGHIMPACT_LEFT;
            break;
        case 2:
            if (CGeneral::GetRandomNumber() & 1)
            {
                nAnim = ANIM_STD_HIT_BACK;
                bFall = false;
            }
            else
                nAnim = ANIM_STD_HIGHIMPACT_BACK;
            break;
        case 3:
            nAnim = ANIM_STD_HIGHIMPACT_RIGHT;
            break;
        default:
            if (m_nHitLevel == MHIT_LEVEL_GROUND)
                nAnim = ANIM_STD_KO_SHOT_STOMACH;
            else if (CGeneral::GetRandomNumber() & 1)
            {
                nAnim = ANIM_STD_HIT_WALK;
                bFall = false;
            }
            else if (CGeneral::GetRandomNumber() & 1)
            {
                nAnim = ANIM_STD_HIT_FRONT;
                bFall = false;
            }
            else
                nAnim = ANIM_STD_KO_SHOT_FACE;
            break;
        }
        if (bFall)
        {
            CAnimBlendAssociation *pAnim = NULL;
            if (pPed->m_pAttachToEntity == NULL)
            {
                pPed->ClearLookFlag();
                pPed->ClearAimFlag();
                if (nAnim != ANIM_STD_NUM)
                {
                    pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, nAnim);
                    if (pAnim)
                    {
                        pAnim->SetCurrentTime(0.0f);
                        pAnim->SetFlag(ABA_FLAG_ISPLAYING);
                        pAnim->SetBlendAmount(0.0f);
                        pAnim->SetBlendDelta(8.0f);
                    }
                    else
                        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, nAnim, 8.0f);
                }
                else if (pPed->IsPlayer())
                {
                    pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_ROLLOUT_LHS);
                    if (pAnim == NULL)
                        pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_ROLLOUT_RHS);
                }
                if (pPed->IsPlayer() && pAnim)
                {
                    if (pAnim->GetAnimId() == ANIM_STD_ROLLOUT_LHS || pAnim->GetAnimId() == ANIM_STD_ROLLOUT_RHS)
                        pPed->m_nUnconsciousTimer = CTimer::GetTimeInMilliseconds() + pAnim->GetTotalTime() * 1000.0f -
                                                    pAnim->GetCurrentTime() * 1000.0f + 100.0f;
                    else
                        pPed->m_nUnconsciousTimer =
                            CTimer::GetTimeInMilliseconds() + pAnim->GetTotalTime() * 1000.0f + 500.0f;
                }
                else if (pAnim)
                    pPed->m_nUnconsciousTimer = CTimer::GetTimeInMilliseconds() + pAnim->GetTotalTime() * 1000.0f +
                                                500.0f + (pPed->RandomSeed + CTimer::m_FrameCounter) % 1000;
                else
                    pPed->m_nUnconsciousTimer =
                        CTimer::GetTimeInMilliseconds() + (pPed->RandomSeed + CTimer::m_FrameCounter) % 1000 + 1000;
            }
        }
        else
        {
            m_pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, nAnim);
            if (m_pAnim == NULL || m_pAnim->GetBlendDelta() < 0.0f)
                m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, nAnim, 8.0f);
            m_pAnim->SetCurrentTime(0.0f);
            m_pAnim->SetFlag(ABA_FLAG_ISPLAYING);
            m_pAnim->SetFlag(ABA_FLAG_ISFINISHAUTOREMOVE);
        }
    }
    else if (!pPed->IsPlayer() && (CGeneral::GetRandomNumber() & 1) == 0)
    {
        // nTime is never used, so only the rand() call is left
        uint32 nTime = CGeneral::GetRandomNumberInRange(1000, 3000);
    }
    else
    {
        switch (m_nDirn)
        {
        case 1:
            iCurrentAnimId = ANIM_STD_HITBYGUN_LEFT;
            break;
        case 2:
            iCurrentAnimId = ANIM_STD_HITBYGUN_BACK;
            break;
        case 3:
            iCurrentAnimId = ANIM_STD_HITBYGUN_RIGHT;
            break;
        default:
            iCurrentAnimId = ANIM_STD_HITBYGUN_FRONT;
            break;
        }
        m_pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, iCurrentAnimId);
        if (m_pAnim == NULL || m_pAnim->GetBlendDelta() < 0.0f)
            m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED,
                                                   (AnimationId)iCurrentAnimId, 8.0f);
        m_pAnim->SetCurrentTime(0.0f);
        m_pAnim->SetFlag(ABA_FLAG_ISPLAYING);
        m_pAnim->SetFlag(ABA_FLAG_ISFINISHAUTOREMOVE);
    }
    m_pAnim->SetFinishCallback(FinishAnimBeHitWhileMovingCB, this);
}

bool CTaskSimpleBeHitWhileMoving::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;
    if (m_pAnim)
        return false;
    StartAnim(pPed);
    return false;
}

CTaskSimpleChoking::CTaskSimpleChoking(CPed *pAttacker, bool8 isTeargas)
    : CTaskSimple(),
      m_pAttacker(pAttacker),
      m_pAnim(NULL),
      m_bIsTeargas(isTeargas),
      m_bIsFinished(false)
{
    if (m_pAttacker)
        m_pAttacker->RegisterReference((CEntity **)&m_pAttacker);
    m_nTimeRemaining = CGeneral::GetRandomNumberInRange(1000, 2000);
    m_nTimeStarted = CTimer::GetTimeInMilliseconds();
}

CTaskSimpleChoking::~CTaskSimpleChoking()
{
    if (m_pAnim)
    {
        m_pAnim->SetBlendDelta(-4.0f);
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
    }
    if (m_pAttacker)
        m_pAttacker->CleanUpOldReference((CEntity **)&m_pAttacker);
}

bool CTaskSimpleChoking::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (pEvent && pEvent->GetEventPriority() < 57)
            return false;
        if (m_pAnim)
        {
            m_pAnim->SetBlendDelta(-4.0f);
            m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        m_bIsFinished = true;
        return true;
    }
    if (m_pAnim)
    {
        m_pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
        m_pAnim->SetBlendDelta(-4.0f);
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
        m_pAnim = NULL;
    }
    return true;
}

void CTaskSimpleChoking::DeleteAnimChokeCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleChoking *pTask = (CTaskSimpleChoking *)pData;
    pTask->m_pAnim = NULL;
    pTask->m_bIsFinished = true;
}

bool CTaskSimpleChoking::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;
    if (m_pAttacker && !pPed->IsPlayer() && !m_bIsTeargas)
    {
        CVector vecDir = m_pAttacker->GetPosition() - pPed->GetPosition();
        if (DotProduct(vecDir, pPed->m_pMat->GetForward()) > 0.0f)
            pPed->m_fDesiredHeading = CMaths::ATan2(-vecDir.x, vecDir.y);
    }
    if (m_nTimeRemaining > CTimer::GetTimeElapsedInMilliseconds())
        m_nTimeRemaining -= CTimer::GetTimeElapsedInMilliseconds();
    else
        m_nTimeRemaining = 0;
    if (m_pAnim == NULL)
    {
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_CHOKING_GAS, 4.0f);
        m_pAnim->SetFinishCallback(DeleteAnimChokeCB, this);
        m_pAnim->SetSpeed(CGeneral::GetRandomNumberInRange(0.75f, 1.0f));
    }
    else if (m_nTimeRemaining == 0)
    {
        if (m_pAnim->GetAnimId() == ANIM_STD_CHOKING_GAS)
        {
            m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim =
                CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_IDLE_TIRED, 4.0f);
            m_pAnim->SetFinishCallback(DeleteAnimChokeCB, this);
            m_nTimeRemaining = CTimer::GetTimeInMilliseconds() - m_nTimeStarted;
            m_nTimeRemaining = m_nTimeRemaining < CGeneral::GetRandomNumberInRange(8000, 12000)
                                   ? m_nTimeRemaining
                                   : CGeneral::GetRandomNumberInRange(8000, 12000);
        }
        else
        {
            m_pAnim->SetBlendDelta(-4.0f);
            m_pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
        }
    }
    pPed->Say(CONTEXT_GLOBAL_PAIN_COUGH, 0, 1.0f, false, false, false);
    return false;
}

void CTaskSimpleChoking::UpdateChoke(CPed *pPed, CPed *pAttacker, bool8 isTeargas)
{
    m_bIsTeargas = isTeargas;
    if (pAttacker != m_pAttacker)
    {
        if (m_pAttacker)
            m_pAttacker->CleanUpOldReference((CEntity **)&m_pAttacker);
        m_pAttacker = pAttacker;
        if (m_pAttacker)
            m_pAttacker->RegisterReference((CEntity **)&m_pAttacker);
    }
    if (m_bIsFinished)
        m_bIsFinished = false;
    if (m_pAnim && m_pAnim->GetAnimId() != ANIM_STD_CHOKING_GAS)
    {
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_CHOKING_GAS, 4.0f);
        m_pAnim->SetFinishCallback(DeleteAnimChokeCB, this);
        m_pAnim->SetSpeed(CGeneral::GetRandomNumberInRange(0.8f, 1.1f));
        m_nTimeStarted = CTimer::GetTimeInMilliseconds() - m_nTimeRemaining;
        m_nTimeRemaining = CGeneral::GetRandomNumberInRange(1000, 2000);
    }
    else
        m_nTimeRemaining = CGeneral::GetRandomNumberInRange(1000, 2000);
}

CTaskSimpleBeHit::CTaskSimpleBeHit(CPed *pAttacker, const ePedPieceTypes eHitZone, const int nDir, const int nHitPower)
    : CTaskSimple(),
      m_pAttacker(pAttacker),
      m_bIsFinished(false),
      m_bAnimAdded(false),
      m_nAnimId(ANIM_STD_NUM),
      m_nAnimGroup(ANIM_STD_PED),
      m_eHitZone(eHitZone),
      m_nHitPower(nHitPower),
      m_nDirn(nDir),
      m_pAnim(NULL)
{
    if (m_pAttacker)
        m_pAttacker->RegisterReference((CEntity **)&m_pAttacker);
}

CTaskSimpleBeHit::~CTaskSimpleBeHit()
{
    if (m_pAnim)
    {
        m_pAnim->SetBlendDelta(-4.0f);
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
    }
    if (m_pAttacker)
        m_pAttacker->CleanUpOldReference((CEntity **)&m_pAttacker);
}

bool CTaskSimpleBeHit::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (pEvent && pEvent->GetEventPriority() < 62)
            return false;
        if (m_pAnim)
        {
            m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        m_bIsFinished = true;
        return true;
    }
    if (m_pAnim && !m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING))
    {
        m_pAnim->SetFlag(ABA_FLAG_ISBLENDAUTOREMOVE);
        m_pAnim->SetBlendDelta(-4.0f);
    }
    return false;
}

void CTaskSimpleBeHit::FinishAnimBeHitCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleBeHit *pTask = (CTaskSimpleBeHit *)pData;
    pTask->m_pAnim = NULL;
    pTask->m_bIsFinished = true;
}

void CTaskSimpleBeHit::StartAnim(CPed *pPed)
{
    CTaskSimpleFight *pTaskFight;
    if (m_nAnimId == ANIM_STD_NUM)
    {
        if (m_nDirn == 0 && m_pAttacker &&
            (pTaskFight = m_pAttacker->GetPedIntelligence()->GetTaskFighting()) != NULL &&
            pTaskFight->GetCurrentCombo() >= MCOMBO_UNARMED_1 && pTaskFight->GetCurrentMove() <= MATTACK_3)
        {
            tMeleeComboSet &MeleeData =
                CTaskSimpleFight::m_aComboData[pTaskFight->GetCurrentCombo() - MCOMBO_UNARMED_1];
            m_nAnimId = (AnimationId)(ANIM_MELEE_HIT_1 + pTaskFight->GetCurrentMove());
            m_nAnimGroup = MeleeData.nAnimGroup;
        }
        else if (m_eHitZone != PED_SPHERE_CHEST)
        {
            switch (m_nDirn)
            {
            case 1:
                m_nAnimId = ANIM_STD_HIT_LEFT;
                break;
            case 2:
                m_nAnimId = ANIM_STD_HIT_BACK;
                break;
            case 3:
                m_nAnimId = ANIM_STD_HIT_RIGHT;
                break;
            default:
                m_nAnimId = m_nHitPower > 5 ? ANIM_STD_HIT_WALK : ANIM_STD_HIT_FRONT;
                break;
            }
        }
        else
            m_nAnimId = ANIM_STD_HIT_FRONT;
    }
    if (!m_bAnimAdded)
    {
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_nAnimGroup, m_nAnimId, 8.0f);
        m_pAnim->SetCurrentTime(0.0f);
        m_bAnimAdded = true;
    }
    else
    {
        m_pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, m_nAnimId);
        if (m_pAnim == NULL)
        {
            m_bIsFinished = true;
            return;
        }
    }
    m_pAnim->SetFinishCallback(FinishAnimBeHitCB, this);
}

bool CTaskSimpleBeHit::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;
    if (m_nDirn == 0 && m_pAttacker && !pPed->IsPlayer())
    {
        CVector vecDir = m_pAttacker->GetPosition() - pPed->GetPosition();
        pPed->m_fDesiredHeading = CMaths::ATan2(-vecDir.x, vecDir.y);
    }
    if (m_pAnim == NULL)
    {
        if (m_pAttacker && m_pAttacker->IsPlayer() && pPed->GetPedType() == PEDTYPE_GANG2)
        {
            pPed->DisablePedSpeech(1);
            pPed->EnablePedSpeech();
            if (pPed->Say(CONTEXT_GLOBAL_ATTACK_BY_PLAYER_LIKE, 1000, 1.0f, false, false, false) < 0)
                pPed->Say(CONTEXT_GLOBAL_PAIN_LOW, 0, 1.0f, false, false, false);
        }
        else
            pPed->Say(CONTEXT_GLOBAL_PAIN_LOW, 0, 1.0f, false, false, false);
        StartAnim(pPed);
    }
    return false;
}

CTaskComplexReactToAttack::CTaskComplexReactToAttack(const eWeaponType eWeaponUsed, CEntity *pInflictor, float fDamage,
                                                     const int iPedHitDir, const ePedPieceTypes eHitZone)
    : CTaskComplex(),
      m_bNewTarget(false),
      m_bHasAborted(false),
      m_eWeaponUsed(eWeaponUsed),
      m_pInflictor(pInflictor),
      m_fDamage(fDamage),
      m_iPedHitDir(iPedHitDir),
      m_eHitZone(eHitZone)
{
    if (m_pInflictor)
        m_pInflictor->RegisterReference(&m_pInflictor);
}

CTaskComplexReactToAttack::~CTaskComplexReactToAttack()
{
    if (m_pInflictor)
        m_pInflictor->CleanUpOldReference(&m_pInflictor);
}

bool CTaskComplexReactToAttack::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (m_bHasAborted)
        return true;
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        m_bHasAborted = m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
        return m_bHasAborted;
    }
    return false;
}

CTask *CTaskComplexReactToAttack::CreateNextSubTask(CPed *pPed)
{
    CTask *p = NULL;
    if (m_bHasAborted)
        return NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_BE_HIT:
    case CTaskTypes::TASK_COMPLEX_FALL_AND_GET_UP:
    case CTaskTypes::TASK_NONE:
        p = CreateSubTask(CTaskTypes::TASK_FINISHED);
        break;
    default:
        break;
    }
    return p;
}

CTask *CTaskComplexReactToAttack::CreateFirstSubTask(CPed *pPed)
{
    m_bNewTarget = false;
    CTask *pFirstSubTask = NULL;

    if (pPed->IsPlayer() && m_eWeaponUsed > WEAPONTYPE_CHAINSAW)
    {
        CPad *pPad = CPad::GetPad(0);
        if (pPad->DisablePlayerControls == 0 &&
            (pPad->GetTarget() || pPad->GetLeftStickX() || pPad->GetLeftStickY() || pPad->GetDPadUp() ||
             pPad->GetDPadDown() || pPad->GetDPadLeft() || pPad->GetDPadRight()))
            return CreateSubTask(CTaskTypes::TASK_NONE);
    }

    if (m_eHitZone == PED_SPHERE_CHEST)
    {
        if (pPed->m_nPedFlags.bCanBeShotInVehicle &&
            (m_eWeaponUsed == WEAPONTYPE_SPAS12_SHOTGUN || m_eWeaponUsed == WEAPONTYPE_SHOTGUN ||
             (m_eWeaponUsed == WEAPONTYPE_DESERT_EAGLE && !pPed->IsPlayer())))
        {
            CVector2D vec2DPedDist(m_pInflictor->GetPosition().x - pPed->GetPosition().x,
                                   m_pInflictor->GetPosition().y - pPed->GetPosition().y);
            vec2DPedDist.Normalise();
            pPed->SetIsStanding(false);
            pPed->ApplyMoveForce(CVector(-5.0f * vec2DPedDist.x, -5.0f * vec2DPedDist.y, 5.0f));
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_FALL_AND_GET_UP);
        }
        else if (m_eWeaponUsed < WEAPONTYPE_CHAINSAW && pPed->m_nHealth < 30.0f)
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_FALL_AND_GET_UP);
        else
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_BE_HIT);
    }
    else
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_BE_HIT);

    return pFirstSubTask;
}

CTask *CTaskComplexReactToAttack::CreateSubTask(const int iSubTaskType)
{
    CTask *pSubTask;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_FALL_AND_GET_UP:
        if (m_iPedHitDir == 2)
            pSubTask = new CTaskComplexFallAndGetUp(ANIM_STD_HIGHIMPACT_BACK, ANIM_STD_PED, 1000);
        else
            pSubTask = new CTaskComplexFallAndGetUp(ANIM_STD_KO_SHOT_STOMACH, ANIM_STD_PED, 1000);
        break;
    case CTaskTypes::TASK_SIMPLE_BE_HIT:
        if (m_pInflictor && m_pInflictor->GetIsTypePed())
            pSubTask = new CTaskSimpleBeHit((CPed *)m_pInflictor, m_eHitZone, m_iPedHitDir, (int)m_fDamage);
        else
            pSubTask = new CTaskSimpleBeHit(NULL, m_eHitZone, m_iPedHitDir, (int)m_fDamage);
        break;
    case CTaskTypes::TASK_NONE:
        pSubTask = new CTaskSimpleNone();
        break;
    // not in Android: the original splits its compare tree at TASK_SIMPLE_BE_HIT (cmp, jg to the default, je), which a
    // fourth case above it with the default's body gives; CreateNextSubTask's TASK_FINISHED is the value it passes
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    default:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexReactToAttack::ControlSubTask(CPed *pPed)
{
    if (m_bNewTarget)
        return CreateFirstSubTask(pPed);
    m_pSubTask->GetTaskType();
    return m_pSubTask;
}

CTaskComplexKillPedOnFoot::CTaskComplexKillPedOnFoot(CPed *pTargetPed, int32 nDuration, uint32 nDuckingConditions,
                                                     uint32 nTimeToDuck, uint32 nPercentageDuckChance,
                                                     int32 nCompetence)
    : CTaskComplex(),
      m_pTargetPed(pTargetPed),
      m_nDuration(nDuration),
      m_nDuckingConditions(nDuckingConditions),
      m_nTimeToDuck(nTimeToDuck),
      m_nPercentageDuckChance(nPercentageDuckChance),
      m_nCompetence(nCompetence),
      m_bRoomToDragPedOutOfCar(true),
      m_bAimImmediate(false),
      m_bWaitForPlayerToBeSafe(false),
      m_bWaitingForPlayerToBeSafe(false)
{
    if (m_pTargetPed)
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
    m_nStartTime = CTimer::GetTimeInMilliseconds();
    m_bTargetKilled = false;
}

CTaskComplexKillPedOnFoot::~CTaskComplexKillPedOnFoot()
{
    if (m_pTargetPed)
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
}

void CTaskComplexKillPedOnFoot::AbortIK(CPed *pPed)
{
    pPed->m_nPedFlags.bDontAcceptIKLookAts = false;
}

CTaskComplexKillPedOnFootStealth::CTaskComplexKillPedOnFootStealth(CPed *pTargetPed)
    : CTaskComplexKillPedOnFoot(pTargetPed, -1, 0, 0, 0, 1),
      m_vecLastPositionSeen(0.0f, 0.0f, -9999.9f),
      m_iCantSeePedStartTime(-1)
{
    if (pTargetPed)
        m_vecLastPositionSeen = pTargetPed->GetPosition();
}

CTaskComplexKillPedOnFootStealth::~CTaskComplexKillPedOnFootStealth()
{
}

CTaskComplexKillPedOnFootMelee::CTaskComplexKillPedOnFootMelee(CPed *pTargetPed)
    : CTaskComplex(),
      m_pTargetPed(pTargetPed),
      m_vecTargetPos(0.0f, 0.0f, 0.0f),
      m_fArriveRange(0.0f),
      m_fAttackRange(0.0f),
      m_fAttackAngle(0.0f),
      m_nAttackPointIndex(-1),
      m_nLastAttackTime(0),
      m_bShotFiredByPlayerFlag(false),
      m_bNewTarget(false),
      m_pauseTimer(-1)
{
    if (m_pTargetPed)
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
}

CTaskComplexKillPedOnFootMelee::~CTaskComplexKillPedOnFootMelee()
{
    if (m_pTargetPed)
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
}

bool CTaskComplexKillPedOnFootMelee::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
}

void CTaskComplexKillPedOnFootMelee::CalculateSearchPositionAndRanges(CPed *pPed)
{
    m_fAttackRange = 8.0f;
    if (pPed->GetPedIntelligence()->GetTaskFighting())
        m_fArriveRange = ((CTaskSimpleFight *)pPed->GetPedIntelligence()->GetTaskSecondaryAttack())->GetRange();
    else
        m_fArriveRange = CTaskSimpleFight::GetBaseAttackRange();
    if (m_pTargetPed)
        m_vecTargetPos = m_pTargetPed->GetPosition();
}

CTaskComplexKillPedOnFootArmed::CTaskComplexKillPedOnFootArmed(CPed *pTargetPed, uint32 nDuckingConditions,
                                                               uint32 nTimeToDuck, uint32 nPercentageDuckChance,
                                                               int32 nCompetence)
    : CTaskComplex(),
      m_pTargetPed(pTargetPed),
      m_nShootTimer(0),
      m_nLastAttackTime(0),
      m_nTimeOfLastRoll(0),
      m_nDuckingConditions(nDuckingConditions),
      m_nTimeToDuck(nTimeToDuck),
      m_nPercentageDuckChance(nPercentageDuckChance),
      m_nDuckTimer(0),
      m_nStrafeTimer(0),
      m_nCompetence(nCompetence),
      m_bStrafeBack(false),
      m_bShotFiredByPlayerFlag(false),
      m_bNewTarget(false),
      m_bAimImmediate(false),
      m_vecLosBlockedOurPos(0.0f, 0.0f, -9999.0f),
      m_vecLosBlockedTargetPos(0.0f, 0.0f, -9999.0f),
      m_nLosBlockedTime(0),
      m_nLosClearTime(0),
      m_iNeedToMoveInCloserTime(0)
{
    if (m_pTargetPed)
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
}

CTaskComplexKillPedOnFootArmed::~CTaskComplexKillPedOnFootArmed()
{
    if (m_pTargetPed)
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
}

bool CTaskComplexKillPedOnFootArmed::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_URGENT && pEvent && pEvent->GetEventType() == CEventTypes::EVENT_GUN_AIMED_AT &&
        ((const CEventGunAimedAt *)pEvent)->GetAggressorPed() == m_pTargetPed)
        return false;
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
        return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
    return false;
}

bool CTaskComplexKillPedOnFootArmed::IsPedInLeaderFiringLine(CPed *pPed) const
{
    CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(pPed);
    if (pPedGroup == NULL)
        return false;
    CPed *pLeader = pPedGroup->GetGroupMembership()->GetLeader();
    if (pLeader == NULL || !pLeader->IsPlayer() || pLeader->GetWeaponLockOnTarget() == NULL ||
        pLeader->GetWeapon()->IsTypeMelee())
        return false;
    const CVector &v = pLeader->GetPosition();
    CVector w;
    w.FromSubtract(pLeader->GetWeaponLockOnTarget()->GetPosition(), v);
    w.z = 0.0f;
    w.Normalise();
    CVector pv;
    pv.FromSubtract(pPed->GetPosition(), v);
    const float t = DotProduct(pv, w);
    CVector vPos = w;
    vPos *= t;
    vPos += v;
    w.FromSubtract(vPos, pPed->GetPosition());
    w.z = 0.0f;
    const float f2 = w.MagnitudeSqr();
    if (f2 < 4.0f)
    {
        CVector w1;
        w1.FromSubtract(pLeader->GetWeaponLockOnTarget()->GetPosition(), v);
        CVector w2;
        w2.FromSubtract(pPed->GetPosition(), v);
        if (DotProduct(w1, w2) > 0.0f)
        {
            CVector w3;
            w3.FromSubtract(pPed->GetPosition(), pLeader->GetPosition());
            const float f3 = w3.MagnitudeSqr();
            if (f3 < 100.0f)
                return true;
        }
    }
    return false;
}

bool CTaskComplexKillPedOnFootArmed::LineOfSightClearForAttack(CPed *pPed)
{
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
    uint32 nTimePeriod = 10000;
    float fMoveDistSqr = 9.0f;
    if (pPed->GetAreaCode() != AREA_MAIN_MAP ||
        (m_pTargetPed && m_pTargetPed->IsPlayer() &&
         (CGame::currArea != AREA_MAIN_MAP || pPed->GetCharCreatedBy() == MISSION_CHAR)))
    {
        nTimePeriod = 5000;
        if (g_LoadMonitor.GetProcLevel() < eProcLevelHigh)
            fMoveDistSqr = 4.0f;
    }
    if (CTimer::GetTimeInMilliseconds() - m_nLosClearTime < nTimePeriod)
        return true;
    if (CTimer::GetTimeInMilliseconds() - m_nLosBlockedTime <= nTimePeriod &&
        !(m_pTargetPed && (m_pTargetPed->GetPosition() - m_vecLosBlockedTargetPos).MagnitudeSqr() > fMoveDistSqr) &&
        !((pPed->GetPosition() - m_vecLosBlockedOurPos).MagnitudeSqr() > fMoveDistSqr))
        return false;
    {
        CVector vecGunPos(0.1f, 0.0f, 0.0f);
        if (pPed->m_nPedFlags.bIsDucking)
            vecGunPos = pPed->GetPosition() + CVector(0.0f, 0.0f, 0.25f);
        else
            pPed->GetTransformedBonePosition(vecGunPos, BONETAG_HEAD, false);
        CVector vecTargetPos(0.1f, 0.0f, 0.0f);
        m_pTargetPed->GetTransformedBonePosition(vecTargetPos, BONETAG_HEAD, false);
        bool bColl;
        bool bTargetPedInVehicle = m_pTargetPed && m_pTargetPed->m_nPedFlags.bInVehicle && m_pTargetPed->m_pMyVehicle;
        if (bTargetPedInVehicle)
        {
            bColl = m_pTargetPed->m_pMyVehicle->GetUsesCollision();
            m_pTargetPed->m_pMyVehicle->SetUsesCollision(false);
        }
        bool bRet;
        if (CWorld::GetIsLineOfSightClear(vecGunPos, vecTargetPos, true, true, false, true, false, true, false))
        {
            m_nLosClearTime = CTimer::GetTimeInMilliseconds();
            m_nLosBlockedTime = 0;
            bRet = true;
        }
        else
        {
            m_nLosClearTime = 0;
            m_nLosBlockedTime = CTimer::GetTimeInMilliseconds();
            m_vecLosBlockedTargetPos = m_pTargetPed->GetPosition();
            m_vecLosBlockedOurPos = pPed->GetPosition();
            bRet = false;
        }
        if (bTargetPedInVehicle)
            m_pTargetPed->m_pMyVehicle->SetUsesCollision(bColl);
        return bRet;
    }
}

float CTaskSimpleGangDriveBy::ANIM_LOOP_START = 0.2667f;
float CTaskSimpleGangDriveBy::ANIM_LOOP_END = 0.4333f;
float CTaskSimpleGangDriveBy::ANIM_LOOP_FIRE = 0.3f;

CTaskSimpleGangDriveBy::CTaskSimpleGangDriveBy(CEntity *pTargetEntity, const CVector *pVecTarget, float fAbortRange,
                                               int8 nFrequencyPercentage, int8 nDrivebyStyle, bool bSeatRHS)
    : CTaskSimple(),
      m_bIsFinished(false),
      m_bAnimsReferenced(false),
      m_bSeatRHS(bSeatRHS),
      m_bInRangeToShoot(false),
      m_bInWeaponRange(false),
      m_bReachedAbortRange(false),
      m_bFromScriptCommand(false),
      m_fAbortRange(fAbortRange),
      m_nFrequencyPercentage(nFrequencyPercentage),
      m_nDrivebyStyle(nDrivebyStyle),
      m_pTargetEntity(pTargetEntity),
      m_vecCoords(0.0f, 0.0f, 0.0f)
{
    m_nLastCommand = GCOMMAND_NONE;
    m_nNextCommand = GCOMMAND_AIM;
    m_nBurstShots = -1;
    m_nFakeShootDirn = -1;
    m_nAttackTimer = -1;
    m_nLOSCheckTime = 0;
    m_nLOSBlocked = true;
    m_pAnim = NULL;
    m_nRequiredAnim = ANIM_STD_NUM;
    m_nRequiredAnimGroup = ANIM_STD_PED;
    m_pWeaponInfo = NULL;
    if (m_pTargetEntity)
        m_pTargetEntity->RegisterReference(&m_pTargetEntity);
    if (pVecTarget)
        m_vecCoords = *pVecTarget;
}

CTaskSimpleGangDriveBy::~CTaskSimpleGangDriveBy()
{
    if (m_bAnimsReferenced)
    {
        CAnimBlock *pAnimBlock = CAnimManager::GetAnimBlendAssoc(m_nRequiredAnimGroup)->GetAnimBlock();
        int32 blockIndex = pAnimBlock - CAnimManager::ms_aAnimBlocks;
        CAnimManager::RemoveAnimBlockRef(blockIndex);
    }
    if (m_pAnim)
        m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
    if (m_pTargetEntity)
        m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
}

void CTaskSimpleGangDriveBy::PlayerTarget(CPed *pPed)
{
    if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_AIMWEAPON_FROMCAR ||
        TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_TWOPLAYER_IN_CAR_AND_SHOOTING)
    {
        m_bInWeaponRange = m_bInRangeToShoot = true;
        int8 nChosenFireDirection = -1;
        CVector vecFront = TheCamera.Cams[TheCamera.ActiveCam].Front;
        if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_TWOPLAYER_IN_CAR_AND_SHOOTING)
            TheCamera.Cams[TheCamera.ActiveCam].Get_TwoPlayer_AimVector(vecFront);
        float fCameraAngle = CMaths::ATan2(-vecFront.x, vecFront.y);
        float fAngle = fCameraAngle - pPed->m_pMyVehicle->GetHeading();
        if (fAngle > PI)
            fAngle -= TWOPI;
        else if (fAngle < -PI)
            fAngle += TWOPI;
        fAngle += PI / 4.0f;
        if (fAngle < 0.0f)
            fAngle += TWOPI;
        nChosenFireDirection = (int32)(fAngle / HALFPI);
        switch (nChosenFireDirection)
        {
        case 0:
            m_nRequiredAnim = m_bSeatRHS ? ANIM_GANGDB_FWD_RHS : ANIM_GANGDB_FWD_LHS;
            break;
        case 1:
            m_nRequiredAnim = m_bSeatRHS ? ANIM_GANGDB_ROOF_RHS : ANIM_GANGDB_WINDOW_LHS;
            break;
        case 2:
            m_nRequiredAnim = m_bSeatRHS ? ANIM_GANGDB_BAK_RHS : ANIM_GANGDB_BAK_LHS;
            break;
        case 3:
            m_nRequiredAnim = m_bSeatRHS ? ANIM_GANGDB_WINDOW_RHS : ANIM_GANGDB_ROOF_LHS;
            break;
        }
    }
    else
    {
        m_bInRangeToShoot = false;
        m_bInWeaponRange = true;
    }
    if (!CGameLogic::IsCoopGameGoingOn())
        TheCamera.SetNewPlayerWeaponMode(CCam::MODE_AIMWEAPON_FROMCAR, 0, 0);
    if (pPed->GetPlayerData())
        pPed->GetPlayerData()->m_bFreeAiming = true;
    if (pPed->IsPlayer())
        ((CPlayerPed *)pPed)->GetPlayerInfoForThisPlayerPed()->bCanDoDriveBy = false;
}

static const uint32 GANG_DRIVEBY_LOS_CHECK_TIME = 2000;

bool CTaskSimpleGangDriveBy::LineOfSightClearForAttack(CPed *pPed, CVector &vecTarget)
{
    if (CTimer::GetTimeInMilliseconds() > m_nLOSCheckTime)
    {
        m_nLOSBlocked = false;
        if (m_pTargetEntity)
        {
            CVector vecGunPos = pPed->GetPosition() + CVector(0.0f, 0.0f, 0.5f);
            CWorld::pIgnoreEntity = m_pTargetEntity;
            if (!CWorld::GetIsLineOfSightClear(vecGunPos, vecTarget, true, false, false, false, false, true, false))
                m_nLOSBlocked = true;
            CWorld::pIgnoreEntity = NULL;
        }
        m_nLOSCheckTime =
            CTimer::GetTimeInMilliseconds() + GANG_DRIVEBY_LOS_CHECK_TIME + CGeneral::GetRandomNumberInRange(-250, 250);
    }
    return !m_nLOSBlocked;
}

void CTaskSimpleGangDriveBy::FinishAnimGangDriveByCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleGangDriveBy *pTaskDriveBy = (CTaskSimpleGangDriveBy *)pData;
    if (pTaskDriveBy->m_pAnim == pAnim)
        pTaskDriveBy->m_pAnim = NULL;
}

CTaskComplexDestroyCar::CTaskComplexDestroyCar(CVehicle *pTargetVehicle, uint32 nDuckingConditions, uint32 nTimeToDuck,
                                               uint32 nPercentageDuckChance)
    : CTaskComplex(),
      m_pTargetVehicle(pTargetVehicle),
      m_nDuckingConditions(nDuckingConditions),
      m_nTimeToDuck(nTimeToDuck),
      m_nPercentageDuckChance(nPercentageDuckChance)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

bool CTaskComplexDestroyCar::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
        return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
    return false;
}

CTaskComplexDestroyCar::~CTaskComplexDestroyCar()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
}

CTaskComplexDestroyCarMelee::CTaskComplexDestroyCarMelee(CVehicle *pTargetVehicle)
    : CTaskComplex(),
      m_bAbortAtLeisure(false),
      m_bNewTarget(false),
      m_pTargetVehicle(pTargetVehicle),
      m_vecTargetPos(0.0f, 0.0f, 0.0f),
      m_fAttackRange(0.0f),
      m_fArriveRange(0.0f),
      m_nLastAttackTime(0),
      m_pauseTimer(-1)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskComplexDestroyCarMelee::~CTaskComplexDestroyCarMelee()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
}

bool CTaskComplexDestroyCarMelee::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
        return m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_IMMEDIATE, pEvent);
    else if (iPriority == ABORT_PRIORITY_URGENT)
    {
        // don't stop for the target car bumping into the ped, unless it's moving slowly towards it
        if (pEvent && pEvent->GetEventType() == CEventTypes::EVENT_VEHICLE_COLLISION)
        {
            CEventVehicleCollision *pEventVehCol = (CEventVehicleCollision *)pEvent;
            if (m_pTargetVehicle && pEventVehCol->GetVehicle() == m_pTargetVehicle)
            {
                const float minSpeed = 0.15f;
                CVector moveSpeed = m_pTargetVehicle->m_vecMoveSpeed;
                float m2 = moveSpeed.MagnitudeSqr();
                if (m2 == 0.0f)
                    return false;
                if (m2 < minSpeed * minSpeed)
                {
                    moveSpeed.Normalise();
                    CVector vDiff = pPed->GetPosition() - m_pTargetVehicle->GetPosition();
                    if (DotProduct(moveSpeed, vDiff) > 0.0f)
                        return false;
                }
            }
        }
        // nor for walking into it
        if (pEvent && pEvent->GetEventType() == CEventTypes::EVENT_POTENTIAL_WALK_INTO_VEHICLE)
        {
            CEventPotentialWalkIntoVehicle *pEventPotVehCol = (CEventPotentialWalkIntoVehicle *)pEvent;
            if (m_pTargetVehicle && pEventPotVehCol->GetThreatVehicle() == m_pTargetVehicle)
                return false;
        }
        return m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, pEvent);
    }
    else
    {
        m_bAbortAtLeisure = true;
        return false;
    }
}

CTaskComplexDestroyCarArmed::CTaskComplexDestroyCarArmed(CVehicle *pTargetVehicle, uint32 nDuckingConditions,
                                                         uint32 nTimeToDuck, uint32 nPercentageDuckChance)
    : CTaskComplex(),
      m_pTargetVehicle(pTargetVehicle),
      m_vecAttackerPos(0.0f, 0.0f, 0.0f),
      m_vecTargetPos(0.0f, 0.0f, 0.0f),
      m_vecToTarget(0.0f, 0.0f, 0.0f),
      m_fAttackRange(0.0f),
      m_nShootTimer(0),
      m_fArriveRange(0.0f),
      m_nLastAttackTime(0),
      m_fDistanceToTarget(0.0f),
      m_fDistanceToAttackPoint(0.0f),
      m_bUsingAttackPoint(false),
      m_nAttackPointIndex(-1),
      m_nDuckingConditions(nDuckingConditions),
      m_nTimeToDuck(nTimeToDuck),
      m_nPercentageDuckChance(nPercentageDuckChance)
{
    // the original registers the argument's address, not the member's
    if (pTargetVehicle)
        pTargetVehicle->RegisterReference((CEntity **)&pTargetVehicle);
}

CTaskComplexDestroyCarArmed::~CTaskComplexDestroyCarArmed()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
}

bool CTaskComplexDestroyCarArmed::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
        return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
    return false;
}

CTaskComplexRoadRage::CTaskComplexRoadRage(CPed *pTargetPed)
    : CTaskComplex(),
      m_pTargetPed(pTargetPed)
{
    if (m_pTargetPed)
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
}

CTaskComplexRoadRage::~CTaskComplexRoadRage()
{
    if (m_pTargetPed)
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
}

bool CTaskComplexRoadRage::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
}

CTaskComplexKillAllThreats::CTaskComplexKillAllThreats(const uint32 nDuckingConditions, const uint32 nTimeToDuck,
                                                       const uint32 nPercentageDuckChance)
    : CTaskComplex(),
      m_nDuckingConditions(nDuckingConditions),
      m_nTimeToDuck(nTimeToDuck),
      m_nPercentageDuckChance(nPercentageDuckChance)
{
}

CTaskComplexKillAllThreats::~CTaskComplexKillAllThreats()
{
}

CPed *CTaskComplexKillAllThreats::GetNextThreatPed(CPed &ped) const
{
    CPedIntelligence *pPedIntelligence = ped.GetPedIntelligence();
    CEntity **ppNearbyPeds = pPedIntelligence->GetNearbyPeds();
    const int iMaxNumPeds = 16;
    CPed *pThreatPed = NULL;
    int iThreatPedAcquaintanceType;
    CPedAcquaintanceScanner scanner(true, false, false);
    scanner.FindClosestAcquaintance(ped, ACQUAINTANCE_TYPE_PED_HATE, ppNearbyPeds, iMaxNumPeds, pThreatPed,
                                    iThreatPedAcquaintanceType);
    return pThreatPed;
}

CTask *CTaskComplexKillAllThreats::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

CTaskComplexKillPedGroupOnFoot::CTaskComplexKillPedGroupOnFoot(const int iGroupID, CPed *pCurrentPed)
    : CTaskComplex(),
      m_iGroupID(iGroupID),
      m_pCurrentPed(pCurrentPed)
{
    if (m_pCurrentPed)
        m_pCurrentPed->RegisterReference((CEntity **)&m_pCurrentPed);
}

CTaskComplexKillPedGroupOnFoot::~CTaskComplexKillPedGroupOnFoot()
{
    if (m_pCurrentPed)
        m_pCurrentPed->CleanUpOldReference((CEntity **)&m_pCurrentPed);
}

CTask *CTaskComplexKillPedGroupOnFoot::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

CTask *CTaskComplexKillPedGroupOnFoot::CreateSubTask(const int iSubTaskType, CPed *pPed) const
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        pSubTask = new CTaskComplexKillPedOnFoot(m_pCurrentPed, -1, CTaskComplexKillPedOnFoot::NO_DUCKING, 0, 0,
                                                 CTaskComplexKillPedOnFoot::COMPETENCE_AVERAGE);
        break;
    case CTaskTypes::TASK_SIMPLE_LOOK_ABOUT:
        pSubTask = new CTaskSimpleLookAbout(CGeneral::GetRandomNumberInRange(3000, 4000));
        break;
    case CTaskTypes::TASK_NONE:
        pSubTask = new CTaskSimpleNone();
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CPed *CTaskComplexKillPedGroupOnFoot::ComputeNearestLivingGroupPed(const CPed &ped, const bool bFlag) const
{
    CPedGroup &group = CPedGroups::ms_groups[m_iGroupID];
    const CPedGroupMembership &membership = *group.GetGroupMembership();
    CEntity *pLeaderTargetEntity = NULL;
    if (!bFlag)
    {
        CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(&ped);
        if (pPedGroup)
        {
            CPed *pLeader = pPedGroup->GetGroupMembership()->GetLeader();
            if (pLeader && pLeader != &ped)
            {
                pLeaderTargetEntity = pLeader->GetWeaponLockOnTarget();
                if (pLeaderTargetEntity == NULL || !pLeaderTargetEntity->GetIsTypePed())
                    pLeaderTargetEntity = ComputeNearestLivingGroupPed(*pLeader, true);
            }
        }
    }
    CPed *pNearestLiving = NULL;
    float fMinDist2 = FLT_MAX;
    int i;
    for (i = 0; i < CPedGroupMembership::MAX_NUM_MEMBERS; i++)
    {
        CPed *pMember = membership.GetMember(i);
        if (pMember && pMember != pLeaderTargetEntity && pMember->IsAlive() && pMember->m_nHealth > 0.0f &&
            pMember != &ped && !CPedGroups::AreInSameGroup(pMember, &ped))
        {
            CVector vDiff;
            vDiff.FromSubtract(pMember->GetPosition(), ped.GetPosition());
            const float fDist2 = vDiff.MagnitudeSqr();
            if (fDist2 < fMinDist2)
            {
                bool bCanPursue = true;
                if (pMember->IsPlayer() && pMember->GetPlayerWanted()->m_nCopsInPursuit > 0)
                    bCanPursue = ped.GetPedType() == PEDTYPE_COP || ped.GetCharCreatedBy() != RANDOM_CHAR;
                if (bCanPursue)
                {
                    fMinDist2 = fDist2;
                    pNearestLiving = pMember;
                }
            }
        }
    }
    if (pNearestLiving)
        pLeaderTargetEntity = pNearestLiving;
    return (CPed *)pLeaderTargetEntity;
}

CTaskSimpleStealthKill::CTaskSimpleStealthKill(bool bAttacker, CPed *pOtherPed, AssocGroupId nAnimGroup)
    : CTaskSimple(),
      m_bAttacker(bAttacker),
      m_pOtherPed(pOtherPed),
      m_nAnimGroup(nAnimGroup),
      m_bIsFinished(false),
      m_bAnimAdded(false),
      m_pAnim(NULL),
      m_nWaitForAnimCounter(0)
{
    if (m_pOtherPed)
        m_pOtherPed->RegisterReference((CEntity **)&m_pOtherPed);
}

CTaskSimpleStealthKill::~CTaskSimpleStealthKill()
{
    if (m_pOtherPed)
        m_pOtherPed->CleanUpOldReference((CEntity **)&m_pOtherPed);
    if (m_pAnim)
        m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

bool CTaskSimpleStealthKill::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
        {
            m_pAnim->SetBlendDelta(-1000.0f);
            m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        m_bIsFinished = true;
        return true;
    }
    else if (iPriority == ABORT_PRIORITY_URGENT && !m_bAttacker && m_pAnim &&
             m_pAnim->GetAnimId() == ANIM_STEALTH_HIT_PART2 && pEvent &&
             pEvent->GetEventType() == CEventTypes::EVENT_DAMAGE &&
             ((CEventDamage *)pEvent)->GetInflictor() == m_pOtherPed)
    {
        m_bIsFinished = true;
        m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
        m_pAnim = NULL;
        return true;
    }
    return false;
}

void CTaskSimpleStealthKill::FinishAnimStealthKillCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleStealthKill *pTask = (CTaskSimpleStealthKill *)pData;
    if (pAnim->GetAnimId() == ANIM_STEALTH_ATTACK || pAnim->GetAnimId() == ANIM_STEALTH_HIT_PART2)
        pTask->m_bIsFinished = true;
    pTask->m_pAnim = NULL;
}

CTaskComplexKillPedFromBoat::CTaskComplexKillPedFromBoat(CPed *pTargetPed)
    : CTaskComplex(),
      m_pTargetPed(pTargetPed)
{
    if (m_pTargetPed)
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
}

CTaskComplexKillPedFromBoat::~CTaskComplexKillPedFromBoat()
{
    if (m_pTargetPed)
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
}

CTask *CTaskComplexKillPedFromBoat::CreateNextSubTask(CPed *pPed)
{
    return new CTaskSimpleStandStill(0, true, false, 8.0f);
}

CTask *CTaskComplexKillPedFromBoat::CreateFirstSubTask(CPed *pPed)
{
    pPed->m_nPedFlags.bStayInSamePlace = true;
    return new CTaskSimpleStandStill(0, true, false, 8.0f);
}

CTask *CTaskComplexKillPedFromBoat::ControlSubTask(CPed *pPed)
{
    CTask *pReturnTask = m_pSubTask;
    switch (pReturnTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        if (pPed->GetPedType() == PEDTYPE_COP && m_pTargetPed && m_pTargetPed->IsPlayer() &&
            FindPlayerWanted(-1)->m_WantedLevel != WANTED_CLEAN &&
            m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            pReturnTask = new CTaskComplexKillPedOnFoot(m_pTargetPed, -1, CTaskComplexKillPedOnFoot::NO_DUCKING, 0, 0,
                                                        CTaskComplexKillPedOnFoot::COMPETENCE_AVERAGE);
        break;
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        if (pPed->GetPedType() == PEDTYPE_COP && m_pTargetPed && m_pTargetPed->IsPlayer())
        {
            if (m_pTargetPed->m_nPedFlags.bInVehicle && m_pTargetPed->m_pMyVehicle)
            {
                if (m_pTargetPed->m_pMyVehicle->m_VehicleAudioEntity.m_VehicleAudioSetting.VehicleAudioType == AE_BOAT)
                    AudioEngine.SayPedless(AUDIO_EVENT_SPEECH_PED, CONTEXT_GLOBAL_POLICE_BOAT, pPed, 0, 1.0f, false,
                                           false, false);
            }
            else if (m_pTargetPed->m_nPhysicalFlags.bIsInWater)
                AudioEngine.SayPedless(AUDIO_EVENT_SPEECH_PED, CONTEXT_GLOBAL_POLICE_OVERBOARD, pPed, 0, 1.0f, false,
                                       false, false);
        }
        if (pPed->GetPedType() == PEDTYPE_COP && m_pTargetPed && m_pTargetPed->IsPlayer() &&
            FindPlayerWanted(-1)->m_WantedLevel == WANTED_CLEAN &&
            m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
            pReturnTask = new CTaskSimpleStandStill(0, true, false, 8.0f);
        break;
    }
    return pReturnTask;
}

bool CTaskSimpleSetCharIgnoreWeaponRangeFlag::ProcessPed(CPed *pPed)
{
    pPed->m_nPedFlags.bIgnoreWeaponRange = m_bIgnoreRange;
    return true;
}

CTaskComplexSeekCoverUntilTargetDead::CTaskComplexSeekCoverUntilTargetDead(const int iGroupId)
    : CTaskComplex(),
      m_iGroupId(iGroupId),
      m_pTargetPed(NULL),
      m_pCoverPed(NULL)
{
}

CTaskComplexSeekCoverUntilTargetDead::CTaskComplexSeekCoverUntilTargetDead(CPed *pTargetPed)
    : CTaskComplex(),
      m_iGroupId(-1),
      m_pTargetPed(pTargetPed),
      m_pCoverPed(NULL)
{
    if (m_pTargetPed)
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
}

CTaskComplexSeekCoverUntilTargetDead::~CTaskComplexSeekCoverUntilTargetDead()
{
    if (m_pTargetPed)
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
    if (m_pCoverPed)
        m_pCoverPed->CleanUpOldReference((CEntity **)&m_pCoverPed);
}

CTask *CTaskComplexSeekCoverUntilTargetDead::CreateNextSubTask(CPed *pPed)
{
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_STAND_STILL)
        return NULL;
    return CreateFirstSubTask(pPed);
}

CPed *CTaskComplexSeekCoverUntilTargetDead::GetTargetPed() const
{
    // with a group: its leader if alive, else its first living follower; without one, the target ped if alive
    CPed *pTargetPed = NULL;
    if (m_iGroupId >= 0)
    {
        CPed *p = CPedGroups::ms_groups[m_iGroupId].GetGroupMembership()->GetLeader();
        if (p && p->IsAlive())
            pTargetPed = p;
        else
        {
            for (int i = 0; i < CPedGroupMembership::LEADER; i++)
            {
                CPed *pMember = CPedGroups::ms_groups[m_iGroupId].GetGroupMembership()->GetMember(i);
                if (pMember && pMember->IsAlive())
                {
                    pTargetPed = pMember;
                    break;
                }
            }
        }
    }
    else if (m_pTargetPed && m_pTargetPed->IsAlive())
        pTargetPed = m_pTargetPed;
    return pTargetPed;
}

CPed *CTaskComplexSeekCoverUntilTargetDead::GetCoverPed(CPed *pPed) const
{
    float fClosest2 = FLT_MAX;
    CPed *pCoverPed = NULL;
    CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(pPed);
    if (pPedGroup)
    {
        for (int i = 0; i < CPedGroupMembership::MAX_NUM_MEMBERS; i++)
        {
            CPed *pMember = pPedGroup->GetGroupMembership()->GetMember(i);
            if (pMember && pMember != pPed && !pMember->GetWeapon()->IsTypeMelee() && pMember->IsAlive())
            {
                CVector vDiff;
                vDiff.FromSubtract(pPed->GetPosition(), pMember->GetPosition());
                const float f2 = vDiff.MagnitudeSqr();
                if (f2 < fClosest2)
                {
                    fClosest2 = f2;
                    pCoverPed = pMember;
                }
            }
        }
    }
    return pCoverPed;
}

bool CTaskComplexKillPedOnFoot::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    AbortIK(pPed);
    if (m_pSubTask == NULL)
        return true;
    return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
}

const uint32 CTaskComplexKillPedOnFoot::ms_iCheckRoomToLeaveCarFreq = 2000;

CTask *CTaskComplexKillPedOnFoot::CreateSubTask(int iSubTaskType, CPed *pPed)
{
    CTask *pSubTask;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        pSubTask = new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, true, true);
        break;
    case CTaskTypes::TASK_COMPLEX_DRAG_PED_FROM_CAR:
        pSubTask = new CTaskComplexDragPedFromCar(m_pTargetPed, 0);
        m_RoomToLeaveCarTimer.Set(CTimer::GetTimeInMilliseconds(), ms_iCheckRoomToLeaveCarFreq);
        break;
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_MELEE:
        pSubTask = new CTaskComplexKillPedOnFootMelee(m_pTargetPed);
        m_RoomToLeaveCarTimer.Set(CTimer::GetTimeInMilliseconds(), ms_iCheckRoomToLeaveCarFreq);
        break;
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_ARMED:
        pSubTask = new CTaskComplexKillPedOnFootArmed(m_pTargetPed, m_nDuckingConditions, m_nTimeToDuck,
                                                      m_nPercentageDuckChance, m_nCompetence);
        // the aim-immediately request is passed on once
        ((CTaskComplexKillPedOnFootArmed *)pSubTask)->SetAimImmediate(m_bAimImmediate);
        m_bAimImmediate = false;
        m_RoomToLeaveCarTimer.Set(CTimer::GetTimeInMilliseconds(), ms_iCheckRoomToLeaveCarFreq);
        break;
    case CTaskTypes::TASK_FINISHED:
        AbortIK(pPed);
        pSubTask = NULL;
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        pSubTask = new CTaskSimpleStandStill(0, false, false, 8.0f);
        break;
    case CTaskTypes::TASK_COMPLEX_DESTROY_CAR:
        pSubTask = new CTaskComplexDestroyCar(m_pTargetPed->m_pMyVehicle, 0, 0, 0);
        break;
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED:
        pSubTask = new CTaskSimpleCarDriveTimed(pPed->m_pMyVehicle, 2000);
        break;
    case CTaskTypes::TASK_COMPLEX_SIGNAL_AT_PED:
    {
        if (m_pTargetPed == FindPlayerPed(0))
            pPed->Say(CONTEXT_GLOBAL_PLAYER_WASTED, 0, 1.0f, false, false, false);
        else if (CPedGroups::GetPedsGroup(m_pTargetPed) == NULL ||
                 CPedGroups::GetPedsGroup(m_pTargetPed)->GetGroupMembership()->GetLeader() != FindPlayerPed(0))
            pPed->Say(CONTEXT_GLOBAL_ENEMY_GANG_WASTED, 0, 1.0f, false, false, false);
        int32 time = CGeneral::GetRandomNumberInRange(0, 1500);
        pSubTask = new CTaskComplexSignalAtPed(m_pTargetPed, time, true);
        break;
    }
    case CTaskTypes::TASK_SIMPLE_PAUSE:
    {
        CTaskSimpleStandStill task(0, false, false, 8.0f);
        task.ProcessPed(pPed);
        if (m_bWaitForPlayerToBeSafe && m_bWaitingForPlayerToBeSafe)
            pSubTask = new CTaskSimplePause(10000);
        else
            pSubTask = new CTaskSimplePause(2000);
        break;
    }
    case CTaskTypes::TASK_NONE:
        pSubTask = new CTaskSimpleNone();
        break;
    default:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexKillPedOnFoot::ControlSubTask(CPed *pPed)
{
    int32 newTaskType = CTaskTypes::TASK_NONE;
    CTask *pNewSubTask;
    pPed->m_nPedFlags.bDontAcceptIKLookAts = true;
    if (m_pTargetPed == NULL)
        newTaskType = CTaskTypes::TASK_FINISHED;
    else if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_PAUSE)
    {
        if (m_bWaitForPlayerToBeSafe && m_bWaitingForPlayerToBeSafe && !FindPlayerWanted(-1)->m_EverybodyBackOff)
        {
            CTaskSimplePause *pTaskPause = (CTaskSimplePause *)m_pSubTask;
            pTaskPause->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
        }
        return m_pSubTask;
    }
    else
    {
        if (m_nDuration > 0 && CTimer::GetTimeInMilliseconds() > m_nStartTime + m_nDuration)
        {
            if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                return CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_STILL, pPed);
        }
        else if (m_bNewTarget)
        {
            if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                return CreateFirstSubTask(pPed);
        }
        else
        {
            if (!m_bTargetKilled)
            {
                if (m_pTargetPed->m_nHealth <= 0.0f)
                {
                    if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                    {
                        m_bTargetKilled = true;
                        if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_SIGNAL_AT_PED)
                            return m_pSubTask;
                        if (pPed->GetPedType() == PEDTYPE_COP && !m_pTargetPed->IsPlayer())
                            pPed->Say(CONTEXT_GLOBAL_ARREST_CRIM, 0, 1.0f, false, false, false);
                        if (pPed->m_nPedFlags.bSignalAfterKill)
                            return CreateSubTask(CTaskTypes::TASK_COMPLEX_SIGNAL_AT_PED, pPed);
                        return CreateSubTask(CTaskTypes::TASK_NONE, pPed);
                    }
                }
                else if (m_pTargetPed->IsPlayer() &&
                         (m_pTargetPed->GetPlayerWanted()->m_EverybodyBackOff ||
                          (pPed->GetPedType() == PEDTYPE_COP && ((CCopPed *)pPed)->m_bRoadBlockCop &&
                           FindPlayerWanted(-1)->m_nChanceOnRoadBlock == 0)) &&
                         m_pSubTask->GetTaskType() != CTaskTypes::TASK_SIMPLE_PAUSE)
                {
                    if (m_bWaitForPlayerToBeSafe)
                    {
                        newTaskType = CTaskTypes::TASK_SIMPLE_PAUSE;
                        if (m_pTargetPed->GetPlayerWanted()->m_EverybodyBackOff)
                            m_bWaitingForPlayerToBeSafe = true;
                    }
                    else
                        newTaskType = CTaskTypes::TASK_SIMPLE_PAUSE;
                }
            }
            // the switch only picks a new subtask when the target isn't making everybody back off (that sets a pause)
            if (newTaskType == CTaskTypes::TASK_NONE)
            {
                switch (m_pSubTask->GetTaskType())
                {
                case CTaskTypes::TASK_COMPLEX_DRAG_PED_FROM_CAR:
                    if (m_pTargetPed->m_nPedFlags.bInVehicle && m_pTargetPed->m_pMyVehicle &&
                        (m_pTargetPed->m_pMyVehicle->IsDriver(m_pTargetPed) ||
                         m_pTargetPed->m_pMyVehicle->IsPassenger(m_pTargetPed)))
                    {
                        CVector2D vec2DCarSpeed = CVector2D::ConvertTo2D(m_pTargetPed->m_pMyVehicle->m_vecMoveSpeed);
                        if (vec2DCarSpeed.Magnitude() > 0.1f)
                            newTaskType = CTaskTypes::TASK_COMPLEX_DESTROY_CAR;
                        else if (m_RoomToLeaveCarTimer.IsOutOfTime() && m_pTargetPed->m_pMyVehicle &&
                                 (m_pTargetPed->m_pMyVehicle->IsPassenger(m_pTargetPed) ||
                                  m_pTargetPed->m_pMyVehicle->IsDriver(m_pTargetPed)))
                        {
                            m_bRoomToDragPedOutOfCar = CCarEnterExit::IsRoomForPedToLeaveCar(
                                *m_pTargetPed->m_pMyVehicle,
                                CCarEnterExit::ComputeTargetDoorToExit(*m_pTargetPed->m_pMyVehicle, *m_pTargetPed),
                                NULL);
                            if (!m_bRoomToDragPedOutOfCar)
                            {
                                newTaskType = CTaskTypes::TASK_COMPLEX_DESTROY_CAR;
                            }
                            m_RoomToLeaveCarTimer.Set(CTimer::GetTimeInMilliseconds(), ms_iCheckRoomToLeaveCarFreq);
                        }
                    }
                    break;
                case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_MELEE:
                    ((CTaskComplexKillPedOnFootMelee *)m_pSubTask)->SetShotFiredByPlayerFlag(m_bShotFiredByPlayerFlag);
                    if (!pPed->GetWeapon()->IsTypeMelee())
                        newTaskType = CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_ARMED;
                    else
                    {
                        if (m_pTargetPed->m_nPedFlags.bInVehicle &&
                            (m_pTargetPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_PLANE ||
                             m_pTargetPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_HELI))
                            newTaskType = CTaskTypes::TASK_COMPLEX_DESTROY_CAR;
                        else if (m_pTargetPed->m_nPedFlags.bInVehicle && m_pTargetPed->m_pMyVehicle &&
                                 m_pTargetPed->m_pMyVehicle->GetBaseVehicleType() != VEHICLE_TYPE_BOAT &&
                                 !pPed->m_nPedFlags.bStayInSamePlace &&
                                 m_pTargetPed->m_pMyVehicle->CanPedOpenLocks(pPed))
                        {
                            m_bRoomToDragPedOutOfCar = CCarEnterExit::IsRoomForPedToLeaveCar(
                                *m_pTargetPed->m_pMyVehicle,
                                CCarEnterExit::ComputeTargetDoorToExit(*m_pTargetPed->m_pMyVehicle, *m_pTargetPed),
                                NULL);
                            newTaskType = m_bRoomToDragPedOutOfCar ? CTaskTypes::TASK_COMPLEX_DRAG_PED_FROM_CAR
                                                                   : CTaskTypes::TASK_COMPLEX_DESTROY_CAR;
                        }
                    }
                    break;
                case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_ARMED:
                    ((CTaskComplexKillPedOnFootArmed *)m_pSubTask)->SetShotFiredByPlayerFlag(m_bShotFiredByPlayerFlag);
                    if (pPed->GetWeapon()->IsTypeMelee() && !pPed->IsPlayer())
                        newTaskType = CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_MELEE;
                    else if (pPed->GetWeapon()->GetWeaponAmmoTotal() == 0 && !pPed->IsPlayer())
                    {
                        int i;
                        for (i = 0; i < 13; i++)  // every weapon slot (CPed::m_WeaponSlots)
                        {
                            if (pPed->m_WeaponSlots[i].m_nAmmoTotal > 0)
                            {
                                pPed->SetCurrentWeapon(i);
                                break;
                            }
                        }
                        if (i == 13)
                        {
                            pPed->SetCurrentWeapon(WEAPONTYPE_UNARMED);
                            newTaskType = CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_MELEE;
                        }
                    }
                    if (m_pTargetPed->m_nPedFlags.bInVehicle && m_pTargetPed->m_pMyVehicle &&
                        (m_pTargetPed->m_pMyVehicle->IsDriver(m_pTargetPed) ||
                         m_pTargetPed->m_pMyVehicle->IsPassenger(m_pTargetPed)))
                    {
                        CVector2D vec2DCarSpeed = CVector2D::ConvertTo2D(m_pTargetPed->m_pMyVehicle->m_vecMoveSpeed);
                        if (m_pTargetPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_PLANE ||
                            m_pTargetPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_HELI)
                            newTaskType = CTaskTypes::TASK_COMPLEX_DESTROY_CAR;
                        else
                        {
                            if (m_pTargetPed->m_pMyVehicle->GetBaseVehicleType() != VEHICLE_TYPE_BIKE &&
                                m_pTargetPed->m_pMyVehicle->GetBaseVehicleType() != VEHICLE_TYPE_BOAT &&
                                !pPed->m_nPedFlags.bStayInSamePlace && vec2DCarSpeed.Magnitude() <= 0.1f &&
                                m_pTargetPed->m_pMyVehicle->CanPedOpenLocks(pPed))
                            {
                                m_bRoomToDragPedOutOfCar = CCarEnterExit::IsRoomForPedToLeaveCar(
                                    *m_pTargetPed->m_pMyVehicle,
                                    CCarEnterExit::ComputeTargetDoorToExit(*m_pTargetPed->m_pMyVehicle, *m_pTargetPed),
                                    NULL);
                                newTaskType = m_bRoomToDragPedOutOfCar ? CTaskTypes::TASK_COMPLEX_DRAG_PED_FROM_CAR
                                                                       : CTaskTypes::TASK_COMPLEX_DESTROY_CAR;
                            }
                        }
                    }
                    break;
                case CTaskTypes::TASK_COMPLEX_DESTROY_CAR:
                    if (!m_pTargetPed->m_nPedFlags.bInVehicle)
                        newTaskType = pPed->m_WeaponSlots[pPed->m_nCurrentWeapon].IsTypeMelee()
                                          ? CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_MELEE
                                          : CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_ARMED;
                    else if (m_pTargetPed->m_pMyVehicle &&
                             !CCarEnterExit::IsVehicleHealthy(*m_pTargetPed->m_pMyVehicle))
                        newTaskType = CTaskTypes::TASK_COMPLEX_SIGNAL_AT_PED;
                    else if (!m_pTargetPed->m_nPedFlags.bDontDragMeOutCar)
                    {
                        CVector2D vec2DCarSpeed = CVector2D::ConvertTo2D(m_pTargetPed->m_pMyVehicle->m_vecMoveSpeed);
                        if (m_pTargetPed->m_pMyVehicle->GetVehicleType() != VEHICLE_TYPE_PLANE &&
                            m_pTargetPed->m_pMyVehicle->GetVehicleType() != VEHICLE_TYPE_HELI &&
                            m_pTargetPed->m_pMyVehicle->GetBaseVehicleType() != VEHICLE_TYPE_BIKE &&
                            m_pTargetPed->m_pMyVehicle->GetBaseVehicleType() != VEHICLE_TYPE_BOAT)
                        {
                            if (!pPed->m_nPedFlags.bStayInSamePlace && vec2DCarSpeed.Magnitude() <= 0.1f &&
                                m_pTargetPed->m_pMyVehicle->CanPedOpenLocks(pPed))
                            {
                                if (!m_bRoomToDragPedOutOfCar)
                                {
                                    if (m_RoomToLeaveCarTimer.IsOutOfTime())
                                    {
                                        m_bRoomToDragPedOutOfCar = CCarEnterExit::IsRoomForPedToLeaveCar(
                                            *m_pTargetPed->m_pMyVehicle,
                                            CCarEnterExit::ComputeTargetDoorToExit(*m_pTargetPed->m_pMyVehicle,
                                                                                   *m_pTargetPed),
                                            NULL);
                                        if (m_bRoomToDragPedOutOfCar)
                                        {
                                            newTaskType = CTaskTypes::TASK_COMPLEX_DRAG_PED_FROM_CAR;
                                        }
                                        m_RoomToLeaveCarTimer.Set(CTimer::GetTimeInMilliseconds(),
                                                                  ms_iCheckRoomToLeaveCarFreq);
                                    }
                                }
                                else
                                    newTaskType = CTaskTypes::TASK_COMPLEX_DRAG_PED_FROM_CAR;
                            }
                        }
                    }
                    break;
                }
            }
            SetShotFiredByPlayerFlag(false);
        }
    }
    if (m_pTargetPed && m_pTargetPed->m_pEntityStandingOn && pPed->m_pEntityStandingOn &&
        m_pTargetPed->m_pEntityStandingOn->GetAreaCode() != pPed->m_pEntityStandingOn->GetAreaCode())
    {
        CEventAreaCodes event(m_pTargetPed);
        pPed->GetPedIntelligence()->AddEvent(event, false);
    }
    if (newTaskType != CTaskTypes::TASK_NONE && m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
    {
        pNewSubTask = CreateSubTask(newTaskType, pPed);
        return pNewSubTask;
    }
    if (m_pTargetPed)
        CTaskComplexGangLeader::DoGangAttackSpeech(pPed, m_pTargetPed);
    return m_pSubTask;
}

CTask *CTaskComplexKillPedOnFootMelee::CreateSubTask(int iSubTaskType, CPed *pPed)
{
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_FIGHT_CTRL:
        m_pauseTimer = -1;
        return new CTaskSimpleFightingControl(m_pTargetPed, m_fAttackAngle, m_fAttackRange);
    case CTaskTypes::TASK_SIMPLE_PAUSE:
    {
        {
            CTaskSimpleStandStill task(0, false, false, 8.0f);
            task.ProcessPed(pPed);
        }
        if (m_pauseTimer == -1)
            m_pauseTimer = CTimer::GetTimeInMilliseconds();
        return new CTaskSimplePause(100);
    }
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        m_pauseTimer = -1;
        return new TTaskComplexSeekEntityStandard(m_pTargetPed, 50000, 1000, TTaskComplexSeekEntityStandard::ms_fTargetRadius,
                                                  TTaskComplexSeekEntityStandard::ms_fSlowDownDistance,
                                                  TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange,
                                                  true, true);
    case CTaskTypes::TASK_COMPLEX_SEQUENCE:
    {
        // face the target and shake a fist at it
        m_pauseTimer = -1;
        CTaskComplexSequence *pSequence = new CTaskComplexSequence();
        pSequence->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(
            m_pTargetPed, CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
            CTaskSimpleAchieveHeading::ms_fHeadingTolerance));
        pSequence->AddTask(new CTaskSimpleShakeFist());
        return pSequence;
    }
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        m_pauseTimer = -1;
        return new CTaskSimpleStandStill(2000, false, false, 8.0f);
    case CTaskTypes::TASK_FINISHED:
        m_pauseTimer = -1;
        return NULL;
    }
    return NULL;
}

CTask *CTaskComplexKillPedOnFootMelee::ControlSubTask(CPed *pPed)
{
    CTask *pNewSubtask = m_pSubTask;
    pPed->Say(CONTEXT_GLOBAL_FIGHT, 0, 1.0f, false, false, false);
    if (m_bNewTarget)
        return CreateFirstSubTask(pPed);
    if (m_pTargetPed == NULL || m_pTargetPed->m_nHealth <= 0.0f)
        pNewSubtask = NULL;
    else
    {
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_SIMPLE_FIGHT_CTRL:
            if (m_pTargetPed->m_nPhysicalFlags.bIsInWater)
            {
                if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                    pNewSubtask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEQUENCE, pPed);
            }
            else
            {
                CalculateSearchPositionAndRanges(pPed);
                if ((m_vecTargetPos - pPed->GetPosition()).MagnitudeSqr() > m_fAttackRange * m_fAttackRange &&
                    m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                {
                    if (!pPed->m_nPedFlags.bStayInSamePlace)
                        pNewSubtask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
                    else
                        pNewSubtask = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
                }
            }
            break;
        case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        case CTaskTypes::TASK_SIMPLE_PAUSE:
            if (m_pTargetPed->m_nPhysicalFlags.bIsInWater)
            {
                if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                    pNewSubtask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEQUENCE, pPed);
            }
            else
            {
                CalculateSearchPositionAndRanges(pPed);
                if ((m_vecTargetPos - pPed->GetPosition()).MagnitudeSqr() < m_fArriveRange * m_fArriveRange &&
                    m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                    pNewSubtask = CreateSubTask(CTaskTypes::TASK_SIMPLE_FIGHT_CTRL, pPed);
            }
            break;
        case CTaskTypes::TASK_COMPLEX_SEQUENCE:
        case CTaskTypes::TASK_SIMPLE_STAND_STILL:
            if (!m_pTargetPed->m_nPhysicalFlags.bIsInWater &&
                m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                pNewSubtask = CreateSubTask(CTaskTypes::TASK_SIMPLE_FIGHT_CTRL, pPed);
            break;
        }
    }
    return pNewSubtask;
}

CTask *CTaskComplexDestroyCar::CreateSubTask(int iSubTaskType, CPed *pPed)
{
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        return new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, true, false);
    case CTaskTypes::TASK_COMPLEX_DESTROY_CAR_MELEE:
        return new CTaskComplexDestroyCarMelee(m_pTargetVehicle);
    case CTaskTypes::TASK_COMPLEX_DESTROY_CAR_ARMED:
        return new CTaskComplexDestroyCarArmed(m_pTargetVehicle, m_nDuckingConditions, m_nTimeToDuck,
                                               m_nPercentageDuckChance);
    case CTaskTypes::TASK_FINISHED:
        return NULL;
    }
    return NULL;
}

CTask *CTaskComplexDestroyCar::ControlSubTask(CPed *pPed)
{
    CTask *pNewSubTask;
    if (m_pTargetVehicle == NULL || m_pTargetVehicle->m_nHealth <= 0.0f)
        return NULL;
    int newTaskType = CTaskTypes::TASK_NONE;
    if (m_bNewTarget)
        return CreateFirstSubTask(pPed);
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_DESTROY_CAR_MELEE:
        if (!pPed->GetWeapon()->IsTypeMelee())
            newTaskType = CTaskTypes::TASK_COMPLEX_DESTROY_CAR_ARMED;
        break;
    case CTaskTypes::TASK_COMPLEX_DESTROY_CAR_ARMED:
        if (pPed->GetWeapon()->GetWeaponAmmoTotal() == 0 && !pPed->IsPlayer())
        {
            int i;
            for (i = 0; i < 13; i++)  // every weapon slot (CPed::m_WeaponSlots)
            {
                if (pPed->m_WeaponSlots[i].m_nAmmoTotal > 0)
                {
                    pPed->SetCurrentWeapon(i);
                    break;
                }
            }
            if (i == 13)
            {
                pPed->SetCurrentWeapon(0);
                newTaskType = CTaskTypes::TASK_COMPLEX_DESTROY_CAR_MELEE;
            }
        }
        break;
    }
    if (newTaskType != CTaskTypes::TASK_NONE && m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
    {
        pNewSubTask = CreateSubTask(newTaskType, pPed);
        return pNewSubTask;
    }
    return m_pSubTask;
}

void CTaskComplexDestroyCarMelee::CalculateSearchPositionAndRanges(CPed *pPed)
{
    m_vecTargetPos = m_pTargetVehicle->GetPosition();
    CVector vecToTarget = pPed->GetPosition() - m_vecTargetPos;
    m_fAttackRange = CModelInfo::GetColModel(m_pTargetVehicle->GetModelIndex()).GetBoundRadius() + 0.35f;
    m_fArriveRange = m_fAttackRange;
    m_fAttackAngle = CMaths::ATan2(vecToTarget.x, -vecToTarget.y);
}

CTask *CTaskComplexDestroyCarMelee::CreateSubTask(int iSubTaskType, CPed *pPed)
{
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_FIGHT_CTRL:
        m_pauseTimer = -1;
        return new CTaskSimpleFightingControl(m_pTargetVehicle, m_fAttackAngle, m_fAttackRange);
    case CTaskTypes::TASK_SIMPLE_PAUSE:
    {
        {
            CTaskSimpleStandStill task(0, false, false, 8.0f);
            task.ProcessPed(pPed);
        }
        if (m_pauseTimer == -1)
            m_pauseTimer = CTimer::GetTimeInMilliseconds();
        return new CTaskSimplePause(100);
    }
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        m_pauseTimer = -1;
        return new CTaskComplexGoToPointAndStandStill(PEDMOVE_RUN, m_vecTargetPos, 0.25f, 0.5f, false, false);
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        m_pauseTimer = -1;
        return new TTaskComplexSeekEntityStandard(m_pTargetVehicle, 50000, 1000, TTaskComplexSeekEntityStandard::ms_fTargetRadius,
                                                  TTaskComplexSeekEntityStandard::ms_fSlowDownDistance,
                                                  TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange,
                                                  true, true);
    case CTaskTypes::TASK_FINISHED:
        m_pauseTimer = -1;
        return NULL;
    }
    return NULL;
}

void CTaskComplexDestroyCarArmed::CalculateSearchPositionAndRanges(CPed *pPed)
{
    m_vecAttackerPos = pPed->GetPosition();
    m_vecTargetPos = m_pTargetVehicle->GetPosition();
    m_vecToTarget = m_vecTargetPos - m_vecAttackerPos;
    m_fDistanceToTarget = m_vecToTarget.Magnitude();
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
    m_fAttackRange = pWeaponInfo->GetWeaponRange() * 0.5f;
    m_fArriveRange = MAX(0.8f, m_fAttackRange * 0.9f);
    m_fAttackRange *= 1.1f;
}

CTask *CTaskComplexDestroyCarArmed::CreateSubTask(int iSubTaskType, CPed *pPed)
{
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_GUN_CTRL:
    {
        CWeaponInfo *pWeaponInfo =
            CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
        if (pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_THROW))
            return new CTaskSimpleThrowControl(m_pTargetVehicle, NULL);
        return new CTaskSimpleGunControl(m_pTargetVehicle, NULL, NULL, FTASK_FIRE_RANDOM_BURSTS, 5, 5000);
    }
    case CTaskTypes::TASK_SIMPLE_PAUSE:
        return new CTaskSimplePause(100);
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        return new CTaskComplexGoToPointAndStandStill(PEDMOVE_RUN, m_vecTargetPos,
                                                      CTaskComplexGoToPointAndStandStill::ms_fTargetRadius,
                                                      CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance, false,
                                                      false);
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        return new TTaskComplexSeekEntityStandard(m_pTargetVehicle, 50000, 1000, TTaskComplexSeekEntityStandard::ms_fTargetRadius,
                                                  TTaskComplexSeekEntityStandard::ms_fSlowDownDistance,
                                                  TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange,
                                                  true, true);
    }
    return NULL;
}

CTask *CTaskComplexDestroyCarArmed::ControlSubTask(CPed *pPed)
{
    if (m_pTargetVehicle == NULL)
        return NULL;
    CTask *pNewSubtask = m_pSubTask;
    if (m_bNewTarget)
        return CreateFirstSubTask(pPed);
    if (m_pTargetVehicle->m_nHealth <= 0.0f)
        pNewSubtask = NULL;
    else
    {
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
            CalculateSearchPositionAndRanges(pPed);
            if (m_fDistanceToTarget < m_fDistanceToAttackPoint || m_fDistanceToTarget < m_fAttackRange ||
                pPed->m_nPedFlags.bStayInSamePlace)
            {
                pPed->SetMoveState(PEDMOVE_STILL);
                pNewSubtask = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
            }
            break;
        case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
            CalculateSearchPositionAndRanges(pPed);
            if (m_fDistanceToTarget < m_fAttackRange || pPed->m_nPedFlags.bStayInSamePlace)
            {
                pPed->SetMoveState(PEDMOVE_STILL);
                pNewSubtask = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
            }
            break;
        }
    }
    return pNewSubtask;
}

CTask *CTaskComplexRoadRage::CreateSubTask(const int iSubTaskType, CPed *pPed) const
{
    if (m_pTargetPed == NULL)
        return NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        return new CTaskComplexKillPedOnFoot(m_pTargetPed, -1, CTaskComplexKillPedOnFoot::NO_DUCKING, 0, 0,
                                             CTaskComplexKillPedOnFoot::COMPETENCE_AVERAGE);
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        return new CTaskComplexLeaveCar(pPed->m_pMyVehicle, 0, 0, true, false);
    case CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY:
        return new CTaskComplexTurnToFaceEntityOrCoord(m_pTargetPed, CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                       CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
    case CTaskTypes::TASK_SIMPLE_SHAKE_FIST:
        return new CTaskSimpleShakeFist();
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        if (m_pTargetPed->m_pMyVehicle)
        {
            float inflictorRadius =
                CModelInfo::GetColModel(m_pTargetPed->m_pMyVehicle->GetModelIndex()).GetBoundRadius();
            // Android passes 2.0f twice here; the original reads the template's constants
            return new TTaskComplexSeekEntityStandard(m_pTargetPed->m_pMyVehicle, 20000, 1000, inflictorRadius + 1.0f,
                                                      TTaskComplexSeekEntityStandard::ms_fSlowDownDistance,
                                                      TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange,
                                                      true, true);
        }
        return new CTaskComplexKillPedOnFoot(m_pTargetPed, -1, CTaskComplexKillPedOnFoot::NO_DUCKING, 0, 0,
                                             CTaskComplexKillPedOnFoot::COMPETENCE_AVERAGE);
    case CTaskTypes::TASK_COMPLEX_DESTROY_CAR:
        if (m_pTargetPed->m_pMyVehicle)
            return new CTaskComplexDestroyCar(m_pTargetPed->m_pMyVehicle, 0, 0, 0);
        return new CTaskComplexKillPedOnFoot(m_pTargetPed, -1, CTaskComplexKillPedOnFoot::NO_DUCKING, 0, 0,
                                             CTaskComplexKillPedOnFoot::COMPETENCE_AVERAGE);
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER:
        return new CTaskComplexEnterCarAsDriver(pPed->m_pMyVehicle);
    case CTaskTypes::TASK_FINISHED:
        return NULL;
    }
    return NULL;
}

CTask *CTaskComplexKillAllThreats::CreateNextSubTask(CPed *pPed)
{
    // the original has the stand-still case (CreateFirstSubTask's fallback) and sets NULL in each branch
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        pNextSubTask = NULL;
        break;
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
    {
        CPed *pThreatPed = GetNextThreatPed(*pPed);
        if (pThreatPed)
            pNextSubTask =
                new CTaskComplexKillPedOnFoot(pThreatPed, -1, m_nDuckingConditions, m_nTimeToDuck,
                                              m_nPercentageDuckChance, CTaskComplexKillPedOnFoot::COMPETENCE_AVERAGE);
        else
            pNextSubTask = NULL;
        break;
    }
    }
    return pNextSubTask;
}

CTask *CTaskComplexKillAllThreats::CreateFirstSubTask(CPed *pPed)
{
    CPed *pThreatPed = GetNextThreatPed(*pPed);
    if (pThreatPed)
        return new CTaskComplexKillPedOnFoot(pThreatPed, -1, m_nDuckingConditions, m_nTimeToDuck,
                                             m_nPercentageDuckChance, CTaskComplexKillPedOnFoot::COMPETENCE_AVERAGE);
    return new CTaskSimpleStandStill(0, false, false, 8.0f);
}

CTask *CTaskComplexKillPedGroupOnFoot::CreateNextSubTask(CPed *pPed)
{
    if (m_pCurrentPed)
    {
        m_pCurrentPed->CleanUpOldReference((CEntity **)&m_pCurrentPed);
        m_pCurrentPed = NULL;
    }
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_NONE:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_LOOK_ABOUT:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        // the target died: go for the group's next nearest living member, or look about when none is left
        m_pCurrentPed = ComputeNearestLivingGroupPed(*pPed, false);
        if (m_pCurrentPed == NULL)
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_LOOK_ABOUT, pPed);
        else
        {
            m_pCurrentPed->RegisterReference((CEntity **)&m_pCurrentPed);
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
        }
        break;
    }
    return pNextSubTask;
}

CTask *CTaskComplexKillPedGroupOnFoot::CreateFirstSubTask(CPed *pPed)
{
    if (m_pCurrentPed == NULL)
    {
        m_pCurrentPed = ComputeNearestLivingGroupPed(*pPed, false);
        if (m_pCurrentPed == NULL)
            return CreateSubTask(CTaskTypes::TASK_NONE, pPed);
        m_pCurrentPed->RegisterReference((CEntity **)&m_pCurrentPed);
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
    }
    if (CPedGroups::AreInSameGroup(pPed, m_pCurrentPed))
        return CreateSubTask(CTaskTypes::TASK_NONE, pPed);
    return CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
}

void CTaskSimpleStealthKill::ManageAnim(CPed *pPed)
{
    CAnimBlock *pAnimBlock = CAnimManager::GetAnimBlendAssoc(m_nAnimGroup)->GetAnimBlock();
    if (pAnimBlock == NULL || !pAnimBlock->m_loaded)
    {
        m_nWaitForAnimCounter += CTimer::GetTimeElapsedInMilliseconds();
        if (m_nWaitForAnimCounter > 10000)  // give up after 10 s without the anim block
            m_bIsFinished = true;
        return;
    }
    if (m_bAttacker)
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_nAnimGroup, ANIM_STEALTH_ATTACK, 8.0f);
    else if (!m_bAnimAdded)
        m_pAnim =
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_nAnimGroup, ANIM_STEALTH_HIT_PART1, 8.0f);
    else
    {
        m_pAnim =
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_nAnimGroup, ANIM_STEALTH_HIT_PART2, 8.0f);
        CPedDamageResponseCalculator damageResponseCalculator(
            m_pOtherPed, CPedDamageResponseCalculator::ms_fStealthKillDamage, m_pOtherPed->GetWeapon()->GetWeaponType(),
            PED_SPHERE_CHEST, false);
        CEventDamage event(m_pOtherPed, CTimer::GetTimeInMilliseconds(), m_pOtherPed->GetWeapon()->GetWeaponType(),
                           PED_SPHERE_CHEST, 0, false, pPed->m_nPedFlags.bInVehicle);
        if (event.AffectsPed(pPed))
        {
            damageResponseCalculator.ComputeDamageResponse(pPed, event.GetDamageResponseData(), true);
            event.SetAnimInfo(m_nAnimGroup, ANIM_STEALTH_HIT_PART2, 8.0f, 1.0f);
            event.SetAnimAdded();
            pPed->GetPedIntelligence()->AddEvent(event, false);
        }
    }
    m_pAnim->SetFinishCallback(FinishAnimStealthKillCB, this);
    m_bAnimAdded = true;
}

// TASK_COMPLEX_DESTROY_CAR is its own case after TASK_NONE/TASK_SIMPLE_STAND_STILL: sharing their body lets cl merge
// the target-less TASK_FINISHED call with it and rotates the temporaries through the whole function.
CTask *CTaskComplexKillPedOnFoot::CreateNextSubTask(CPed *pPed)
{
    CTask *p = NULL;
    if (m_pTargetPed == NULL)
        p = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
    else
    {
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED:
            p = CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR, pPed);
            break;
        case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        {
            CPlayerPed *pPlayerPed = NULL;
            if (m_pTargetPed->IsPlayer())
                pPlayerPed = (CPlayerPed *)m_pTargetPed;
            if (pPed->m_nPedFlags.bInVehicle)
            {
                p = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE_TIMED, pPed);
                break;
            }
            float fDistanceToTarget = (m_pTargetPed->GetPosition() - pPed->GetPosition()).Magnitude();
            if (m_pTargetPed &&
                (CCullZones::NoPolice() || (m_pTargetPed->m_pGroundPhysical != NULL) &&
                                               m_pTargetPed->m_pGroundPhysical != pPed->m_pGroundPhysical &&
                                               fDistanceToTarget < 5.0f) &&
                pPlayerPed && pPlayerPed->GetPlayerData()->m_bStoppedMoving &&
                (CPedType::IsGangType(pPed->GetPedType()) || pPed->GetPedType() == PEDTYPE_COP) &&
                pPed->GetCharCreatedBy() != MISSION_CHAR)
            {
                pPed->GiveWeapon(WEAPONTYPE_PISTOL, 1000, true);
                pPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
                pPed->SetMoveState(PEDMOVE_STILL);
            }
            if (pPed->m_WeaponSlots[pPed->m_nCurrentWeapon].IsTypeMelee())
                p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_MELEE, pPed);
            else
                p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_ARMED, pPed);
            break;
        }
        case CTaskTypes::TASK_COMPLEX_DRAG_PED_FROM_CAR:
        {
            if (((CTaskComplexDragPedFromCar *)m_pSubTask)->AchievedDragPedFromCar())
            {
                if (pPed->GetWeapon()->IsTypeMelee())
                    p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_MELEE, pPed);
                else
                    p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_ARMED, pPed);
            }
            else
                p = CreateSubTask(CTaskTypes::TASK_COMPLEX_DESTROY_CAR, pPed);
            break;
        }
        case CTaskTypes::TASK_SIMPLE_PAUSE:
            if (pPed->GetPedType() == PEDTYPE_COP && ((CCopPed *)pPed)->m_bRoadBlockCop)
            {
                if (FindPlayerWanted(-1)->m_nChanceOnRoadBlock <= 0)
                    p = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
                else
                    p = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_ARMED, pPed);
            }
            else if (m_bWaitForPlayerToBeSafe && m_bWaitingForPlayerToBeSafe &&
                     !FindPlayerWanted(-1)->m_EverybodyBackOff)
            {
                m_bWaitingForPlayerToBeSafe = false;
                p = CreateFirstSubTask(pPed);
            }
            else
                p = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        case CTaskTypes::TASK_NONE:
        case CTaskTypes::TASK_SIMPLE_STAND_STILL:
            p = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        case CTaskTypes::TASK_COMPLEX_DESTROY_CAR:
            p = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_MELEE:
        case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_ARMED:
            p = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        case CTaskTypes::TASK_COMPLEX_SIGNAL_AT_PED:
            p = NULL;
            break;
        }
    }
    return p;
}

CTask *CTaskComplexKillPedOnFoot::CreateFirstSubTask(CPed *pPed)
{
    CTask *pFirstSubTask;
    CPlayerPed *pPlayerPed = NULL;
    m_bNewTarget = false;
    m_bRoomToDragPedOutOfCar = true;
    if (m_pTargetPed == NULL)
    {
        AbortIK(pPed);
        return NULL;
    }
    if (m_pTargetPed->m_nHealth <= 0.0f)
        m_bTargetKilled = true;
    float fDistanceToTarget = (m_pTargetPed->GetPosition() - pPed->GetPosition()).Magnitude();
    if (m_pTargetPed->IsPlayer())
        pPlayerPed = (CPlayerPed *)m_pTargetPed;
    if (pPed->m_pMyVehicle && pPed->m_nPedFlags.bInVehicle)
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR, pPed);
    else
    {
        if (pPlayerPed &&
            (CCullZones::NoPolice() || (m_pTargetPed->m_pGroundPhysical != NULL) &&
                                           m_pTargetPed->m_pGroundPhysical != pPed->m_pGroundPhysical &&
                                           fDistanceToTarget < 5.0f) &&
            // the second pPlayerPed test is the original's (Android tests it once): in libGTASA.so's line table this
            // line (TaskAttack.cpp:5354) starts at column 7, the m_bStoppedMoving read spans 21-65 and the `&&` after
            // it is at 67, which leaves exactly `pPlayerPed && ` ahead of the read. cl folds it away, but it keeps
            // CPedType::IsGangType a call (weighted 71 without it, inlT 74)
            pPlayerPed && pPlayerPed->GetPlayerData()->m_bStoppedMoving &&
            (CPedType::IsGangType(pPed->GetPedType()) || pPed->GetPedType() == PEDTYPE_COP) &&
            pPed->GetCharCreatedBy() != MISSION_CHAR)
        {
            pPed->GiveWeapon(WEAPONTYPE_PISTOL, 1000, true);
            pPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
            pPed->SetMoveState(PEDMOVE_STILL);
        }
        if (m_pTargetPed->m_nPedFlags.bInVehicle && m_pTargetPed->m_pMyVehicle &&
            (m_pTargetPed->m_pMyVehicle->IsDriver(m_pTargetPed) ||
             m_pTargetPed->m_pMyVehicle->IsPassenger(m_pTargetPed)))
        {
            CVector2D vec2DCarSpeed = CVector2D::ConvertTo2D(m_pTargetPed->m_pMyVehicle->m_vecMoveSpeed);
            m_bRoomToDragPedOutOfCar = true;
            // shoot the vehicle unless the ped can be dragged out (the room check is stored as it's made)
            if (m_pTargetPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_HELI ||
                m_pTargetPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_PLANE ||
                pPed->m_nPedFlags.bStayInSamePlace || vec2DCarSpeed.Magnitude() > 0.1f ||
                !m_pTargetPed->m_pMyVehicle->CanPedOpenLocks(pPed) ||
                (m_pTargetPed->m_pMyVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE &&
                 !pPed->m_WeaponSlots[pPed->m_nCurrentWeapon].IsTypeMelee()) ||
                m_pTargetPed->m_pMyVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BOAT ||
                (m_bRoomToDragPedOutOfCar = CCarEnterExit::IsRoomForPedToLeaveCar(
                     *m_pTargetPed->m_pMyVehicle,
                     CCarEnterExit::ComputeTargetDoorToExit(*m_pTargetPed->m_pMyVehicle, *m_pTargetPed), NULL)) != true)
                pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_DESTROY_CAR, pPed);
            else if (!m_pTargetPed->m_nPedFlags.bDontDragMeOutCar)
                pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_DRAG_PED_FROM_CAR, pPed);
            else
                pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_DESTROY_CAR, pPed);
        }
        else if (pPed->m_WeaponSlots[pPed->m_nCurrentWeapon].IsTypeMelee())
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_MELEE, pPed);
        else
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT_ARMED, pPed);
    }
    pPed->DropEntityThatThisPedIsHolding(true);
    return pFirstSubTask;
}

CTask *CTaskComplexKillPedOnFootStealth::CreateNextSubTask(CPed *pPed)
{
    if (m_pSubTask &&
        (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_SEQUENCE ||
         m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_INVESTIGATE_DISTURBANCE) &&
        m_iCantSeePedStartTime == -1)
        return CTaskComplexKillPedOnFoot::CreateFirstSubTask(pPed);
    if (m_pTargetPed == NULL || m_pTargetPed->m_nHealth < 1.0f)
        return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
    return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
}

CTask *CTaskComplexKillPedOnFootStealth::CreateFirstSubTask(CPed *pPed)
{
    pPed->Say(CONTEXT_GLOBAL_STEALTH_DEF_SIGHTING, 0, 1.0f, false, false, false);
    return CTaskComplexKillPedOnFoot::CreateFirstSubTask(pPed);
}

CTask *CTaskComplexKillPedOnFootStealth::ControlSubTask(CPed *pPed)
{
    if (m_pTargetPed == NULL)
        return CTaskComplexKillPedOnFoot::ControlSubTask(pPed);
    const bool bLineOfSight = CPedGeometryAnalyser::CanPedTargetPed(*pPed, *m_pTargetPed, true);
    if (m_iCantSeePedStartTime == -1)
    {
        if (bLineOfSight)
        {
            m_iCantSeePedStartTime = -1;
            m_vecLastPositionSeen = m_pTargetPed->GetPosition();
        }
        else
            m_iCantSeePedStartTime = CTimer::GetTimeInMilliseconds();
    }
    else if (bLineOfSight)
    {
        CVector vDiff;
        vDiff.FromSubtract(m_pTargetPed->GetPosition(), pPed->GetPosition());
        vDiff.Normalise();
        const CVector &vForward = pPed->GetMatrix().GetForward();
        const float fDot = DotProduct(vForward, vDiff);
        if (pPed->GetPedIntelligence()->CanSeeEntityWithLights(m_pTargetPed, true) > 0.0f &&
            fDot > CPedAcquaintanceScanner::ms_fThresholdDotProduct)
        {
            m_iCantSeePedStartTime = -1;
            m_vecLastPositionSeen = m_pTargetPed->GetPosition();
        }
    }
    if (m_iCantSeePedStartTime != -1 && (int32)(CTimer::GetTimeInMilliseconds() - m_iCantSeePedStartTime) > 5000)
    {
        pPed->Say(CONTEXT_GLOBAL_STEALTH_NOTHING_THERE, 0, 1.0f, false, false, false);
        if (m_vecLastPositionSeen.z > -9999.9f && m_pSubTask &&
            m_pSubTask->GetTaskType() != CTaskTypes::TASK_COMPLEX_INVESTIGATE_DISTURBANCE &&
            m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
        {
            CTaskComplexInvestigateDisturbance *p =
                new CTaskComplexInvestigateDisturbance(m_vecLastPositionSeen, m_pTargetPed);
            return p;
        }
        if (m_vecLastPositionSeen.z <= -9999.9f && m_pSubTask &&
            m_pSubTask->GetTaskType() != CTaskTypes::TASK_COMPLEX_SEQUENCE &&
            m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
        {
            CTaskComplexSequence *p = new CTaskComplexSequence();
            p->AddTask(new CTaskSimpleStandStill(1000, false, false, 8.0f));
            p->AddTask(new CTaskSimpleRunAnim(pPed->m_motionAnimGroup, ANIM_STD_ROADCROSS, 4.0f, false));
            p->AddTask(new CTaskSimpleScratchHead());
            return p;
        }
    }
    else if (m_iCantSeePedStartTime == -1 && m_pSubTask &&
             (m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_INVESTIGATE_DISTURBANCE ||
              m_pSubTask->GetTaskType() == CTaskTypes::TASK_COMPLEX_SEQUENCE) &&
             m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
        return CTaskComplexKillPedOnFoot::CreateFirstSubTask(pPed);
    return m_pSubTask;
}

CTask *CTaskComplexKillPedOnFootMelee::CreateNextSubTask(CPed *pPed)
{
    if (m_pTargetPed == NULL)
        return NULL;
    CTask *pNewTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_FIGHT_CTRL:
        if (!pPed->m_nPedFlags.bStayInSamePlace)
        {
            CalculateSearchPositionAndRanges(pPed);
            if ((m_vecTargetPos - pPed->GetPosition()).MagnitudeSqr() > m_fArriveRange * m_fArriveRange)
                pNewTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
            else
                pNewTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
        }
        else
            pNewTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_PAUSE:
        CalculateSearchPositionAndRanges(pPed);
        if ((m_vecTargetPos - pPed->GetPosition()).MagnitudeSqr() > m_fArriveRange * m_fArriveRange)
        {
            if (!pPed->m_nPedFlags.bStayInSamePlace)
                pNewTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
            else if (m_pauseTimer != -1 && CTimer::GetTimeInMilliseconds() - m_pauseTimer > 3000)
                pNewTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);  // paused 3 s: finish
            else
                pNewTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
        }
        else
            pNewTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_FIGHT_CTRL, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        pNewTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_FIGHT_CTRL, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_SEQUENCE:
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        if (m_pTargetPed->m_nPhysicalFlags.bIsInWater)
            pNewTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_STAND_STILL, pPed);
        else
            pNewTask = CreateFirstSubTask(pPed);
        break;
    case CTaskTypes::TASK_FINISHED:
        pNewTask = NULL;
        break;
    }
    return pNewTask;
}

CTask *CTaskComplexKillPedOnFootMelee::CreateFirstSubTask(CPed *pPed)
{
    CTask *pFirstSubTask;
    g_InterestingEvents.Add(CInterestingEvents::EFistFight, pPed);
    m_bNewTarget = false;
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), WEAPONSKILL_STD);
    if (m_pTargetPed == NULL)
        return NULL;
    CalculateSearchPositionAndRanges(pPed);
    if ((m_vecTargetPos - pPed->GetPosition()).MagnitudeSqr() > m_fArriveRange * m_fArriveRange)
    {
        if (!pPed->m_nPedFlags.bStayInSamePlace)
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        else
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
    }
    else
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_FIGHT_CTRL, pPed);
    return pFirstSubTask;
}

// Also the only emitter of CTaskSimpleGunControl::IsLineOfSightBlocked's out-of-line copy (61c270). The final test
// written as `if (!bNeedToMoveInCloser) ... else if (...)` is what lets cl thread each case's known flag into its own
// `m_iNeedToMoveInCloserTime = 0` (Android tests the flag the other way round with a nested if). The TASK_FINISHED case
// and the untested cover coordinates (as in CreateFirstSubTask) are as the original has them
CTask *CTaskComplexKillPedOnFootArmed::CreateNextSubTask(CPed *pPed)
{
    if (m_pTargetPed == NULL)
        return NULL;
    CTask *p = NULL;
    bool bPlayerHasRangeWeapon = !m_pTargetPed->GetWeapon()->IsTypeMelee();
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
    float WeaponRange = pWeaponInfo->GetTargetRange();
    float CurrentDist = (m_pTargetPed->GetPosition() - pPed->GetPosition()).Magnitude();
    bool bLOSBlocked = false;
    bool bNeedToMoveInCloser = false;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_SHOOTING:
    case CTaskTypes::TASK_SIMPLE_GUN_CTRL:
    case CTaskTypes::TASK_SIMPLE_THROW_CTRL:
        if (!pPed->m_nPedFlags.bStayInSamePlace)
        {
            float SeekDist;
            if (CurrentDist < 3.0f)
                p = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
            else if (CurrentDist > MIN(WeaponRange * 0.8f, 23.0f))
            {
                if (!pPed->m_nPedFlags.bKindaStayInSamePlace)
                {
                    SeekDist = MIN(WeaponRange * 0.6f, 20.0f);
                    p = new TTaskComplexSeekEntityStandard(m_pTargetPed, 50000, 1000, SeekDist,
                                                       TTaskComplexSeekEntityStandard::ms_fSlowDownDistance,
                                                       TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange,
                                                       true, true);
                }
            }
            else
            {
                if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_GUN_CTRL &&
                    ((CTaskSimpleGunControl *)m_pSubTask)->IsLineOfSightBlocked() &&
                    !pPed->m_nPedFlags.bStayInSamePlace && !pPed->m_nPedFlags.bKindaStayInSamePlace)
                {
                    pPed->Say(CONTEXT_GLOBAL_MOVE_IN, 0, 1.0f, false, false, false);
                    p = new TTaskComplexSeekEntityStandard(m_pTargetPed, 50000, 1000, 2.0f, TTaskComplexSeekEntityStandard::ms_fSlowDownDistance, TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange, true, true);
                }
                else if (bPlayerHasRangeWeapon)
                {
                    if (pPed->m_pCoverPoint && CCover::DoesCoverPointStillProvideCover(
                                                   pPed->m_pCoverPoint, m_pTargetPed->GetPosition()))
                    {
                        CVector CoverCoors;
                        if (CCover::FindCoordinatesCoverPoint(pPed->m_pCoverPoint, pPed, m_pTargetPed->GetPosition(),
                                                              CoverCoors))
                        {
                            if ((pPed->GetPosition() - CoverCoors).Magnitude2D() < 0.75f)
                            {
                                if (pPed->m_pCoverPoint->m_Usage == CCoverPoint::COVUSE_LOWCOVER)
                                {
                                    if (CurrentDist < 12.0f && !pPed->m_nPedFlags.bNotAllowedToDuck)
                                    {
                                        if ((CGeneral::GetRandomNumber() & 3) == 0 &&
                                            pPed->GetPedIntelligence()->GetTaskSecondaryDuck() == NULL)
                                        {
                                            pPed->Say(CONTEXT_GLOBAL_DUCK, 0, 1.0f, false, false, false);
                                            p = new CTaskSimpleDuck(DUCK_STANDALONE, 2500, -1);
                                        }
                                    }
                                }
                                else if ((CGeneral::GetRandomNumber() & 1) == 0)
                                {
                                    if (!pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_THROW))
                                    {
                                        p = new CTaskSimpleGunControl(m_pTargetPed, NULL, NULL,
                                                                      FTASK_FIRE_RANDOM_BURSTS, 5, -1);
                                        ((CTaskSimpleGunControl *)p)->SetAimImmediate(m_bAimImmediate);
                                        m_bAimImmediate = false;
                                        m_nShootTimer = CTimer::GetTimeInMilliseconds() + 5000;
                                        m_nLastAttackTime = CTimer::GetTimeInMilliseconds();
                                        m_nStrafeTimer = CTimer::GetTimeInMilliseconds() + 2500;
                                        m_StrafeDirection = STRAFEDIR_RIGHT;
                                        m_bStrafeBack = true;
                                        if (pPed->m_pCoverPoint->m_Usage == CCoverPoint::COVUSE_WALLTOLEFT)
                                            m_StrafeDirection = STRAFEDIR_LEFT;
                                        pPed->GetPedIntelligence()->ClearTaskDuckSecondary();
                                    }
                                }
                            }
                            if (p == NULL)
                                pPed->ReleaseCoverPoint();
                        }
                    }
                }
                if (p == NULL && m_nCompetence > CTaskComplexKillPedOnFoot::COMPETENCE_CRAP && CurrentDist > 6.0f &&
                    bPlayerHasRangeWeapon)
                {
                    if (CGeneral::GetRandomNumber() & 1)
                    {
                        pPed->ReleaseCoverPoint();
                        pPed->m_pCoverPoint = CCover::FindAndReserveCoverPoint(
                            pPed, m_pTargetPed->GetPosition(),
                            m_nCompetence == CTaskComplexKillPedOnFoot::COMPETENCE_GOOD);
                        if (pPed->m_pCoverPoint)
                        {
                            CVector CoverCoors;
                            // unlike Android, the original doesn't test whether the cover point gave coordinates
                            CCover::FindCoordinatesCoverPoint(pPed->m_pCoverPoint, pPed, m_pTargetPed->GetPosition(),
                                                              CoverCoors);
                            CoverCoors.z += 1.0f;
                            if ((CoverCoors - m_pTargetPed->GetPosition()).Magnitude2D() < WeaponRange * 0.75f &&
                                CWorld::GetIsLineOfSightClear(CoverCoors, pPed->GetPosition(), true, true, false, false,
                                                              false, false, false))
                            {
                                if (CPedGroups::GetPedsGroup(pPed))
                                    pPed->Say(CONTEXT_GLOBAL_COVER_ME, 0, 1.0f, false, false, false);
                                pPed->GetPedIntelligence()->SetTaskDuckSecondary(6000);
                                p = new CTaskSimpleGoToPoint(PEDMOVE_RUN, CoverCoors, 0.5f, true, false);
                            }
                            else
                                pPed->ReleaseCoverPoint();
                        }
                    }
                }
                if (p == NULL)
                {
                    if (CurrentDist > 10.0f)
                    {
                        switch (CGeneral::GetRandomNumber() & 3)
                        {
                        case 0:
                            if (!pPed->m_nPedFlags.bKindaStayInSamePlace)
                            {
                                SeekDist = CurrentDist - 4.0f;
                                pPed->Say(CONTEXT_GLOBAL_MOVE_IN, 0, 1.0f, false, false, false);
                                p = new TTaskComplexSeekEntityStandard(
                                    m_pTargetPed, 50000, 1000, SeekDist, TTaskComplexSeekEntityStandard::ms_fSlowDownDistance, TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange, true, true);
                            }
                            break;
                        case 1:
                            if (!pPed->m_nPedFlags.bKindaStayInSamePlace)
                            {
                                m_StrafeDirection = STRAFEDIR_FORWARD;
                                m_nStrafeTimer = CTimer::GetTimeInMilliseconds() + 2000;
                                m_bStrafeBack = false;
                            }
                            break;
                        }
                    }
                    if (CurrentDist > 5.0f && (CGeneral::GetRandomNumber() & 3) == 0)
                    {
                        m_StrafeDirection = STRAFEDIR_LEFT;
                        if (CGeneral::GetRandomNumber() & 1)
                            m_StrafeDirection = STRAFEDIR_RIGHT;
                        CVector VecStart = pPed->GetPosition();
                        CVector VecEnd = pPed->GetMatrix().GetRight() * 2.5f;
                        if (m_StrafeDirection == STRAFEDIR_RIGHT)
                        {
                            VecEnd = VecStart + VecEnd;
                            if (!CWorld::GetIsLineOfSightClear(VecStart, VecEnd, true, true, false, true, false, false,
                                                               false))
                                m_StrafeDirection = STRAFEDIR_LEFT;
                        }
                        else
                        {
                            VecEnd = VecStart - VecEnd;
                            if (!CWorld::GetIsLineOfSightClear(VecStart, VecEnd, true, true, false, true, false, false,
                                                               false))
                                m_StrafeDirection = STRAFEDIR_RIGHT;
                        }
                        m_nStrafeTimer = CTimer::GetTimeInMilliseconds() + 2000;
                        m_bStrafeBack = false;
                    }
                    if (p == NULL)
                    {
                        if (LineOfSightClearForAttack(pPed))
                            p = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
                        else if ((CGeneral::GetRandomNumber() & 3) == 0)
                        {
                            m_StrafeDirection = CGeneral::GetRandomNumber() < RAND_MAX / 2;  // GetRandomTrueFalse, which cl calls here: STRAFEDIR_LEFT or _RIGHT
                            m_nStrafeTimer = CTimer::GetTimeInMilliseconds() + 2000;
                            m_bStrafeBack = false;
                        }
                    }
                }
            }
        }
        if (p == NULL)
        {
            p = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
            m_nLastAttackTime = CTimer::GetTimeInMilliseconds();
        }
        if ((CGeneral::GetRandomNumber() & 1) && m_nCompetence > CTaskComplexKillPedOnFoot::COMPETENCE_CRAP &&
            !pPed->m_nPedFlags.bNotAllowedToDuck &&
            !(pPed->m_pCoverPoint && (pPed->m_pCoverPoint->m_Usage == CCoverPoint::COVUSE_WALLTOLEFT ||
                                      pPed->m_pCoverPoint->m_Usage == CCoverPoint::COVUSE_WALLTORIGHT)))
            pPed->GetPedIntelligence()->SetTaskDuckSecondary(6000);
        break;
    case CTaskTypes::TASK_SIMPLE_PAUSE:
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        if (!pPed->m_nPedFlags.bStayInSamePlace && !pPed->m_nPedFlags.bKindaStayInSamePlace)
        {
            pPed->Say(CONTEXT_GLOBAL_MOVE_IN, 0, 1.0f, false, false, false);
            p = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
            bNeedToMoveInCloser = true;
        }
        else
        {
            CWeaponInfo *pWeaponInfo =
                CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
            CVector vecToTarget = m_pTargetPed->GetPosition() - pPed->GetPosition();
            if (vecToTarget.MagnitudeSqr() < pWeaponInfo->GetTargetRange() * pWeaponInfo->GetTargetRange() &&
                LineOfSightClearForAttack(pPed))
                p = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
            else
                p = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
        }
        break;
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        if (LineOfSightClearForAttack(pPed))
            p = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
        else
        {
            p = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
            bNeedToMoveInCloser = true;
        }
        break;
    case CTaskTypes::TASK_SIMPLE_DUCK:
        if (LineOfSightClearForAttack(pPed))
            p = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
        else
            p = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
        pPed->m_nPedFlags.bIsDucking = false;
        break;
    case CTaskTypes::TASK_SIMPLE_GO_TO_POINT:
        if (LineOfSightClearForAttack(pPed))
            p = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
        else
            p = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
        break;
    // not in Android: the original's compare tree has a TASK_FINISHED case above TASK_SIMPLE_THROW_CTRL
    case CTaskTypes::TASK_FINISHED:
        p = NULL;
        break;
    }
    if (!bNeedToMoveInCloser)
        m_iNeedToMoveInCloserTime = 0;
    else if (m_iNeedToMoveInCloserTime == 0)
        m_iNeedToMoveInCloserTime = CTimer::GetTimeInMilliseconds();
    return p;
}

CTask *CTaskComplexKillPedOnFootArmed::CreateFirstSubTask(CPed *pPed)
{
    CTask *pFirstSubTask = NULL;
    m_bNewTarget = false;
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
    if (m_pTargetPed == NULL)
        return pFirstSubTask;
    CVector vecToTarget = m_pTargetPed->GetPosition() - pPed->GetPosition();
    float CurrentDist = vecToTarget.Magnitude();
    bool bPlayerHasRangeWeapon = !m_pTargetPed->GetWeapon()->IsTypeMelee();
    if (!pPed->m_nPedFlags.bStayInSamePlace && (CGeneral::GetRandomNumber() & 1) &&
        m_nCompetence > CTaskComplexKillPedOnFoot::COMPETENCE_CRAP &&
        (CurrentDist > 30.0f || (CurrentDist > 6.0f && bPlayerHasRangeWeapon)))
    {
        pPed->ReleaseCoverPoint();
        pPed->m_pCoverPoint = CCover::FindAndReserveCoverPoint(pPed, m_pTargetPed->GetPosition(), false);
        if (pPed->m_pCoverPoint)
        {
            // unlike Android, the original doesn't test whether the cover point gave coordinates
            CVector CoverCoors;
            CCover::FindCoordinatesCoverPoint(pPed->m_pCoverPoint, pPed, m_pTargetPed->GetPosition(), CoverCoors);
            CoverCoors.z += 1.0f;
            if (CWorld::GetIsLineOfSightClear(CoverCoors, pPed->GetPosition(), true, true, false, false, false, false,
                                              false))
            {
                pPed->GetPedIntelligence()->SetTaskDuckSecondary(6000);
                pFirstSubTask = new CTaskSimpleGoToPoint(PEDMOVE_RUN, CoverCoors, 0.5f, true, false);
            }
            else
                pPed->ReleaseCoverPoint();
        }
    }
    if (pFirstSubTask)
        return pFirstSubTask;
    if (!(vecToTarget.MagnitudeSqr() > pWeaponInfo->GetTargetRange() * pWeaponInfo->GetTargetRange() * 0.25f) &&
        LineOfSightClearForAttack(pPed))
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
    else if (pPed->m_nPedFlags.bStayInSamePlace || pPed->m_nPedFlags.bKindaStayInSamePlace)
    {
        if (!LineOfSightClearForAttack(pPed) && !pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_THROW))
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
        else
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
    }
    else
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
    return pFirstSubTask;
}

// Where it differs from Android's text: `pNewSubtask = NULL` for a missing or dead target with the rest in the else (the
// original stores 0 in pNewSubtask's slot and falls into the shared return), the seek case's three creations as an
// else-if chain that each assign pNewSubtask (one test for all three puts the creation after the group's Say; Android's
// three `return CreateSubTask(...)` have no store to pNewSubtask), and the zero vector stored again for a target in
// the water (the original has both pairs of stores).
// The gun-control case calls ChangeFiringTask(FTASK_END) from two ifs, the three range tests and then the line of
// sight, where Android has one `||` (#2217). The original's line table (libGTASA.so) has the three range tests on
// consecutive lines (TaskAttack.cpp:7396-7398), LineOfSightClearForAttack four lines on (7402) and the inlined call two
// after that (7404), and the call's `this` load at line 0, which r15c clang gives a load merged from two calls on
// different lines and not one call's: so two calls, split 3+1. Here the original keeps a zero in ebx from the duck
// task's test to the inlined `m_nNextAttackTime = 0`, which one call doesn't give (the store is then the constant's
// only counted reference, weight 0 in the allocator's log), and cross-jumping merges the two copies into one.
CTask *CTaskComplexKillPedOnFootArmed::ControlSubTask(CPed *pPed)
{
    CTask *pNewSubtask = m_pSubTask;
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
    if (m_bNewTarget)
        return CreateFirstSubTask(pPed);
    if (m_pTargetPed == NULL || m_pTargetPed->m_nHealth <= 0.0f)
        pNewSubtask = NULL;
    else
    {
        if ((m_nDuckingConditions & CTaskComplexKillPedOnFoot::DUCK_RANDOMLY) &&
            CTimer::GetTimeInMilliseconds() > m_nDuckTimer + m_nTimeToDuck + 2000 && !pPed->m_nPedFlags.bIsDucking)
        {
            if ((m_pTargetPed->GetPosition() - pPed->GetPosition()).MagnitudeSqr() < 400.0f &&
                CGeneral::GetRandomNumberInRange(0, 100) < m_nPercentageDuckChance)
                pPed->GetPedIntelligence()->SetTaskDuckSecondary(m_nTimeToDuck);
            m_nDuckTimer = CTimer::GetTimeInMilliseconds();
        }
        else if ((m_nDuckingConditions & CTaskComplexKillPedOnFoot::DUCK_WHEN_PLAYER_SHOOTING) && m_bShotFiredByPlayerFlag)
        {
            if (CGeneral::GetRandomNumberInRange(0, 100) < m_nPercentageDuckChance)
            {
                if (pPed->GetPedIntelligence()->GetTaskDuck(true))
                    pPed->GetPedIntelligence()->GetTaskDuck(true)->SetDuckTimer(m_nTimeToDuck);
                else
                    pPed->GetPedIntelligence()->SetTaskDuckSecondary(m_nTimeToDuck);
            }
        }
        CTaskSimpleDuck *pDuckTask = pPed->GetPedIntelligence()->GetTaskDuck(true);
        if (pDuckTask)
            pDuckTask->PassiveControlDuck();
        if (pNewSubtask == m_pSubTask)
        {
            switch (m_pSubTask->GetTaskType())
            {
            case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
            {
                bool bStopAndAttack = false;
                if (!pPed->m_nPedFlags.bStayInSamePlace &&
                    (m_pTargetPed->GetPosition() - pPed->GetPosition()).Magnitude() < pWeaponInfo->GetTargetRange() * 0.5f)
                {
                    if (DotProduct(m_pTargetPed->m_vecMoveSpeed, pPed->GetMatrix().GetForward()) < 0.0f)
                        bStopAndAttack = true;
                    else if (CTimer::GetTimeInMilliseconds() - m_nLastAttackTime > 2000)
                        bStopAndAttack = true;
                }
                if (IsPedInLeaderFiringLine(pPed))
                    pNewSubtask = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
                else if ((bStopAndAttack || pPed->m_nPedFlags.bStayInSamePlace) && LineOfSightClearForAttack(pPed))
                    pNewSubtask = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
                else if (m_pTargetPed->m_nPhysicalFlags.bIsInWater && LineOfSightClearForAttack(pPed))
                    pNewSubtask = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
                else if (CPedGroups::GetPedsGroup(pPed))
                    pPed->Say(CONTEXT_GLOBAL_COVER_ME, 0, 1.0f, false, false, false);
                break;
            }
            case CTaskTypes::TASK_SIMPLE_GUN_CTRL:
            {
                float fRange2Target = (m_pTargetPed->GetPosition() - pPed->GetPosition()).Magnitude();
                if (fRange2Target > pWeaponInfo->GetTargetRange() ||
                    (fRange2Target > pWeaponInfo->GetTargetRange() * 0.5f && !pPed->m_nPedFlags.bStayInSamePlace &&
                     CTimer::GetTimeInMilliseconds() > m_nLastAttackTime + 2500) ||
                    (fRange2Target > 4.0f && !pPed->m_nPedFlags.bStayInSamePlace &&
                     CTimer::GetTimeInMilliseconds() > m_nShootTimer))
                    ((CTaskSimpleGunControl *)m_pSubTask)->ChangeFiringTask(FTASK_END, NULL, NULL, NULL);
                else if (!LineOfSightClearForAttack(pPed))
                    ((CTaskSimpleGunControl *)m_pSubTask)->ChangeFiringTask(FTASK_END, NULL, NULL, NULL);
                CTaskSimpleUseGun *pGunTask = pPed->GetPedIntelligence()->GetTaskUseGun();
                if (pGunTask)
                {
                    if (CPedGroups::GetPedsGroup(pPed))
                        pPed->Say(CONTEXT_GLOBAL_SURROUNDED, 0, 1.0f, false, false, false);
                    CVector2D MoveDir(0.0f, 0.0f);
                    if (m_pTargetPed->m_nPhysicalFlags.bIsInWater)
                        MoveDir = CVector2D(0.0f, 0.0f);
                    else
                    {
                        if (CTimer::GetTimeInMilliseconds() < m_nStrafeTimer && !pPed->m_nPedFlags.bStayInSamePlace)
                        {
                            switch (m_StrafeDirection)
                            {
                            case STRAFEDIR_LEFT:
                                MoveDir = CVector2D(-1.0f, 0.0f);
                                break;
                            case STRAFEDIR_RIGHT:
                                MoveDir = CVector2D(1.0f, 0.0f);
                                break;
                            case STRAFEDIR_FORWARD:
                                MoveDir = CVector2D(0.0f, -1.0f);
                                break;
                            case STRAFEDIR_BACK:
                                MoveDir = CVector2D(0.0f, 1.0f);
                                break;
                            }
                        }
                        else if (fRange2Target < 4.0f && !pPed->m_nPedFlags.bStayInSamePlace)
                            MoveDir = CVector2D(0.0f, 1.0f);
                        else if (m_bStrafeBack)
                        {
                            switch (m_StrafeDirection)
                            {
                            case STRAFEDIR_LEFT:
                                m_StrafeDirection = STRAFEDIR_RIGHT;
                                break;
                            case STRAFEDIR_RIGHT:
                                m_StrafeDirection = STRAFEDIR_LEFT;
                                break;
                            case STRAFEDIR_FORWARD:
                                m_StrafeDirection = STRAFEDIR_BACK;
                                break;
                            case STRAFEDIR_BACK:
                                m_StrafeDirection = STRAFEDIR_FORWARD;
                                break;
                            }
                            m_bStrafeBack = false;
                            m_nStrafeTimer = CTimer::GetTimeInMilliseconds() + 2500;
                        }
                    }
                    if (pDuckTask)
                    {
                        if (m_StrafeDirection == STRAFEDIR_LEFT || m_StrafeDirection == STRAFEDIR_RIGHT)
                        {
                            if (CTimer::GetTimeInMilliseconds() > m_nTimeOfLastRoll + 3000)
                            {
                                pDuckTask->ControlDuckMove(MoveDir);
                                m_nTimeOfLastRoll = CTimer::GetTimeInMilliseconds();
                            }
                            else
                                pDuckTask->ControlDuckMove(CVector2D(0.0f, 0.0f));
                        }
                        else
                            pDuckTask->ControlDuckMove(MoveDir);
                    }
                    else
                        pGunTask->ControlGunMove(&MoveDir);
                }
                break;
            }
            }
        }
    }
    return pNewSubtask;
}

CTask *CTaskComplexKillPedOnFootArmed::CreateSubTask(int iSubTaskType, CPed *pPed)
{
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
    CTask *pSubTask;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_GUN_CTRL:
        if (pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_THROW))
            pSubTask = new CTaskSimpleThrowControl(m_pTargetPed, NULL);
        else
        {
            uint8 nTask = FTASK_FIRE_RANDOM_BURSTS;
            if (!LineOfSightClearForAttack(pPed))
                nTask = FTASK_AIM;
            pSubTask = new CTaskSimpleGunControl(m_pTargetPed, NULL, NULL, nTask, 5, -1);
            ((CTaskSimpleGunControl *)pSubTask)->SetAimImmediate(m_bAimImmediate);
            m_bAimImmediate = false;
            m_nShootTimer = CTimer::GetTimeInMilliseconds() + CGeneral::GetRandomNumberInRange(4000, 8000);
            if (CPedGroups::GetPedsGroup(pPed))
                pPed->Say(CONTEXT_GLOBAL_SURROUNDED, 0, 1.0f, false, false, false);
        }
        m_nLastAttackTime = CTimer::GetTimeInMilliseconds();
        m_nLosBlockedTime = 0;
        break;
    case CTaskTypes::TASK_SIMPLE_STAND_STILL:
        pSubTask = new CTaskSimpleStandStill(CTaskSimpleStandStill::ms_iStandStillTime, false, false, 8.0f);
        break;
    case CTaskTypes::TASK_SIMPLE_PAUSE:
    {
        {
            CTaskSimpleStandStill taskStandStill(0, false, false, 8.0f);
            taskStandStill.ProcessPed(pPed);
        }
        pSubTask = new CTaskSimplePause(100);
        break;
    }
    case CTaskTypes::TASK_SIMPLE_DUCK:
        pSubTask = new CTaskSimpleDuck(DUCK_STANDALONE, m_nTimeToDuck, -1);
        break;
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
    {
        const float fMaxRadius = 6.0f;
        const float fMinRadius = 1.0f;
        const float fMinTime = 3000.0f;
        const float fMaxTime = 8000.0f;
        float fTimeLapsed = 0.0f;
        if (m_iNeedToMoveInCloserTime)
            fTimeLapsed = CTimer::GetTimeInMilliseconds() - m_iNeedToMoveInCloserTime;
        float fRadius;
        if (fTimeLapsed < fMinTime)
            pSubTask = new TTaskComplexSeekEntityStandard(m_pTargetPed, 50000, 1000, fMaxRadius,
                                                          TTaskComplexSeekEntityStandard::ms_fSlowDownDistance,
                                                          TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange,
                                                          true, true);
        else if (fTimeLapsed > fMaxTime)
        {
            CVector vDir;
            vDir.FromSubtract(m_pTargetPed->GetPosition(), pPed->GetPosition());
            vDir.z = 0.0f;
            vDir.Normalise();
            CVector vNorm(-vDir.y, vDir.x, 0.0f);
            vNorm *= 1.5f;
            CVector v1;
            v1.FromAdd(m_pTargetPed->GetPosition(), vNorm);
            CVector v2;
            v2.FromSubtract(m_pTargetPed->GetPosition(), vNorm);
            if (CWorld::GetIsLineOfSightClear(m_pTargetPed->GetPosition(), v1, true, true, false, false, true, false,
                                              false))
                pSubTask = new CTaskComplexGoToPointAndStandStill(
                    PEDMOVE_RUN, v1, CTaskComplexGoToPointAndStandStill::ms_fTargetRadius,
                    CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance, false, false);
            else if (CWorld::GetIsLineOfSightClear(m_pTargetPed->GetPosition(), v2, true, true, false, false, true,
                                                   false, false))
                pSubTask = new CTaskComplexGoToPointAndStandStill(
                    PEDMOVE_RUN, v2, CTaskComplexGoToPointAndStandStill::ms_fTargetRadius,
                    CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance, false, false);
            else
                pSubTask = new TTaskComplexSeekEntityStandard(
                    m_pTargetPed, 50000, 1000, fMinRadius, TTaskComplexSeekEntityStandard::ms_fSlowDownDistance,
                    TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange, true, true);
        }
        else
        {
            fRadius = fMaxRadius + (fMinRadius - fMaxRadius) * (fTimeLapsed - fMinTime) / (fMaxTime - fMinTime);
            pSubTask = new TTaskComplexSeekEntityStandard(m_pTargetPed, 50000, 1000, fRadius,
                                                          TTaskComplexSeekEntityStandard::ms_fSlowDownDistance,
                                                          TTaskComplexSeekEntityStandard::ms_fFollowNodeThresholdHeightChange,
                                                          true, true);
        }
        if (m_pTargetPed && m_pTargetPed->IsPlayer())
        {
            if (pPed->GetPedType() == PEDTYPE_COP)
            {
                if (FindPlayerWanted(-1)->m_nCopsInPursuit > 1)
                {
                    if (pPed->Say(CONTEXT_GLOBAL_CHASE_FOOT, 0, 1.0f, false, false, false) >= 0)
                        m_pTargetPed->Say(CONTEXT_GLOBAL_CHASED, 3500, 1.0f, false, false, false);
                }
                else
                {
                    if (pPed->Say(CONTEXT_GLOBAL_SOLO, 0, 1.0f, false, false, false) >= 0)
                        m_pTargetPed->Say(CONTEXT_GLOBAL_CHASED, 3500, 1.0f, false, false, false);
                }
            }
            else if (CPedGroups::GetPedsGroup(pPed))
                pPed->Say(CONTEXT_GLOBAL_CHASE_FOOT, 0, 1.0f, false, false, false);
        }
        break;
    }
    // not in Android: the original splits its compare tree at TASK_COMPLEX_SEEK_ENTITY (cmp, jg, je), which a sixth
    // case above it with the default's body gives
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    default:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

bool CTaskSimpleGangDriveBy::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (pEvent && pEvent->GetEventType() == CEventTypes::EVENT_DAMAGE &&
            (!((const CEventDamage *)pEvent)->HasKilledPed() || !((const CEventDamage *)pEvent)->m_bWitnessedFirstHand))
            return false;
        m_nNextCommand = GCOMMAND_END_NOW;
        if (ManageAnim(pPed))
        {
            m_nLastCommand = m_nNextCommand;
            if (iPriority == ABORT_PRIORITY_IMMEDIATE)
                m_pAnim->SetBlendDelta(-1000.0f);
            else if (!m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING))
                m_pAnim->SetFlag(ABA_FLAG_ISPLAYING);
        }
        if (pPed->GetPlayerData())
            pPed->GetPlayerData()->m_bFreeAiming = true;
        if (pPed->IsPlayer())
            ((CPlayerPed *)pPed)->GetPlayerInfoForThisPlayerPed()->bCanDoDriveBy = true;
        if (m_pAnim)
        {
            if (!m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING) &&
                (m_pAnim->GetBlendDelta() > 0.0f ||
                 (m_pAnim->GetBlendAmount() > 0.0f && m_pAnim->GetBlendDelta() >= 0.0f)))
                m_pAnim->SetBlendDelta(-8.0f);
            m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        m_bIsFinished = true;
        return true;
    }
    m_nNextCommand = GCOMMAND_END_LEISURE;
    return false;
}

bool CTaskSimpleGangDriveBy::ProcessPed(CPed *pPed)
{
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
    if (pWeaponInfo && pWeaponInfo->GetWeaponFireType() != FIRETYPE_INSTANT_HIT)
        return true;
    if (pPed->m_pMyVehicle && !pPed->m_pMyVehicle->CanPedLeanOut(pPed))
        return true;
    if (m_bIsFinished)
        return true;
    if (m_nLOSCheckTime == 0)
        m_nLOSCheckTime = CTimer::GetTimeInMilliseconds() + CGeneral::GetRandomNumberInRange(0, 1000);
    if (m_pWeaponInfo == NULL)
        m_pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
    if (!pPed->m_nPedFlags.bInVehicle || !pPed->m_pMyVehicle || pPed->m_nHealth < 1.0f)
    {
        MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
        return true;
    }
    if (!pPed->IsPlayer())
        pPed->m_nPedFlags.bTestForShotInVehicle = true;
    if (m_nRequiredAnimGroup == ANIM_STD_PED)
    {
        if (pPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_QUADBIKE)
        {
            m_nRequiredAnimGroup = ANIM_QUAD_DRIVEBY;
            m_bSeatRHS = false;
        }
        else if (pPed->m_pMyVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
        {
            if (((CBike *)pPed->m_pMyVehicle)->RideAnimData.m_animGroup == ANIM_BIKE_PED &&
                pPed->m_pMyVehicle->pDriver == pPed)
                m_nRequiredAnimGroup = ANIM_COP_DRIVEBY;
            else
                m_nRequiredAnimGroup = ANIM_BIKE_DRIVEBY;
            m_bSeatRHS = false;
        }
        else
        {
            if (pPed->m_pMyVehicle->GetVehicleType() == VEHICLE_TYPE_CAR)
            {
                uint8 nDoor = 0;
                if (pPed == pPed->m_pMyVehicle->pPassengers[0])
                {
                    nDoor = CAR_DOOR_RF;
                    m_bSeatRHS = true;
                }
                else if (pPed == pPed->m_pMyVehicle->pPassengers[1])
                {
                    nDoor = CAR_DOOR_LR;
                    m_bSeatRHS = false;
                }
                else if (pPed == pPed->m_pMyVehicle->pPassengers[2])
                {
                    nDoor = CAR_DOOR_RR;
                    m_bSeatRHS = true;
                }
                if (nDoor != CAR_NULL)
                    pPed->m_pMyVehicle->SetWindowOpenFlag(nDoor);
            }
            m_nRequiredAnimGroup = ANIM_GANG_DRIVEBY;
        }
        if (!pPed->IsPlayer() && pPed->m_pWeaponClump == NULL)
            pPed->AddWeaponModel(
                CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), WEAPONSKILL_STD)->GetModelId());
    }
    if (pPed->IsPlayer())
        PlayerTarget(pPed);
    else
        LookForTarget(pPed);
    if (m_nRequiredAnimGroup == ANIM_COP_DRIVEBY && pPed->m_pMyVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
        ((CBike *)pPed->m_pMyVehicle)->m_nFixLeftHand = true;
    if (ManageAnim(pPed))
    {
        if (m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING) && m_pAnim->GetCurrentTime() > ANIM_LOOP_FIRE &&
            m_pAnim->GetCurrentTime() - m_pAnim->GetTimeStep() <= ANIM_LOOP_FIRE &&
            (m_nLastCommand == GCOMMAND_FIRE || m_nLastCommand == GCOMMAND_FIREBURST))
            FireGun(pPed);
        if (!m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING) && m_nAttackTimer <= 0 &&
            (m_nNextCommand == GCOMMAND_FIRE || m_nNextCommand == GCOMMAND_FIREBURST) &&
            (m_pAnim->GetCurrentTime() < m_pAnim->GetTotalTime() || m_pAnim->GetBlendDelta() >= 0.0f))
        {
            m_pAnim->SetFlag(ABA_FLAG_ISPLAYING);
            m_nBurstShots = CGeneral::GetRandomNumberInRange(1, (int32)(m_pWeaponInfo->GetWeaponAmmo() * 0.5f));
            m_nLastCommand = m_nNextCommand;
            m_nNextCommand = GCOMMAND_NONE;
        }
        else if (!m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING) && m_nNextCommand == GCOMMAND_END_NOW)
        {
            m_pAnim->SetFlag(ABA_FLAG_ISPLAYING);
            m_nLastCommand = m_nNextCommand;
            m_nNextCommand = GCOMMAND_END_NOW;
        }
        else if (!m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING) && m_pAnim->GetAnimId() != m_nRequiredAnim)
            m_pAnim->SetFlag(ABA_FLAG_ISPLAYING);
        else if (m_nLastCommand == GCOMMAND_AIM && m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING) &&
                 m_pAnim->GetAnimId() == m_nRequiredAnim && m_pAnim->GetCurrentTime() > ANIM_LOOP_START &&
                 m_pAnim->GetCurrentTime() - m_pAnim->GetTimeStep() <= ANIM_LOOP_START)
        {
            m_pAnim->ClearFlag(ABA_FLAG_ISPLAYING);
            m_pAnim->SetCurrentTime(ANIM_LOOP_START);
        }
        if (m_pAnim->GetAnimId() == m_nRequiredAnim && m_pAnim->GetCurrentTime() > ANIM_LOOP_END &&
            m_pAnim->GetCurrentTime() - m_pAnim->GetTimeStep() <= ANIM_LOOP_END)
        {
            if (pPed->GetWeapon()->GetWeaponState() == WEAPONSTATE_RELOADING && m_nNextCommand <= GCOMMAND_FIRE)
            {
                m_nNextCommand = GCOMMAND_FIRE;
                m_nAttackTimer = 2000;
            }
            else if ((m_nNextCommand == GCOMMAND_FIRE || m_nNextCommand == GCOMMAND_FIREBURST ||
                      (m_nLastCommand == GCOMMAND_FIREBURST && m_nBurstShots > 0)) &&
                     m_bInRangeToShoot)
            {
                m_pAnim->SetCurrentTime(ANIM_LOOP_START);
                m_pAnim->SetFlag(ABA_FLAG_ISPLAYING);
                if (m_nNextCommand > m_nLastCommand)
                    m_nLastCommand = m_nNextCommand;
                m_nNextCommand = GCOMMAND_NONE;
                if (m_nLastCommand == GCOMMAND_FIREBURST)
                    m_nBurstShots -= 1;
                else
                    m_nBurstShots = 0;
            }
            else if (m_nNextCommand == GCOMMAND_AIM)
            {
                m_pAnim->SetCurrentTime(ANIM_LOOP_START);
                m_pAnim->ClearFlag(ABA_FLAG_ISPLAYING);
                m_nLastCommand = GCOMMAND_AIM;
                m_nNextCommand = GCOMMAND_NONE;
                m_nAttackTimer = -1;
            }
        }
    }
    if (m_nLastCommand != GCOMMAND_NONE && m_nLastCommand < GCOMMAND_RELOAD && m_pAnim &&
        (m_pAnim->GetBlendAmount() > 0.5f ||
         (m_pAnim->GetBlendDelta() > 0.0f && !m_pAnim->IsFlagSet(ABA_FLAG_ISPLAYING))))
        AimGun(pPed);
    if (m_nAttackTimer < 0)
        m_nAttackTimer = CGeneral::GetRandomNumberInRange(200, (100 - m_nFrequencyPercentage) * 100);
    else
        m_nAttackTimer -= CTimer::GetTimeElapsedInMilliseconds();
    if (pPed->IsPlayer() && m_nNextCommand < GCOMMAND_RELOAD)
    {
        m_nAttackTimer = 0;
        CPad *pPad = ((CPlayerPed *)pPed)->GetPadFromPlayer();
        if (pPad->GetWeapon((CPlayerPed *)pPed))
            m_nNextCommand = GCOMMAND_FIRE;
        else
            m_nNextCommand = GCOMMAND_AIM;
    }
    else if (m_nNextCommand == GCOMMAND_NONE)
    {
        switch (m_nLastCommand)
        {
        case GCOMMAND_NONE:
            if (m_bInWeaponRange)
                m_nNextCommand = GCOMMAND_AIM;
            break;
        case GCOMMAND_AIM:
            if (m_nFrequencyPercentage == 0 && m_bInWeaponRange)
                m_nNextCommand = GCOMMAND_AIM;
            else if (m_bInRangeToShoot)
                m_nNextCommand = GCOMMAND_FIREBURST;
            else if (m_nAttackTimer <= 0)
                m_nAttackTimer = 2 * CTimer::GetTimeElapsedInMilliseconds();
            break;
        case GCOMMAND_END_LEISURE:
        case GCOMMAND_END_NOW:
            m_nNextCommand = GCOMMAND_END_NOW;
            break;
        case GCOMMAND_FIRE:
        case GCOMMAND_FIREBURST:
        case GCOMMAND_RELOAD:
            if (m_bInWeaponRange)
                m_nNextCommand = GCOMMAND_AIM;
            break;
        default:
            if (m_bInWeaponRange)
                m_nNextCommand = GCOMMAND_AIM;
            break;
        }
    }
    if (m_nLastCommand != GCOMMAND_RELOAD && m_pAnim == NULL &&
        (m_nLastCommand == GCOMMAND_END_NOW || m_nNextCommand == GCOMMAND_END_NOW))
        m_bIsFinished = true;
    if (pPed->IsPlayer())
        pPed->GetWeapon()->Update(pPed);
    const float fSpeedSqr = pPed->m_pMyVehicle->m_vecMoveSpeed.x * pPed->m_pMyVehicle->m_vecMoveSpeed.x +
                            pPed->m_pMyVehicle->m_vecMoveSpeed.y * pPed->m_pMyVehicle->m_vecMoveSpeed.y;
    if (fSpeedSqr > 0.5f)
        pPed->Say(CONTEXT_GLOBAL_CAR_DRIVEBY_TOO_FAST, 0, 1.0f, false, false, false);
    else if (fSpeedSqr < 0.01f)
        pPed->Say(CONTEXT_GLOBAL_CAR_DRIVEBY_BURN_RUBBER, 0, 1.0f, false, false, false);
    return false;
}

// The two abort-range tests and the single END_NOW condition are the original's (it tests m_bReachedAbortRange again
// after the first test fails), which Android's nested form doesn't give. The three side styles fall through into each
// other, each with its own test of m_nRequiredAnim (the original has three `cmp [esi + 24h], edi; jne` to one shared
// side test, with ANIM_STD_NUM in edi), and the side test is two ifs (`== 1`, then `== 3`); Android's text for them is
// 83 to 93 masked instructions off. The DWARF inlines CPed::GetHealth at the ped's health test, and the second
// switch's anims are if/else, as libGTASA's rows have them.
// The original keeps DRIVEBY_FIXED_RHS's own `mov al, 3; jmp` right after the table jump, which needs its jump to be
// the first in the switch end's jump list, ahead of START_FROM_RHS's and the AI_SIDE `nChooseLR == 1` arm's copies,
// with FIXED_LHS's copy merged before it (docs/symptoms/2026-11-14-2316-*, 2026-11-15-2022-*): see #2686.
void CTaskSimpleGangDriveBy::LookForTarget(CPed *pPed)
{
    float GANG_DRIVEBY_RANGE = m_pWeaponInfo->GetWeaponRange();
    CVector vecDelta;
    if (m_pTargetEntity)
        vecDelta = m_pTargetEntity->GetMatrix() * m_vecCoords - pPed->GetPosition();
    else
        vecDelta = m_vecCoords - pPed->GetPosition();
    float fRangeToTarget = vecDelta.Magnitude();
    float fAngleToTarget = CMaths::ATan2(-vecDelta.x, vecDelta.y);
    fAngleToTarget -= pPed->m_pMyVehicle->GetHeading();
    if (fAngleToTarget > PI)
        fAngleToTarget -= TWOPI;
    else if (fAngleToTarget < -PI)
        fAngleToTarget += TWOPI;
    m_bInRangeToShoot = false;
    m_bInWeaponRange = fRangeToTarget < GANG_DRIVEBY_RANGE;
    if (!m_bReachedAbortRange && fRangeToTarget < m_fAbortRange)
        m_bReachedAbortRange = true;
    else if (m_bReachedAbortRange && fRangeToTarget > m_fAbortRange)
    {
        m_nNextCommand = GCOMMAND_END_NOW;
        return;
    }
    if (m_pTargetEntity &&
        ((m_pTargetEntity->GetIsTypePed() && ((CPed *)m_pTargetEntity)->GetHealth() <= 0.0f) ||
         (m_pTargetEntity->GetIsTypeVehicle() && ((CVehicle *)m_pTargetEntity)->m_nHealth <= 0.0f)))
    {
        m_nNextCommand = GCOMMAND_END_NOW;
        return;
    }
    CVector vecTempTarget = vecDelta + pPed->GetPosition();
    if (!LineOfSightClearForAttack(pPed, vecTempTarget))
    {
        m_bInRangeToShoot = false;
        return;
    }
    int8 nChooseSide = -1;
    int8 nChooseLR = 0;
    int8 nChooseFB = 0;
    if (m_nDrivebyStyle != DRIVEBY_FIXED_LHS && m_nDrivebyStyle != DRIVEBY_FIXED_RHS &&
        m_nDrivebyStyle != DRIVEBY_FIXED_FWD && m_nDrivebyStyle != DRIVEBY_FIXED_BAK)
    {
        float fAngle = fAngleToTarget + PI / 4.0f;
        if (fAngle < 0.0f)
            fAngle += TWOPI;
        nChooseSide = (int32)(fAngle / HALFPI);
        if (fAngleToTarget > PI / 12.0f && fAngleToTarget < 11.0f * (PI / 12.0f))
            nChooseLR = -1;
        else if (fAngleToTarget < -(PI / 12.0f) && fAngleToTarget > -11.0f * (PI / 12.0f))
            nChooseLR = 1;
        if (fAngleToTarget < 5.0f * (PI / 12.0f) && fAngleToTarget > -5.0f * (PI / 12.0f))
            nChooseFB = -1;
        else if (fAngleToTarget > 7.0f * (PI / 12.0f) && fAngleToTarget < -7.0f * (PI / 12.0f))
            nChooseFB = 1;
    }
    int8 nChosenFireDirection = -1;
    switch (m_nDrivebyStyle)
    {
    // FAKEMATCH (#2686): FIXED_RHS written ahead of FIXED_LHS, and leaving by a goto to AI_SIDE's break, so its jump
    // is first in the switch end's list and its copy is kept
    case DRIVEBY_FIXED_RHS:
        nChosenFireDirection = 3;
        goto rhs_join;
    case DRIVEBY_FIXED_LHS:
        nChosenFireDirection = 1;
        break;
    case DRIVEBY_START_FROM_LHS:
        if (m_nRequiredAnim == ANIM_STD_NUM)
        {
            nChosenFireDirection = 1;
            break;
        }
        // falls through: with an anim already chosen all three styles share the side test below
    case DRIVEBY_START_FROM_RHS:
        if (m_nRequiredAnim == ANIM_STD_NUM)
        {
            nChosenFireDirection = 3;
            break;
        }
        // falls through
    case DRIVEBY_AI_SIDE:
        if (m_nRequiredAnim == ANIM_STD_NUM)
        {
            if (nChooseLR == -1)
                nChosenFireDirection = 1;
            else if (nChooseLR == 1)
                nChosenFireDirection = 3;
        }
        else if (nChooseSide == 1)
            nChosenFireDirection = nChooseSide;
        else if (nChooseSide == 3)
            nChosenFireDirection = nChooseSide;
    rhs_join: // FAKEMATCH (#2686)
        break;
    case DRIVEBY_FIXED_FWD:
        nChosenFireDirection = 0;
        break;
    case DRIVEBY_FIXED_BAK:
        nChosenFireDirection = 2;
        break;
    case DRIVEBY_AI_FWD_BAK:
        if (m_nRequiredAnim == ANIM_STD_NUM)
        {
            if (nChooseFB == -1)
                nChosenFireDirection = 0;
            else if (nChooseFB == 1)
                nChosenFireDirection = 2;
        }
        else if (nChooseSide == 0)
            nChosenFireDirection = nChooseSide;
        else if (nChooseSide == 2)
            nChosenFireDirection = nChooseSide;
        break;
    case DRIVEBY_AI_ALL_DIRN:
        nChosenFireDirection = nChooseSide;
        break;
    }
    switch (nChosenFireDirection)
    {
    case 0:
        if (m_bSeatRHS)
            m_nRequiredAnim = ANIM_GANGDB_FWD_RHS;
        else
            m_nRequiredAnim = ANIM_GANGDB_FWD_LHS;
        if (fRangeToTarget < GANG_DRIVEBY_RANGE && fAngleToTarget >= -PI / 4.0f && fAngleToTarget <= PI / 4.0f)
            m_bInRangeToShoot = true;
        break;
    case 1:
        if (m_bSeatRHS)
            m_nRequiredAnim = ANIM_GANGDB_ROOF_RHS;
        else
            m_nRequiredAnim = ANIM_GANGDB_WINDOW_LHS;
        if (fRangeToTarget < GANG_DRIVEBY_RANGE && fAngleToTarget >= PI / 4.0f && fAngleToTarget <= 3.0f * PI / 4.0f)
            m_bInRangeToShoot = true;
        break;
    case 2:
        if (m_bSeatRHS)
            m_nRequiredAnim = ANIM_GANGDB_BAK_RHS;
        else
            m_nRequiredAnim = ANIM_GANGDB_BAK_LHS;
        if (fRangeToTarget < GANG_DRIVEBY_RANGE &&
            (fAngleToTarget >= -3.0f * PI / 4.0f || fAngleToTarget <= 3.0f * PI / 4.0f))
            m_bInRangeToShoot = true;
        break;
    case 3:
        if (m_bSeatRHS)
            m_nRequiredAnim = ANIM_GANGDB_WINDOW_RHS;
        else
            m_nRequiredAnim = ANIM_GANGDB_ROOF_LHS;
        if (fRangeToTarget < GANG_DRIVEBY_RANGE && fAngleToTarget >= -3.0f * PI / 4.0f && fAngleToTarget <= -PI / 4.0f)
            m_bInRangeToShoot = true;
        break;
    }
}

bool CTaskSimpleGangDriveBy::ManageAnim(CPed *pPed)
{
    CAnimBlock *pAnimBlock = CAnimManager::GetAnimBlendAssoc(m_nRequiredAnimGroup)->GetAnimBlock();
    if (pAnimBlock == NULL)
        pAnimBlock = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(m_nRequiredAnimGroup));
    int32 blockIndex = pAnimBlock - CAnimManager::ms_aAnimBlocks;
    if (pAnimBlock->m_loaded != true)
    {
        CStreaming::RequestAnimations(blockIndex, STREAMING_KEEP_IN_MEMORY);
        return false;
    }
    if (!m_bAnimsReferenced)
    {
        CAnimManager::AddAnimBlockRef(blockIndex);
        m_bAnimsReferenced = true;
    }
    if (m_nRequiredAnim == ANIM_STD_NUM && m_pAnim == NULL)
        return false;
    if ((m_pAnim == NULL && m_nAttackTimer <= 0 && m_bInWeaponRange) ||
        (m_pAnim && m_pAnim->GetAnimId() != m_nRequiredAnim &&
         (m_nNextCommand == GCOMMAND_AIM || m_nNextCommand == GCOMMAND_FIRE || m_nNextCommand == GCOMMAND_FIREBURST) &&
         m_nLastCommand < GCOMMAND_RELOAD))
    {
        bool bStraightToStart = false;
        if (m_pAnim)
        {
            m_pAnim->SetDeleteCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim->ClearFlag(ABA_FLAG_ISPLAYING);
            bStraightToStart = true;
        }
        m_pAnim =
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_nRequiredAnimGroup, m_nRequiredAnim, 4.0f);
        m_pAnim->SetDeleteCallback(FinishAnimGangDriveByCB, this);
        if (m_nNextCommand == GCOMMAND_FIREBURST && m_nBurstShots <= 1)
            m_nBurstShots = CGeneral::GetRandomNumberInRange(2, m_pWeaponInfo->m_nAmmo);
        if (bStraightToStart)
        {
            m_pAnim->SetCurrentTime(ANIM_LOOP_START);
            m_pAnim->ClearFlag(ABA_FLAG_ISPLAYING);
            m_nLastCommand = GCOMMAND_AIM;
            m_nNextCommand = GCOMMAND_NONE;
            if (!pPed->IsPlayer())
                m_nAttackTimer = 100;
        }
        else
        {
            m_nLastCommand = m_nNextCommand;
            m_nNextCommand = GCOMMAND_NONE;
        }
    }
    if (m_pAnim && m_pAnim->GetBlendAmount() > 0.9f && m_pAnim->GetBlendDelta() >= 0.0f)
        return true;
    return false;
}

extern uint16 unk_8d2e90;  // 250: FireGun's gun flash duration, not in Android

void CTaskSimpleGangDriveBy::FireGun(CPed *pPed)
{
    CVector vec = m_pWeaponInfo->GetWeaponFireOffset();
    RpHAnimHierarchy *pHierarchy = GetAnimHierarchyFromSkinClump((RpClump *)pPed->m_pRwObject);
    int32 nBone = RpHAnimIDGetIndex(pHierarchy, pPed->m_aPedFrames[PED_HANDR]->boneTag);
    RwMatrix *pMatrix = RpHAnimHierarchyGetMatrixArray(pHierarchy) + nBone;
    RwV3dTransformPoints((RwV3d *)&vec, (RwV3d *)&vec, 1, pMatrix);
    CColModel &colModel = CModelInfo::GetColModel(pPed->m_pMyVehicle->GetModelIndex());
    float fOffset, fSideFrac;
    CVector vecShot, vecOffset;
    vecOffset = vec - pPed->m_pMyVehicle->GetPosition();
    if (pPed->IsPlayer())
    {
        float fRange = 20.0f;
        if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_TWOPLAYER_IN_CAR_AND_SHOOTING)
            fRange += (pPed->GetPosition() - TheCamera.Cams[TheCamera.ActiveCam].Source).Magnitude();
        else if (TheCamera.Cams[TheCamera.ActiveCam].Mode != CCam::MODE_AIMWEAPON_FROMCAR)
            return;
        CVector vecStart;
        TheCamera.Find3rdPersonCamTargetVector(fRange, vec, vecStart, vecShot);
        vecShot -= vec;
        pPed->GetPlayerData()->m_fAttackButtonCounter = 0.0f;
    }
    else if (m_pTargetEntity)
        vecShot = m_pTargetEntity->GetMatrix() * m_vecCoords - vec;
    else
        vecShot = m_vecCoords - vec;
    vecShot.Normalise();
    if ((m_pAnim && (m_pAnim->GetAnimId() == ANIM_GANGDB_WINDOW_LHS || m_pAnim->GetAnimId() == ANIM_GANGDB_ROOF_RHS)) ||
        m_nFakeShootDirn == 1)
    {
        fOffset = DotProduct(vecOffset, pPed->m_pMyVehicle->GetMatrix().GetRight());
        fOffset = colModel.GetBoundBoxMin().x - fOffset - 0.2f;
        fSideFrac = -DotProduct(vecShot, pPed->m_pMyVehicle->GetMatrix().GetRight());
        if (fSideFrac > 0.1f)
        {
            fOffset = fOffset / fSideFrac;
            vecOffset = vec + fOffset * vecShot;
        }
        else
            vecOffset = vec;
    }
    else if ((m_pAnim &&
              (m_pAnim->GetAnimId() == ANIM_GANGDB_WINDOW_RHS || m_pAnim->GetAnimId() == ANIM_GANGDB_ROOF_LHS)) ||
             m_nFakeShootDirn == 3)
    {
        fOffset = DotProduct(vecOffset, pPed->m_pMyVehicle->GetMatrix().GetRight());
        fOffset = colModel.GetBoundBoxMax().x - fOffset + 0.2f;
        fSideFrac = DotProduct(vecShot, pPed->m_pMyVehicle->GetMatrix().GetRight());
        if (fSideFrac > 0.1f)
        {
            fOffset = fOffset / fSideFrac;
            vecOffset = vec + fOffset * vecShot;
        }
        else
            vecOffset = vec;
    }
    else if ((m_pAnim &&
              (m_pAnim->GetAnimId() == ANIM_GANGDB_BAK_LHS || m_pAnim->GetAnimId() == ANIM_GANGDB_BAK_RHS)) ||
             m_nFakeShootDirn == 2)
    {
        fOffset = DotProduct(vecOffset, pPed->m_pMyVehicle->GetMatrix().GetForward());
        fOffset = colModel.GetBoundBoxMin().y - fOffset - 0.2f;
        fSideFrac = -DotProduct(vecShot, pPed->m_pMyVehicle->GetMatrix().GetForward());
        if (fSideFrac > 0.1f)
        {
            fOffset = fOffset / fSideFrac;
            vecOffset = vec + fOffset * vecShot;
        }
        else
            vecOffset = vec;
    }
    else
    {
        fOffset = DotProduct(vecOffset, pPed->m_pMyVehicle->GetMatrix().GetForward());
        fOffset = colModel.GetBoundBoxMax().y - fOffset + 0.2f;
        fSideFrac = DotProduct(vecShot, pPed->m_pMyVehicle->GetMatrix().GetForward());
        if (fSideFrac > 0.1f)
        {
            fOffset = fOffset / fSideFrac;
            vecOffset = vec + fOffset * vecShot;
        }
        else
            vecOffset = vec;
    }
    pPed->m_ik.SetFlag(PEDIK_GUN_REACHED_TARGET);
    if (m_vecCoords.x != 0.0f || m_vecCoords.y != 0.0f || m_vecCoords.z != 0.0f)
    {
        CVector tempTargetPos = m_vecCoords;
        if (m_pTargetEntity)
            tempTargetPos = m_pTargetEntity->GetMatrix() * tempTargetPos;
        pPed->GetWeapon()->Fire(pPed, &vec, &vec, m_pTargetEntity, &tempTargetPos, &vecOffset);
    }
    else
        pPed->GetWeapon()->Fire(pPed, &vec, &vec, m_pTargetEntity, NULL, &vecOffset);
    pPed->DoGunFlash(unk_8d2e90, false);
}

void CTaskSimpleGangDriveBy::AimGun(CPed *pPed)
{
    pPed->m_ik.ClearFlag(PEDIK_USE_ARM);
    CVector vecAimAt(0.0f, 0.0f, 0.0f);
    if (pPed->IsPlayer())
    {
        float fRange = 20.0f;
        if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_TWOPLAYER_IN_CAR_AND_SHOOTING)
            fRange += (pPed->GetPosition() - TheCamera.Cams[TheCamera.ActiveCam].Source).Magnitude();
        else if (TheCamera.Cams[TheCamera.ActiveCam].Mode != CCam::MODE_AIMWEAPON_FROMCAR)
            return;
        CVector vecStart;
        TheCamera.Find3rdPersonCamTargetVector(fRange, pPed->GetPosition() + CVector(0.0f, 0.0f, 0.7f), vecStart,
                                               vecAimAt);
    }
    else if (m_pTargetEntity)
    {
        if (m_vecCoords.x != 0.0f || m_vecCoords.y != 0.0f || m_vecCoords.z != 0.0f)
            vecAimAt = m_pTargetEntity->GetMatrix() * m_vecCoords;
        else if (m_pTargetEntity->GetIsTypePed())
            ((CPed *)m_pTargetEntity)->GetBonePosition(vecAimAt, BONETAG_SPINE1, false);
        else
            vecAimAt = m_pTargetEntity->GetPosition();
    }
    else if (m_vecCoords.x != 0.0f || m_vecCoords.y != 0.0f || m_vecCoords.z != 0.0f)
        vecAimAt = m_vecCoords;
    CVector vecAimFrom(0.0f, 0.0f, 0.0f);
    pPed->GetBonePosition(vecAimFrom, BONETAG_R_UPPERARM, false);
    vecAimFrom.x = pPed->GetPosition().x;
    vecAimFrom.y = pPed->GetPosition().y;
    float desiredYaw = CGeneral::GetRadianAngleBetweenPoints(vecAimAt.x, vecAimAt.y, vecAimFrom.x, vecAimFrom.y);
    float desiredPitch = 0.0f;
    if (pPed->m_pMyVehicle && pPed->m_pMyVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
    {
        float xD = vecAimFrom.x - vecAimAt.x;
        float yD = vecAimFrom.y - vecAimAt.y;
        float xyMag = CMaths::Sqrt(xD * xD + yD * yD);
        desiredPitch = CGeneral::GetRadianAngleBetweenPoints(vecAimAt.z, xyMag, vecAimFrom.z, 0.0f);
        // libGTASA's rows and fSideAngle's location list: the angle on 8679 (its subtraction at 33, `\t\t\tfloat
        // fSideAngle = desiredYaw - `), Sin inlined at 8680, the lean product at 8682 (`*` at 30, the lean at 76), the
        // angle again at 8684 (27) and Cos at 8685; fSideAngle holds both differences (from 4e5b94 and 4e5bd0) and the
        // cosine (D10, the multiply's s20 at 8686). The DWARF has no other local in the block.
        float fSideAngle = desiredYaw - pPed->m_pMyVehicle->GetHeading();
        fSideAngle = CMaths::Sin(fSideAngle);
        desiredPitch += fSideAngle * ((CBike *)pPed->m_pMyVehicle)->RideAnimData.m_fLeanAngle;
        fSideAngle = desiredYaw - pPed->m_pMyVehicle->GetHeading();
        fSideAngle = CMaths::Cos(fSideAngle);
        desiredPitch += fSideAngle * CMaths::ASin(MIN(1.0f, MAX(-1.0f, pPed->m_pMyVehicle->GetMatrix().GetForward().z)));
    }
    bool bApplyPitchToRoll = false;
    if (m_pAnim->GetAnimId() == ANIM_GANGDB_WINDOW_LHS || m_pAnim->GetAnimId() == ANIM_GANGDB_ROOF_RHS)
    {
        desiredYaw -= HALFPI;
        desiredPitch *= -1.0f;
        bApplyPitchToRoll = true;
    }
    else if (m_pAnim->GetAnimId() == ANIM_GANGDB_WINDOW_RHS || m_pAnim->GetAnimId() == ANIM_GANGDB_ROOF_LHS)
    {
        desiredYaw += HALFPI;
        bApplyPitchToRoll = true;
    }
    else if (m_pAnim->GetAnimId() == ANIM_GANGDB_BAK_LHS || m_pAnim->GetAnimId() == ANIM_GANGDB_BAK_RHS)
    {
        desiredYaw -= PI;
        desiredPitch *= -1.0f;
    }
    pPed->m_ik.PointGunInDirection(desiredYaw, desiredPitch, bApplyPitchToRoll, -1.0f);
}

CTask *CTaskComplexDestroyCar::CreateNextSubTask(CPed *pPed)
{
    CTask *p = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_DRAG_PED_FROM_CAR:
        if (pPed->GetWeapon()->IsTypeMelee())
            p = CreateSubTask(CTaskTypes::TASK_COMPLEX_DESTROY_CAR_MELEE, NULL);
        else
            p = CreateSubTask(CTaskTypes::TASK_COMPLEX_DESTROY_CAR_ARMED, NULL);
        break;
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        if (pPed->m_WeaponSlots[pPed->m_nCurrentWeapon].IsTypeMelee())
            p = CreateSubTask(CTaskTypes::TASK_COMPLEX_DESTROY_CAR_MELEE, NULL);
        else
            p = CreateSubTask(CTaskTypes::TASK_COMPLEX_DESTROY_CAR_ARMED, NULL);
        break;
    case CTaskTypes::TASK_COMPLEX_FALL_AND_GET_UP:
        p = CreateSubTask(CTaskTypes::TASK_FINISHED, NULL);
        break;
    case CTaskTypes::TASK_COMPLEX_DESTROY_CAR_MELEE:
    case CTaskTypes::TASK_COMPLEX_DESTROY_CAR_ARMED:
    case CTaskTypes::TASK_SIMPLE_BE_HIT:
        p = CreateSubTask(CTaskTypes::TASK_FINISHED, NULL);
        break;
    }
    return p;
}

CTask *CTaskComplexDestroyCar::CreateFirstSubTask(CPed *pPed)
{
    CTask *pFirstSubTask;
    m_bNewTarget = false;
    if (m_pTargetVehicle == NULL)
        return CreateSubTask(CTaskTypes::TASK_FINISHED, NULL);
    if (pPed->m_pMyVehicle && pPed->m_nPedFlags.bInVehicle)
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR, pPed);
    else if (pPed->m_WeaponSlots[pPed->m_nCurrentWeapon].IsTypeMelee())
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_DESTROY_CAR_MELEE, NULL);
    else
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_DESTROY_CAR_ARMED, NULL);
    return pFirstSubTask;
}

CTask *CTaskComplexDestroyCarMelee::CreateFirstSubTask(CPed *pPed)
{
    CTask *pFirstSubTask;
    m_bNewTarget = false;
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), WEAPONSKILL_STD);
    CalculateSearchPositionAndRanges(pPed);
    if ((m_pTargetVehicle->GetPosition() - pPed->GetPosition()).MagnitudeSqr() > m_fArriveRange * m_fArriveRange)
    {
        if (!pPed->m_nPedFlags.bStayInSamePlace)
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        else
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
    }
    else
    {
        pPed->m_fDesiredHeading = CGeneral::GetRadianAngleBetweenPoints(m_vecTargetPos.x, m_vecTargetPos.y,
                                                                        pPed->GetPosition().x, pPed->GetPosition().y);
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_FIGHT_CTRL, pPed);
    }
    return pFirstSubTask;
}

CTask *CTaskComplexDestroyCarMelee::CreateNextSubTask(CPed *pPed)
{
    CTask *p = NULL;
    if (m_bAbortAtLeisure)
        return NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_PAUSE:
    case CTaskTypes::TASK_SIMPLE_FIGHT_CTRL:
        if (!pPed->m_nPedFlags.bStayInSamePlace)
        {
            CalculateSearchPositionAndRanges(pPed);
            p = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        }
        else if (m_pauseTimer != -1 && CTimer::GetTimeInMilliseconds() - m_pauseTimer > 3000)
            p = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);  // paused 3 s: finish
        else
            p = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        CalculateSearchPositionAndRanges(pPed);
        if ((m_pTargetVehicle->GetPosition() - pPed->GetPosition()).MagnitudeSqr() < m_fAttackRange * m_fAttackRange)
            p = CreateSubTask(CTaskTypes::TASK_SIMPLE_FIGHT_CTRL, pPed);
        else if (!pPed->m_nPedFlags.bStayInSamePlace)
            p = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        else
            p = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        p = CreateSubTask(CTaskTypes::TASK_SIMPLE_FIGHT_CTRL, pPed);
        break;
    case CTaskTypes::TASK_FINISHED:
        p = NULL;
        break;
    }
    return p;
}

CTask *CTaskComplexDestroyCarMelee::ControlSubTask(CPed *pPed)
{
    CTask *pNewSubtask = m_pSubTask;
    if (m_bNewTarget)
        return CreateFirstSubTask(pPed);
    if (m_pTargetVehicle->m_nHealth <= 0.0f)
        pNewSubtask = NULL;
    else
    {
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_SIMPLE_FIGHT_CTRL:
            CalculateSearchPositionAndRanges(pPed);
            if ((m_pTargetVehicle->GetPosition() - pPed->GetPosition()).Magnitude() > m_fAttackRange + 0.6f)
                pNewSubtask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
            else
                ((CTaskSimpleFightingControl *)m_pSubTask)->SetAttackOffset(m_fAttackAngle, m_fAttackRange);
            break;
        case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
            CalculateSearchPositionAndRanges(pPed);
            if ((m_pTargetVehicle->GetPosition() - pPed->GetPosition()).MagnitudeSqr() <
                m_fAttackRange * m_fAttackRange)
                pNewSubtask = CreateSubTask(CTaskTypes::TASK_SIMPLE_FIGHT_CTRL, pPed);
            break;
        }
    }
    return pNewSubtask;
}

// TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL and TASK_COMPLEX_SEEK_ENTITY each have their own copy of the body: sharing
// one moved the ped, the weapon slot and the vector temporary to other registers through the function.
CTask *CTaskComplexDestroyCarArmed::CreateNextSubTask(CPed *pPed)
{
    if (m_pTargetVehicle == NULL)
        return NULL;
    CTask *p = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_GUN_CTRL:
    case CTaskTypes::TASK_SIMPLE_THROW_CTRL:
        if (!pPed->m_nPedFlags.bStayInSamePlace)
        {
            CalculateSearchPositionAndRanges(pPed);
            p = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        }
        else
            p = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_PAUSE:
        if (!pPed->m_nPedFlags.bStayInSamePlace)
        {
            CalculateSearchPositionAndRanges(pPed);
            p = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        }
        else
        {
            CWeaponInfo *pWeaponInfo =
                CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
            // staying put: shoot when the car is in range, else keep waiting
            CVector vecToTarget = m_pTargetVehicle->GetPosition() - pPed->GetPosition();
            if (vecToTarget.MagnitudeSqr() < pWeaponInfo->GetTargetRange() * pWeaponInfo->GetTargetRange())
                p = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
            else
                p = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
        }
        break;
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
        p = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        p = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
        break;
    case CTaskTypes::TASK_FINISHED:
        p = NULL;
        break;
    }
    return p;
}

CTask *CTaskComplexDestroyCarArmed::CreateFirstSubTask(CPed *pPed)
{
    CTask *pFirstSubTask;
    if (m_pTargetVehicle == NULL)
        return NULL;
    m_bNewTarget = false;
    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());
    CalculateSearchPositionAndRanges(pPed);
    if (m_fDistanceToTarget > m_fArriveRange)
    {
        if (!pPed->m_nPedFlags.bStayInSamePlace)
        {
            if (m_bUsingAttackPoint)
                pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL, pPed);
            else
                pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        }
        else
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_PAUSE, pPed);
    }
    else
    {
        pPed->m_fDesiredHeading = CGeneral::GetRadianAngleBetweenPoints(m_vecTargetPos.x, m_vecTargetPos.y,
                                                                        m_vecAttackerPos.x, m_vecAttackerPos.y);
        pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_GUN_CTRL, pPed);
    }
    return pFirstSubTask;
}

CTask *CTaskComplexRoadRage::CreateFirstSubTask(CPed *pPed)
{
    if (m_pTargetPed == NULL)
        return NULL;
    if (pPed->m_pMyVehicle && pPed->m_nPedFlags.bInVehicle && m_pTargetPed->GetPedType() != PEDTYPE_COP)
    {
        if (pPed->m_nPedType >= PEDTYPE_GANG1 && pPed->m_nPedType <= PEDTYPE_GANG10)
        {
            pPed->GiveDelayedWeapon(WEAPONTYPE_PISTOL, 2000);
            pPed->SetCurrentWeapon(WEAPONTYPE_PISTOL);
        }
        else
        {
            int32 rand = CGeneral::GetRandomNumberInRange(0, 100);
            if (rand < 50)
            {
                eWeaponType weaponType;
                rand = CGeneral::GetRandomNumberInRange(0, 100);
                if (rand <= 33)
                    weaponType = WEAPONTYPE_BASEBALLBAT;
                else if (rand <= 66)
                    weaponType = WEAPONTYPE_GOLFCLUB;
                else
                    weaponType = WEAPONTYPE_SHOVEL;
                pPed->GiveDelayedWeapon(weaponType, 1);
                pPed->SetCurrentWeapon(weaponType);
            }
        }
        g_InterestingEvents.Add(CInterestingEvents::ERoadRage, pPed);
        if (!m_pTargetPed->m_nPedFlags.bInVehicle)
            return CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
        return CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_CAR, pPed);
    }
    return NULL;
}

CTask *CTaskComplexRoadRage::CreateNextSubTask(CPed *pPed)
{
    CTask *pNewSubTask = NULL;
    if (m_pTargetPed == NULL)
        return NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_DESTROY_CAR:
        pNewSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
        pNewSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_SHAKE_FIST:
        pNewSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_SEEK_ENTITY, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_SEEK_ENTITY:
        if (m_pTargetPed->m_nPedFlags.bInVehicle && m_pTargetPed->m_pMyVehicle &&
            pPed->GetWeapon() && pPed->GetWeapon()->m_eWeaponType != WEAPONTYPE_UNARMED)
            pNewSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_DESTROY_CAR, pPed);
        else
            pNewSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY:
        pNewSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_SHAKE_FIST, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_LEAVE_CAR:
        if (!pPed->m_nPedFlags.bInVehicle)
            pNewSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_TURN_TO_FACE_ENTITY, pPed);
        else
            pNewSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER:
        if (pPed->m_pMyVehicle)
        {
            pPed->m_pMyVehicle->AutoPilot.Mission = CAutoPilot::MISSION_CRUISE;
            pPed->m_pMyVehicle->AutoPilot.CruiseSpeed = 10;
        }
        pNewSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    }
    return pNewSubTask;
}

CTask *CTaskComplexRoadRage::ControlSubTask(CPed *pPed)
{
    CTask *pNewSubTask = m_pSubTask;
    if (m_pTargetPed == NULL)
    {
        m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, NULL);
    }
    else
    {
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT:
            // too far from the target on foot: go back to the car
            if (pPed->m_pMyVehicle)
            {
                CVector targetDir = m_pTargetPed->GetPosition() - pPed->GetPosition();
                float targetDist = targetDir.MagnitudeSqr();
                if (targetDist > 20.0f * 20.0f)
                    pNewSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER, pPed);
            }
            break;
        case CTaskTypes::TASK_COMPLEX_DESTROY_CAR:
            if (!m_pTargetPed->m_nPedFlags.bInVehicle)
                pNewSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_KILL_PED_ON_FOOT, pPed);
            else if (pPed->m_pMyVehicle)
            {
                CVector targetDir = m_pTargetPed->GetPosition() - pPed->GetPosition();
                float targetDist = targetDir.MagnitudeSqr();
                if (targetDist > 20.0f * 20.0f)
                    pNewSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER, pPed);
            }
            break;
        }
    }
    return pNewSubTask;
}

static const float STEALTH_KILL_RANGE_OFFSET = 1.0f;
static const float STEALTH_KILL_RANGE_ERROR = 0.02f;
static const float STEALTH_KILL_RANGE_MOVERATE = 0.05f;

// The body after the anim tests is one block under `if (m_pAnim || !m_bAnimAdded)`, as the original's DWARF has it
// (vecDelta is declared in a lexical block, and line 10260's columns are the `||` and m_bAnimAdded), not an early
// `return false`: that puts the shared `return true` at the end and saves edi after the first test, as the original
// does.
bool CTaskSimpleStealthKill::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished || m_pOtherPed == NULL)
        return true;
    if (m_pAnim == NULL)
    {
        if (!m_bAttacker)
            pPed->SetPedState(PED_DIE_BY_STEALTH);
        ManageAnim(pPed);
    }
    if (m_pAnim || !m_bAnimAdded)
    {
        pPed->m_ik.SetFlag(PEDIK_SLOPE_PITCH);
        CVector vecDelta = m_pOtherPed->GetPosition() - pPed->GetPosition();
        if (m_bAttacker)
        {
            // the attacker closes in to STEALTH_KILL_RANGE_OFFSET from the victim
            float fDist = vecDelta.Magnitude() - STEALTH_KILL_RANGE_OFFSET;
            if (CMaths::Abs(fDist) > STEALTH_KILL_RANGE_ERROR)
            {
                float fMove = CTimer::GetTimeStep() * STEALTH_KILL_RANGE_MOVERATE;
                if (fDist > fMove)
                    fDist = fMove;
                pPed->m_extractedVelocity.x = 0.0f;
                pPed->m_extractedVelocity.y = fDist;
            }
            pPed->m_fDesiredHeading = CMaths::ATan2(-vecDelta.x, vecDelta.y);
        }
        else if (m_pAnim == NULL || m_pAnim->GetAnimId() == ANIM_STEALTH_HIT_PART1)
        {
            // the victim turns its back on the attacker
            vecDelta *= -1.0f;
            pPed->m_fDesiredHeading = CMaths::ATan2(-vecDelta.x, vecDelta.y);
        }
    }
    return false;
}

// The condition tests m_pCoverPed first, as Android's does
CTask *CTaskComplexSeekCoverUntilTargetDead::CreateFirstSubTask(CPed *pPed)
{
    if (m_pTargetPed)
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
    if (m_pCoverPed)
        m_pCoverPed->CleanUpOldReference((CEntity **)&m_pCoverPed);
    m_pCoverPed = GetCoverPed(pPed);
    m_pTargetPed = GetTargetPed();
    if (m_pCoverPed && m_pTargetPed)
    {
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
        m_pCoverPed->RegisterReference((CEntity **)&m_pCoverPed);
        CTaskComplexSequence *pTaskSeq = new CTaskComplexSequence();
        TTaskComplexSeekEntityRadiusAngleOffset *p = new TTaskComplexSeekEntityRadiusAngleOffset(
            m_pCoverPed, 50000, 1000, 1.0f, TTaskComplexSeekEntityRadiusAngleOffset::ms_fSlowDownDistance,
            TTaskComplexSeekEntityRadiusAngleOffset::ms_fFollowNodeThresholdHeightChange, true, true);
        CEntitySeekPosCalculatorRadiusAngleOffset r(1.5f, PI);
        p->SetEntitySeekPosCalculator(r);
        pTaskSeq->AddTask(p);
        pTaskSeq->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(m_pTargetPed,
                                                                  CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                                  CTaskSimpleAchieveHeading::ms_fHeadingTolerance));
        pTaskSeq->AddTask(new CTaskSimpleStandStill(2000, false, false, 8.0f));
        return pTaskSeq;
    }
    return NULL;
}

CTask *CTaskComplexSeekCoverUntilTargetDead::ControlSubTask(CPed *pPed)
{
    if (m_pTargetPed == NULL || !m_pTargetPed->IsAlive())
    {
        if (m_pTargetPed)
            m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
        m_pTargetPed = GetTargetPed();
        if (m_pTargetPed)
            m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
        if (m_pTargetPed == NULL)
        {
            if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                return new CTaskSimpleStandStill(-1, false, false, 8.0f);
        }
    }
    if (m_pCoverPed == NULL || !m_pCoverPed->IsAlive())
    {
        if (m_pCoverPed)
            m_pCoverPed->CleanUpOldReference((CEntity **)&m_pCoverPed);
        // original bug: the new cover ped is the target (GetTargetPed), not GetCoverPed(pPed)
        m_pCoverPed = GetTargetPed();
        if (m_pCoverPed)
            m_pCoverPed->RegisterReference((CEntity **)&m_pCoverPed);
        if (m_pCoverPed == NULL)
        {
            if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
                return new CTaskSimpleStandStill(-1, false, false, 8.0f);
        }
        else if (m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
        {
            CTaskComplexSequence *pTaskSeq = new CTaskComplexSequence();
            TTaskComplexSeekEntityRadiusAngleOffset *p = new TTaskComplexSeekEntityRadiusAngleOffset(
                m_pCoverPed, 50000, 1000, 1.0f, TTaskComplexSeekEntityRadiusAngleOffset::ms_fSlowDownDistance,
                TTaskComplexSeekEntityRadiusAngleOffset::ms_fFollowNodeThresholdHeightChange, true, true);
            CEntitySeekPosCalculatorRadiusAngleOffset r(1.5f, PI);
            p->SetEntitySeekPosCalculator(r);
            pTaskSeq->AddTask(p);
            pTaskSeq->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(
                m_pTargetPed, CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                CTaskSimpleAchieveHeading::ms_fHeadingTolerance));
            pTaskSeq->AddTask(new CTaskSimpleStandStill(2000, false, false, 8.0f));
            return pTaskSeq;
        }
    }
    return m_pSubTask;
}
