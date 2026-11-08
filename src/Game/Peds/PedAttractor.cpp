#include "PedAttractor.h"
#include <stdio.h>
#include "../Core/General.h"
#include "../Event/Events.h"
#include "../Maths/Maths.h"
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

bool CPedAttractor::BroadcastDeparture(CPed *pLeavingPed)
{
    int iFreeSlot = -1;
    int i;
    const int N = m_arrivedPeds.size();
    for (i = 0; i < N; i++)
    {
        CPed *pArrivedPed = m_arrivedPeds[i];
        if (pArrivedPed == pLeavingPed)
        {
            iFreeSlot = i;
            break;
        }
    }

    if (iFreeSlot < 0)
        return false;

    for (i = iFreeSlot + 1; i < N; i++)
    {
        CPed *pArrivedPed = m_arrivedPeds[i];
        const int iSlot = i - 1;
        CVector vAttractPos;
        ComputeAttractPos(iSlot, vAttractPos);
        float fAttractHeading;
        ComputeAttractHeading(iSlot, fAttractHeading);
        float fTime;
        ComputeAttractTime(iSlot, true, fTime);
        CTaskComplexSequence *pTaskSeq = new CTaskComplexSequence;
        pTaskSeq->AddTask(new CTaskSimpleStandStill(2000 * i, false, false, 8.0f));
        pTaskSeq->AddTask(new CTaskComplexGoToAttractor(this, vAttractPos, fAttractHeading, fTime, iSlot, 4));
        SetTaskForPed(pArrivedPed, pTaskSeq);
    }

    for (std::vector<CPedTaskPair>::iterator it = m_pedTaskPairs.begin(); it != m_pedTaskPairs.end(); it++)
    {
        const CPedTaskPair &r = *it;
        if (r.m_pPed == pLeavingPed)
        {
            m_pedTaskPairs.erase(it);
            break;
        }
    }

    m_arrivedPeds.erase(m_arrivedPeds.begin() + iFreeSlot);

    {
        int i;
        const int N = m_attractPeds.size();
        for (i = 0; i < N; i++)
        {
            CPed *pAttractPed = m_attractPeds[i];
            const int iSlot = ComputeFreeSlot();
            CVector vPos;
            ComputeAttractPos(iSlot, vPos);
            float fHeading;
            ComputeAttractHeading(iSlot, fHeading);
            float fTime;
            ComputeAttractTime(iSlot, false, fTime);
            SetTaskForPed(pAttractPed, new CTaskComplexGoToAttractor(this, vPos, fHeading, fTime, iSlot, 4));
        }
    }

    return true;
}

const CVector &CPedShelterAttractor::GetDisplacement(const int iSlot)
{
    if (ms_displacements.size() == 0)
    {
        for (int i = 0; i < 5; i++)
        {
            bool bDegeneratePoint = true;
            CVector v;
            while (bDegeneratePoint)
            {
                bDegeneratePoint = false;
                const float fTheta = CGeneral::GetRandomNumberInRange(0.0f, TWOPI);
                const float fCosTheta = CMaths::Cos(fTheta);
                const float fSinTheta = CMaths::Sin(fTheta);
                const float fRadius = CGeneral::GetRandomNumberInRange(0.0f, 2.0f);
                v = CVector(fCosTheta * fRadius, fSinTheta * fRadius, 0.0f);
                int j;
                const int N = ms_displacements.size();
                for (j = 0; j < N; j++)
                {
                    if ((ms_displacements[j] - v).MagnitudeSqr() < 1.0f)
                    {
                        bDegeneratePoint = true;
                        j = N;
                    }
                }
            }
            ms_displacements.push_back(v);
        }
    }
    return ms_displacements[iSlot];
}

bool CPedShelterAttractor::BroadcastDeparture(CPed *pLeavingPed)
{
    int iFreeSlot = -1;
    int i;
    const int N = m_arrivedPeds.size();
    for (i = 0; i < N; i++)
    {
        CPed *pArrivedPed = m_arrivedPeds[i];
        if (pArrivedPed == pLeavingPed)
        {
            iFreeSlot = i;
            break;
        }
    }

    if (iFreeSlot < 0)
        return false;

    for (std::vector<CPedTaskPair>::iterator it = m_pedTaskPairs.begin(); it != m_pedTaskPairs.end(); it++)
    {
        const CPedTaskPair &r = *it;
        if (r.m_pPed == pLeavingPed)
        {
            m_pedTaskPairs.erase(it);
            break;
        }
    }

    m_arrivedPeds.erase(m_arrivedPeds.begin() + iFreeSlot);

    {
        const int N = m_attractPeds.size();
        for (int i = 0; i < N; i++)
        {
            CPed *pAttractPed = m_attractPeds[i];
            const int iSlot = m_arrivedPeds.size();
            CVector vPos;
            ComputeAttractPos(iSlot, vPos);
            float fHeading;
            ComputeAttractHeading(iSlot, fHeading);
            float fTime = m_fAchieveQueueTime;
            CTask *pTask = new CTaskComplexGoToAttractor(this, vPos, fHeading, fTime, iSlot, 4);
            SetTaskForPed(pAttractPed, pTask);
        }
    }
    return true;
}

void CPedShelterAttractor::ComputeAttractPos(const int iSlot, CVector &vAttractPos) const
{
    if (m_pEffect)
    {
        const CVector &vPos = m_vPos;
        const CVector &vDelta = GetDisplacement(iSlot);
        vAttractPos = vPos + vDelta;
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

#ifdef NONMATCHING
// the original works out GetSlot's NULL into ecx (jns / xor ecx, ecx / jmp) and then tests it (cmp ecx, esi) before the
// switch, where cl jumps from the flag test straight to the loop's end and tests the pointer with add's flags; tried the
// pointer declared in the loop. CEntryExitManager::Shutdown's original has cl's form, so something else here keeps it
void CPedAttractorManager::RestoreStuffFromMem()
{
    m_seats.clear();
    m_atms.clear();
    m_stops.clear();
    m_pizzas.clear();
    m_shelters.clear();
    m_triggerScripts.clear();
    m_lookAts.clear();
    m_scripted.clear();
    m_parks.clear();
    m_steps.clear();

    CPedAttractorPool &PedAttractorPool = CPools::GetPedAttractorPool();
    CPedAttractor *pPedAttractor;
    int i = PedAttractorPool.GetSize();
    while (i--)
    {
        pPedAttractor = PedAttractorPool.GetSlot(i);
        if (pPedAttractor)
        {
            switch (pPedAttractor->GetType())
            {
            case QT_ATM:
                m_atms.push_back(pPedAttractor);
                break;
            case QT_SEAT:
                m_seats.push_back(pPedAttractor);
                break;
            case QT_BUS_STOP:
                m_stops.push_back(pPedAttractor);
                break;
            case QT_PIZZA:
                m_pizzas.push_back(pPedAttractor);
                break;
            case QT_SHELTER:
                m_shelters.push_back(pPedAttractor);
                break;
            case QT_TRIGGER_SCRIPT:
                m_triggerScripts.push_back(pPedAttractor);
                break;
            case QT_LOOK_AT:
                m_lookAts.push_back(pPedAttractor);
                break;
            case QT_SCRIPTED:
                m_scripted.push_back(pPedAttractor);
                break;
            case QT_PARK:
                m_parks.push_back(pPedAttractor);
                break;
            case QT_STEP:
                m_steps.push_back(pPedAttractor);
                break;
            }
        }
    }
}
#endif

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

CPedAttractor *CPedAttractorManager::RegisterPedWithAttractor(CPed *pPed, C2dEffect *pEffect, CEntity *pEntity,
                                                              const int iMoveState)
{
    if (CScripted2dEffects::GetIndex(pEffect) < 0 && !CEventAttractor::IsEffectActive(pEntity, pEffect))
        return NULL;

    if (IsPedRegisteredWithEffect(pPed, pEffect, pEntity))
        return NULL;

    if (pEffect->m_type != ET_PEDQUEUE)
        return NULL;

    switch (pEffect->attr.q.m_type)
    {
    case QT_SEAT:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_seats);
    case QT_ATM:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_atms);
    case QT_BUS_STOP:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_stops);
    case QT_PIZZA:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_pizzas);
    case QT_SHELTER:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_shelters);
    case QT_TRIGGER_SCRIPT:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_triggerScripts);
    case QT_LOOK_AT:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_lookAts);
    case QT_SCRIPTED:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_scripted);
    case QT_PARK:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_parks);
    case QT_STEP:
        return RegisterPed(pPed, pEffect, pEntity, iMoveState, m_steps);
    }
    return NULL;
}

bool CPedAttractorManager::BroadcastArrival(CPed *pPed, CPedAttractor *pAttractor)
{
    if (!pAttractor)
        return false;

    // Android's tests != true (cmp al, 1); this build tests it as a bool
    if (!IsPedRegisteredWithEffect(pPed))
        return false;

    switch (pAttractor->GetType())
    {
    case QT_SEAT:
        return BroadcastArrival(pPed, pAttractor, m_seats);
    case QT_ATM:
        return BroadcastArrival(pPed, pAttractor, m_atms);
    case QT_BUS_STOP:
        return BroadcastArrival(pPed, pAttractor, m_stops);
    case QT_PIZZA:
        return BroadcastArrival(pPed, pAttractor, m_pizzas);
    case QT_SHELTER:
        return BroadcastArrival(pPed, pAttractor, m_shelters);
    case QT_TRIGGER_SCRIPT:
        return BroadcastArrival(pPed, pAttractor, m_triggerScripts);
    case QT_LOOK_AT:
        return BroadcastArrival(pPed, pAttractor, m_lookAts);
    case QT_SCRIPTED:
        return BroadcastArrival(pPed, pAttractor, m_scripted);
    case QT_PARK:
        return BroadcastArrival(pPed, pAttractor, m_parks);
    case QT_STEP:
        return BroadcastArrival(pPed, pAttractor, m_steps);
    }
    return false;
}

bool CPedAttractorManager::BroadcastArrival(CPed *pPed, CPedAttractor *pInputAttractor,
                                            std::vector<CPedAttractor *> &attractors)
{
    if (!pInputAttractor)
        return false;

    CPedAttractor *pAttractor = NULL;
    int i;
    const int N = attractors.size();
    for (i = 0; i < N; i++)
    {
        CPedAttractor *p = attractors[i];
        if (p == pInputAttractor)
        {
            pAttractor = p;
            break;
        }
    }

    if (!pAttractor)
        return false;

    // Android returns true after the call; here the attractor's result is returned
    return pAttractor->BroadcastArrival(pPed);
}
