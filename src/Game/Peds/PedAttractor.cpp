#include "PedAttractor.h"
#include <stdio.h>
#include "../Maths/matrix.h"
#include "../Renderer/2DEffect.h"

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
