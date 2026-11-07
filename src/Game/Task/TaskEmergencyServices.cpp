#include "TaskEmergencyServices.h"
#include "TaskAnims.h"
#include "TaskGoTo.h"
#include "../Core/General.h"
#include "../Peds/Ped.h"

CTaskComplexPresentIDToCop::CTaskComplexPresentIDToCop(CPed *pHassleCop)
    : m_pHassleCop(pHassleCop)
{
    m_pHassleCop->RegisterReference((CEntity **)&m_pHassleCop);
}

CTaskComplexPresentIDToCop::~CTaskComplexPresentIDToCop()
{
    if (m_pHassleCop)
    {
        m_pHassleCop->CleanUpOldReference((CEntity **)&m_pHassleCop);
    }
}

CTask *CTaskComplexPresentIDToCop::CreateNextSubTask(CPed *pPed)
{
    CTask *pSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING:
        pPed->Say(69, 0, 1.0f, false, false, false);
        pSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_HANDS_UP, pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_HANDS_UP:
        pSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexPresentIDToCop::CreateFirstSubTask(CPed *pPed)
{
    return CreateSubTask(CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING, pPed);
}

CTask *CTaskComplexPresentIDToCop::ControlSubTask(CPed *pPed)
{
    if (m_pHassleCop == NULL)
    {
        return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
    }
    return m_pSubTask;
}

CTask *CTaskComplexPresentIDToCop::CreateSubTask(const int iSubTaskType, const CPed *pPed) const
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_ACHIEVE_HEADING:
        pSubTask = new CTaskSimpleAchieveHeading(ComputeTargetHeading(*pPed),
                                                 CTaskSimpleAchieveHeading::ms_fHeadingChangeRateFrac,
                                                 CTaskSimpleAchieveHeading::ms_fHeadingTolerance);
        break;
    case CTaskTypes::TASK_SIMPLE_HANDS_UP:
        pSubTask = new CTaskSimpleHandsUp(3000);
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

float CTaskComplexPresentIDToCop::ComputeTargetHeading(const CPed &ped) const
{
    float fHeading = CGeneral::GetRadianAngleBetweenPoints(m_pHassleCop->GetPosition().x, m_pHassleCop->GetPosition().y,
                                                           ped.GetPosition().x, ped.GetPosition().y);
    fHeading = CGeneral::LimitRadianAngle(fHeading);
    return fHeading;
}
