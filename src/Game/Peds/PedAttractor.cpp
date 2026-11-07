#include "PedAttractor.h"
#include <stdio.h>
#include "../Maths/matrix.h"
#include "../Renderer/2DEffect.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskGoTo.h"

// inline on PC: the attractor's constructor has their bodies
inline void CPedAttractorManager::ComputeEffectPos(const C2dEffect *pEffect, const CMatrix &mat, CVector &vPos)
{
    vPos.FromMultiply(mat, pEffect->m_posn);
}

inline void CPedAttractorManager::ComputeEffectUseDir(const C2dEffect *pEffect, const CMatrix &mat, CVector &vUseDir)
{
    vUseDir = Multiply3x3(mat, CVector(pEffect->attr.q.m_useDir));
}

inline void CPedAttractorManager::ComputeEffectQueueDir(const C2dEffect *pEffect, const CMatrix &mat,
                                                        CVector &vQueueDir)
{
    vQueueDir = Multiply3x3(mat, CVector(pEffect->attr.q.m_queueDir));
}

// inline on PC: RegisterPed and the broadcasts have their bodies
inline int CPedAttractor::ComputeFreeSlot() const
{
    return m_arrivedPeds.size();
}

inline int CPedAttractor::GetNoOfRegisteredPeds() const
{
    return m_arrivedPeds.size() + m_attractPeds.size();
}

inline void CPedAttractor::ComputeAttractTime(const int iSlot, bool bHasArrived, float &fAttractTime) const
{
    if (bHasArrived)
        fAttractTime = m_fAchieveQueueShuffleTime;
    else
        fAttractTime = m_fAchieveQueueTime;
}

CPedAttractor::CPedAttractor(C2dEffect *pEffect, CEntity *pEntity, const int iMoveState, const int iMaxNoOfPeds,
                             const float fSpacing, const float fAchieveQueueTime, const float fAchieveQueueShuffleTime,
                             const float fArriveRange, const float fHeadingRange, const float fDeltaPos,
                             const float fDeltaHeading)
    : m_pEffect(pEffect),
      m_pEntity(pEntity),
      m_iMaxNoOfPeds(iMaxNoOfPeds),
      m_fSpacing(fSpacing),
      m_fAchieveQueueTime(fAchieveQueueTime),
      m_fAchieveQueueShuffleTime(fAchieveQueueShuffleTime),
      m_fArriveRange(fArriveRange),
      m_fHeadingRange(fHeadingRange),
      m_fDeltaPos(fDeltaPos),
      m_fDeltaHeading(fDeltaHeading),
      m_iMoveState(iMoveState)
{
    if (m_pEntity)
        m_pEntity->RegisterReference(&m_pEntity);

    {
        CMatrix m;
        if (m_pEntity)
            m = m_pEntity->GetMatrix();
        else
            m.SetScale(1.0f);
        CPedAttractorManager::ComputeEffectPos(pEffect, m, m_vPos);
        CPedAttractorManager::ComputeEffectQueueDir(pEffect, m, m_vQueueDir);
        CPedAttractorManager::ComputeEffectUseDir(pEffect, m, m_vUseDir);

        sprintf(m_scriptName, m_pEffect->attr.q.m_scriptName);
    }
}

void CPedAttractor::SetTaskForPed(CPed *pPed, CTask *pTask)
{
    int i;
    const int N = m_pedTaskPairs.size();
    for (i = 0; i < N; i++)
    {
        CPedTaskPair &pedTaskPair = m_pedTaskPairs[i];
        if (pedTaskPair.m_pPed == pPed)
        {
            if (!pedTaskPair.m_bUsedTask && pedTaskPair.m_pTask)
            {
                std::vector<const CTask *>::iterator it = ms_tasks.begin();
                while (it != ms_tasks.end())
                {
                    if (*it == pedTaskPair.m_pTask)
                    {
                        ms_tasks.erase(it);
                        break;
                    }
                    it++;
                }
                delete pedTaskPair.m_pTask;
            }
            pedTaskPair.m_pTask = pTask;
            pedTaskPair.m_bUsedTask = false;
            ms_tasks.push_back(pedTaskPair.m_pTask);
            return;
        }
    }

    CPedTaskPair pedTaskPair(pPed, pTask, -1);
    m_pedTaskPairs.push_back(pedTaskPair);
    ms_tasks.push_back(pedTaskPair.m_pTask);
}

bool CPedAttractor::RegisterPed(CPed *pPed)
{
    for (std::vector<CPed *>::iterator it = m_attractPeds.begin(); it != m_attractPeds.end(); it++)
    {
        if (*it == pPed)
        {
            m_attractPeds.erase(it);
            return false;
        }
    }

    if (GetNoOfRegisteredPeds() >= m_iMaxNoOfPeds)
        return false;

    {
        m_attractPeds.push_back(pPed);
        const int iSlot = ComputeFreeSlot();
        CVector vAttractPos;
        ComputeAttractPos(iSlot, vAttractPos);
        float fAttractHeading;
        ComputeAttractHeading(iSlot, fAttractHeading);
        float fAttractTime;
        ComputeAttractTime(iSlot, false, fAttractTime);
        SetTaskForPed(
            pPed, new CTaskComplexGoToAttractor(this, vAttractPos, fAttractHeading, fAttractTime, iSlot, m_iMoveState));
    }
    return true;
}

bool CPedAttractor::BroadcastArrival(CPed *pPed)
{
    bool bHasAlreadyArrived = false;
    std::vector<CPed *>::iterator it = m_arrivedPeds.begin();
    while (it != m_arrivedPeds.end())
    {
        CPed *p = *it;
        if (p == pPed)
        {
            bHasAlreadyArrived = true;
            break;
        }
        it++;
    }

    if (!bHasAlreadyArrived)
    {
        m_arrivedPeds.push_back(pPed);

        it = m_attractPeds.begin();
        while (it != m_attractPeds.end())
        {
            CPed *p = *it;
            if (p == pPed)
            {
                it = m_attractPeds.erase(it);
                break;
            }
            it++;
        }

        it = m_attractPeds.begin();
        while (it != m_attractPeds.end())
        {
            CPed *p = *it;
            it++;
            const int iSlot = ComputeFreeSlot();
            CVector vPos;
            ComputeAttractPos(iSlot, vPos);
            float fHeading;
            ComputeAttractHeading(iSlot, fHeading);
            float fTime;
            ComputeAttractTime(iSlot, false, fTime);
            SetTaskForPed(p, new CTaskComplexGoToAttractor(this, vPos, fHeading, fTime, iSlot, 4));
        }
    }

    if (IsAtHeadOfQueue(pPed))
    {
        if (GetType() == QT_SCRIPTED)
            SetTaskForPed(pPed, new CTaskComplexUsePairedAttractor(this));
        else
            SetTaskForPed(pPed, new CTaskComplexUseAttractor(this));
    }
    else
        SetTaskForPed(pPed, new CTaskComplexWaitAtAttractor(this, GetQueueSlot(pPed)));

    return true;
}

const int CPedShelterAttractor::ms_iMaxSlots = 5;
const float CPedAttractorManager::ms_fInfluenceCosTheta = 0.25f;

const int CPedAtmAttractor::ms_iMaxSlots = 5;
const float CPedAtmAttractor::ms_fSpacing = 1.0f;
const float CPedAtmAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedAtmAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedAtmAttractor::ms_fArriveRange = 0.2f;
const float CPedAtmAttractor::ms_fHeadingRange = 0.15f;
const float CPedAtmAttractor::ms_fDeltaPos = 0.1f;
const float CPedAtmAttractor::ms_fDeltaHeading = 0.1f;

const int CPedSeatAttractor::ms_iMaxSlots = 1;
const float CPedSeatAttractor::ms_fSpacing = 1.0f;
const float CPedSeatAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedSeatAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedSeatAttractor::ms_fArriveRange = 0.125f;
const float CPedSeatAttractor::ms_fHeadingRange = 0.1f;
const float CPedSeatAttractor::ms_fDeltaPos = 0.1f;
const float CPedSeatAttractor::ms_fDeltaHeading = 0.1f;

const int CPedStopAttractor::ms_iMaxSlots = 5;
const float CPedStopAttractor::ms_fSpacing = 1.0f;
const float CPedStopAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedStopAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedStopAttractor::ms_fArriveRange = 0.2f;
const float CPedStopAttractor::ms_fHeadingRange = 0.1f;
const float CPedStopAttractor::ms_fDeltaPos = 0.1f;
const float CPedStopAttractor::ms_fDeltaHeading = 0.1f;

const int CPedPizzaAttractor::ms_iMaxSlots = 5;
const float CPedPizzaAttractor::ms_fSpacing = 1.0f;
const float CPedPizzaAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedPizzaAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedPizzaAttractor::ms_fArriveRange = 0.2f;
const float CPedPizzaAttractor::ms_fHeadingRange = 0.1f;
const float CPedPizzaAttractor::ms_fDeltaPos = 0.1f;
const float CPedPizzaAttractor::ms_fDeltaHeading = 0.1f;
const float CPedPizzaAttractor::ms_fPizzaOrderTime = 2000.0f;

const float CPedShelterAttractor::ms_fSpacing = 1.0f;
const float CPedShelterAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedShelterAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedShelterAttractor::ms_fArriveRange = 0.5f;
const float CPedShelterAttractor::ms_fHeadingRange = 6.28f;
const float CPedShelterAttractor::ms_fDeltaPos = 0.1f;
const float CPedShelterAttractor::ms_fDeltaHeading = 0.1f;

const int CPedTriggerScriptAttractor::ms_iMaxSlots = 1;
const float CPedTriggerScriptAttractor::ms_fSpacing = 1.0f;
const float CPedTriggerScriptAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedTriggerScriptAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedTriggerScriptAttractor::ms_fArriveRange = 0.125f;
const float CPedTriggerScriptAttractor::ms_fHeadingRange = 0.1f;
const float CPedTriggerScriptAttractor::ms_fDeltaPos = 0.1f;
const float CPedTriggerScriptAttractor::ms_fDeltaHeading = 0.1f;

const int CPedLookAtAttractor::ms_iMaxSlots = 1;
const float CPedLookAtAttractor::ms_fSpacing = 1.0f;
const float CPedLookAtAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedLookAtAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedLookAtAttractor::ms_fArriveRange = 0.125f;
const float CPedLookAtAttractor::ms_fHeadingRange = 0.1f;
const float CPedLookAtAttractor::ms_fDeltaPos = 0.1f;
const float CPedLookAtAttractor::ms_fDeltaHeading = 0.1f;

const int CPedScriptedAttractor::ms_iMaxSlots = 1;
const float CPedScriptedAttractor::ms_fSpacing = 1.0f;
const float CPedScriptedAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedScriptedAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedScriptedAttractor::ms_fArriveRange = 0.125f;
const float CPedScriptedAttractor::ms_fHeadingRange = 0.1f;
const float CPedScriptedAttractor::ms_fDeltaPos = 0.1f;
const float CPedScriptedAttractor::ms_fDeltaHeading = 0.1f;

const int CPedParkAttractor::ms_iMaxSlots = 1;
const float CPedParkAttractor::ms_fSpacing = 1.0f;
const float CPedParkAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedParkAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedParkAttractor::ms_fArriveRange = 0.125f;
const float CPedParkAttractor::ms_fHeadingRange = 0.1f;
const float CPedParkAttractor::ms_fDeltaPos = 0.1f;
const float CPedParkAttractor::ms_fDeltaHeading = 0.1f;

const int CPedStepAttractor::ms_iMaxSlots = 1;
const float CPedStepAttractor::ms_fSpacing = 1.0f;
const float CPedStepAttractor::ms_fAchieveQueueTime = 30000.0f;
const float CPedStepAttractor::ms_fAchieveQueueShuffleTime = 3000.0f;
const float CPedStepAttractor::ms_fArriveRange = 0.125f;
const float CPedStepAttractor::ms_fHeadingRange = 0.1f;
const float CPedStepAttractor::ms_fDeltaPos = 0.1f;
const float CPedStepAttractor::ms_fDeltaHeading = 0.1f;

const float CPedAttractorManager::ms_fSearchDistance = 15.0f;
const float CPedAttractorManager::ms_fInfluenceDistance = 10.0f;

CPedAttractorManager *GetPedAttractorManager()
{
    static CPedAttractorManager *p = NULL;
    if (p == NULL)
    {
        p = new CPedAttractorManager;
    }
    return p;
}

CPedAttractor *CPedAttractorManager::RegisterPed(CPed *pPed, C2dEffect *pEffect, CEntity *pEntity, const int iMoveState,
                                                 std::vector<CPedAttractor *> &attractors)
{
    CPedAttractor *pAttractor = NULL;
    int i;
    const int N = attractors.size();
    for (i = 0; i < N; i++)
    {
        CPedAttractor *p = attractors[i];
        if (p->GetEffect() == pEffect && p->GetEntity() == pEntity)
        {
            pAttractor = p;
            break;
        }
    }

    if (pAttractor == NULL)
    {
        switch (pEffect->attr.q.m_type)
        {
        case QT_ATM:
            pAttractor = new CPedAtmAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_SEAT:
            pAttractor = new CPedSeatAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_BUS_STOP:
            pAttractor = new CPedStopAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_PIZZA:
            pAttractor = new CPedPizzaAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_SHELTER:
            pAttractor = new CPedShelterAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_TRIGGER_SCRIPT:
            pAttractor = new CPedTriggerScriptAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_LOOK_AT:
            pAttractor = new CPedLookAtAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_SCRIPTED:
            pAttractor = new CPedScriptedAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_PARK:
            pAttractor = new CPedParkAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        case QT_STEP:
            pAttractor = new CPedStepAttractor(pEffect, pEntity, iMoveState);
            attractors.push_back(pAttractor);
            break;
        default:
            break;
        }
    }

    if (pAttractor)
        pAttractor->RegisterPed(pPed);

    return pAttractor;
}
