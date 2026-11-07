#include "TaskPlayer.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "../Animation/RpAnimBlend.h"
#include "../Core/Camera.h"
#include "../Core/Timer.h"
#include "../Core/player.h"
#include "../Effects/fxManager.h"
#include "../Effects/fxSystem.h"
#include "../Event/EventTypes.h"
#include "../Event/Events.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Maths/matrix.h"
#include "../Renderer/HierarchyIds.h"
#include "../Weapons/WeaponEffects.h"
#include "../Weapons/WeaponInfo.h"

CTaskSimplePlayerOnFoot::CTaskSimplePlayerOnFoot()
    : CTaskSimple(),
      m_nPlayerIdlesAnimBlock(CAnimManager::GetAnimationBlockIndex("playidles")),
      m_fControlSprint(0.0f)
{
    m_nLastFrameProcessed = CTimer::m_FrameCounter;
    m_nFightIdleMoveCount = 0;
    m_lastLookAtEntity = NULL;
}

CTaskSimplePlayerOnFoot::~CTaskSimplePlayerOnFoot()
{
}

bool CTaskSimplePlayerOnFoot::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    bool bReturn = false;
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        pPed->GetPlayerData()->m_moveBlendRatio = 0.0f;
        CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_IDLE, 1000.0f);
        bReturn = true;
    }
    else if (iPriority == ABORT_PRIORITY_URGENT)
    {
        if (pPed->GetPedIntelligence()->GetTaskSecondaryAttack())
        {
            if (pEvent && pEvent->GetEventPriority() < E_PRIORITY_IN_AIR)
                bReturn = false;
            else if (pEvent && pEvent->GetEventType() == CEventTypes::EVENT_DAMAGE)
            {
                if (pPed->GetPedIntelligence()->GetTaskSecondaryAttack()->GetTaskType() ==
                        CTaskTypes::TASK_SIMPLE_THROW ||
                    ((CEventDamage *)pEvent)->GetFallDown())
                    pPed->GetPedIntelligence()->GetTaskSecondaryAttack()->MakeAbortable(pPed, ABORT_PRIORITY_URGENT,
                                                                                        pEvent);
                bReturn = true;
            }
            else if (pPed->GetPedIntelligence()->GetTaskSecondaryAttack())
                bReturn = pPed->GetPedIntelligence()->GetTaskSecondaryAttack()->MakeAbortable(
                    pPed, ABORT_PRIORITY_URGENT, pEvent);
            else
                bReturn = true;
        }
        else
            bReturn = true;
    }

    if (bReturn == true)
    {
        if (pPed->GetWeaponLockOnTarget() || pPed->GetPlayerData()->m_bFreeAiming ||
            TheCamera.Using1stPersonWeaponMode())
        {
            if (pEvent && (pEvent->GetEventType() == CEventTypes::EVENT_DAMAGE ||
                           pEvent->GetEventType() == CEventTypes::EVENT_IN_WATER))
            {
                CEventDamage *pDamageEvent = (CEventDamage *)pEvent;
                if (pEvent->GetEventType() != CEventTypes::EVENT_DAMAGE ||
                    (pDamageEvent->HasKilledPed() && pDamageEvent->m_bWitnessedFirstHand) ||
                    (!pPed->m_pAttachToEntity &&
                     (pDamageEvent->GetFallDown() || (pDamageEvent->GetWeaponUsed() > WEAPONTYPE_LAST_WEAPONTYPE &&
                                                      pDamageEvent->GetWeaponUsed() != WEAPONTYPE_UZI_DRIVEBY))))
                {
                    TheCamera.ClearPlayerWeaponMode();
                    CWeaponEffects::ClearCrossHair(pPed->GetPedType());
                    pPed->SetWeaponLockOnTarget(NULL);
                }
            }
        }
    }
    return bReturn;
}

CTaskSimpleSwim::CTaskSimpleSwim(const CVector *pTargetPos, CPed *pTargetPed)
    : CTaskSimple(),
      m_bAddedIdleAnim(false),
      m_bAnimsReferenced(false),
      m_fControlSpeed(-1.0f),
      m_vecTargetPos(0.0f, 0.0f, 0.0f),
      m_pTargetPed(pTargetPed),
      m_fDiveAngle(0.0f),
      m_fRollAngle(0.0f),
      m_fPitchTorso(0.0f),
      m_fRollTorso(0.0f),
      m_fDiveSurfaceSpeed(0.0f),
      m_pClimbEnt(NULL),
      m_fStopTimer(0.0f),
      m_nSwimTimer(0)
{
    m_nSwimState = SWIM_IDLE;
    m_nSwimAnim = ANIM_STD_NUM;
    if (pTargetPos)
        m_vecTargetPos = *pTargetPos;
    if (m_pTargetPed)
        m_pTargetPed->RegisterReference((CEntity **)&m_pTargetPed);
    m_pFxSys = NULL;
    m_playedDiveSplash = false;
    fDistanceOffset = 0.0f;
}

CTaskSimpleSwim::~CTaskSimpleSwim()
{
    if (m_bAnimsReferenced)
    {
        CAnimBlock *pAnimBlock = CAnimManager::GetAnimBlendAssoc(ANIM_SWIM_PED)->GetAnimBlock();
        int32 blockIndex = pAnimBlock - CAnimManager::ms_aAnimBlocks;
        CAnimManager::RemoveAnimBlockRef(blockIndex);
    }
    if (m_pClimbEnt)
        m_pClimbEnt->CleanUpOldReference(&m_pClimbEnt);
    if (m_pTargetPed)
        m_pTargetPed->CleanUpOldReference((CEntity **)&m_pTargetPed);
}

void CTaskSimpleSwim::ApplyRollAndPitch(CPed *pPed)
{
    LimbOrientation torso;
    torso.yaw = m_fRollTorso;
    torso.pitch = m_fPitchTorso;
    pPed->m_ik.RotateTorso(pPed->m_aPedFrames[PED_TORSO], torso, false);

    CMatrix bodyMat(pPed->GetRwMatrix(), false);
    CMatrix rotMat;
    rotMat.SetTranslate(0.0f, 0.0f, 0.0f);
    rotMat.RotateY(m_fRollAngle);
    rotMat.RotateX(m_fDiveAngle);
    bodyMat *= rotMat;
    bodyMat.UpdateRW();
    pPed->UpdateRwFrame();
}

void CTaskSimpleSwim::CreateFxSystem(CPed *pPed, RwMatrix *pMat)
{
    CVector offset(0.0f, 0.0f, 0.0f);
    m_pFxSys = g_fxMan.CreateFxSystem("water_ripples", &offset, pMat, false);
    if (m_pFxSys)
    {
        m_pFxSys->CopyParentMatrix();
        m_pFxSys->Play();
    }
}

void CTaskSimpleSwim::DestroyFxSystem()
{
    if (m_pFxSys)
    {
        m_pFxSys->Kill();
        m_pFxSys = NULL;
    }
}

bool CTaskSimpleSwim::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_IDLE, 1000.0f);
        // Android calls SetMoveState, which is out of line on PC (CPed::SetMoveState): this stores it directly
        pPed->m_eMoveState = PEDMOVE_STILL;
        pPed->m_eMoveStateAnim = PEDMOVE_STILL;
        if (m_nSwimAnim != ANIM_STD_NUM)
        {
            CAnimBlendAssociation *pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, m_nSwimAnim);
            if (pAnim)
                pAnim->SetBlendDelta(-1000.0f);
        }
        pPed->RestoreHeadingRate();
    }
    else if (pEvent)
    {
        // Android has `> E_PRIORITY_KNOCK_OFF_BIKE`, which cl compiles to `cmp 0x46; jg`: PC's `cmp 0x47; jge` is this
        if (pEvent->GetEventPriority() >= E_PRIORITY_SCRIPT_COMMAND_SP ||
            (pEvent->GetEventType() == CEventTypes::EVENT_DAMAGE && ((CEventDamage *)pEvent)->HasKilledPed() &&
             ((CEventDamage *)pEvent)->m_bWitnessedFirstHand))
        {
            DestroyFxSystem();
            return true;
        }
        return false;
    }
    else
        return false;
    DestroyFxSystem();
    return true;
}
