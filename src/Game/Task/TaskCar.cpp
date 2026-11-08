#include <float.h>
#include "TaskCar.h"
#include "../Collision/ColModel.h"
#include "../Control/Route.h"
#include "../Control/autopilot.h"
#include "../Control/carai.h"
#include "../Control/carctrl.h"
#include "../Control/script.h"
#include "../Core/Timer.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Renderer/HierarchyIds.h"
#include "../Vehicles/Vehicle.h"
#include "TaskBasic.h"
#include "TaskCarAccessories.h"
#include "TaskCarUtils.h"
#include "TaskGoTo.h"

// Out of line in the original (6402f0); its body has to be seen here for
// CTaskComplexEnterAnyCarAsDriver::CreateFirstSubTask to inline it
CTaskComplexEnterCarAsDriver::CTaskComplexEnterCarAsDriver(CVehicle *pTargetVehicle)
    : CTaskComplexEnterCar(pTargetVehicle, true, false, false, false)
{
}

CTaskComplexCarDrive::CTaskComplexCarDrive(CVehicle *pVehicle, const float fCruiseSpeed, const int iDesiredCarModel,
                                           const int iDrivingStyle)
    : CTaskComplex(),
      m_pVehicle(pVehicle),
      m_fCruiseSpeed(fCruiseSpeed),
      m_iDesiredCarModel(iDesiredCarModel),
      m_iDrivingStyle(iDrivingStyle),
      m_bAsDriver(true),
      m_bIsCarSetUp(false)
{
    if (m_pVehicle)
        m_pVehicle->RegisterReference((CEntity **)&m_pVehicle);
}

CTaskComplexCarDrive::CTaskComplexCarDrive(CVehicle *pVehicle)
    : CTaskComplex(),
      m_pVehicle(pVehicle),
      m_fCruiseSpeed(0.0f),
      m_iDesiredCarModel(-1),
      m_iDrivingStyle(0),
      m_bAsDriver(true),
      m_bIsCarSetUp(false)
{
    if (m_pVehicle)
        m_pVehicle->RegisterReference((CEntity **)&m_pVehicle);
}

CTaskComplexCarDrive::~CTaskComplexCarDrive()
{
    if (m_pVehicle)
    {
        if (m_bIsCarSetUp)
        {
            m_pVehicle->AutoPilot.DrivingMode = m_origDrivingMode;
            m_pVehicle->AutoPilot.Mission = m_origMission;
            m_pVehicle->AutoPilot.CruiseSpeed = m_origCruiseSpeed;
        }
        if (m_pVehicle)
            m_pVehicle->CleanUpOldReference((CEntity **)&m_pVehicle);
    }
}

CTask *CTaskComplexCarDrive::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE:
        pNextSubTask = CreateFirstSubTask(pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER:
        if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed);
        else
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_ANY_CAR_AS_DRIVER, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER:
        if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed);
        else
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_LEAVE_ANY_CAR:
        if (m_pVehicle == NULL)
        {
            if (m_bAsDriver)
                pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_ANY_CAR_AS_DRIVER, pPed);
            else
                pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        }
        else if (m_bAsDriver)
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER, pPed);
        else
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER, pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_ANY_CAR_AS_DRIVER:
        if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
        {
            if (m_pVehicle)
                m_pVehicle->CleanUpOldReference((CEntity **)&m_pVehicle);
            m_pVehicle = pPed->m_pMyVehicle;
            m_pVehicle->RegisterReference((CEntity **)&m_pVehicle);
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed);
        }
        else if (m_iDesiredCarModel >= 0)
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CREATE_CAR_AND_GET_IN, pPed);
        else
            pNextSubTask = CreateSubTaskCannotGetInCar(pPed);
        break;
    case CTaskTypes::TASK_SIMPLE_CREATE_CAR_AND_GET_IN:
        if (pPed->m_pMyVehicle && pPed->m_nPedFlags.bInVehicle)
        {
            m_pVehicle = pPed->m_pMyVehicle;
            m_pVehicle->RegisterReference((CEntity **)&m_pVehicle);
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed);
        }
        else
            pNextSubTask = CreateSubTaskCannotGetInCar(pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_ANY_MEANS:
        pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        break;
    }
    return pNextSubTask;
}

CTask *CTaskComplexCarDrive::CreateFirstSubTask(CPed *pPed)
{
    CTask *pFirstSubTask = NULL;
    if (m_pVehicle == NULL)
    {
        if (pPed->m_pMyVehicle && pPed->m_nPedFlags.bInVehicle)
        {
            m_pVehicle = pPed->m_pMyVehicle;
            m_pVehicle->RegisterReference((CEntity **)&m_pVehicle);
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed);
        }
        else if (m_bAsDriver)
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_ANY_CAR_AS_DRIVER, pPed);
    }
    else if (pPed->m_pMyVehicle && pPed->m_nPedFlags.bInVehicle)
    {
        if (pPed->m_pMyVehicle == m_pVehicle)
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed);
        else
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_LEAVE_ANY_CAR, pPed);
    }
    else if (m_pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
    {
        if (m_bAsDriver)
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER, pPed);
        else
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER, pPed);
    }
    else
    {
        CUpsideDownCarCheck upsideDownCarChecker;
        if (upsideDownCarChecker.IsCarUpsideDown(m_pVehicle))
        {
            if (m_bAsDriver)
                pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_ANY_CAR_AS_DRIVER, pPed);
        }
        else if (m_bAsDriver)
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER, pPed);
        else
            pFirstSubTask = CreateSubTask(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER, pPed);
    }
    return pFirstSubTask;
}

CTask *CTaskComplexCarDrive::ControlSubTask(CPed *pPed)
{
    CTask *pReturnTask = m_pSubTask;
    if (!pPed->m_pMyVehicle || !pPed->m_nPedFlags.bInVehicle)
        return pReturnTask;
    switch (m_pSubTask->GetTaskType())
    {
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE:
        pReturnTask = Drive(pPed);
        break;
    case CTaskTypes::TASK_COMPLEX_GO_TO_POINT_ANY_MEANS:
        if (pPed->m_pMyVehicle && pPed->m_nPedFlags.bInVehicle)
        {
            m_pVehicle = pPed->m_pMyVehicle;
            m_pVehicle->RegisterReference((CEntity **)&m_pVehicle);
            pReturnTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_DRIVE, pPed);
        }
        break;
    }
    return pReturnTask;
}

CTask *CTaskComplexCarDrive::CreateSubTask(const int iSubTaskType, CPed *pPed) const
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_CAR_DRIVE:
        SetUpCar();
        pSubTask = new CTaskSimpleCarDrive(m_pVehicle, NULL, false);
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER:
        pSubTask = new CTaskComplexEnterCarAsDriver(m_pVehicle);
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER:
        pSubTask = new CTaskComplexEnterCarAsPassenger(m_pVehicle, 0, false);
        break;
    case CTaskTypes::TASK_COMPLEX_ENTER_ANY_CAR_AS_DRIVER:
        pSubTask = new CTaskComplexEnterAnyCarAsDriver();
        break;
    case CTaskTypes::TASK_COMPLEX_LEAVE_ANY_CAR:
        pSubTask = new CTaskComplexLeaveAnyCar(0, true, false);
        break;
    case CTaskTypes::TASK_SIMPLE_CREATE_CAR_AND_GET_IN:
        pSubTask = new CTaskSimpleCreateCarAndGetIn(pPed->GetPosition(), m_iDesiredCarModel);
        break;
    case CTaskTypes::TASK_COMPLEX_WANDER:
        pSubTask = CTaskComplexWander::GetWanderTaskByPedType(*pPed);
        break;
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexCarDrive::CreateSubTaskCannotGetInCar(CPed *pPed) const
{
    return CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
}

CTask *CTaskComplexCarDrive::Drive(CPed *pPed)
{
    return m_pSubTask;
}

void CTaskComplexCarDrive::SetUpCar() const
{
    m_origDrivingMode = m_pVehicle->AutoPilot.DrivingMode;
    m_origMission = m_pVehicle->AutoPilot.Mission;
    m_origCruiseSpeed = m_pVehicle->AutoPilot.CruiseSpeed;
    m_bIsCarSetUp = true;
}

CTaskComplexCarDriveWander::CTaskComplexCarDriveWander(CVehicle *pVehicle, const int iDrivingStyle,
                                                       const float fCruiseSpeed)
    : CTaskComplexCarDrive(pVehicle, fCruiseSpeed, -1, iDrivingStyle)
{
}

CTaskComplexCarDriveWander::~CTaskComplexCarDriveWander()
{
}

void CTaskComplexCarDriveWander::SetUpCar() const
{
    CTaskComplexCarDrive::SetUpCar();
    if (!CCarCtrl::bCarIsBeingCreated)
    {
        CCarCtrl::JoinCarWithRoadSystem(m_pVehicle);
        m_pVehicle->SetStatus(STATUS_PHYSICS);
        m_pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_CRUISE;
        m_pVehicle->AutoPilot.CruiseSpeed = m_fCruiseSpeed;
        m_pVehicle->AutoPilot.ActualSpeed = m_pVehicle->AutoPilot.CruiseSpeed;
        m_pVehicle->AutoPilot.DrivingMode = m_iDrivingStyle;
    }
    m_pVehicle->SetEngineOn(true);
    m_pVehicle->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds();
}

CTask *CTaskComplexCarDriveWander::CreateSubTaskCannotGetInCar(CPed *pPed) const
{
    return CreateSubTask(CTaskTypes::TASK_COMPLEX_WANDER, pPed);
}

CTaskComplexCarDriveMission::CTaskComplexCarDriveMission(CVehicle *pVehicle, CEntity *pTargetEntity, const int iMission,
                                                         const int iDrivingStyle, const float fCruiseSpeed)
    : CTaskComplexCarDrive(pVehicle, fCruiseSpeed, -1, iDrivingStyle),
      m_pTargetEntity(pTargetEntity),
      m_iMission(iMission)
{
    if (m_pTargetEntity)
        m_pTargetEntity->RegisterReference(&m_pTargetEntity);
}

CTaskComplexCarDriveMission::~CTaskComplexCarDriveMission()
{
    if (m_pTargetEntity)
        m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
}

void CTaskComplexCarDriveMission::SetUpCar() const
{
    CTaskComplexCarDrive::SetUpCar();
    CCarCtrl::JoinCarWithRoadSystem(m_pVehicle);
    m_pVehicle->SetStatus(STATUS_PHYSICS);
    m_pVehicle->AutoPilot.Mission = m_iMission;
    m_pVehicle->AutoPilot.CruiseSpeed = m_fCruiseSpeed;
    m_pVehicle->AutoPilot.ActualSpeed = m_pVehicle->AutoPilot.CruiseSpeed;
    m_pVehicle->AutoPilot.DrivingMode = m_iDrivingStyle;
    m_pVehicle->AutoPilot.pTargetEntity = m_pTargetEntity;
    m_pVehicle->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds();
    if (m_pTargetEntity)
        m_pTargetEntity->RegisterReference(&m_pVehicle->AutoPilot.pTargetEntity);
    m_pVehicle->SetEngineOn(true);
}

const float CTaskComplexDriveToPoint::ms_fSlowDownDistance = 3.0f;
const float CTaskComplexDriveToPoint::ms_fBlockedTargetDistance = 6.0f;

CTaskComplexDriveToPoint::CTaskComplexDriveToPoint(CVehicle *pVehicle, const CVector &vTarget, const float fCruiseSpeed,
                                                   const int iMode, const int iDesiredCarModel,
                                                   const float fTargetRadius, const int iDrivingStyle)
    : CTaskComplexCarDrive(pVehicle, fCruiseSpeed, iDesiredCarModel, iDrivingStyle),
      m_vTarget(vTarget),
      m_iMode(iMode),
      m_fTargetRadius(fTargetRadius),
      m_bAchievedTarget(false)
{
}

CTaskComplexDriveToPoint::~CTaskComplexDriveToPoint()
{
}

CTask *CTaskComplexDriveToPoint::CreateSubTaskCannotGetInCar(CPed *pPed) const
{
    return new CTaskComplexGoToPointAnyMeans(PEDMOVE_RUN, m_vTarget, CTaskComplexGoToPointAnyMeans::ms_fTargetRadius,
                                             m_iDesiredCarModel);
}

void CTaskComplexDriveToPoint::SetUpCar() const
{
    CTaskComplexCarDrive::SetUpCar();
    const bool bSetCruiseSpeed = m_fCruiseSpeed > 0.0f;
    if (bSetCruiseSpeed)
        m_pVehicle->AutoPilot.CruiseSpeed = m_fCruiseSpeed;
    m_pVehicle->AutoPilot.DrivingMode = m_iDrivingStyle;
    m_pVehicle->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds();
}

CTask *CTaskComplexDriveToPoint::Drive(CPed *pPed)
{
    CTask *pReturnTask = m_pSubTask;

    CVector vDiff;
    vDiff.FromSubtract(m_vTarget, m_pVehicle->GetPosition());
    const float fDistance = vDiff.Magnitude();
    if (fDistance < m_fTargetRadius)
    {
        m_pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
        m_bAchievedTarget = true;
        pReturnTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
    }
    else if (fDistance < ms_fSlowDownDistance && m_pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_NONE)
    {
        m_bAchievedTarget = true;
        pReturnTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
    }
    else
    {
        if (m_pVehicle->AutoPilot.CruiseSpeed == 0)
            m_pVehicle->AutoPilot.CruiseSpeed = m_fCruiseSpeed;
        if (IsTargetBlocked(pPed))
        {
            m_bAchievedTarget = true;
            pReturnTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
        }
        else
        {
            // m_iMode's values have no names in the DWARF; the original has case 2 before case 1
            switch (m_iMode)
            {
            case 0:
                CCarAI::GetCarToGoToCoors(m_pVehicle, &m_vTarget, m_iDrivingStyle, false);
                break;
            case 2:
                CCarAI::GetCarToGoToCoorsStraightLine(m_pVehicle, &m_vTarget, m_iDrivingStyle, false);
                break;
            case 1:
                CCarAI::GetCarToGoToCoorsAccurate(m_pVehicle, &m_vTarget, m_iDrivingStyle, false);
                break;
            case 3:
                CCarAI::GetCarToGoToCoorsRacing(m_pVehicle, &m_vTarget, m_iDrivingStyle, false);
                break;
            }
        }
    }
    return pReturnTask;
}

bool CTaskComplexDriveToPoint::IsTargetBlocked(CPed *pPed) const
{
    CVector vDiff;
    vDiff.FromSubtract(pPed->GetPosition(), m_vTarget);
    const float f2 = vDiff.MagnitudeSqr();
    if (f2 > ms_fBlockedTargetDistance * ms_fBlockedTargetDistance)
        return false;
    // 16 is CEntityScanner::MAX_NUM_ENTITIES: CEntityScanner isn't declared yet
    CPedIntelligence *pIntelligence = pPed->GetPedIntelligence();
    if (IsTargetBlocked(pPed, pIntelligence->GetNearbyPeds(), 16))
        return true;
    if (IsTargetBlocked(pPed, pIntelligence->GetNearbyVehicles(), 16))
        return true;
    return false;
}

// Whether something stands on the target closely enough to keep the ped's vehicle from reaching it
bool CTaskComplexDriveToPoint::IsTargetBlocked(CPed *pPed, CEntity **ppEntities, const int N) const
{
    if (pPed->m_pMyVehicle == NULL)
        return false;

    const float fVehicleRadius = CModelInfo::GetColModel(pPed->m_pMyVehicle->GetModelIndex()).GetBoundRadius();
    const CVector &vVehPos = pPed->m_pMyVehicle->GetPosition();
    CVector vDiffToTarget;
    vDiffToTarget.FromSubtract(vVehPos, m_vTarget);
    const float f2ToTarget = vDiffToTarget.MagnitudeSqr();
    int i;
    for (i = 0; i < N; i++)
    {
        CEntity *pEntity = ppEntities[i];
        if (pEntity && pEntity != pPed->m_pMyVehicle)
        {
            CVector vDiff;
            vDiff.FromSubtract(pEntity->GetPosition(), m_vTarget);
            float f2 = vDiff.MagnitudeSqr();
            const float fRadius = CModelInfo::GetColModel(pEntity->GetModelIndex()).GetBoundRadius();
            if (f2 < fRadius * fRadius)
            {
                const float fRadiusSum = fVehicleRadius + fRadius;
                if (f2ToTarget < fRadiusSum * fRadiusSum * 1.5)
                    return true;
            }
        }
    }
    return false;
}

CTaskComplexDrivePointRoute::CTaskComplexDrivePointRoute(CVehicle *pVehicle, const CPointRoute &route,
                                                         const float fCruiseSpeed, const int iMode,
                                                         const int iDesiredCarModel, const float fTargetRadius,
                                                         const int iDrivingStyle)
    : CTaskComplex(),
      m_pVehicle(pVehicle),
      m_pRoute(new CPointRoute(route)),
      m_fCruiseSpeed(fCruiseSpeed),
      m_iMode(iMode),
      m_iDesiredCarModel(iDesiredCarModel),
      m_fTargetRadius(fTargetRadius),
      m_iDrivingStyle(iDrivingStyle),
      m_iProgress(0)
{
}

CTaskComplexDrivePointRoute::~CTaskComplexDrivePointRoute()
{
    delete m_pRoute;
}

CTask *CTaskComplexDrivePointRoute::CreateNextSubTask(CPed *pPed)
{
    m_iProgress++;
    CTask *pNextSubTask = NULL;
    if (m_iProgress == m_pRoute->GetSize())
    {
        pNextSubTask = NULL;
    }
    else
    {
        pNextSubTask = new CTaskComplexDriveToPoint(m_pVehicle, m_pRoute->Get(m_iProgress), m_fCruiseSpeed, m_iMode,
                                                    m_iDesiredCarModel, m_fTargetRadius, m_iDrivingStyle);
    }
    return pNextSubTask;
}

CTask *CTaskComplexDrivePointRoute::CreateFirstSubTask(CPed *pPed)
{
    return new CTaskComplexDriveToPoint(m_pVehicle, m_pRoute->Get(m_iProgress), m_fCruiseSpeed, m_iMode,
                                        m_iDesiredCarModel, m_fTargetRadius, m_iDrivingStyle);
}

CTask *CTaskComplexDrivePointRoute::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

CTaskComplexEnterAnyCarAsDriver::CTaskComplexEnterAnyCarAsDriver()
    : CTaskComplex()
{
}

CTaskComplexEnterAnyCarAsDriver::~CTaskComplexEnterAnyCarAsDriver()
{
}

CTask *CTaskComplexEnterAnyCarAsDriver::CreateNextSubTask(CPed *pPed)
{
    return NULL;
}

CTask *CTaskComplexEnterAnyCarAsDriver::CreateFirstSubTask(CPed *pPed)
{
    CVehicle *pNearestVehicle = pPed->GetPedIntelligence()->GetClosestVehicleInRange();
    if (pNearestVehicle && CCarEnterExit::IsVehicleStealable(*pNearestVehicle, *pPed))
        return new CTaskComplexEnterCarAsDriver(pNearestVehicle);
    else
    {
        pNearestVehicle = NULL;
        CEntity **ppVehicles = pPed->GetPedIntelligence()->GetNearbyVehicles();
        float fDist2 = FLT_MAX;
        int i;
        const int N = 16;  // CEntityScanner::MAX_NUM_ENTITIES: CEntityScanner isn't declared yet
        for (i = 0; i < N; i++)
        {
            CEntity *p = ppVehicles[i];
            if (p)
            {
                CVehicle *pVehicle = (CVehicle *)p;
                CVector vDiff;
                vDiff.FromSubtract(pPed->GetPosition(), pVehicle->GetPosition());
                const float f2 = vDiff.MagnitudeSqr();
                if (f2 < fDist2 && CCarEnterExit::IsVehicleStealable(*pVehicle, *pPed))
                {
                    fDist2 = f2;
                    pNearestVehicle = pVehicle;
                }
            }
        }
        if (pNearestVehicle)
            return new CTaskComplexEnterCarAsDriver(pNearestVehicle);
        return new CTaskSimpleNone();
    }
}

CTask *CTaskComplexEnterAnyCarAsDriver::ControlSubTask(CPed *pPed)
{
    return m_pSubTask;
}

CTaskComplexShuffleSeats::CTaskComplexShuffleSeats(CVehicle *pTargetVehicle)
    : CTaskComplex(),
      m_pTargetVehicle(pTargetVehicle),
      m_pTaskUtilityLineUpPedWithCar(NULL),
      m_bIsAborting(false)
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
}

CTaskComplexShuffleSeats::~CTaskComplexShuffleSeats()
{
    if (m_pTargetVehicle)
        m_pTargetVehicle->CleanUpOldReference((CEntity **)&m_pTargetVehicle);
    delete m_pTaskUtilityLineUpPedWithCar;
}

bool CTaskComplexShuffleSeats::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    if (iPriority == ABORT_PRIORITY_IMMEDIATE)
        return m_pSubTask->MakeAbortable(pPed, iPriority, pEvent);
    return false;
}

CTask *CTaskComplexShuffleSeats::CreateSubTask(const int iSubTaskType, CPed *pPed)
{
    CTask *pSubTask = NULL;
    switch (iSubTaskType)
    {
    case CTaskTypes::TASK_SIMPLE_CAR_SHUFFLE:
        pSubTask = new CTaskSimpleCarShuffle(m_pTargetVehicle, m_iStartDoor, m_pTaskUtilityLineUpPedWithCar);
        break;
    case CTaskTypes::TASK_SIMPLE_CAR_SET_PED_IN_AS_DRIVER:
        m_pTargetVehicle->RemovePassenger(pPed);
        pSubTask = new CTaskSimpleCarSetPedInAsDriver(m_pTargetVehicle, m_pTaskUtilityLineUpPedWithCar);
        break;
    case CTaskTypes::TASK_SIMPLE_CAR_SET_PED_IN_AS_PASSENGER:
        if (m_pTargetVehicle->pDriver == pPed)
            m_pTargetVehicle->RemoveDriver(true);
        else
            m_pTargetVehicle->RemovePassenger(pPed);
        pSubTask =
            new CTaskSimpleCarSetPedInAsPassenger(m_pTargetVehicle, m_iDestinationDoor, m_pTaskUtilityLineUpPedWithCar);
        break;
    case CTaskTypes::TASK_SIMPLE_CAR_SET_PED_OUT:
    {
        const int iTargetDoor = CCarEnterExit::ComputeTargetDoorToExit(*pPed->m_pMyVehicle, *pPed);
        pSubTask = new CTaskSimpleCarSetPedOut(pPed->m_pMyVehicle, iTargetDoor, true);
        break;
    }
    case CTaskTypes::TASK_FINISHED:
        pSubTask = NULL;
        if (pPed && !pPed->m_nPedFlags.bInVehicle)
            pPed->SetUsesCollision(true);
        break;
    }
    return pSubTask;
}

CTask *CTaskComplexShuffleSeats::CreateNextSubTask(CPed *pPed)
{
    CTask *pNextSubTask = NULL;
    if (m_bIsAborting)
    {
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_SIMPLE_CAR_SHUFFLE:
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_SET_PED_OUT, pPed);
            break;
        case CTaskTypes::TASK_SIMPLE_CAR_SET_PED_IN_AS_PASSENGER:
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_SET_PED_OUT, pPed);
            break;
        case CTaskTypes::TASK_SIMPLE_CAR_SET_PED_IN_AS_DRIVER:
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_SET_PED_OUT, pPed);
            break;
        case CTaskTypes::TASK_SIMPLE_CAR_SET_PED_OUT:
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        case CTaskTypes::TASK_NONE:
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        }
    }
    else
    {
        switch (m_pSubTask->GetTaskType())
        {
        case CTaskTypes::TASK_SIMPLE_CAR_SHUFFLE:
            switch (m_iStartDoor)
            {
            case CAR_DOOR_LF:
                m_iDestinationDoor = CAR_DOOR_RF;
                break;
            case CAR_DOOR_RF:
                m_iDestinationDoor = CAR_DOOR_LF;
                break;
            case CAR_DOOR_LR:
                m_iDestinationDoor = CAR_DOOR_RR;
                break;
            case CAR_DOOR_RR:
                m_iDestinationDoor = CAR_DOOR_LR;
                break;
            }
            if (m_iDestinationDoor == CAR_DOOR_LF)
            {
                if (m_pTargetVehicle->pDriver == NULL)
                    pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_SET_PED_IN_AS_DRIVER, pPed);
                else
                    pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            }
            else
            {
                const int index =
                    CCarEnterExit::ComputePassengerIndexFromCarDoor(*m_pTargetVehicle, m_iDestinationDoor);
                if (m_pTargetVehicle->pPassengers[index] == NULL)
                    pNextSubTask = CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_SET_PED_IN_AS_PASSENGER, pPed);
                else
                    pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            }
            break;
        case CTaskTypes::TASK_SIMPLE_CAR_SET_PED_IN_AS_PASSENGER:
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        case CTaskTypes::TASK_SIMPLE_CAR_SET_PED_IN_AS_DRIVER:
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        case CTaskTypes::TASK_SIMPLE_CAR_SET_PED_OUT:
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        case CTaskTypes::TASK_NONE:
            pNextSubTask = CreateSubTask(CTaskTypes::TASK_FINISHED, pPed);
            break;
        }
    }
    return pNextSubTask;
}

CTask *CTaskComplexShuffleSeats::CreateFirstSubTask(CPed *pPed)
{
    if (m_pTargetVehicle && CCarEnterExit::IsVehicleHealthy(*m_pTargetVehicle) &&
        CCarEnterExit::IsPedHealthy(*pPed))
    {
        CreateTaskUtilityLineUpPedWithCar(pPed);
        return CreateSubTask(CTaskTypes::TASK_SIMPLE_CAR_SHUFFLE, pPed);
    }
    return CreateSubTask(CTaskTypes::TASK_NONE, pPed);
}

CTask *CTaskComplexShuffleSeats::ControlSubTask(CPed *pPed)
{
    CTask *pReturnSubTask = m_pSubTask;
    // the type is read and not used (no local in the DWARF)
    m_pSubTask->GetTaskType();
    if (!m_pTargetVehicle || !CCarEnterExit::IsVehicleHealthy(*m_pTargetVehicle) ||
        !CCarEnterExit::IsPedHealthy(*pPed))
    {
        m_bIsAborting = true;
        m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_LEISURE, NULL);
    }
    return pReturnSubTask;
}

void CTaskComplexShuffleSeats::CreateTaskUtilityLineUpPedWithCar(CPed *pPed)
{
    CVector vInitialBlendVector;
    if (m_pTargetVehicle->pDriver == pPed)
        m_iStartDoor = CAR_DOOR_LF;
    else if (m_pTargetVehicle->pPassengers[0] == pPed)
        m_iStartDoor = CAR_DOOR_RF;
    else if (m_pTargetVehicle->pPassengers[1] == pPed)
        m_iStartDoor = CAR_DOOR_LR;
    else
        m_iStartDoor = CAR_DOOR_RR;
    vInitialBlendVector.FromSubtract(CCarEnterExit::GetPositionToOpenCarDoor(*m_pTargetVehicle, m_iStartDoor),
                                     pPed->GetPosition());
    const int iBlendTime = 600;
    m_pTaskUtilityLineUpPedWithCar = new CTaskUtilityLineUpPedWithCar(vInitialBlendVector, iBlendTime, 0, m_iStartDoor);
}

CTaskSimpleCarSetTempAction::CTaskSimpleCarSetTempAction(CVehicle *pTargetVehicle, const int iAction, const int iTime)
    : CTaskSimpleCarDrive(pTargetVehicle, NULL, false),
      m_iAction(iAction),
      m_iTime(iTime)
{
}

CTaskSimpleCarSetTempAction::~CTaskSimpleCarSetTempAction()
{
}

bool CTaskSimpleCarSetTempAction::MakeAbortable(CPed *pPed, const int iPriority, const CEvent *pEvent)
{
    const bool b = CTaskSimpleCarDrive::MakeAbortable(pPed, iPriority, pEvent);
    if (b && m_pTargetVehicle)
    {
        m_pTargetVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_NONE;
        m_pTargetVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds();
    }
    return b;
}

bool CTaskSimpleCarSetTempAction::ProcessPed(CPed *pPed)
{
    if (!m_pTargetVehicle)
    {
        m_pTargetVehicle = pPed->m_pMyVehicle;
        if (m_pTargetVehicle)
            m_pTargetVehicle->RegisterReference((CEntity **)&m_pTargetVehicle);
    }
    const bool b = CTaskSimpleCarDrive::ProcessPed(pPed);
    if (b && m_pTargetVehicle)
    {
        m_pTargetVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_NONE;
        m_pTargetVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds();
        return true;
    }
    if (m_pTargetVehicle && m_iAction)
    {
        m_pTargetVehicle->AutoPilot.TempAction = m_iAction;
        m_pTargetVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + m_iTime;
        m_iAction = CAutoPilot::TEMPACT_NONE;
        return false;
    }
    if (m_pTargetVehicle && m_pTargetVehicle->AutoPilot.TempAction == CAutoPilot::TEMPACT_NONE)
        return true;
    return false;
}
