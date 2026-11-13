#include "TaskSecondary.h"
#include "TaskAnims.h"
#include "TaskBasic.h"
#include "TaskManager.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimBlendClumpData.h"
#include "../Animation/AnimManager.h"
#include "../Animation/RpAnimBlend.h"
#include "../Core/Camera.h"
#include "../Core/General.h"
#include "../Core/Timer.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Core/Pad.h"
#include "../Core/World.h"
#include "../Collision/ColModel.h"
#include "../Collision/ColPoint.h"
#include "../Event/EventGroup.h"
#include "../Event/EventTypes.h"
#include "../Weapons/WeaponInfo.h"
#include "../Event/Events.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "TaskAttack.h"
#include "TaskGoTo.h"
#include "../Objects/Object.h"
#include "../Renderer/Streaming.h"
#include "../RwStuff/handy.h"

// Named float constants of this file, which cl keeps in its .rdata (870a64 on, after the header constants) and loads
// from there rather than as immediates. Their names aren't known; Android writes the literals.
static const float fConst_870a64 = 0.1f;
static const float fConst_870a68 = 0.6f;
static const float fConst_870a6c = 11.0f / 30.0f;
static const float fConst_870a70 = 13.0f / 30.0f;
static const float fConst_870a74 = -0.2f;
static const float fConst_870a78 = 0.2f;
static const float fConst_870a7c = 0.4f;
static const float fConst_870a80 = 0.6f;
static const float fConst_870a84 = 8.0f / 30.0f;
static const float fConst_870a88 = 0.2f;
static const float fConst_870a90 = 0.6f;

CTaskSimpleShakeFist::CTaskSimpleShakeFist()
    : CTaskSimple(),
      m_bIsFinished(false),
      m_pAnim(NULL)
{
}

CTaskSimpleShakeFist::~CTaskSimpleShakeFist()
{
    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
}

bool CTaskSimpleShakeFist::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
        {
            m_pAnim->SetBlendDelta(-4.0f);
            m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        return true;
    }

    if (m_pAnim)
        m_pAnim->SetBlendDelta(-4.0f);
    return false;
}

bool CTaskSimpleShakeFist::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished)
        return true;

    if (!m_pAnim)
        StartAnim(pPed);

    return false;
}

void CTaskSimpleShakeFist::StartAnim(CPed *pPed)
{
    m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_PARTIAL_FUCKU, 4.0f);
    m_pAnim->SetFlag(ASSOC_FADEOUTWHENDONE);
    m_pAnim->SetFlag(ASSOC_DELETEFADEDOUT);
    m_pAnim->SetDeleteCallback(FinishAnimShakeFistCB, this);
}

void CTaskSimpleShakeFist::FinishAnimShakeFistCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleShakeFist *pTask = (CTaskSimpleShakeFist *)pData;
    pTask->m_pAnim = NULL;
    pTask->m_bIsFinished = true;
}

CTaskSimpleFacial::CTaskSimpleFacial(int32 type, int32 duration)
    : CTaskSimple()
{
    m_duration = duration;
    m_type = type;
}

CTaskSimpleFacial::~CTaskSimpleFacial()
{
}

bool CTaskSimpleFacial::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    AnimationId animId = GetAnimId(m_type);
    CAnimBlendAssociation *pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, animId);
    if (pAnim)
        pAnim->SetBlendDelta(-4.0f);
    return true;
}

AnimationId CTaskSimpleFacial::GetAnimId(int32 type)
{
    switch (type)
    {
    case 0:
        return ANIM_STD_FACIAL_SURPRISEPANIC;
    case 1:
        return ANIM_STD_FACIAL_SURPRISEMILD;
    case 2:
        return ANIM_STD_FACIAL_CURIOSITY;
    case 3:
        return ANIM_STD_FACIAL_ANGER;
    case 4:
        return ANIM_STD_FACIAL_CURIOSITY;
    case 5:
        return ANIM_STD_FACIAL_ANGER;
    case 7:
        return ANIM_STD_FACIAL_TALKING;
    case 8:
        return ANIM_STD_FACIAL_CHEWING;
    }
    return (AnimationId)-1;
}

bool CTaskSimpleFacial::ProcessPed(CPed *pPed)
{
    AnimationId animId = GetAnimId(m_type);
    CAnimBlendAssociation *pAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, animId);

    if (RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_FACIAL_TALKING))
    {
        if (animId == ANIM_STD_FACIAL_TALKING)
        {
            if (CGeneral::GetRandomNumberInRange(0, 100) < 40)
                pAnim->SetSpeed(CGeneral::GetRandomNumberInRange(0.5f, 3.0f));
            return false;
        }

        if (pAnim)
        {
            pAnim->SetBlendDelta(-4.0f);
            pAnim->SetFlag(ASSOC_DELETEFADEDOUT);
        }
        return true;
    }
    // Android has else-ifs and a last return true. The original keeps the talking branch's return true as the copy the
    // others jump to (`merge tail ... kept jmp@` the first), which cl only does when the function ends in this else,
    // not in a top-level return (that keeps the last copy), so the else is the original's
    else
    {
        if (!m_timer.IsSet())
        {
            if (pAnim)
                return true;
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, animId, 4.0f);
            m_timer.Set(CTimer::GetTimeInMilliseconds(), m_duration);
            return false;
        }
        else if (!pAnim)
            return true;
        else if (m_timer.IsOutOfTime())
        {
            pAnim->SetBlendDelta(-4.0f);
            return true;
        }
        return false;
    }
}

CTaskComplexFacial::CTaskComplexFacial()
    : CTaskComplex(),
      m_request(-1),
      m_request2(-1)
{
    m_chews = CGeneral::GetRandomNumberInRange(0, 100) > 70;
    m_talkingLastFrame = false;
    m_stopAll = false;
}

CTaskComplexFacial::~CTaskComplexFacial()
{
}

bool CTaskComplexFacial::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
        return m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_IMMEDIATE, pEvent);
    return false;
}

CTask *CTaskComplexFacial::CreateNextSubTask(CPed *pPed)
{
    if (!pPed->IsAlive() && m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_IMMEDIATE, NULL))
        return new CTaskSimplePause(5000);

    if (m_request2 != -1)
    {
        int request = m_request2;
        m_request2 = -1;
        return new CTaskSimpleFacial(request, m_request2Time);
    }

    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_FACIAL)
        return new CTaskSimplePause(5000);

    if (m_chews)
        return new CTaskSimpleFacial(8, 5000);

    return new CTaskSimplePause(5000);
}

CTask *CTaskComplexFacial::CreateFirstSubTask(CPed *pPed)
{
    if (pPed->IsPlayer())
        m_chews = false;
    return new CTaskSimplePause(5000);
}

// (m1s1, 2026-11-13) S1 probes: the zero's kept temporary is prio 17 (weight 7) and takes ebx; the 1's is 4 (weight 0)
// and stays in memory. A probe store of 1 in any one block raises the 1 to 8 at most (the stop-all block), so a merged
// copy of one statement can't swap them: the zero needs fewer references in the heavy blocks, not the 1 more
// (tri2, 2026-11-13) Triage, first difference by the stage that decides it: colour (zero register). ours materialises
// `xor ebx, ebx` before the first test and pushes ebx for 0; the original pushes 0 (no zero register yet) and lays the
// jne elsewhere [61/442]
// (swp, 2026-11-12) Also tried: gp3b's gen.py with every adjacent swap and every move of a statement within its block
// (up to 8 places), with its other generators: `m_request = -1` before the timer's Set is 60 against 61, not kept.
// (gp3c batch) m_talkingLastFrame before m_request2, `pAnim == NULL`, m_stopAll cleared first, the IsAlive test nested,
// the talking anim tested without a local, the new facial task built before m_request is cleared, all combinations,
// plus generators: 61 normalised (a wrapping `else` round the rest after the first two returns, with the timer Set
// after `m_request = -1`, is 59: not kept)
// Still a draft, but compiled in the matching build (its asm is what's linked) so that this file emits
// CTaskSimpleFacial::GetFacialType's copy (690b00), which only this function uses here.
// The code and its layout are the original's, but for registers: the original keeps 1 in ebx from after the IsAlive
// branch (ABORT_PRIORITY_URGENT, m_talkingLastFrame = true and the EH state) and pushes and stores its zeros as
// immediates, where cl keeps 0 in ebx from the start; that also sends the inlined pause's failed `new` to a shared
// `return NULL` where the original's has its own
CTask *CTaskComplexFacial::ControlSubTask(CPed *pPed)
{
    if (!pPed->IsAlive() && m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_IMMEDIATE, NULL))
        return new CTaskSimplePause(5000);

    if (m_stopAll && m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
    {
        m_talkingLastFrame = false;
        m_stopAll = false;
        return new CTaskSimplePause(5000);
    }

    if (RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_CHAT))
    {
        CAnimBlendAssociation *pAnim =
            RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_FACIAL_TALKING);
        m_request2 = -1;
        m_talkingLastFrame = true;
        if (!pAnim)
            return new CTaskSimpleFacial(7, 0);
    }
    else if (m_talkingLastFrame && m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
    {
        m_talkingLastFrame = false;
        return new CTaskSimplePause(5000);
    }
    else if (m_request != -1)
    {
        if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_FACIAL &&
            ((CTaskSimpleFacial *)m_pSubTask)->GetFacialType() == m_request)
        {
            ((CTaskSimpleFacial *)m_pSubTask)->m_timer.Set(CTimer::GetTimeInMilliseconds(), m_requestTime);
            m_request = -1;
        }
        else
        {
            int request = m_request;
            m_request = -1;
            return new CTaskSimpleFacial(request, m_requestTime);
        }
    }

    return m_pSubTask;
}

void CTaskComplexFacial::SetRequest(int32 type, int32 time, int32 type2, int32 time2)
{
    m_request = type;
    m_requestTime = time;
    m_request2 = type2;
    m_request2Time = time2;
}

void CTaskComplexFacial::StopAll()
{
    if (m_pSubTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_FACIAL)
        m_stopAll = true;
}

CTaskSimpleAffectSecondaryBehaviour::CTaskSimpleAffectSecondaryBehaviour(const bool bAdd, const int iType, CTask *pTask)
    : CTaskSimple(),
      m_bAdd(bAdd),
      m_iType(iType),
      m_pTask(pTask)
{
}

CTaskSimpleAffectSecondaryBehaviour::~CTaskSimpleAffectSecondaryBehaviour()
{
    if (m_pTask)
        delete m_pTask;
}

bool CTaskSimpleAffectSecondaryBehaviour::ProcessPed(CPed *pPed)
{
    CTask *pTask = pPed->GetPedIntelligence()->GetTaskSecondary(m_iType);
    bool bReturn = false;
    if (m_bAdd)
    {
        if (!pTask || pTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
        {
            pPed->GetPedIntelligence()->AddTaskSecondary(m_pTask->Clone(), m_iType);
            bReturn = true;
        }
    }
    else if (pTask)
    {
        pTask->MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, NULL);
        // FAKEMATCH (#1751): Android returns bReturn from both failure paths; this single return and the redundant
        // store keep the original's bl for the urgent abort's false and the constant for this one
        bReturn = false;
    }
    else
        bReturn = true;
    return bReturn;
}


CTaskSimpleHoldEntity::CTaskSimpleHoldEntity(CEntity *pEntity, const CVector *pAttachOffset, uint8 nBoneId,
                                             uint8 nOrientateFlags, AnimationId nAnimId, AssocGroupId nAnimGroup,
                                             bool bDontDropWhenAnimDone)
    : CTaskSimple(),
      m_pHoldEntity(pEntity),
      m_vecAttachOffset(0.0f, 0.0f, 0.0f),
      m_nBoneId(nBoneId),
      m_nOrientateFlags(nOrientateFlags),
      m_nAnimId(nAnimId),
      m_nAnimGroup(nAnimGroup),
      m_pAnimBlock(NULL),
      m_pAnimHierarchy(NULL),
      m_bIsFinished(false),
      m_bIsFirstTime(true),
      m_bDontDropWhenAnimDone(bDontDropWhenAnimDone),
      m_pAnim(NULL)
{
    if (pAttachOffset)
        m_vecAttachOffset = *pAttachOffset;

    if (m_pHoldEntity)
    {
        m_pHoldEntity->m_nFlags.bStreamingDontDelete = true;
        m_pHoldEntity->RegisterReference(&m_pHoldEntity);
    }
}

CTaskSimpleHoldEntity::CTaskSimpleHoldEntity(CEntity *pEntity, const CVector *pAttachOffset, uint8 nBoneId,
                                             uint8 nOrientateFlags, const char *pAnimName, const char *pAnimBlockName,
                                             int32 nAnimFlags)
    : CTaskSimple(),
      m_pHoldEntity(pEntity),
      m_vecAttachOffset(0.0f, 0.0f, 0.0f),
      m_nBoneId(nBoneId),
      m_nOrientateFlags(nOrientateFlags),
      m_nAnimId(ANIM_STD_NUM),
      m_nAnimGroup(ANIM_STD_PED),
      m_bIsFinished(false),
      m_bIsFirstTime(true),
      m_bDontDropWhenAnimDone(false),
      m_pAnim(NULL)
{
    if (pAttachOffset)
        m_vecAttachOffset = *pAttachOffset;

    if (m_pHoldEntity)
    {
        m_pHoldEntity->m_nFlags.bStreamingDontDelete = true;
        m_pHoldEntity->RegisterReference(&m_pHoldEntity);
    }

    m_nAnimFlags = nAnimFlags;
    m_pAnimBlock = CAnimManager::GetAnimationBlock(pAnimBlockName);
    m_pAnimHierarchy = CAnimManager::GetAnimation(pAnimName, m_pAnimBlock);
    CAnimManager::AddAnimBlockRef(m_pAnimBlock - CAnimManager::ms_aAnimBlocks);
}

CTaskSimpleHoldEntity::CTaskSimpleHoldEntity(CEntity *pEntity, const CVector *pAttachOffset, uint8 nBoneId,
                                             uint8 nOrientateFlags, CAnimBlock *pAnimBlock,
                                             CAnimBlendHierarchy *pAnimHierarchy, int32 nAnimFlags)
    : CTaskSimple(),
      m_pHoldEntity(pEntity),
      m_vecAttachOffset(0.0f, 0.0f, 0.0f),
      m_nBoneId(nBoneId),
      m_nOrientateFlags(nOrientateFlags),
      m_fHeadingOffset(0.0f),
      m_nAnimId(ANIM_STD_NUM),
      m_nAnimGroup(ANIM_STD_PED),
      m_bIsFinished(false),
      m_bIsFirstTime(true),
      m_bDontDropWhenAnimDone(false),
      m_pAnim(NULL)
{
    if (pAttachOffset)
        m_vecAttachOffset = *pAttachOffset;

    if (m_pHoldEntity)
    {
        m_pHoldEntity->m_nFlags.bStreamingDontDelete = true;
        m_pHoldEntity->RegisterReference(&m_pHoldEntity);
    }

    m_nAnimFlags = nAnimFlags;
    m_pAnimBlock = pAnimBlock;
    m_pAnimHierarchy = pAnimHierarchy;
    CAnimManager::AddAnimBlockRef(m_pAnimBlock - CAnimManager::ms_aAnimBlocks);
}

CTaskSimpleHoldEntity::~CTaskSimpleHoldEntity()
{
    if (!m_bIsFirstTime && m_pHoldEntity)
    {
        m_pHoldEntity->m_nFlags.bStreamingDontDelete = false;
        m_pHoldEntity->CleanUpOldReference(&m_pHoldEntity);
        m_pHoldEntity->m_nFlags.bRemoveFromWorld = true;
        m_pHoldEntity = NULL;
    }

    if (m_pAnim)
        m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);

    if (m_pAnimBlock)
        CAnimManager::RemoveAnimBlockRef(m_pAnimBlock - CAnimManager::ms_aAnimBlocks);
}

bool CTaskSimpleHoldEntity::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_URGENT || iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pAnim)
        {
            m_pAnim->SetBlendDelta(-4.0f);
            m_pAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pAnim = NULL;
        }
        DropEntity(pPed, true);
        m_bIsFinished = true;
        return true;
    }

    if (m_pAnim)
        m_pAnim->SetBlendDelta(-4.0f);
    return false;
}

bool CTaskSimpleHoldEntity::ProcessPed(CPed *pPed)
{
    if (m_bIsFirstTime)
    {
        m_bIsFirstTime = false;

        if (GetTaskType() == CTaskTypes::TASK_SIMPLE_PUTDOWN_ENTITY && m_pHoldEntity == NULL &&
            m_pAnimHierarchy == NULL && m_nAnimGroup == ANIM_STD_PED)
        {
            CTaskSimpleHoldEntity *pTaskHold = NULL;
            if (pPed->GetPedIntelligence()->GetTaskSecondaryPartialAnim() &&
                pPed->GetPedIntelligence()->GetTaskSecondaryPartialAnim()->GetTaskType() ==
                    CTaskTypes::TASK_SIMPLE_HOLD_ENTITY)
                pTaskHold = (CTaskSimpleHoldEntity *)pPed->GetPedIntelligence()->GetTaskSecondaryPartialAnim();

            if (pTaskHold && pTaskHold->GetEntityBeingHeld() && pTaskHold->m_nAnimGroup != ANIM_STD_PED)
            {
                m_pHoldEntity = pTaskHold->GetEntityBeingHeld();
                m_pHoldEntity->RegisterReference(&m_pHoldEntity);
                m_vecAttachOffset = pTaskHold->m_vecAttachOffset;
                m_nAnimId = ANIM_CARRY_PUTDOWN;
                m_nAnimGroup = pTaskHold->m_nAnimGroup;
                ChoosePutDownHeight(pPed);
                pTaskHold->ReleaseEntity();
            }
            else
                m_bIsFinished = true;
        }

        if (m_pHoldEntity && !m_bIsFinished)
        {
            m_pHoldEntity->m_nFlags.bUsesCollision = false;
            if (m_pHoldEntity->GetIsTypeObject())
            {
                if (m_pHoldEntity->GetIsStatic())
                {
                    m_pHoldEntity->SetIsStatic(false);
                    ((CPhysical *)m_pHoldEntity)->AddToMovingList();
                }
                ((CPhysical *)m_pHoldEntity)->SetNeverGoStatic(true);
                ((CPhysical *)m_pHoldEntity)->m_nNoOfStaticFrames = 0;
            }
            m_fHeadingOffset = m_pHoldEntity->GetHeading() - pPed->GetCurrentHeading();
        }
        else
            m_bIsFinished = true;
    }

    if (m_bIsFinished)
        return true;

    if (m_nAnimId != ANIM_STD_NUM || m_pAnimHierarchy)
    {
        if (m_pAnim == NULL)
            StartAnim(pPed);
        else if (m_pAnim->GetBlendDelta() < 0.0f && !m_bDontDropWhenAnimDone)
            DropEntity(pPed, true);
    }

    if (m_pHoldEntity)
    {
        switch (GetTaskType())
        {
        case CTaskTypes::TASK_SIMPLE_PICKUP_ENTITY:
        {
            CTaskSimplePickUpEntity *pTaskPickUp = (CTaskSimplePickUpEntity *)this;
            if ((m_pAnim == NULL || m_pAnim->GetCurrentTime() < pTaskPickUp->GetTimeToAttach()) &&
                (pTaskPickUp->GetTargetOffset()->x != 0.0f || pTaskPickUp->GetTargetOffset()->y != 0.0f))
            {
                CVector vecTargetPos = m_pHoldEntity->GetMatrix() * *pTaskPickUp->GetTargetOffset();
                float fDotProd;
                vecTargetPos -= pPed->GetPosition();
                fDotProd = DotProduct(vecTargetPos, pPed->GetMatrix().GetRight());
                pPed->m_extractedVelocity.x += fDotProd / CTimer::GetTimeStep() * fConst_870a64;
                fDotProd = DotProduct(vecTargetPos, pPed->GetMatrix().GetForward());
                pPed->m_extractedVelocity.y += fDotProd / CTimer::GetTimeStep() * fConst_870a64;

                vecTargetPos = m_pHoldEntity->GetPosition() - pPed->GetPosition();
                pPed->SetDesiredHeading(CMaths::ATan2(-vecTargetPos.x, vecTargetPos.y));
            }
            break;
        }
        case CTaskTypes::TASK_SIMPLE_HOLD_ENTITY:
            if ((m_nAnimGroup == ANIM_CARRY_BOX || m_nAnimGroup == ANIM_CARRY_BOX_05 ||
                 m_nAnimGroup == ANIM_CARRY_BOX_105) &&
                pPed->IsPlayer() &&
                ((CPlayerPed *)pPed)->GetPadFromPlayer()->ExitVehicleJustDown())
            {
                CTask *pTask = new CTaskSimplePutDownEntity();
                CEventScriptCommand cEvent(TASK_PRIMARY_PRIMARY, pTask, false);
                pPed->GetPedIntelligence()->AddEvent(cEvent, false);
            }
            break;
        case CTaskTypes::TASK_SIMPLE_PUTDOWN_ENTITY:
            if (pPed->GetPedIntelligence()->GetTaskSecondaryPartialAnim() &&
                pPed->GetPedIntelligence()->GetTaskSecondaryPartialAnim()->GetTaskType() ==
                    CTaskTypes::TASK_SIMPLE_HOLD_ENTITY)
                pPed->GetPedIntelligence()->GetTaskSecondaryPartialAnim()->MakeAbortable(pPed, ABORT_PRIORITY_URGENT,
                                                                                         NULL);
            break;
        }
    }

    return false;
}

bool CTaskSimpleHoldEntity::SetPedPosition(CPed *pPed)
{
    if (GetTaskType() == CTaskTypes::TASK_SIMPLE_PICKUP_ENTITY)
    {
        if (m_pAnim == NULL || m_pAnim->GetCurrentTime() < ((CTaskSimplePickUpEntity *)this)->GetTimeToAttach())
            return false;
    }
    else if (GetTaskType() == CTaskTypes::TASK_SIMPLE_PUTDOWN_ENTITY && !m_bIsFirstTime)
    {
        if (m_pAnim == NULL || m_pAnim->GetCurrentTime() > ((CTaskSimplePutDownEntity *)this)->GetTimeToDrop())
        {
            if (m_pHoldEntity)
                DropEntity(pPed, false);
            return false;
        }
    }

    if (m_pHoldEntity == NULL)
    {
        MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
        return false;
    }

    m_pHoldEntity->m_nFlags.bIsVisible = pPed->m_nFlags.bIsVisible;

    if (!pPed->m_nPedFlags.bCalledPreRender)
        m_pHoldEntity->SetPosition(pPed->GetPosition());
    else if (m_nOrientateFlags & 0x10)
    {
        CVector vec = m_vecAttachOffset;
        RpHAnimHierarchy *pHierarchy = GetAnimHierarchyFromSkinClump((RpClump *)pPed->m_pRwObject);
        int32 bone = RpHAnimIDGetIndex(pHierarchy, pPed->m_aPedFrames[m_nBoneId]->boneTag);
        RwMatrix *pMatrix = &RpHAnimHierarchyGetMatrixArray(pHierarchy)[bone];
        RwV3dTransformPoints(&vec, &vec, 1, pMatrix);
        m_pHoldEntity->GetMatrix().UpdateMatrix(pMatrix);
        m_pHoldEntity->SetPosition(vec);
    }
    else
    {
        CVector vec = m_vecAttachOffset;
        vec = Multiply3x3(pPed->GetMatrix(), vec);
        RpHAnimHierarchy *pHierarchy = GetAnimHierarchyFromSkinClump((RpClump *)pPed->m_pRwObject);
        int32 bone = RpHAnimIDGetIndex(pHierarchy, pPed->m_aPedFrames[m_nBoneId]->boneTag);
        RwMatrix *pMatrix = &RpHAnimHierarchyGetMatrixArray(pHierarchy)[bone];
        vec += CVector(pMatrix->pos);
        CMatrix OrientateMat(pPed->GetMatrix());
        OrientateMat.RotateZ(m_fHeadingOffset);
        m_pHoldEntity->GetMatrix() = OrientateMat;
        m_pHoldEntity->SetPosition(vec);
    }

    m_pHoldEntity->UpdateRwMatrix();
    m_pHoldEntity->UpdateRwFrame();
    return true;
}

void CTaskSimpleHoldEntity::StartAnim(CPed *pPed)
{
    if (m_pAnimHierarchy)
    {
        m_nAnimFlags |= 0x400 | ASSOC_PARTIAL | ASSOC_DELETEFADEDOUT;
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_pAnimHierarchy, m_nAnimFlags, 4.0f);
    }
    else
    {
        if (m_nAnimGroup && m_pAnimBlock == NULL)
        {
            CAnimBlock *pAnimBlock = CAnimManager::GetAnimBlendAssoc(m_nAnimGroup)->GetAnimBlock();
            if (pAnimBlock == NULL)
                pAnimBlock = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(m_nAnimGroup));
            int32 index = pAnimBlock - CAnimManager::ms_aAnimBlocks;
            if (pAnimBlock->m_loaded)
            {
                CAnimManager::AddAnimBlockRef(index);
                m_pAnimBlock = pAnimBlock;
            }
            else
            {
                CStreaming::RequestAnimations(index, STREAMING_KEEP_IN_MEMORY);
                return;
            }
        }
        m_pAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, m_nAnimGroup, m_nAnimId, 4.0f);
        m_pAnim->SetFlag(ASSOC_DELETEFADEDOUT);
        if (GetTaskType() == CTaskTypes::TASK_SIMPLE_HOLD_ENTITY)
            m_pAnim->SetFlag(0x400);
    }

    if (GetTaskType() == CTaskTypes::TASK_SIMPLE_PICKUP_ENTITY)
        m_pAnim->SetFinishCallback(FinishAnimHoldEntityCB, this);
    else
        m_pAnim->SetDeleteCallback(FinishAnimHoldEntityCB, this);
}

void CTaskSimpleHoldEntity::ReleaseEntity()
{
    if (m_pHoldEntity)
    {
        m_pHoldEntity->CleanUpOldReference(&m_pHoldEntity);
        m_pHoldEntity = NULL;
    }
}

bool CTaskSimpleHoldEntity::CanThrowEntity()
{
    if (m_pHoldEntity && m_nOrientateFlags == 0x10 && m_nBoneId == 6)
        return true;
    return false;
}

void CTaskSimpleHoldEntity::DropEntity(CPed *pPed, bool bAtSpeed)
{
    if (m_pHoldEntity)
    {
        m_pHoldEntity->m_nFlags.bUsesCollision = true;
        bool bPlaceOnGroundAtPlayersFeet = false;

        if (m_pHoldEntity->GetIsTypeObject())
        {
            CObject *pObj = (CObject *)m_pHoldEntity;
            pObj->m_pNOCollisionVehicle = pPed;

            if (pObj->m_nPhysicalFlags.bInfiniteMass && bAtSpeed)
            {
                if (pObj->m_nObjectFlags.bIsStealable || pObj->ObjectCreatedBy == MISSION_OBJECT ||
                    pObj->ObjectCreatedBy == 6)
                    bPlaceOnGroundAtPlayersFeet = true;
                else
                {
                    if (pObj->ObjectCreatedBy != TEMP_OBJECT)
                        CObject::nNoTempObjects++;
                    pObj->ObjectCreatedBy = TEMP_OBJECT;
                    pObj->m_nEndOfLifeTime = 0;
                    pObj->m_nFlags.bUsesCollision = false;
                    pObj->m_nFlags.bIsVisible = false;
                }
            }
            else
            {
                pObj->SetNeverGoStatic(false);
                if (bAtSpeed)
                {
                    if (pObj->GetIsStatic())
                    {
                        pObj->SetIsStatic(false);
                        pObj->AddToMovingList();
                    }
                    pObj->m_vecMoveSpeed = pPed->m_vecMoveSpeed;
                    pObj->m_vecMoveSpeed +=
                        CGeneral::GetRandomNumberInRange(0.03f, 0.06f) * pPed->GetMatrix().GetForward();
                    pObj->m_vecMoveSpeed +=
                        CGeneral::GetRandomNumberInRange(-0.03f, 0.03f) * pPed->GetMatrix().GetRight();
                    pObj->m_vecMoveSpeed += 0.01f * pPed->GetMatrix().GetUp();
                    if (pObj->TestCollision(false))
                        bPlaceOnGroundAtPlayersFeet = true;
                }
                else
                    pObj->SetMoveSpeed(0.0f, 0.0f, 0.0f);
            }

            if (pObj->m_nObjectFlags.bIsStealable && pPed->GetPlayerData() && bAtSpeed)
            {
                CEventSoundQuiet eventNoise(pPed, 60.0f, -1, CVector(0.0f, 0.0f, 0.0f));
                GetEventGlobalGroup()->Add(eventNoise, false);
            }

            if (bPlaceOnGroundAtPlayersFeet)
            {
                pObj->SetMoveSpeed(0.0f, 0.0f, 0.0f);
                pObj->SetIsStatic(true);
                pObj->RemoveFromMovingList();
                CVector vecPos = pPed->GetPosition();
                vecPos.z = vecPos.z - 1.0f - pObj->GetColModel().GetBoundBoxMin().z;
                pObj->SetPosition(vecPos);
                pObj->UpdateRwMatrix();
                pObj->UpdateRwFrame();
            }
        }

        m_pHoldEntity->CleanUpOldReference(&m_pHoldEntity);
        m_pHoldEntity = NULL;
    }
}

void CTaskSimpleHoldEntity::ChoosePutDownHeight(CPed *pPed)
{
    CVector vecTestPos = pPed->GetPosition() + 0.65f * pPed->GetMatrix().GetForward();
    vecTestPos.z += 0.2f;
    CColPoint colPoint;
    CEntity *pHitEntity = NULL;

    if (CWorld::ProcessVerticalLine(vecTestPos, vecTestPos.z - 1.5f, colPoint, pHitEntity, true, false, false, true,
                                    false, false, NULL))
    {
        if (colPoint.GetPosition().z >= pPed->GetPosition().z - 0.2f)
            m_nAnimGroup = ANIM_CARRY_BOX_105;
        else if (colPoint.GetPosition().z >= pPed->GetPosition().z - 0.7f)
            m_nAnimGroup = ANIM_CARRY_BOX_05;
        else
            m_nAnimGroup = ANIM_CARRY_BOX;
    }
    else
        m_nAnimGroup = ANIM_CARRY_BOX;

    if (GetTaskType() == CTaskTypes::TASK_SIMPLE_PUTDOWN_ENTITY)
    {
        if (m_nAnimGroup == ANIM_CARRY_BOX_105)
            ((CTaskSimplePutDownEntity *)this)->SetTimeToDrop(fConst_870a70);
        else if (m_nAnimGroup == ANIM_CARRY_BOX_05)
            ((CTaskSimplePutDownEntity *)this)->SetTimeToDrop(fConst_870a6c);
        else
            ((CTaskSimplePutDownEntity *)this)->SetTimeToDrop(fConst_870a68);
    }
}

void CTaskSimpleHoldEntity::PlayAnim(AnimationId nAnimId, AssocGroupId nAnimGroup)
{
    m_nAnimId = nAnimId;
    m_nAnimGroup = nAnimGroup;
}

void CTaskSimpleHoldEntity::FinishAnimHoldEntityCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CTaskSimpleHoldEntity *pTask = (CTaskSimpleHoldEntity *)pData;

    if (pTask->m_bDontDropWhenAnimDone)
    {
        pTask->m_pAnim = NULL;
        pTask->PlayAnim(ANIM_STD_NUM, ANIM_STD_PED);
        return;
    }

    if (pTask->GetTaskType() == CTaskTypes::TASK_SIMPLE_PICKUP_ENTITY && pAnim->GetBlendAmount() > 0.0f &&
        pTask->m_pHoldEntity)
    {
        pTask->m_pHoldEntity->CleanUpOldReference(&pTask->m_pHoldEntity);
        pTask->m_pHoldEntity = NULL;
    }

    pTask->m_pAnim = NULL;
    pTask->m_bIsFinished = true;
}

CTaskSimplePickUpEntity::CTaskSimplePickUpEntity(CEntity *pEntity, const CVector *pAttachOffset, uint8 nBoneId,
                                                 uint8 nOrientateFlags, AnimationId nAnimId, AssocGroupId nAnimGroup,
                                                 float fTimeToAttach)
    : CTaskSimpleHoldEntity(pEntity, pAttachOffset, nBoneId, nOrientateFlags, nAnimId, nAnimGroup, false),
      m_fTimeToAttach(fTimeToAttach),
      m_vecTargetOffset(0.0f, 0.0f, 0.0f)
{
}

CTaskSimplePickUpEntity::CTaskSimplePickUpEntity(CEntity *pEntity, const CVector *pAttachOffset, uint8 nBoneId,
                                                 uint8 nOrientateFlags, const char *pAnimName,
                                                 const char *pAnimBlockName, int32 nAnimFlags, float fTimeToAttach)
    : CTaskSimpleHoldEntity(pEntity, pAttachOffset, nBoneId, nOrientateFlags, pAnimName, pAnimBlockName, nAnimFlags),
      m_fTimeToAttach(fTimeToAttach),
      m_vecTargetOffset(0.0f, 0.0f, 0.0f)
{
}

CTaskSimplePickUpEntity::CTaskSimplePickUpEntity(CEntity *pEntity, const CVector *pAttachOffset, uint8 nBoneId,
                                                 uint8 nOrientateFlags, CAnimBlock *pAnimBlock,
                                                 CAnimBlendHierarchy *pAnimHierarchy, int32 nAnimFlags,
                                                 float fTimeToAttach)
    : CTaskSimpleHoldEntity(pEntity, pAttachOffset, nBoneId, nOrientateFlags, pAnimBlock, pAnimHierarchy, nAnimFlags),
      m_fTimeToAttach(fTimeToAttach),
      m_vecTargetOffset(0.0f, 0.0f, 0.0f)
{
}

CTaskSimplePutDownEntity::CTaskSimplePutDownEntity(CEntity *pEntity, const CVector *pAttachOffset, uint8 nBoneId,
                                                   uint8 nOrientateFlags, AnimationId nAnimId, AssocGroupId nAnimGroup,
                                                   float fTimeToDrop)
    : CTaskSimpleHoldEntity(pEntity, pAttachOffset, nBoneId, nOrientateFlags, nAnimId, nAnimGroup, false),
      m_fTimeToDrop(fTimeToDrop)
{
}

CTaskSimplePutDownEntity::CTaskSimplePutDownEntity(CEntity *pEntity, const CVector *pAttachOffset, uint8 nBoneId,
                                                   uint8 nOrientateFlags, const char *pAnimName,
                                                   const char *pAnimBlockName, int32 nAnimFlags, float fTimeToDrop)
    : CTaskSimpleHoldEntity(pEntity, pAttachOffset, nBoneId, nOrientateFlags, pAnimName, pAnimBlockName, nAnimFlags),
      m_fTimeToDrop(fTimeToDrop)
{
}

CTaskSimplePutDownEntity::CTaskSimplePutDownEntity(CEntity *pEntity, const CVector *pAttachOffset, uint8 nBoneId,
                                                   uint8 nOrientateFlags, CAnimBlock *pAnimBlock,
                                                   CAnimBlendHierarchy *pAnimHierarchy, int32 nAnimFlags,
                                                   float fTimeToDrop)
    : CTaskSimpleHoldEntity(pEntity, pAttachOffset, nBoneId, nOrientateFlags, pAnimBlock, pAnimHierarchy, nAnimFlags),
      m_fTimeToDrop(fTimeToDrop)
{
}

CTaskSimplePutDownEntity::CTaskSimplePutDownEntity()
    : CTaskSimpleHoldEntity(NULL, NULL, 6, 1, ANIM_STD_NUM, ANIM_STD_PED, false),
      m_fTimeToDrop(fConst_870a68)
{
}

uint32 CTaskComplexGoPickUpEntity::MAX_GOTO_TIME = 5000;
uint32 CTaskComplexGoPickUpEntity::MAX_PICKUP_TIME = 8000;

CTaskComplexGoPickUpEntity::CTaskComplexGoPickUpEntity(CEntity *pEntity, AssocGroupId nAnimGroup)
    : CTaskComplex(),
      m_pHoldEntity(pEntity),
      m_vecAttachOffset(-999.0f, 0.0f, 0.0f),
      m_vecGoTargetOffset(-999.0f, 0.0f, 0.0f),
      m_nAnimGroup(nAnimGroup)
{
    if (m_pHoldEntity)
        m_pHoldEntity->RegisterReference(&m_pHoldEntity);
    m_nStartTime = 0;
    m_bAnimsReferenced = false;
}

CTaskComplexGoPickUpEntity::~CTaskComplexGoPickUpEntity()
{
    if (m_pHoldEntity)
        m_pHoldEntity->CleanUpOldReference(&m_pHoldEntity);

    if (m_bAnimsReferenced)
    {
        CAnimBlock *pAnimBlock = CAnimManager::GetAnimBlendAssoc(m_nAnimGroup)->GetAnimBlock();
        CAnimManager::RemoveAnimBlockRef(pAnimBlock - CAnimManager::ms_aAnimBlocks);
        m_bAnimsReferenced = false;
    }
}

CTask *CTaskComplexGoPickUpEntity::CreateFirstSubTask(CPed *pPed)
{
    if (m_pHoldEntity == NULL)
        return NULL;

    m_nStartTime = CTimer::GetTimeInMilliseconds();
    CVector vecDelta = pPed->GetPosition() - m_pHoldEntity->GetPosition();
    CColModel &HoldCol = CModelInfo::GetColModel(m_pHoldEntity->GetModelIndex());

    m_vecAttachOffset.x = fConst_870a74;
    m_vecAttachOffset.y = -HoldCol.GetBoundBoxMin().y - fConst_870a78;
    m_vecAttachOffset.z = -HoldCol.GetBoundBoxMin().z;

    if (HoldCol.GetBoundBoxMax().x > 2.0f * HoldCol.GetBoundBoxMax().y)
        m_pHoldEntity->SetHeading(CMaths::ATan2(-vecDelta.x, vecDelta.y));
    else if (HoldCol.GetBoundBoxMax().y > 2.0f * HoldCol.GetBoundBoxMax().x)
        m_pHoldEntity->SetHeading(CMaths::ATan2(-vecDelta.x, vecDelta.y) - HALFPI);
    else if (m_pHoldEntity->GetMatrix().GetUp().z < 0.9f)
        m_pHoldEntity->SetHeading(m_pHoldEntity->GetHeading());

    if (m_pHoldEntity->GetIsTypeObject())
    {
        ((CPhysical *)m_pHoldEntity)->SetMoveSpeed(0.0f, 0.0f, 0.0f);
        ((CPhysical *)m_pHoldEntity)->SetTurnSpeed(0.0f, 0.0f, 0.0f);
        m_pHoldEntity->SetIsStatic(true);
    }
    m_pHoldEntity->UpdateRwMatrix();

    float fSideDot = DotProduct(vecDelta, m_pHoldEntity->GetMatrix().GetRight());
    float fFrontDot = DotProduct(vecDelta, m_pHoldEntity->GetMatrix().GetForward());
    if (fSideDot > CMaths::Abs(fFrontDot))
    {
        m_vecGoTargetOffset.x = HoldCol.GetBoundBoxMax().x + fConst_870a7c;
        m_vecGoTargetOffset.y = 0.0f;
    }
    else if (fSideDot < -CMaths::Abs(fFrontDot))
    {
        m_vecGoTargetOffset.x = HoldCol.GetBoundBoxMin().x - fConst_870a7c;
        m_vecGoTargetOffset.y = 0.0f;
    }
    else
    {
        m_vecGoTargetOffset.x = 0.0f;
        if (fFrontDot > 0.0f)
            m_vecGoTargetOffset.y = HoldCol.GetBoundBoxMax().y + fConst_870a7c;
        else
            m_vecGoTargetOffset.y = HoldCol.GetBoundBoxMin().y - fConst_870a7c;
    }
    m_vecGoTargetOffset.z = HoldCol.GetBoundBoxMin().z + 1.0f;

    vecDelta = m_pHoldEntity->GetMatrix() * m_vecGoTargetOffset;
    return new CTaskComplexGoToPointAndStandStill(PEDMOVE_WALK, vecDelta, 0.2f, 0.0f, false, true);
}

CTask *CTaskComplexGoPickUpEntity::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = NULL;
    if (m_pHoldEntity == NULL)
        return NULL;

    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
    {
        CVector vecDiff = m_pHoldEntity->GetPosition() - pPed->GetPosition();
        pNextSubTask = new CTaskSimpleAchieveHeading(CMaths::ATan2(-vecDiff.x, vecDiff.y), 1.0f, 0.001f);
        break;
    }
    case CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING:
    {
        float fTimeToAttach = fConst_870a80;
        if (m_nAnimGroup == ANIM_CARRY_BOX)
        {
            float fHeight = m_pHoldEntity->GetPosition().z + m_pHoldEntity->GetColModel().GetBoundBoxMin().z;
            if (pPed->GetPosition().z < fHeight)
            {
                m_nAnimGroup = ANIM_CARRY_BOX_105;
                fTimeToAttach = fConst_870a88;
            }
            else if (pPed->GetPosition().z < fHeight + 0.55f)
            {
                m_nAnimGroup = ANIM_CARRY_BOX_05;
                fTimeToAttach = fConst_870a84;
            }
        }
        CTaskSimplePickUpEntity *pTask = new CTaskSimplePickUpEntity(m_pHoldEntity, &m_vecAttachOffset, 6, 1,
                                                                     ANIM_CARRY_PICKUP, m_nAnimGroup, fTimeToAttach);
        pNextSubTask = pTask;
        pTask->SetTargetOffset(m_vecGoTargetOffset);
        break;
    }
    case CTaskTypes::TASK_SIMPLE_PICKUP_ENTITY:
        m_nStartTime = CTimer::GetTimeInMilliseconds();
        if (pPed->GetPedIntelligence()->GetTaskSecondaryPartialAnim() == NULL)
            pPed->GetPedIntelligence()->AddTaskSecondaryPartialAnim(new CTaskSimpleHoldEntity(
                m_pHoldEntity, &m_vecAttachOffset, 6, 1, ANIM_CARRY_HOLD, ANIM_CARRY_BOX, false));
        return NULL;
    }

    return pNextSubTask;
}

CTask *CTaskComplexGoPickUpEntity::ControlSubTask(CPed *pPed)
{
    if (m_nAnimGroup && !m_bAnimsReferenced)
    {
        CAnimBlock *pAnimBlock = CAnimManager::GetAnimBlendAssoc(m_nAnimGroup)->GetAnimBlock();
        if (pAnimBlock == NULL)
            pAnimBlock = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(m_nAnimGroup));
        int32 index = pAnimBlock - CAnimManager::ms_aAnimBlocks;
        if (pAnimBlock->m_loaded)
        {
            CAnimManager::AddAnimBlockRef(index);
            m_bAnimsReferenced = true;
        }
        else
            CStreaming::RequestAnimations(index, STREAMING_KEEP_IN_MEMORY);
    }

    if (m_pSubTask)
    {
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_AND_STAND_STILL:
            if (CTimer::GetTimeInMilliseconds() > m_nStartTime + MAX_GOTO_TIME)
            {
                m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
                return NULL;
            }
            if (pPed->GetPlayerData())
            {
                CTaskComplexGoToPointAndStandStill *pTaskGoTo = (CTaskComplexGoToPointAndStandStill *)m_pSubTask;
                CPad *pPad = ((CPlayerPed *)pPed)->GetPadFromPlayer();
                if (pPad)
                {
                    CVector2D vecStick(pPad->GetPedWalkLeftRight(), pPad->GetPedWalkUpDown());
                    float fInputMag = vecStick.Magnitude() / 128.0f;
                    float fTargetHeading = CMaths::ATan2(-(pTaskGoTo->GetTarget().x - pPed->GetPosition().x),
                                                         pTaskGoTo->GetTarget().y - pPed->GetPosition().y);
                    float fInputDirn = CGeneral::GetRadianAngleBetweenPoints(0.0f, 0.0f, -vecStick.x, vecStick.y) -
                                       TheCamera.Orientation;
                    if (fInputDirn > fTargetHeading + PI)
                        fInputDirn -= TWOPI;
                    else if (fInputDirn < fTargetHeading - PI)
                        fInputDirn += TWOPI;

                    // PC takes the absolute value of the comparison, not of the difference: the asm turns the
                    // compare into 0 or 1, loads it with fild, and tests its fabs against 0 (Android's has the
                    // bracket after the difference)
                    if (pPad->JumpJustDown() || pPad->SprintJustDown() ||
                        (fInputMag > 0.75f && CMaths::Abs(fInputDirn - fTargetHeading > PI / 4.0f)))
                    {
                        m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
                        return NULL;
                    }
                }
            }
            break;
        case CTaskTypes::TASK_SIMPLE_PICKUP_ENTITY:
            if (!((CTaskSimpleHoldEntity *)m_pSubTask)->GetIsAnimPlaying() &&
                !((CTaskSimpleHoldEntity *)m_pSubTask)->GetIsFinished() &&
                CTimer::GetTimeInMilliseconds() > m_nStartTime + MAX_PICKUP_TIME)
            {
                m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
                return NULL;
            }
            break;
        }
    }

    return m_pSubTask;
}

const uint16 CTaskSimpleDuck::ms_nLengthOfDuck = 20000;

CTaskSimpleDuck::CTaskSimpleDuck(uint8 nDuckControlType, uint16 nLengthOfDuck, int16 nShotWhizzingCounter)
    : CTaskSimple(),
      m_bIsFinished(false),
      m_bIsAborting(false),
      m_bNeedToSetDuckFlag(true),
      m_bIsInControl(true),
      m_vecMoveCommand(0.0f, 0.0f)
{
    m_nCountDownFrames = 0xff;
    m_nDuckControlType = nDuckControlType;
    m_nStartTime = CTimer::GetTimeInMilliseconds();
    m_nLengthOfDuck = nLengthOfDuck;
    m_nShotWhizzingCounter = nShotWhizzingCounter;
    m_pDuckAnim = NULL;
    m_pMoveAnim = NULL;
}

CTaskSimpleDuck::~CTaskSimpleDuck()
{
    if (m_pDuckAnim)
    {
        m_pDuckAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
        if (m_pDuckAnim->GetBlendAmount() > 0.0f && m_pDuckAnim->GetBlendDelta() >= 0.0f &&
            m_pDuckAnim->IsFlagSet(ASSOC_PARTIAL))
            m_pDuckAnim->SetBlendDelta(-8.0f);
    }

    if (m_pMoveAnim)
    {
        m_pMoveAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
        if (m_pMoveAnim->GetBlendAmount() > 0.0f && m_pMoveAnim->GetBlendDelta() >= 0.0f)
            m_pMoveAnim->SetBlendDelta(-8.0f);
    }
}

bool CTaskSimpleDuck::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
    {
        if (m_pDuckAnim)
        {
            if (m_pDuckAnim->IsFlagSet(ASSOC_PARTIAL))
                m_pDuckAnim->SetBlendDelta(-1000.0f);
            else
                CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_IDLE,
                                             1000.0f);
            m_pDuckAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pDuckAnim = NULL;
        }
        if (m_pMoveAnim)
        {
            m_pMoveAnim->SetBlendDelta(-1000.0f);
            m_pMoveAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pMoveAnim = NULL;
        }
        pPed->m_nPedFlags.bIsDucking = false;
        m_bNeedToSetDuckFlag = true;
        return true;
    }
    else
    {
        if (iPriority == ABORT_PRIORITY_URGENT && m_nShotWhizzingCounter > -1 && pEvent &&
            pEvent->GetEventType() == CEventTypes::EVENT_SHOT_FIRED_WHIZZED_BY &&
            ((CEventEditableResponse *)pEvent)->GetResponseTaskType() ==
                CTaskTypes::TASK_SIMPLE_DUCK_WHILE_SHOTS_WHIZZING &&
            pEvent->GetSourceEntity())
        {
            pPed->m_nPedFlags.bIsDucking = false;
            m_bNeedToSetDuckFlag = true;
            return true;
        }

        if (m_pMoveAnim && (m_pMoveAnim->GetAnimId() == ANIM_STD_WEAPON_CROUCH_LEFT ||
                            m_pMoveAnim->GetAnimId() == ANIM_STD_WEAPON_CROUCH_RIGHT))
            return false;

        float fBlendDelta = -4.0f;
        if (iPriority == ABORT_PRIORITY_URGENT)
            fBlendDelta = -8.0f;

        if (m_pDuckAnim)
        {
            if (m_pDuckAnim->GetBlendAmount() > 0.0f && m_pDuckAnim->GetBlendDelta() >= 0.0f)
            {
                if (m_pDuckAnim->IsFlagSet(ASSOC_PARTIAL))
                    m_pDuckAnim->SetBlendDelta(fBlendDelta);
                CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, pPed->m_motionAnimGroup, ANIM_STD_IDLE,
                                             -fBlendDelta);
                pPed->m_eMoveStateAnim = PEDMOVE_STILL;
            }
            if (iPriority == ABORT_PRIORITY_URGENT)
            {
                m_pDuckAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
                m_pDuckAnim = NULL;
            }
        }

        if (m_pMoveAnim)
        {
            if (m_pMoveAnim->GetBlendAmount() > 0.0f && m_pMoveAnim->GetBlendDelta() >= 0.0f &&
                (iPriority == ABORT_PRIORITY_URGENT || m_pMoveAnim->GetAnimId() == ANIM_STD_WEAPON_CROUCH_FWD ||
                 m_pMoveAnim->GetAnimId() == ANIM_STD_WEAPON_CROUCH_BACK))
            {
                m_pMoveAnim->SetBlendDelta(fBlendDelta);
                m_pMoveAnim->ClearFlag(ASSOC_RUNNING);
            }
            if (iPriority == ABORT_PRIORITY_URGENT)
            {
                m_pMoveAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
                m_pMoveAnim = NULL;
            }
        }

        if (pPed->GetPedIntelligence()->GetTaskUseGun())
            pPed->GetPedIntelligence()->GetTaskUseGun()->ClearAnim(pPed);

        if (iPriority == ABORT_PRIORITY_URGENT)
        {
            m_bIsFinished = true;
            pPed->m_nPedFlags.bIsDucking = false;
            m_bNeedToSetDuckFlag = true;
            return true;
        }

        m_bIsAborting = true;
        return false;
    }
}

bool CTaskSimpleDuck::AbortBecauseOfOtherDuck(CPed *pPed)
{
    if (m_pDuckAnim)
    {
        m_pDuckAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
        m_pDuckAnim = NULL;
    }
    if (m_pMoveAnim)
    {
        m_pMoveAnim->SetBlendDelta(-8.0f);
        m_pMoveAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
        m_pMoveAnim = NULL;
    }
    m_bNeedToSetDuckFlag = true;
    m_bIsFinished = true;
    return true;
}

CTask *CTaskSimpleDuck::RestartTask(CPed *pPed)
{
    if (m_bNeedToSetDuckFlag)
    {
        pPed->m_nPedFlags.bIsDucking = true;
        m_bNeedToSetDuckFlag = false;
    }
    m_nStartTime = CTimer::GetTimeInMilliseconds();
    if (m_nShotWhizzingCounter > -1)
        m_nShotWhizzingCounter = CGeneral::GetRandomNumberInRange(0, 1500) + 1000;
    return this;
}

bool CTaskSimpleDuck::ProcessPed(CPed *pPed)
{
    if (m_bIsFinished || pPed->m_nHealth < 1.0f)
    {
        if (!m_bIsAborting)
            MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
        if (!m_bNeedToSetDuckFlag)
            pPed->m_nPedFlags.bIsDucking = false;
        return true;
    }

    if (m_bNeedToSetDuckFlag)
    {
        CTaskSimpleDuck *pLoneDuck = (CTaskSimpleDuck *)pPed->GetPedIntelligence()->GetTaskActiveSimplest();
        if (pLoneDuck && pLoneDuck->GetTaskType() != CTaskTypes::TASK_SIMPLE_DUCK)
            pLoneDuck = NULL;

        CTaskSimpleDuck *pSecondaryDuck = (CTaskSimpleDuck *)pPed->GetPedIntelligence()->GetTaskSecondaryDuck();
        if (pSecondaryDuck && pSecondaryDuck->GetTaskType() != CTaskTypes::TASK_SIMPLE_DUCK)
            pSecondaryDuck = NULL;

        if (pSecondaryDuck == this && pLoneDuck)
            pLoneDuck->AbortBecauseOfOtherDuck(pPed);
        else if (pLoneDuck == this && pSecondaryDuck)
        {
            MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL);
            return false;
        }

        if (pPed->GetPedIntelligence()->GetTaskUseGun())
            pPed->GetPedIntelligence()->GetTaskUseGun()->ClearAnim(pPed);
        pPed->m_nPedFlags.bIsDucking = true;
        m_bNeedToSetDuckFlag = false;
    }
    else if (!pPed->m_nPedFlags.bIsDucking)
        m_bIsFinished = true;

    if (m_bIsAborting)
        return false;

    if (m_bIsInControl)
    {
        m_nCountDownFrames = 4;
        if (m_nLengthOfDuck > 0 && CTimer::GetTimeInMilliseconds() > m_nStartTime + m_nLengthOfDuck)
            MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, NULL);
    }
    else
    {
        if (m_nCountDownFrames-- == 0 && MakeAbortable(pPed, ABORT_PRIORITY_URGENT, NULL))
        {
            pPed->m_nPedFlags.bIsDucking = false;
            return true;
        }
        return false;
    }

    if (m_nShotWhizzingCounter > 0)
        m_nShotWhizzingCounter = m_nLengthOfDuck - CTimer::GetTimeElapsedInMilliseconds();

    if (m_pDuckAnim == NULL)
    {
        CAnimBlendAssociation *pTiredAnim =
            RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, ANIM_STD_IDLE_TIRED);
        if (pTiredAnim)
            pTiredAnim->SetBlendDelta(-2.0f);

        AnimationId nBlendInAnim = ANIM_STD_WEAPON_CROUCH;
        AnimationId nCheckForAnim = ANIM_STD_DUCK_COWER;
        if (m_nDuckControlType == DUCK_STANDALONE)
        {
            nBlendInAnim = ANIM_STD_DUCK_COWER;
            nCheckForAnim = ANIM_STD_WEAPON_CROUCH;
        }
        m_pDuckAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, nBlendInAnim, 4.0f);
        m_pDuckAnim->SetDeleteCallback(DeleteDuckAnimCB, this);

        CAnimBlendAssociation *pCheckAnim = RpAnimBlendClumpGetAssociation((RpClump *)pPed->m_pRwObject, nCheckForAnim);
        if (pCheckAnim && pCheckAnim->GetBlendAmount() > 0.0f && pCheckAnim->GetBlendDelta() >= 0.0f)
        {
            if (pCheckAnim->IsFlagSet(ASSOC_PARTIAL))
                pCheckAnim->SetBlendDelta(-4.0f);
            else
                CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_IDLE, 4.0f);
        }
    }
    else if (m_pDuckAnim->GetBlendAmount() > 0.99f &&
             (m_nDuckControlType == DUCK_TASK_CONTROLLED || m_nDuckControlType == DUCK_SCRIPT_CONTROLLED))
        SetMoveAnim(pPed);

    if (m_nDuckControlType == DUCK_TASK_CONTROLLED)
        m_bIsInControl = false;

    return false;
}

bool CTaskSimpleDuck::ControlDuckMove(CVector2D vecMove)
{
    m_bIsInControl = true;

    if (m_vecMoveCommand.x == 1.0f || m_vecMoveCommand.x == -1.0f)
        return true;

    float fStep = CTimer::GetTimeStep() * 0.07f;
    if (vecMove.y - m_vecMoveCommand.y > fStep)
        m_vecMoveCommand.y += fStep;
    else if (vecMove.y - m_vecMoveCommand.y < -fStep)
        m_vecMoveCommand.y -= fStep;
    else
        m_vecMoveCommand.y = vecMove.y;

    if (CMaths::Abs(vecMove.y) < 0.1f && CMaths::Abs(vecMove.x) > 0.9f)
    {
        m_vecMoveCommand.y = 0.0f;
        if (vecMove.x > 0.0f)
            m_vecMoveCommand.x = 1.0f;
        else
            m_vecMoveCommand.x = -1.0f;
    }

    return true;
}

void CTaskSimpleDuck::ForceStopMove()
{
    m_bIsInControl = true;
    m_vecMoveCommand.y = 0.0f;
}

void CTaskSimpleDuck::SetMoveAnim(CPed *pPed)
{
    if (m_vecMoveCommand.x != 0.0f)
    {
        if (m_pMoveAnim == NULL || m_pMoveAnim->GetAnimId() == ANIM_STD_WEAPON_CROUCH_FWD ||
            m_pMoveAnim->GetAnimId() == ANIM_STD_WEAPON_CROUCH_BACK)
        {
            if (m_pMoveAnim)
                m_pMoveAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            if (m_vecMoveCommand.x > 0.0f)
                m_pMoveAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED,
                                                           ANIM_STD_WEAPON_CROUCH_RIGHT, 8.0f);
            else
                m_pMoveAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED,
                                                           ANIM_STD_WEAPON_CROUCH_LEFT, 8.0f);
            m_pMoveAnim->SetFinishCallback(DeleteDuckAnimCB, this);
        }
    }
    else if (m_vecMoveCommand.y > 0.0f)
    {
        if (m_pMoveAnim == NULL || m_pMoveAnim->GetAnimId() == ANIM_STD_WEAPON_CROUCH_FWD)
        {
            if (m_pMoveAnim)
                m_pMoveAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pMoveAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED,
                                                       ANIM_STD_WEAPON_CROUCH_BACK, 8.0f);
            m_pMoveAnim->SetDeleteCallback(DeleteDuckAnimCB, this);
        }
        m_pMoveAnim->SetSpeed(CMaths::Max(fConst_870a90, m_vecMoveCommand.y));
    }
    else if (m_vecMoveCommand.y < 0.0f)
    {
        if (m_pMoveAnim == NULL || m_pMoveAnim->GetAnimId() == ANIM_STD_WEAPON_CROUCH_BACK)
        {
            if (m_pMoveAnim)
                m_pMoveAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pMoveAnim = CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED,
                                                       ANIM_STD_WEAPON_CROUCH_FWD, 8.0f);
            m_pMoveAnim->SetDeleteCallback(DeleteDuckAnimCB, this);
        }
        m_pMoveAnim->SetSpeed(CMaths::Max(fConst_870a90, -m_vecMoveCommand.y));
    }
    else if (m_pMoveAnim && (m_pMoveAnim->GetAnimId() == ANIM_STD_WEAPON_CROUCH_FWD ||
                             m_pMoveAnim->GetAnimId() == ANIM_STD_WEAPON_CROUCH_BACK))
    {
        m_pMoveAnim->ClearFlag(ASSOC_RUNNING);
        m_pMoveAnim->SetBlendDelta(-4.0f);
    }
}

void CTaskSimpleDuck::StartCountDown(uint8 nNumIdleFrames, bool bMax)
{
    if (bMax)
        m_nCountDownFrames = MIN(m_nCountDownFrames, nNumIdleFrames);
    else
        m_nCountDownFrames = nNumIdleFrames;
}

bool CTaskSimpleDuck::SetControlType(uint8 nType)
{
    if (m_bIsFinished || m_bIsAborting)
        return false;

    if (nType == DUCK_SCRIPT_CONTROLLED)
        m_nLengthOfDuck = 0;
    m_nStartTime = CTimer::GetTimeInMilliseconds();
    m_nDuckControlType = nType;
    m_bIsInControl = true;
    return true;
}

void CTaskSimpleDuck::SetDuckTimer(uint16 nLengthOfDuck)
{
    if (m_nDuckControlType == DUCK_SCRIPT_CONTROLLED)
        return;
    m_nStartTime = CTimer::GetTimeInMilliseconds();
    m_nLengthOfDuck = nLengthOfDuck;
}

void CTaskSimpleDuck::DeleteDuckAnimCB(CAnimBlendAssociation *pAnim, void *pData)
{
    if (pData == NULL || pAnim == NULL)
        return;

    CTaskSimpleDuck *pTask = (CTaskSimpleDuck *)pData;
    switch (pAnim->GetAnimId())
    {
    case ANIM_STD_WEAPON_CROUCH:
    case ANIM_STD_DUCK_COWER:
        pTask->m_pDuckAnim = NULL;
        if (pTask->m_pMoveAnim == NULL || !pTask->m_bIsAborting)
            pTask->m_bIsFinished = true;
        break;
    case ANIM_STD_WEAPON_CROUCH_FWD:
    case ANIM_STD_WEAPON_CROUCH_BACK:
        pTask->m_pMoveAnim = NULL;
        if (pTask->m_bIsAborting)
            pTask->m_bIsFinished = true;
        break;
    case ANIM_STD_WEAPON_CROUCH_LEFT:
    case ANIM_STD_WEAPON_CROUCH_RIGHT:
        pTask->m_pMoveAnim = NULL;
        pTask->m_vecMoveCommand.x = 0.0f;
        if (pTask->m_bIsAborting)
            pTask->m_bIsFinished = true;
        break;
    }
}

bool CTaskSimpleDuck::CanPedDuck(CPed *pPed)
{
    if (pPed->IsPlayer() && pPed->GetMoveState() >= PEDMOVE_RUN)
        return false;

    CWeaponInfo *pWeaponInfo = CWeaponInfo::GetWeaponInfo(pPed->GetWeapon()->GetWeaponType(), pPed->GetWeaponSkill());

    if (!(pWeaponInfo->GetWeaponFireType() == FIRETYPE_MELEE || pWeaponInfo->GetWeaponFireType() == FIRETYPE_USE ||
          pPed->GetWeapon()->GetWeaponType() == WEAPONTYPE_SPRAYCAN || pWeaponInfo->IsWeaponFlagSet(WEAPONINFO_CROUCHFIRE)))
        return false;

    return true;
}

CTaskSimpleDuckWhileShotsWhizzing::CTaskSimpleDuckWhileShotsWhizzing(const uint16 nLengthOfDuck)
    : CTaskSimpleDuck(DUCK_STANDALONE, nLengthOfDuck, -1)
{
}

CTaskSimpleDuckWhileShotsWhizzing::~CTaskSimpleDuckWhileShotsWhizzing()
{
}

bool CTaskSimpleDuckWhileShotsWhizzing::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
        return CTaskSimpleDuck::MakeAbortable(pPed, iPriority, pEvent);

    if (pEvent && pEvent->GetEventType() == CEventTypes::EVENT_SHOT_FIRED_WHIZZED_BY)
    {
        if (m_pDuckAnim)
        {
            m_pDuckAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
            m_pDuckAnim = NULL;
            if (m_pMoveAnim)
            {
                m_pMoveAnim->SetFinishCallback(CDefaultAnimCallback::DefaultAnimCB, NULL);
                m_pMoveAnim = NULL;
            }
            pPed->m_nPedFlags.bIsDucking = false;
            return true;
        }
        return false;
    }

    return CTaskSimpleDuck::MakeAbortable(pPed, iPriority, pEvent);
}

bool CTaskSimpleDuckWhileShotsWhizzing::ProcessPed(CPed *pPed)
{
    if (m_pDuckAnim == NULL)
    {
        m_pDuckAnim =
            CAnimManager::BlendAnimation((RpClump *)pPed->m_pRwObject, ANIM_STD_PED, ANIM_STD_DUCK_COWER, 4.0f);
        m_pDuckAnim->SetDeleteCallback(DeleteDuckAnimCB, this);
    }
    return CTaskSimpleDuck::ProcessPed(pPed);
}
