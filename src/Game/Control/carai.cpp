#include "carai.h"
#include "carctrl.h"
#include "record.h"
#include "trafficlights.h"
#include "../Core/General.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Core/Wanted.h"
#include "../Core/player.h"
#include "../Event/Events.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/PopCycle.h"
#include "../Peds/copped.h"
#include "../Renderer/HierarchyIds.h"
#include "../Renderer/zonecull.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskAttack.h"
#include "../Task/TaskCarAccessories.h"
#include "../Task/TaskCar.h"
#include "../Task/TaskEmergencyServices.h"
#include "../Task/TaskPolice.h"
#include "../Task/TaskTypes.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"
#include "../Core/ModelIds.h"

// only UpdateCarAI (a draft, compiled in the matching build) uses these: FindSwitchDistanceClose is inlined everywhere
// it's called, and its out-of-line copy is 41bf50
const float CCarAI::ms_fAchievePointRadius = 3.0f;
const float CCarAI::ms_fAccurateAchievePointRadius = 1.0f;

float CCarAI::FindSwitchDistanceClose(CVehicle *pVehicle)
{
    return pVehicle->AutoPilot.AISwitchToStraightLineDistance;
}

float CCarAI::FindSwitchDistanceFar(CVehicle *pVehicle)
{
    if (pVehicle->GetIsLawEnforcer())
        return 50.0f;

    return pVehicle->AutoPilot.AISwitchToStraightLineDistance + 5.0f;
}

// 0x41C050: here, before AddPoliceCarOccupants, where Android has it after TellCarToFollowOtherCar
void CCarAI::CarHasReasonToStop(CVehicle *pVehicle)
{
    pVehicle->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds();
}

void CCarAI::AddPoliceCarOccupants(CVehicle *pVehicle, bool bAlwaysCreatePassenger)
{
    CPed *pPolice;

    if (pVehicle->m_nVehicleFlags.bOccupantsHaveBeenGenerated)
        return;
    pVehicle->m_nVehicleFlags.bOccupantsHaveBeenGenerated = true;

    switch (pVehicle->GetModelIndex())
    {
    case MODEL_COPCARLA:
    case MODEL_COPCARSF:
    case MODEL_COPCARVG:
    case MODEL_COPCARRU:
    case MODEL_BARRACKS:
        pPolice = pVehicle->SetUpDriver(-1, false, false);

        if (FindPlayerPed(-1)->GetWantedLevel() > WANTED_LEVEL1)
        {
            CPed *pPolice2 = pVehicle->SetupPassenger(0, -1, false, false);

            if (FindPlayerPed(-1)->GetWantedLevel() > WANTED_LEVEL2)
            {
                if (CGeneral::GetRandomNumberInRange(0.0f, 1.0f) < 0.25f)
                    pPolice->GiveDelayedWeapon(WEAPONTYPE_SHOTGUN, 1000);
                else if (CGeneral::GetRandomNumberInRange(0.0f, 1.0f) < 0.25f)
                    pPolice2->GiveDelayedWeapon(WEAPONTYPE_SHOTGUN, 1000);
            }

            pPolice->GetPedIntelligence()->ClearTasks(true, true);
            pPolice->GetPedIntelligence()->AddTaskPrimary(
                new CTaskComplexCopInCar(pVehicle, pPolice2, FindPlayerPed(-1), true), true);
            pPolice2->GetPedIntelligence()->ClearTasks(true, true);
            pPolice2->GetPedIntelligence()->AddTaskPrimary(
                new CTaskComplexCopInCar(pVehicle, pPolice, FindPlayerPed(-1), false), true);
        }
        else if (bAlwaysCreatePassenger || CGeneral::GetRandomNumberInRange(0, 100) < 50)
        {
            pVehicle->SetupPassenger(0, -1, false, false);
        }
        break;
    case MODEL_COPBIKE:
    case MODEL_RHINO:
        pVehicle->SetUpDriver(-1, false, false);
        break;
    case MODEL_ENFORCER:
    case MODEL_FBIRANCH:
        pVehicle->SetUpDriver(-1, false, false);
        pVehicle->SetupPassenger(0, -1, false, false);
        pVehicle->SetupPassenger(1, -1, false, false);
        pVehicle->SetupPassenger(2, -1, false, false);
        break;
    case MODEL_PREDATOR:
        if (FindPlayerPed(-1)->GetWantedLevel() > WANTED_LEVEL1)
        {
            pPolice = pVehicle->SetUpDriver(-1, false, false);
            CTaskSimpleCarSetPedOut task(pVehicle, CAR_DOOR_LF, true);
            task.ProcessPed(pPolice);
            pPolice->AttachPedToEntity(pVehicle, CVector(0.0f, 3.0f, 2.0f), 0, TWOPI, WEAPONTYPE_PISTOL);
            pPolice->m_nPedFlags.bStayInSamePlace = true;
            pPolice->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexKillPedFromBoat(FindPlayerPed(-1)), false);
        }
        pVehicle->SetUpDriver(-1, false, false);
        break;
    }
}

void CCarAI::AddAmbulanceOccupants(CVehicle *pVehicle)
{
    CPed *pDriver = pVehicle->SetUpDriver(-1, false, false);
    CPed *pPassenger = pVehicle->SetupPassenger(1, -1, false, false);
    pDriver->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleCarDrive(pVehicle, NULL, false), false);
    pDriver->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexMedicTreatInjuredPed(pVehicle, pPassenger, true),
                                                  false);
    pPassenger->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleCarDrive(pVehicle, NULL, false), false);
    pPassenger->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexMedicTreatInjuredPed(pVehicle, pDriver, false),
                                                     false);
}

void CCarAI::AddFiretruckOccupants(CVehicle *pVehicle)
{
    CPed *pDriver = pVehicle->SetUpDriver(-1, false, false);
    CPed *pPassenger = pVehicle->SetupPassenger(0, -1, false, false);
    pDriver->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleCarDrive(pVehicle, NULL, false), false);
    pDriver->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexDriveFireTruck(pVehicle, pPassenger, true), false);
    pPassenger->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleCarDrive(pVehicle, NULL, false), false);
    pPassenger->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexDriveFireTruck(pVehicle, pDriver, false), false);
}

void CCarAI::TellOccupantsToLeaveCar(CVehicle *pVehicle)
{
    if (pVehicle->pDriver)
    {
        CTaskComplexCopInCar *pCopInCarTask =
            (CTaskComplexCopInCar *)pVehicle->pDriver->GetPedIntelligence()->FindTaskByType(
                CTaskTypes::TASK_COMPLEX_COP_IN_CAR);
        if (pCopInCarTask)
            pCopInCarTask->SetArrivedAtDestination();
        else
            pVehicle->pDriver->GetPedIntelligence()->AddTaskPrimary(
                new CTaskComplexLeaveCar(pVehicle, 0, 0, true, false), false);
    }

    int iTime = 100;
    for (int i = 0; i < pVehicle->m_nMaxPassengers; i++)
    {
        if (pVehicle->pPassengers[i])
        {
            CTaskComplexCopInCar *pCopInCarTask =
                (CTaskComplexCopInCar *)pVehicle->pPassengers[i]->GetPedIntelligence()->FindTaskByType(
                    CTaskTypes::TASK_COMPLEX_COP_IN_CAR);
            if (pCopInCarTask)
                pCopInCarTask->SetArrivedAtDestination();
            else
            {
                pVehicle->pPassengers[i]->GetPedIntelligence()->AddTaskPrimary(
                    new CTaskComplexLeaveCar(pVehicle, 0, 0, true, false), false);
                iTime += CGeneral::GetRandomNumberInRange(200, 400);
            }
        }
    }
}

void CCarAI::MakeWayForCarWithSiren(CVehicle *pVehicleWithSiren)
{
    CVehiclePool &VehiclePool = CPools::GetVehiclePool();
    CVehicle *pVehicle;
    Int32 i;
    float Distance, SirenCarSpeed, DotProd, DotProd2;
    float SirenCarForwardX, SirenCarForwardY;
    float DeltaX, DeltaY, CarSpeedX, CarSpeedY, CarSpeed;

    i = VehiclePool.GetSize();
    SirenCarSpeed = CMaths::Sqrt(pVehicleWithSiren->m_vecMoveSpeed.x * pVehicleWithSiren->m_vecMoveSpeed.x +
                                 pVehicleWithSiren->m_vecMoveSpeed.y * pVehicleWithSiren->m_vecMoveSpeed.y);

    if (SirenCarSpeed < 0.1f)
        return;

    SirenCarForwardX = pVehicleWithSiren->m_vecMoveSpeed.x / SirenCarSpeed;
    SirenCarForwardY = pVehicleWithSiren->m_vecMoveSpeed.y / SirenCarSpeed;

    while (i--)
    {
        pVehicle = VehiclePool.GetSlot(i);
        if (pVehicle &&
            (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR ||
             pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE) &&
            (pVehicle->GetStatus() == STATUS_SIMPLE || pVehicle->GetStatus() == STATUS_PHYSICS) &&
            pVehicle->GetVehicleCreatedBy() == RANDOM_VEHICLE && !pVehicle->GetIsLawEnforcer() &&
            (!pVehicle->pDriver || pVehicle->pDriver->GetCharCreatedBy() == RANDOM_CHAR) &&
            pVehicle != pVehicleWithSiren && !pVehicle->m_nVehicleFlags.bIsAmbulanceOnDuty &&
            !pVehicle->m_nVehicleFlags.bIsFireTruckOnDuty && !pVehicle->m_nVehicleFlags.bMadDriver &&
            ((CVehicleModelInfo *)CModelInfo::GetModelInfo(pVehicle->GetModelIndex()))->GetVehicleList() !=
                CARRATING_BIG)
        {
            if (ABS(pVehicleWithSiren->GetPosition().z - pVehicle->GetPosition().z) < 5.0f)
            {
                DeltaX = pVehicle->GetPosition().x - pVehicleWithSiren->GetPosition().x;
                DeltaY = pVehicle->GetPosition().y - pVehicleWithSiren->GetPosition().y;

                Distance = CMaths::Sqrt(DeltaX * DeltaX + DeltaY * DeltaY);

                if (Distance < SirenCarSpeed * 45.0f + 40.0f)
                {
                    CarSpeedX = pVehicle->m_vecMoveSpeed.x;
                    CarSpeedY = pVehicle->m_vecMoveSpeed.y;
                    CarSpeed = CMaths::Sqrt(CarSpeedX * CarSpeedX + CarSpeedY * CarSpeedY);

                    if (CarSpeed > 0.05f)
                    {
                        DotProd = (SirenCarForwardX * DeltaX + SirenCarForwardY * DeltaY) / Distance;
                        if (DotProd > 0.8f)
                        {
                            DotProd2 = SirenCarForwardX * pVehicle->m_pMat->GetForward().x +
                                       SirenCarForwardY * pVehicle->m_pMat->GetForward().y;
                            if (DotProd2 > 0.7f || DotProd2 < -0.9f)
                            {
                                if (pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_SWIRVELEFT_STOP &&
                                    pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_SWIRVERIGHT_STOP)
                                {
                                    if (SirenCarForwardY * DeltaX - SirenCarForwardX * DeltaY > 0.0f)
                                        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_SWIRVELEFT_STOP;
                                    else
                                        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_SWIRVERIGHT_STOP;

                                    if (DotProd2 < 0.0f)
                                    {
                                        if (pVehicle->AutoPilot.TempAction == CAutoPilot::TEMPACT_SWIRVELEFT_STOP)
                                            pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_SWIRVERIGHT_STOP;
                                        else
                                            pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_SWIRVELEFT_STOP;
                                    }

                                    if (pVehicle->AutoPilot.TempAction == CAutoPilot::TEMPACT_SWIRVERIGHT_STOP)
                                        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_WAIT;

                                    pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 2500;
                                }
                                if (pVehicle->GetStatus() != STATUS_GHOST)
                                    pVehicle->SetStatus(STATUS_PHYSICS);
                            }
                            else if (DeltaX * pVehicle->m_vecMoveSpeed.x + DeltaY * pVehicle->m_vecMoveSpeed.y < 0.0f)
                            {
                                if (pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_WAIT &&
                                    pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_BRAKE)
                                {
                                    pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_WAIT;
                                    pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 4000;
                                }
                            }
                        }
                        else if (DeltaX * pVehicle->m_vecMoveSpeed.x + DeltaY * pVehicle->m_vecMoveSpeed.y < 0.0f)
                        {
                            if (pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_WAIT &&
                                pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_BRAKE)
                            {
                                pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_WAIT;
                                pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 2000;
                            }
                        }
                    }
                }
            }
        }
    }
}

bool CCarAI::EntitiesGoHeadOn(CEntity *pEnt1, CEntity *pEnt2)
{
    CVector Diff = pEnt1->GetPosition() - pEnt2->GetPosition();
    Diff.Normalise();

    if (DotProduct(Diff, pEnt1->GetForward()) > -0.8f)
        return false;
    if (DotProduct(Diff, pEnt2->GetForward()) < 0.8f)
        return false;

    return true;
}

float CCarAI::GetCarToGoToCoors(CVehicle *pVehicle, CVector *pTargetCoors, const int iDrivingStyle,
                                const bool bSetCruiseSpeed)
{
    switch (pVehicle->AutoPilot.Mission)
    {
    case CAutoPilot::MISSION_PARK_PERPENDICULAR:
    case CAutoPilot::MISSION_PARK_PARALLEL:
    case CAutoPilot::MISSION_PARK_PERPENDICULAR_2:
    case CAutoPilot::MISSION_PARK_PARALLEL_2:
        return CMaths::Sqrt(
            (pVehicle->GetPosition().x - pTargetCoors->x) * (pVehicle->GetPosition().x - pTargetCoors->x) +
            (pVehicle->GetPosition().y - pTargetCoors->y) * (pVehicle->GetPosition().y - pTargetCoors->y));
    default:
        if ((pVehicle->AutoPilot.Mission != CAutoPilot::MISSION_GOTOCOORDINATES &&
             pVehicle->AutoPilot.Mission != CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE) ||
            ABS(pTargetCoors->x - pVehicle->AutoPilot.TargetCoors.x) > 5.0f ||
            ABS(pTargetCoors->y - pVehicle->AutoPilot.TargetCoors.y) > 5.0f)
        {
            pVehicle->AutoPilot.DrivingMode = iDrivingStyle;
            pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_NONE;
            if (bSetCruiseSpeed)
                pVehicle->AutoPilot.CruiseSpeed = 20;
            pVehicle->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds();
            if (pVehicle->GetStatus() != STATUS_GHOST)
                pVehicle->SetStatus(STATUS_PHYSICS);
            pVehicle->AutoPilot.Mission =
                CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, *pTargetCoors, false, false)
                    ? CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE
                    : CAutoPilot::MISSION_GOTOCOORDINATES;
        }
        break;
    }
    return CMaths::Sqrt((pVehicle->GetPosition().x - pTargetCoors->x) * (pVehicle->GetPosition().x - pTargetCoors->x) +
                        (pVehicle->GetPosition().y - pTargetCoors->y) * (pVehicle->GetPosition().y - pTargetCoors->y));
}

float CCarAI::GetCarToGoToCoorsStraightLine(CVehicle *pVehicle, CVector *pTargetCoors, const int iDrivingStyle,
                                            const bool bSetCruiseSpeed)
{
    if (pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE)
    {
        if (ABS(pTargetCoors->x - pVehicle->AutoPilot.TargetCoors.x) > 2.0f ||
            ABS(pTargetCoors->y - pVehicle->AutoPilot.TargetCoors.y) > 2.0f)
            pVehicle->AutoPilot.TargetCoors = *pTargetCoors;
    }
    else
    {
        pVehicle->AutoPilot.DrivingMode = iDrivingStyle;
        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_NONE;
        if (bSetCruiseSpeed)
            pVehicle->AutoPilot.CruiseSpeed = 20;
        pVehicle->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds();
        if (pVehicle->GetStatus() != STATUS_GHOST)
            pVehicle->SetStatus(STATUS_PHYSICS);
        pVehicle->AutoPilot.TargetCoors = *pTargetCoors;
        pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE;
    }
    return CMaths::Sqrt((pVehicle->GetPosition().x - pTargetCoors->x) * (pVehicle->GetPosition().x - pTargetCoors->x) +
                        (pVehicle->GetPosition().y - pTargetCoors->y) * (pVehicle->GetPosition().y - pTargetCoors->y));
}

float CCarAI::GetCarToGoToCoorsAccurate(CVehicle *pVehicle, CVector *pTargetCoors, const int iDrivingStyle,
                                        const bool bSetCruiseSpeed)
{
    if (pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_GOTOCOORDINATES_ACCURATE ||
        pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE_ACCURATE)
    {
        if (ABS(pTargetCoors->x - pVehicle->AutoPilot.TargetCoors.x) > 2.0f ||
            ABS(pTargetCoors->y - pVehicle->AutoPilot.TargetCoors.y) > 2.0f)
            pVehicle->AutoPilot.TargetCoors = *pTargetCoors;
    }
    else
    {
        pVehicle->AutoPilot.DrivingMode = iDrivingStyle;
        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_NONE;
        if (bSetCruiseSpeed)
            pVehicle->AutoPilot.CruiseSpeed = 20;
        pVehicle->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds();
        if (pVehicle->GetStatus() != STATUS_GHOST)
            pVehicle->SetStatus(STATUS_PHYSICS);
        pVehicle->AutoPilot.Mission = CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, *pTargetCoors, false, false)
                                          ? CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE_ACCURATE
                                          : CAutoPilot::MISSION_GOTOCOORDINATES_ACCURATE;
    }
    return CMaths::Sqrt((pVehicle->GetPosition().x - pTargetCoors->x) * (pVehicle->GetPosition().x - pTargetCoors->x) +
                        (pVehicle->GetPosition().y - pTargetCoors->y) * (pVehicle->GetPosition().y - pTargetCoors->y));
}

float CCarAI::GetCarToGoToCoorsRacing(CVehicle *pVehicle, CVector *pTargetCoors, const int iDrivingStyle,
                                      const bool bSetCruiseSpeed)
{
    if (pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_GOTOCOORDINATES_RACING ||
        pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE)
    {
        if (ABS(pTargetCoors->x - pVehicle->AutoPilot.TargetCoors.x) > 2.0f ||
            ABS(pTargetCoors->y - pVehicle->AutoPilot.TargetCoors.y) > 2.0f)
            pVehicle->AutoPilot.TargetCoors = *pTargetCoors;
    }
    else
    {
        pVehicle->AutoPilot.DrivingMode = iDrivingStyle;
        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_NONE;
        if (bSetCruiseSpeed)
            pVehicle->AutoPilot.CruiseSpeed = 20;
        pVehicle->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds();
        if (pVehicle->GetStatus() != STATUS_GHOST)
            pVehicle->SetStatus(STATUS_PHYSICS);
        pVehicle->AutoPilot.TargetCoors = *pTargetCoors;
        pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_GOTOCOORDINATES_RACING;
        CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, *pTargetCoors, false, false);
    }
    return CMaths::Sqrt((pVehicle->GetPosition().x - pTargetCoors->x) * (pVehicle->GetPosition().x - pTargetCoors->x) +
                        (pVehicle->GetPosition().y - pTargetCoors->y) * (pVehicle->GetPosition().y - pTargetCoors->y));
}

void CCarAI::BackToCruisingIfNoWantedLevel(CVehicle *pVehicle)
{
    if (pVehicle->GetIsLawEnforcer())
    {
        if (FindPlayerWanted(-1)->m_EverybodyBackOff ||
            (pVehicle->GetIsLawEnforcer() && (FindPlayerPed(-1)->GetWantedLevel() == WANTED_CLEAN ||
                                              FindPlayerWanted(-1)->PoliceBackOff() || CCullZones::NoPolice())))
        {
            CCarCtrl::JoinCarWithRoadSystem(pVehicle);
            pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_CRUISE;
            pVehicle->AutoPilot.DrivingMode = CAutoPilot::DRIVINGMODE_STOPFORCARS;
            pVehicle->m_nVehicleFlags.bSirenOrAlarm = false;
            if (CCullZones::NoPolice())
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
        }
    }
}

float CCarAI::GetCarToParkAtCoors(CVehicle *pVehicle, CVector *pTargetCoors)
{
    GetCarToGoToCoors(pVehicle, pTargetCoors, CAutoPilot::DRIVINGMODE_STOPFORCARS, true);
    pVehicle->m_nVehicleFlags.bParking = true;
    pVehicle->AutoPilot.CruiseSpeed = 10;
    return CMaths::Sqrt((pVehicle->GetPosition().x - pTargetCoors->x) * (pVehicle->GetPosition().x - pTargetCoors->x) +
                        (pVehicle->GetPosition().y - pTargetCoors->y) * (pVehicle->GetPosition().y - pTargetCoors->y));
}

void CCarAI::MellowOutChaseSpeed(CVehicle *pVehicle)
{
    float Distance;

    if (FindPlayerWanted(-1)->m_WantedLevel == WANTED_LEVEL1)
    {
        Distance = (pVehicle->GetPosition() - FindPlayerCoors(-1)).Magnitude();
        if (FindPlayerVehicle(-1, false))
        {
            if (Distance < 10.0f)
                pVehicle->AutoPilot.CruiseSpeed = 15;
            else if (Distance < 20.0f)
                pVehicle->AutoPilot.CruiseSpeed = 22;
            else
                pVehicle->AutoPilot.CruiseSpeed = 25;
        }
        else
        {
            if (Distance < 20.0f)
                pVehicle->AutoPilot.CruiseSpeed = 5;
            else if (Distance < 40.0f)
                pVehicle->AutoPilot.CruiseSpeed = 13;
            else
                pVehicle->AutoPilot.CruiseSpeed = 25;
        }
    }
    else if (FindPlayerWanted(-1)->m_WantedLevel == WANTED_LEVEL2)
    {
        Distance = (pVehicle->GetPosition() - FindPlayerCoors(-1)).Magnitude();
        if (FindPlayerVehicle(-1, false))
        {
            if (Distance < 10.0f)
                pVehicle->AutoPilot.CruiseSpeed = 27;
            else if (Distance < 20.0f)
                pVehicle->AutoPilot.CruiseSpeed = 30;
            else
                pVehicle->AutoPilot.CruiseSpeed = 34;
        }
        else
        {
            if (Distance < 20.0f)
                pVehicle->AutoPilot.CruiseSpeed = 5;
            else if (Distance < 40.0f)
                pVehicle->AutoPilot.CruiseSpeed = 18;
            else
                pVehicle->AutoPilot.CruiseSpeed = 34;
        }
    }

    if (!FindPlayerVehicle(-1, false) && FindPlayerPed(-1)->m_vecMoveSpeed.Magnitude() < 0.07f &&
        (FindPlayerCoors(-1) - pVehicle->GetPosition()).Magnitude() < 30.0f)
        pVehicle->AutoPilot.CruiseSpeed = MIN(pVehicle->AutoPilot.CruiseSpeed, 10);
}

void CCarAI::TellCarToRamOtherCar(CVehicle *pOurVehicle, CVehicle *pTargetVehicle)
{
    pOurVehicle->AutoPilot.pTargetEntity = pTargetVehicle;
    pTargetVehicle->RegisterReference(&pOurVehicle->AutoPilot.pTargetEntity);

    CCarCtrl::JoinCarWithRoadSystem(pOurVehicle);
    pOurVehicle->AutoPilot.Mission = CAutoPilot::MISSION_RAMCAR_FARAWAY;

    pOurVehicle->SetEngineOn(true);
    pOurVehicle->AutoPilot.CruiseSpeed = MAX(pOurVehicle->AutoPilot.CruiseSpeed, 6);
}

void CCarAI::TellCarToBlockOtherCar(CVehicle *pOurVehicle, CVehicle *pTargetVehicle)
{
    pOurVehicle->AutoPilot.pTargetEntity = pTargetVehicle;
    pTargetVehicle->RegisterReference(&pOurVehicle->AutoPilot.pTargetEntity);

    CCarCtrl::JoinCarWithRoadSystem(pOurVehicle);
    pOurVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKCAR_FARAWAY;

    pOurVehicle->SetEngineOn(true);
    pOurVehicle->AutoPilot.CruiseSpeed = MAX(pOurVehicle->AutoPilot.CruiseSpeed, 6);
}

void CCarAI::TellCarToFollowOtherCar(CVehicle *pOurVehicle, CVehicle *pTargetVehicle, float FollowDistance)
{
    pOurVehicle->AutoPilot.pTargetEntity = pTargetVehicle;
    pTargetVehicle->RegisterReference(&pOurVehicle->AutoPilot.pTargetEntity);

    CCarCtrl::JoinCarWithRoadSystem(pOurVehicle);
    pOurVehicle->AutoPilot.Mission = CAutoPilot::MISSION_FOLLOWCAR_FARAWAY;

    pOurVehicle->SetEngineOn(true);
    pOurVehicle->AutoPilot.CruiseSpeed = MAX(pOurVehicle->AutoPilot.CruiseSpeed, 6);
    pOurVehicle->AutoPilot.FollowCarDistance = FollowDistance;
}

Int8 CCarAI::FindPoliceCarMissionForWantedLevel()
{
    switch (FindPlayerWanted(-1)->m_WantedLevel)
    {
    // PC tests each level as Android's WANTED_LEVEL3 does (`setl` in all three)
    case WANTED_LEVEL2:
        if ((CGeneral::GetRandomNumber() & 3) < 3)
            return CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY;
        return CAutoPilot::MISSION_RAMPLAYER_FARAWAY;
    case WANTED_LEVEL3:
        if ((CGeneral::GetRandomNumber() & 3) < 2)
            return CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY;
        return CAutoPilot::MISSION_RAMPLAYER_FARAWAY;
    case WANTED_LEVEL4:
    case WANTED_LEVEL5:
    case WANTED_LEVEL6:
        if ((CGeneral::GetRandomNumber() & 3) < 1)
            return CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY;
        return CAutoPilot::MISSION_RAMPLAYER_FARAWAY;
    // PC's jump table starts at WANTED_CLEAN, so these two are cases of their own
    case WANTED_CLEAN:
    case WANTED_LEVEL1:
        return CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY;
    default:
        return CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY;
    }
}

// Inlined into UpdateCarAI, which is all this definition is here for; its out-of-line copy is 41ca40
Int8 CCarAI::FindPoliceBikeMissionForWantedLevel()
{
    return CAutoPilot::MISSION_APPROACHPLAYER_FARAWAY;
}

Int8 CCarAI::FindPoliceBoatMissionForWantedLevel()
{
    switch (FindPlayerWanted(-1)->m_WantedLevel)
    {
    default:
        if (FindPlayerVehicle(-1, false))
            return CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY;
        return CAutoPilot::MISSION_BOAT_CIRCLEPLAYER;
    case WANTED_LEVEL2:
    case WANTED_LEVEL3:
    case WANTED_LEVEL4:
    case WANTED_LEVEL5:
    case WANTED_LEVEL6:
        if (FindPlayerVehicle(-1, false))
            return CAutoPilot::MISSION_BOAT_ATTACKPLAYER;
        return CAutoPilot::MISSION_BOAT_CIRCLEPLAYER;
    }
}

Int32 CCarAI::FindPoliceCarSpeedForWantedLevel(CVehicle *pVehicle)
{
    switch (FindPlayerWanted(-1)->m_WantedLevel)
    {
    case WANTED_CLEAN:
        return CGeneral::GetRandomNumberInRange(12.0f, 16.0f);
    case WANTED_LEVEL1:
        return 25;
    case WANTED_LEVEL2:
        return 34;
    case WANTED_LEVEL3:
        return pVehicle->pHandling->Transmission.m_fMaxFlatVelocity * 60.0f * 0.9f;
    case WANTED_LEVEL4:
        return pVehicle->pHandling->Transmission.m_fMaxFlatVelocity * 60.0f * 1.2f;
    case WANTED_LEVEL5:
        return pVehicle->pHandling->Transmission.m_fMaxFlatVelocity * 60.0f * 1.25f;
    case WANTED_LEVEL6:
        return pVehicle->pHandling->Transmission.m_fMaxFlatVelocity * 60.0f * 1.3f;
    }
    return 0;
}

void CCarAI::MellowOutChaseSpeedBoat(CVehicle *pVehicle)
{
    switch (FindPlayerWanted(-1)->m_WantedLevel)
    {
    case WANTED_CLEAN:
        pVehicle->AutoPilot.CruiseSpeed = 8;
        break;
    case WANTED_LEVEL1:
        pVehicle->AutoPilot.CruiseSpeed = 10;
        break;
    case WANTED_LEVEL2:
        pVehicle->AutoPilot.CruiseSpeed = 15;
        break;
    case WANTED_LEVEL3:
        pVehicle->AutoPilot.CruiseSpeed = 20;
        break;
    case WANTED_LEVEL4:
        pVehicle->AutoPilot.CruiseSpeed = 25;
        break;
    case WANTED_LEVEL5:
        pVehicle->AutoPilot.CruiseSpeed = 30;
        break;
    case WANTED_LEVEL6:
        pVehicle->AutoPilot.CruiseSpeed = 40;
        break;
    }
}

// (asm2, 2026-11-15) Matches with c1num's probe measurement made real: KeepIt calls at APPROACHPLAYER_FARAWAY (+1),
// DO_DRIVEBY_FARAWAY (+3) and ESCORT's close test (+1), tagged under #2674. The notes below are from before.
// (idac1, 2026-11-15) What can hold those numbers (docs/symptoms/2026-11-15-0216-*, -0217-*): the front end's
// temporaries (every FindPlayerCoors(-1) copy, the Join argument's) and the named locals are numbered before inlining,
// at their first use, so they move all three sites alike; only the inline calls between the sites move one site. In
// this order the original holds one more from SLOWLY_DRIVE_TOWARDS_PLAYER_2's tests to APPROACHPLAYER_FARAWAY, none by
// DO_DRIVEBY_CLOSE and one more again by ESCORT's test, so it differs in the inline calls of three windows, not in a
// declaration or a temporary. The inline calls in them that keep a number: each GetPosition()'s return temporary, its
// `this` when that's pTargetEntity, each Sqrt's argument, GetMoveSpeed's `this` (a FindPlayerVehicle() result),
// GetPedIntelligence()'s return temporary and GetTaskPrimary's GetTask; FindSwitchDistanceClose, GetModelIndex (it
// widens an int16) and GetIsLawEnforcer keep none. Their natural other forms change the code: m_pPedIntelligence
// (98 bytes), m_vecMoveSpeed (3380), FindSwitchDistanceClose for the 240 test (3315). A number held only during
// APPROACHPLAYER_CLOSE's GetPosition() copies and given back before its Sqrt's argument (+1 there, 0 after) would need
// the copies inside another inline callee's body, which libGTASA's DWARF rules out (Sqrt and the four GetPosition()
// are inlined straight into lines 758-759). No natural form found.
// (c1num, 2026-11-14) One held c1 number is NOT enough: measured with a probe that holds exactly one c1 number and
// adds no code (`template <class T> inline T KeepIt(T x) { return x; }` round a call result or a member load; nested
// copies don't stack, separate ones do, and four of them are the same as none), the three sites each want their own
// shift mod 4. +1 anywhere from SLOWLY_DRIVE_TOWARDS_PLAYER_2's tests to APPROACHPLAYER_FARAWAY fixes 41f137 and
// 41f788 but turns DO_DRIVEBY_CLOSE's y term round (41f63a, 19 bytes): DO_DRIVEBY_CLOSE only takes a net shift of 0
// (1, 2 and 3 all break it). +1 between DO_DRIVEBY_CLOSE's Sqrt and ESCORT's alone fixes 41f788 (4 bytes left). The
// probes match the whole function with +1 there (APPROACHPLAYER_FARAWAY), +3 (= -1) between APPROACHPLAYER_CLOSE's
// Sqrt and DO_DRIVEBY_CLOSE's (its body, DO_DRIVEBY_FARAWAY) and +1 at ESCORT's `AISwitchToStraightLineDistance < 240`
// test. So the original holds one c1 number more ahead of APPROACHPLAYER_CLOSE's x term, one fewer again by
// DO_DRIVEBY_CLOSE, and one more ahead of ESCORT's: a held symbol that comes BEFORE the Sqrt's GetPosition()
// temporaries in the two FindPlayerCoors close cases and after them here (both cases end in
// JoinCarWithRoadSystemGotoCoors(pVehicle, FindPlayerCoors(-1), ...); its FindPlayerCoors temporary, like every
// FindPlayerCoors temporary, is numbered in the front end's first pass at the function's start, not by the
// inliner). Tried without effect: CWanted::GetWantedLevel() in MellowOutChaseSpeedBoat (called, not inlined, here),
// CMaths::Max / Android's MAX order for BLOCKPLAYER_FORWARDANDBACK's Length (thousands of bytes), direct
// m_pPedIntelligence / m_vecMoveSpeed reads in APPROACHPLAYER_CLOSE's body (code changes). A float result passed
// through the probe keeps no number.
// (top9, 2026-11-14) Since the GetPosition switch (#2520): 14 masked instructions, 8 bytes, every Sqrt pairing but
// two is the original's. Left: MISSION_APPROACHPLAYER_CLOSE (41f137) and the ESCORT close cases (41f788), where the
// first two GetPosition() pointers trade slots ([esp+1c]/[esp+14]): the x term's two `(sub ...)` trees are ranked
// by their GetPosition() return temporaries' C2 numbers mod 4 (the top two bits of the commute rank; 80a.bb32 for
// 3838, 80a.fb34 for 3839), so the higher number goes first unless the pair wraps (3 against 0, as 3607/3608 at line
// 1028 already do here). Ours numbers those two 3838/3839 and 4198/4199 (c1 pools 3808 and 4192, ida/pool kit
// hk.py log); the original needs the first one at 3 mod 4. ONE more kept c1 symbol anywhere in pool 3808 ahead of
// APPROACHPLAYER_CLOSE (or three fewer) does both sites at once: it pushes the second pointer into the next c1 pool
// and every later c1 number one place on, ESCORT's included (RAM/BLOCK close pairs don't care: 2652/2653 and
// 2985/2986 keep their order shifted by one). What keeps a c1 number in this function: each GetPosition()'s return
// temporary, CMaths::Sqrt's parameter, and GetPosition()'s `this` when it's a member load
// (pVehicle->AutoPilot.pTargetEntity: 3810, 3813, ... in KILLPED_FARAWAY/CLOSE); pVehicle as an argument is freed
// again (FindSwitchDistanceClose, GetPosition on pVehicle). A dead call (`CMaths::Sqrt(x);`, a dead store of it) is
// turned down by the inliner and keeps nothing; Android's ternary fStaticTimeToGetOut gives 13 bytes, its `&` 4288;
// a named local anywhere is numbered at the function's start and moves every site (248 bytes). Next: a KILLPED or
// APPROACHPLAYER_FARAWAY form with one more (or three fewer) kept inline parameters.
// (ddiff, 2026-11-13) Android declares the same locals (it only leaves StuckDur and DesiredMultiplier uninitialised,
// the same code for scalars), and no same-file helper inlined here differs, so the 7-unused-locals hit (48 -> 22
// normalised instructions) has no Android cause. `CVector TargetCoors; TargetCoors = ...;` gives 42 but more stack
// offsets (95 -> 182).
// A draft, compiled outside NONMATCHING as it is what emits this file's copies at 41bd20-41bf50 and 41cc30. Its asm is
// still what's linked.
// Same size and instructions as the original (0x2d70 bytes), 139 bytes off, all in the Sqrt distances of the
// mission switch: which of the four inlined GetPosition() pointers pairs with which FindPlayerCoors/TargetCoors
// term, and which spill slot ([esp+10/14/1c]) each pointer gets. The same source gives the original's pairing in
// some cases (MISSION_GOTOCOORDINATES) and the other in others (MISSION_GOTOCOORDINATES_ACCURATE), and it moves
// with the count of inlined expressions ahead of it (one dead pVehicle->GetPosition(); at the top cycles it with a
// period of 8, 75 bytes at best), not with declarations ahead of the file or function: it depends on cl's
// numbering of the function's temporaries. Next: find what the original had more or fewer temporaries in. Also tried
// (2026-11-11): valued-int-locals counts 1-11 (87 bytes at best, with 7), each of Android's differing lines on its own,
// each of the 27 Sqrt sums with parentheses round either product, both or the whole (none moved it), and leaving out
// the file's other draft.
// (free3, 2026-11-13) The commute log settles the pairing: each squared difference is a `mul` of two `paren (sub ...)`
// trees whose only difference is the GetPosition() reference temporary ($T...$2651 vs $T...$2647 at line 700), so
// which copy goes first is the 16-bit hash of those numbers. T1's initialised-dummy probe (1-8 `float fDummyN = 0.0f;`
// after the declarations: 136/112/114/140/122/98/82/87 bytes, 168/153/115/118/283/150/88/84 sequence-diff
// instructions against 101) flips the sites independently, with no period: 8 fixes the first two mission cases
// (41dbe6, 41dd0f) and breaks others, and no count fixes every site. The original's temporaries differ BETWEEN the
// sites (an inline call more or fewer somewhere in the switch), not ahead of them all. The spill-slot differences
// (41e7bf, 41f4ef...) are the same pointers' slots and follow the pairing.
// (clangcol, 2026-11-14) The original's columns show the Sqrt distances written out as here, one column per operator,
// in our operand order: line 167 has FindPlayerCoors() at :32, its .x at :50, the `-` at :52, GetPosition().x at :78
// and the `*` at :81 (the y terms on 168); the TargetCoors sum of GOTOCOORDINATES (or its _ACCURATE twin; the test
// on AISwitchToStraightLineDistance is at 345) has TargetCoors.x at 342:64, `-` :66, GetPosition().x :92, `*` :95 and
// the `+` at :161 (clang paired its x and y terms in d registers, so the y terms' rows merged into these). So the
// pairing doesn't come from those lines' form.
// (steamw, 2026-11-14) Steam's VC10 build (41ea40, certain) as a witness: fStaticTimeToGetOut is set to 2500 and then
// to 20000 in an `if` (both exes store the default first; VC10 if-converts a ternary either way round, cl 13 doesn't
// care). Everything else VC10 differs from Steam in is the same GetPosition() pairing in the Sqrt distances (which
// pointer each factor of a square subtracts, and their slots), at the same kind of sites as cl 13: so VC10 numbers the
// four inlined copies by the same count, and the original's count differs in both compilers.
// (dead, 2026-11-18) Re-measured: without the probes 8 bytes (41f137's slots). Android's `?:` for fStaticTimeToGetOut
// (libGTASA's columns at 786 are its text's, not this if) moves another site: 24 bytes with all the probes, 9 to 58
// with every subset of them, so it isn't kept.
// FAKEMATCH (#2674): an invented identity inline; each call holds one c1 number and adds no code, which gives the
// original's GetPosition() pairings in three of UpdateCarAI's Sqrt distances
template <class T> inline T KeepIt(T x) { return x; }

void CCarAI::UpdateCarAI(CVehicle *pVehicle)
{
    float Distance, Vel;
    float dX1, dY1, dX2, dY2, Length1, Length2;
    float DeltaX, DeltaY, Length;

    if (pVehicle->AutoPilot.RecordingNumber >= 0 && !CVehicleRecording::bUseCarAI[pVehicle->AutoPilot.RecordingNumber])
        return;

    if (pVehicle->GetVehicleType() == VEHICLE_TYPE_HELI)
        return;

    if (pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_PLANE_ATTACK_PLAYER_POLICE)
    {
        if (FindPlayerPed(-1)->GetWantedLevel() < WANTED_LEVEL3 || !FindPlayerVehicle(-1, false))
        {
            pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_PLANE_FLYTOCOORS;
            pVehicle->AutoPilot.TargetCoors = CVector(-6000.0f, 10000.0f, 500.0f);
        }
    }

    if (pVehicle->GetIsLawEnforcer())
    {
        if (pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY ||
            pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_RAMPLAYER_FARAWAY ||
            pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_BLOCKPLAYER_CLOSE ||
            pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_RAMPLAYER_CLOSE ||
            pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_APPROACHPLAYER_FARAWAY ||
            pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_APPROACHPLAYER_CLOSE ||
            pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_KILLPED_FARAWAY ||
            pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_KILLPED_CLOSE)
        {
            pVehicle->AutoPilot.CruiseSpeed = FindPoliceCarSpeedForWantedLevel(pVehicle);
        }
    }

    switch (pVehicle->GetStatus())
    {
    case STATUS_SIMPLE:
    case STATUS_PHYSICS:
    case STATUS_GHOST:
        switch (pVehicle->AutoPilot.Mission)
        {
        case CAutoPilot::MISSION_RAMPLAYER_FARAWAY:
            Distance = CMaths::Sqrt((FindPlayerCoors(-1).x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors(-1).x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors(-1).y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors(-1).y - pVehicle->GetPosition().y));
            if (Distance < FindSwitchDistanceClose(pVehicle) ||
                (EntitiesGoHeadOn(FindPlayerEntity(-1), pVehicle) && Distance < 40.0f))
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_RAMPLAYER_CLOSE;
                if (pVehicle->UsesSiren())
                    pVehicle->m_nVehicleFlags.bSirenOrAlarm = true;
            }
            BackToCruisingIfNoWantedLevel(pVehicle);
            break;
        case CAutoPilot::MISSION_RAMPLAYER_CLOSE:
            Distance = CMaths::Sqrt((FindPlayerCoors(-1).x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors(-1).x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors(-1).y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors(-1).y - pVehicle->GetPosition().y));
            if (Distance > FindSwitchDistanceFar(pVehicle))
            {
                if (!CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, FindPlayerCoors(-1), true, false))
                {
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_RAMPLAYER_FARAWAY;
                    pVehicle->m_nVehicleFlags.bSirenOrAlarm = false;
                    pVehicle->m_cHorn = 0;
                }
            }
            else
            {
                if (FindPlayerVehicle(-1, false) && pVehicle->GetHasCollidedWith(FindPlayerVehicle(-1, false)))
                {
                    if (pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_TURNLEFT &&
                        pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_TURNRIGHT)
                    {
                        if (FindPlayerVehicle(-1, false)->GetMoveSpeed().Magnitude() < 0.05f)
                        {
                            pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_REVERSE;
                            pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 800;
                        }
                        else
                        {
                            pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_REVERSE;
                            pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 50;
                        }
                    }
                }

                if (FindPlayerVehicle(-1, false) && FindPlayerVehicle(-1, false)->GetMoveSpeed().Magnitude() < 0.05f)
                    pVehicle->GetOutOfCarTimer += CTimer::GetTimeStep() * (1000.0f / 60.0f);
                else
                    pVehicle->GetOutOfCarTimer = 0;

                if (!FindPlayerVehicle(-1, false) || FindPlayerVehicle(-1, false)->IsUpsideDown() ||
                    (FindPlayerVehicle(-1, false)->GetMoveSpeed().Magnitude() < 0.05f &&
                     pVehicle->GetOutOfCarTimer > 2500))
                {
                    if (pVehicle->GetIsLawEnforcer() &&
                        (pVehicle->GetModelIndex() != MODEL_RHINO || pVehicle->RandomSeed > 10000) && Distance < 10.0f)
                    {
                        TellOccupantsToLeaveCar(pVehicle);
                        pVehicle->AutoPilot.CruiseSpeed = 0;
                        pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                        if (FindPlayerPed(-1)->GetWantedLevel() <= WANTED_LEVEL1)
                            pVehicle->m_nVehicleFlags.bSirenOrAlarm = false;
                    }
                }
            }
            if (pVehicle->GetIsLawEnforcer())
            {
                MellowOutChaseSpeed(pVehicle);
                BackToCruisingIfNoWantedLevel(pVehicle);
            }
            break;
        case CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY:
            Distance = CMaths::Sqrt((FindPlayerCoors(-1).x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors(-1).x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors(-1).y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors(-1).y - pVehicle->GetPosition().y));
            if (Distance < FindSwitchDistanceClose(pVehicle) ||
                (EntitiesGoHeadOn(FindPlayerEntity(-1), pVehicle) && Distance < 40.0f))
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKPLAYER_CLOSE;
                if (pVehicle->UsesSiren())
                    pVehicle->m_nVehicleFlags.bSirenOrAlarm = true;
            }
            BackToCruisingIfNoWantedLevel(pVehicle);
            break;
        case CAutoPilot::MISSION_BLOCKPLAYER_CLOSE:
            Distance = CMaths::Sqrt((FindPlayerCoors(-1).x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors(-1).x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors(-1).y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors(-1).y - pVehicle->GetPosition().y));
            if (Distance > FindSwitchDistanceFar(pVehicle))
            {
                if (!CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, FindPlayerCoors(-1), true, false))
                {
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY;
                    pVehicle->m_nVehicleFlags.bSirenOrAlarm = false;
                    pVehicle->m_cHorn = 0;
                }
            }
            else
            {
                if (FindPlayerVehicle(-1, false) && FindPlayerVehicle(-1, false)->GetMoveSpeed().Magnitude() < 0.04f)
                    pVehicle->GetOutOfCarTimer += CTimer::GetTimeStep() * (1000.0f / 60.0f);
                else
                    pVehicle->GetOutOfCarTimer = 0;

                if (!FindPlayerVehicle(-1, false) || FindPlayerVehicle(-1, false)->IsUpsideDown() ||
                    (FindPlayerVehicle(-1, false)->GetMoveSpeed().Magnitude() < 0.04f &&
                     pVehicle->GetOutOfCarTimer > 2500))
                {
                    if (pVehicle->GetIsLawEnforcer() &&
                        (pVehicle->GetModelIndex() != MODEL_RHINO || pVehicle->RandomSeed > 10000) && Distance < 10.0f)
                    {
                        TellOccupantsToLeaveCar(pVehicle);
                        pVehicle->AutoPilot.CruiseSpeed = 0;
                        pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                        if (FindPlayerPed(-1)->GetWantedLevel() <= WANTED_LEVEL1)
                            pVehicle->m_nVehicleFlags.bSirenOrAlarm = false;
                    }
                }
            }
            if (pVehicle->GetIsLawEnforcer())
            {
                MellowOutChaseSpeed(pVehicle);
                BackToCruisingIfNoWantedLevel(pVehicle);
            }
            break;
        case CAutoPilot::MISSION_GOTOCOORDINATES:
            Distance = CMaths::Sqrt((pVehicle->AutoPilot.TargetCoors.x - pVehicle->GetPosition().x) *
                                        (pVehicle->AutoPilot.TargetCoors.x - pVehicle->GetPosition().x) +
                                    (pVehicle->AutoPilot.TargetCoors.y - pVehicle->GetPosition().y) *
                                        (pVehicle->AutoPilot.TargetCoors.y - pVehicle->GetPosition().y));
            if (Distance < pVehicle->AutoPilot.AISwitchToStraightLineDistance)
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE;
            break;
        case CAutoPilot::MISSION_GOTOCOORDINATES_ACCURATE:
            Distance = CMaths::Sqrt((pVehicle->AutoPilot.TargetCoors.x - pVehicle->GetPosition().x) *
                                        (pVehicle->AutoPilot.TargetCoors.x - pVehicle->GetPosition().x) +
                                    (pVehicle->AutoPilot.TargetCoors.y - pVehicle->GetPosition().y) *
                                        (pVehicle->AutoPilot.TargetCoors.y - pVehicle->GetPosition().y));
            if (Distance < pVehicle->AutoPilot.AISwitchToStraightLineDistance)
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE_ACCURATE;
            break;
        case CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE:
            Distance = CMaths::Sqrt((pVehicle->AutoPilot.TargetCoors.x - pVehicle->GetPosition().x) *
                                        (pVehicle->AutoPilot.TargetCoors.x - pVehicle->GetPosition().x) +
                                    (pVehicle->AutoPilot.TargetCoors.y - pVehicle->GetPosition().y) *
                                        (pVehicle->AutoPilot.TargetCoors.y - pVehicle->GetPosition().y));
            if (Distance < ms_fAchievePointRadius)
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_NONE;
            }
            else if (Distance > pVehicle->AutoPilot.AISwitchToStraightLineDistance + 5.0f &&
                     !(CTimer::m_FrameCounter & 7))
            {
                pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_NONE;
                if (CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, pVehicle->AutoPilot.TargetCoors, true, false))
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE;
                else
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_GOTOCOORDINATES;
            }
            break;
        case CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE_ACCURATE:
            Distance = CMaths::Sqrt((pVehicle->AutoPilot.TargetCoors.x - pVehicle->GetPosition().x) *
                                        (pVehicle->AutoPilot.TargetCoors.x - pVehicle->GetPosition().x) +
                                    (pVehicle->AutoPilot.TargetCoors.y - pVehicle->GetPosition().y) *
                                        (pVehicle->AutoPilot.TargetCoors.y - pVehicle->GetPosition().y));
            if (Distance < ms_fAccurateAchievePointRadius)
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_NONE;
                if (pVehicle->m_nVehicleFlags.bParking)
                {
                    TellOccupantsToLeaveCar(pVehicle);
                    pVehicle->m_nVehicleFlags.bParking = false;
                }
            }
            else if (Distance > pVehicle->AutoPilot.AISwitchToStraightLineDistance + 5.0f &&
                     !(CTimer::m_FrameCounter & 7))
            {
                pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_NONE;
                if (CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, pVehicle->AutoPilot.TargetCoors, true, false))
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE_ACCURATE;
                else
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_GOTOCOORDINATES_ACCURATE;
            }
            break;
        case CAutoPilot::MISSION_RAMCAR_FARAWAY:
            if (pVehicle->AutoPilot.pTargetEntity)
            {
                Distance =
                    CMaths::Sqrt((pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) *
                                     (pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) +
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y) *
                                     (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y));
                if (Distance < FindSwitchDistanceClose(pVehicle))
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_RAMCAR_CLOSE;
            }
            else
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
            }
            break;
        case CAutoPilot::MISSION_RAMCAR_CLOSE:
            if (pVehicle->AutoPilot.pTargetEntity)
            {
                if (pVehicle->AutoPilot.pTargetEntity == FindPlayerVehicle(-1, false))
                    BackToCruisingIfNoWantedLevel(pVehicle);
                Distance =
                    CMaths::Sqrt((pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) *
                                     (pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) +
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y) *
                                     (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y));
                if (Distance > FindSwitchDistanceFar(pVehicle))
                {
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_RAMCAR_FARAWAY;
                    CCarCtrl::JoinCarWithRoadSystem(pVehicle);
                }
                else if (pVehicle->GetHasCollidedWith(pVehicle->AutoPilot.pTargetEntity))
                {
                    if (pVehicle->GetMoveSpeed().Magnitude() < 0.04f)
                    {
                        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_REVERSE;
                        pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 800;
                    }
                }
            }
            else
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_CRUISE;
            }
            break;
        case CAutoPilot::MISSION_BLOCKCAR_FARAWAY:
            if (!pVehicle->AutoPilot.pTargetEntity)
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                break;
            }
            Distance =
                CMaths::Sqrt((pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) *
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) +
                             (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y) *
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y));
            if (Distance < FindSwitchDistanceClose(pVehicle))
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKCAR_CLOSE;
                if (pVehicle->UsesSiren())
                    pVehicle->m_nVehicleFlags.bSirenOrAlarm = true;
            }
            break;
        case CAutoPilot::MISSION_BLOCKCAR_CLOSE:
            if (!pVehicle->AutoPilot.pTargetEntity)
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                break;
            }
            Distance =
                CMaths::Sqrt((pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) *
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) +
                             (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y) *
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y));
            if (Distance > FindSwitchDistanceFar(pVehicle))
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKCAR_FARAWAY;
                pVehicle->m_nVehicleFlags.bSirenOrAlarm = false;
                pVehicle->m_cHorn = 0;
                CCarCtrl::JoinCarWithRoadSystem(pVehicle);
            }
            break;
        case CAutoPilot::MISSION_FOLLOWCAR_FARAWAY:
            if (pVehicle->AutoPilot.pTargetEntity)
            {
                Distance =
                    CMaths::Sqrt((pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) *
                                     (pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) +
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y) *
                                     (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y));
                if (Distance < FindSwitchDistanceClose(pVehicle))
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_FOLLOWCAR_CLOSE;
            }
            else
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
            }
            break;
        case CAutoPilot::MISSION_FOLLOWCAR_CLOSE:
            if (!pVehicle->AutoPilot.pTargetEntity)
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                break;
            }
            Distance =
                CMaths::Sqrt((pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) *
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) +
                             (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y) *
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y));
            if (Distance > FindSwitchDistanceFar(pVehicle))
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_FOLLOWCAR_FARAWAY;
                CCarCtrl::JoinCarWithRoadSystem(pVehicle);
            }
            break;
        case CAutoPilot::MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_1:
            Distance = CMaths::Sqrt((pVehicle->AutoPilot.TargetCoors.x - pVehicle->GetPosition().x) *
                                        (pVehicle->AutoPilot.TargetCoors.x - pVehicle->GetPosition().x) +
                                    (pVehicle->AutoPilot.TargetCoors.y - pVehicle->GetPosition().y) *
                                        (pVehicle->AutoPilot.TargetCoors.y - pVehicle->GetPosition().y));
            if (Distance < 1.5f)
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_2;
            BackToCruisingIfNoWantedLevel(pVehicle);
            break;
        case CAutoPilot::MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_2:
            Distance = CMaths::Sqrt((FindPlayerCoors(-1).x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors(-1).x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors(-1).y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors(-1).y - pVehicle->GetPosition().y));
            if (Distance < 13.0f)
            {
                TellOccupantsToLeaveCar(pVehicle);
                pVehicle->AutoPilot.CruiseSpeed = 0;
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_STOP_FOREVER;
            }
            if (Distance > 70.0f || FindPlayerWanted(-1)->m_EverybodyBackOff ||
                (pVehicle->GetIsLawEnforcer() && (FindPlayerPed(-1)->GetWantedLevel() == WANTED_CLEAN ||
                                                  FindPlayerWanted(-1)->PoliceBackOff() || CCullZones::NoPolice())))
            {
                TellOccupantsToLeaveCar(pVehicle);
                pVehicle->AutoPilot.CruiseSpeed = 0;
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_STOP_FOREVER;
            }
            break;
        case CAutoPilot::MISSION_BLOCKPLAYER_FORWARDANDBACK:
            DeltaX = FindPlayerCoors(-1).x - pVehicle->GetPosition().x;
            DeltaY = FindPlayerCoors(-1).y - pVehicle->GetPosition().y;

            Length = MAX(0.001f, CMaths::Sqrt(DeltaX * DeltaX + DeltaY * DeltaY));
            DeltaX /= Length;
            DeltaY /= Length;

            if (!FindPlayerVehicle(-1, false) ||
                DeltaX * FindPlayerSpeed(-1).x + DeltaY * FindPlayerSpeed(-1).y > 0.05f)
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKPLAYER_CLOSE;
            }
            BackToCruisingIfNoWantedLevel(pVehicle);
            break;
        case CAutoPilot::MISSION_BOAT_ATTACKPLAYER:
            if (pVehicle->GetIsLawEnforcer())
            {
                if (!FindPlayerVehicle(-1, false))
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BOAT_CIRCLEPLAYER;
                MellowOutChaseSpeedBoat(pVehicle);
                BackToCruisingIfNoWantedLevel(pVehicle);
            }
            break;
        case CAutoPilot::MISSION_BOAT_CIRCLEPLAYER:
            if (pVehicle->GetIsLawEnforcer())
            {
                if (FindPlayerVehicle(-1, false))
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BOAT_ATTACKPLAYER;
                pVehicle->AutoPilot.CruiseSpeed = 10;
                BackToCruisingIfNoWantedLevel(pVehicle);
            }
            break;
        case CAutoPilot::MISSION_KILLPED_FARAWAY:
            if (pVehicle->AutoPilot.pTargetEntity)
            {
                Distance =
                    CMaths::Sqrt((pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) *
                                     (pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) +
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y) *
                                     (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y));
                if (Distance < FindSwitchDistanceClose(pVehicle))
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_KILLPED_CLOSE;
            }
            else
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
            }
            break;
        case CAutoPilot::MISSION_KILLPED_CLOSE:
            if (!pVehicle->AutoPilot.pTargetEntity)
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                break;
            }
            Distance =
                CMaths::Sqrt((pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) *
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) +
                             (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y) *
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y));
            if (Distance > FindSwitchDistanceFar(pVehicle))
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_KILLPED_FARAWAY;
                CCarCtrl::JoinCarWithRoadSystem(pVehicle);
            }
            break;
        case CAutoPilot::MISSION_APPROACHPLAYER_FARAWAY:
            Distance = CMaths::Sqrt((FindPlayerCoors(-1).x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors(-1).x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors(-1).y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors(-1).y - pVehicle->GetPosition().y));
            if (Distance < FindSwitchDistanceClose(pVehicle))
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_APPROACHPLAYER_CLOSE;
                // FAKEMATCH (#2674): one more held c1 number ahead of APPROACHPLAYER_CLOSE
                if (KeepIt(pVehicle->UsesSiren()))
                    pVehicle->m_nVehicleFlags.bSirenOrAlarm = true;
            }
            BackToCruisingIfNoWantedLevel(pVehicle);
            break;
        case CAutoPilot::MISSION_APPROACHPLAYER_CLOSE:
        {
            Distance = CMaths::Sqrt((FindPlayerCoors(-1).x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors(-1).x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors(-1).y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors(-1).y - pVehicle->GetPosition().y));
            if (Distance > FindSwitchDistanceFar(pVehicle))
            {
                if (!CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, FindPlayerCoors(-1), true, false))
                {
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_APPROACHPLAYER_FARAWAY;
                    pVehicle->m_nVehicleFlags.bSirenOrAlarm = false;
                    pVehicle->m_cHorn = 0;
                }
            }
            else
            {
                if (FindPlayerVehicle(-1, false) && FindPlayerVehicle(-1, false)->GetMoveSpeed().Magnitude() < 0.05f)
                    pVehicle->GetOutOfCarTimer += CTimer::GetTimeElapsedInMilliseconds();
                else
                    pVehicle->GetOutOfCarTimer = 0;

                float fStaticTimeToGetOut = 2500.0f;
                if (pVehicle->GetModelIndex() == MODEL_COPBIKE)
                    fStaticTimeToGetOut = 20000.0f;

                if ((!FindPlayerVehicle(-1, false) || FindPlayerVehicle(-1, false)->IsUpsideDown() ||
                     pVehicle->GetOutOfCarTimer > fStaticTimeToGetOut) &&
                    pVehicle->GetIsLawEnforcer() && Distance < 10.0f)
                {
                    TellOccupantsToLeaveCar(pVehicle);
                    pVehicle->AutoPilot.CruiseSpeed = 0;
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                    if (FindPlayerPed(-1)->GetWantedLevel() <= WANTED_LEVEL1)
                        pVehicle->m_nVehicleFlags.bSirenOrAlarm = false;
                }
                else if (pVehicle->GetModelIndex() == MODEL_COPBIKE)
                {
                    if (pVehicle->pDriver)
                    {
                        bool bAddNewTask = true;
                        CTask *pTaskPrimary = pVehicle->pDriver->GetPedIntelligence()->GetTaskPrimary();
                        if (pTaskPrimary)
                        {
                            if (pTaskPrimary->GetTaskType() == CTaskTypes::TASK_COMPLEX_SEQUENCE)
                            {
                                CTaskComplexSequence *pTaskSeq = (CTaskComplexSequence *)pTaskPrimary;
                                if (pTaskSeq->Contains(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER) ||
                                    pTaskSeq->Contains(CTaskTypes::TASK_SIMPLE_GANG_DRIVEBY))
                                    bAddNewTask = false;
                            }
                        }
                        if (bAddNewTask)
                        {
                            CTaskComplexSequence *pTaskSeq = new CTaskComplexSequence();
                            pTaskSeq->AddTask(new CTaskComplexEnterCarAsDriver(pVehicle));
                            pTaskSeq->AddTask(new CTaskSimpleGangDriveBy(FindPlayerPed(-1), NULL, 50.0f, 50,
                                                                         DRIVEBY_AI_ALL_DIRN, false));
                            CEventScriptCommand eventScriptCommand(TASK_PRIORITY_PRIMARY, pTaskSeq,
                                                                   false);
                            pVehicle->pDriver->GetPedIntelligence()->AddEvent(eventScriptCommand, false);
                            pVehicle->pDriver->SetCurrentWeapon(WEAPONTYPE_PISTOL);
                        }
                    }
                }
            }
            if (pVehicle->GetIsLawEnforcer())
                MellowOutChaseSpeed(pVehicle);
            BackToCruisingIfNoWantedLevel(pVehicle);
            break;
        }
        case CAutoPilot::MISSION_DO_DRIVEBY_FARAWAY:
            // FAKEMATCH (#2674): three more held c1 numbers (one fewer, mod 4) by DO_DRIVEBY_CLOSE
            if (KeepIt(pVehicle->AutoPilot.pTargetEntity) && KeepIt(pVehicle->AutoPilot.pTargetEntity) &&
                KeepIt(pVehicle->AutoPilot.pTargetEntity))
            {
                Distance =
                    CMaths::Sqrt((pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) *
                                     (pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) +
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y) *
                                     (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y));
                if (Distance < FindSwitchDistanceClose(pVehicle))
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_DO_DRIVEBY_CLOSE;
            }
            else
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
            }
            break;
        case CAutoPilot::MISSION_DO_DRIVEBY_CLOSE:
            if (!pVehicle->AutoPilot.pTargetEntity)
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                break;
            }
            Distance =
                CMaths::Sqrt((pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) *
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().x - pVehicle->GetPosition().x) +
                             (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y) *
                                 (pVehicle->AutoPilot.pTargetEntity->GetPosition().y - pVehicle->GetPosition().y));
            if (Distance > FindSwitchDistanceFar(pVehicle))
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_DO_DRIVEBY_FARAWAY;
                CCarCtrl::JoinCarWithRoadSystem(pVehicle);
            }
            break;
        case CAutoPilot::MISSION_EMERGENCYVEHICLE_STOP:
        case CAutoPilot::MISSION_PROTECTION_REAR:
        case CAutoPilot::MISSION_PROTECTION_FRONT:
            break;
        case CAutoPilot::MISSION_ESCORT_LEFT_FARAWAY:
        case CAutoPilot::MISSION_ESCORT_RIGHT_FARAWAY:
        case CAutoPilot::MISSION_ESCORT_REAR_FARAWAY:
        case CAutoPilot::MISSION_ESCORT_FRONT_FARAWAY:
            Distance = CMaths::Sqrt((FindPlayerCoors(-1).x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors(-1).x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors(-1).y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors(-1).y - pVehicle->GetPosition().y));
            // the four _FARAWAY escorts follow the four close ones in the same order
            if (Distance < FindSwitchDistanceClose(pVehicle))
                pVehicle->AutoPilot.Mission -=
                    CAutoPilot::MISSION_ESCORT_LEFT_FARAWAY - CAutoPilot::MISSION_ESCORT_LEFT;
            break;
        case CAutoPilot::MISSION_ESCORT_LEFT:
        case CAutoPilot::MISSION_ESCORT_RIGHT:
        case CAutoPilot::MISSION_ESCORT_REAR:
        case CAutoPilot::MISSION_ESCORT_FRONT:
            // FAKEMATCH (#2674): one more held c1 number ahead of ESCORT's close distance
            if (KeepIt(pVehicle->AutoPilot.AISwitchToStraightLineDistance) < 240)
            {
                Distance = CMaths::Sqrt((FindPlayerCoors(-1).x - pVehicle->GetPosition().x) *
                                            (FindPlayerCoors(-1).x - pVehicle->GetPosition().x) +
                                        (FindPlayerCoors(-1).y - pVehicle->GetPosition().y) *
                                            (FindPlayerCoors(-1).y - pVehicle->GetPosition().y));
                if (Distance > FindSwitchDistanceFar(pVehicle))
                {
                    if (!CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, FindPlayerCoors(-1), true, false))
                        pVehicle->AutoPilot.Mission +=
                            CAutoPilot::MISSION_ESCORT_LEFT_FARAWAY - CAutoPilot::MISSION_ESCORT_LEFT;
                }
            }
            break;
        default:
            if (pVehicle->GetIsLawEnforcer() && FindPlayerPed(-1)->GetWantedLevel() > WANTED_CLEAN &&
                !CCullZones::NoPolice())
            {
                if (ABS(FindPlayerCoors(-1).x - pVehicle->GetPosition().x) > 10.0f ||
                    ABS(FindPlayerCoors(-1).y - pVehicle->GetPosition().y) > 10.0f)
                {
                    pVehicle->AutoPilot.CruiseSpeed = FindPoliceCarSpeedForWantedLevel(pVehicle);
                    if (pVehicle->GetStatus() != STATUS_GHOST)
                        pVehicle->SetStatus(STATUS_PHYSICS);
                    if (pVehicle->GetVehicleAppearance() == APR_BOAT)
                        pVehicle->AutoPilot.Mission = FindPoliceBoatMissionForWantedLevel();
                    else if (pVehicle->GetVehicleAppearance() == APR_BIKE)
                        pVehicle->AutoPilot.Mission = FindPoliceBikeMissionForWantedLevel();
                    else
                        pVehicle->AutoPilot.Mission = FindPoliceCarMissionForWantedLevel();
                    pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_NONE;
                    pVehicle->AutoPilot.DrivingMode = CAutoPilot::DRIVINGMODE_AVOIDCARS;
                }
                else if (pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_CRUISE)
                {
                    if (pVehicle->GetStatus() != STATUS_GHOST)
                        pVehicle->SetStatus(STATUS_PHYSICS);
                    TellOccupantsToLeaveCar(pVehicle);
                    pVehicle->AutoPilot.CruiseSpeed = 0;
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                    if (FindPlayerPed(-1)->GetWantedLevel() <= WANTED_LEVEL1)
                        pVehicle->m_nVehicleFlags.bSirenOrAlarm = false;
                }
            }
            break;
        }
        break;
    case STATUS_ABANDONED:
    case STATUS_WRECKED:
        pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
        pVehicle->AutoPilot.CruiseSpeed = 0;
        break;
    }

    if (pVehicle->GetIsLawEnforcer() && FindPlayerPed(-1)->GetWantedLevel() >= WANTED_LEVEL1 &&
        CCullZones::PoliceAbandonCars())
    {
        TellOccupantsToLeaveCar(pVehicle);
        pVehicle->AutoPilot.CruiseSpeed = 0;
        pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
    }

    Vel = pVehicle->GetMoveSpeed().x * pVehicle->GetMoveSpeed().x +
          pVehicle->GetMoveSpeed().y * pVehicle->GetMoveSpeed().y;

    if (Vel > 0.05f * 0.05f)
    {
        pVehicle->AutoPilot.LastTimeMoving = CTimer::GetTimeInMilliseconds();
        pVehicle->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds();
    }

    if (pVehicle->AutoPilot.TempAction == CAutoPilot::TEMPACT_NONE &&
        pVehicle->AutoPilot.Mission != CAutoPilot::MISSION_NONE &&
        pVehicle->AutoPilot.Mission != CAutoPilot::MISSION_STOP_FOREVER &&
        pVehicle->AutoPilot.Mission != CAutoPilot::MISSION_BLOCKPLAYER_HANDBRAKESTOP && pVehicle->AutoPilot.CruiseSpeed != 0 &&
        pVehicle->AutoPilot.Mission != CAutoPilot::MISSION_PROTECTION_REAR &&
        pVehicle->AutoPilot.Mission != CAutoPilot::MISSION_PROTECTION_FRONT &&
        pVehicle->AutoPilot.Mission != CAutoPilot::MISSION_ESCORT_LEFT &&
        pVehicle->AutoPilot.Mission != CAutoPilot::MISSION_ESCORT_RIGHT &&
        pVehicle->AutoPilot.Mission != CAutoPilot::MISSION_ESCORT_REAR &&
        pVehicle->AutoPilot.Mission != CAutoPilot::MISSION_ESCORT_FRONT &&
        pVehicle->AutoPilot.Mission != CAutoPilot::MISSION_FOLLOWCAR_CLOSE)
    {
        if (CTimer::GetTimeInMilliseconds() - pVehicle->m_LastCollisionTime > 500)
            pVehicle->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds();

        if (Vel < 0.012f * 0.012f)
        {
            Int32 StuckDur = 1000;
            if (pVehicle->AutoPilot.DrivingMode == CAutoPilot::DRIVINGMODE_STOPFORCARS ||
                pVehicle->AutoPilot.DrivingMode == CAutoPilot::DRIVINGMODE_STOPFORCARS_IGNORELIGHTS)
                StuckDur = (pVehicle->RandomSeed & 15) * 500 + 20000;

            if ((Int32)(CTimer::GetTimeInMilliseconds() - pVehicle->AutoPilot.LastTimeNotStuck) > StuckDur)
            {
                if (CTimer::GetTimeInMilliseconds() < pVehicle->AutoPilot.LastTimeWeStartedTempActReverse + 10000)
                    pVehicle->AutoPilot.WhatToTryForReverse = (pVehicle->AutoPilot.WhatToTryForReverse + 1) % 4;
                else
                    pVehicle->AutoPilot.WhatToTryForReverse = 0;

                pVehicle->AutoPilot.LastTimeWeStartedTempActReverse = CTimer::GetTimeInMilliseconds();

                if ((pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_NONE ||
                     pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_CRUISE) &&
                    pVehicle->GetVehicleCreatedBy() != MISSION_VEHICLE && !pVehicle->m_nVehicleFlags.bMadDriver)
                {
                    pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 700;
                    pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_REVERSE;
                }
                else
                {
                    switch (pVehicle->AutoPilot.WhatToTryForReverse)
                    {
                    case 0:
                        pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 1500;
                        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_REVERSE;
                        break;
                    case 1:
                        pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 4000;
                        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_REVERSE;
                        break;
                    case 2:
                        pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 2500;
                        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_REVERSE_LEFT;
                        break;
                    case 3:
                        pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 2500;
                        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_REVERSE_RIGHT;
                        break;
                    }
                }
                pVehicle->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds();

                if (pVehicle->GetVehicleCreatedBy() == RANDOM_VEHICLE)
                {
                    switch (pVehicle->AutoPilot.DrivingMode)
                    {
                    case CAutoPilot::DRIVINGMODE_STOPFORCARS:
                    case CAutoPilot::DRIVINGMODE_SLOWDOWNFORCARS:
                    case CAutoPilot::DRIVINGMODE_STOPFORCARS_IGNORELIGHTS:
                    case CAutoPilot::DRIVINGMODE_AVOIDCARS_STOPFORPEDS_OBEYLIGHTS:
                        pVehicle->AutoPilot.DrivingMode = CAutoPilot::DRIVINGMODE_AVOIDCARS;
                        break;
                    }
                }

                if (pVehicle->GetStatus() == STATUS_SIMPLE)
                    pVehicle->SetStatus(STATUS_PHYSICS);

                pVehicle->PlayCarHorn();
            }
        }
    }

    if (!(pVehicle->RandomSeed & 7) && CTimer::GetTimeInMilliseconds() - pVehicle->AutoPilot.LastTimeMoving > 30000 &&
        CTimer::GetPreviousTimeInMilliseconds() - pVehicle->AutoPilot.LastTimeMoving <= 30000)
    {
        if (pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_CRUISE)
        {
            if (!CTrafficLights::ShouldCarStopForBridge(pVehicle))
            {
                CCarCtrl::SwitchVehicleToRealPhysics(pVehicle);
                pVehicle->AutoPilot.DrivingMode = CAutoPilot::DRIVINGMODE_AVOIDCARS;
                pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_REVERSE;
                pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 400;
            }
        }
    }

    if (pVehicle->GetIsLawEnforcer() && (pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_RAMPLAYER_FARAWAY ||
                                         pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_RAMPLAYER_CLOSE))
    {
        if (FindPlayerVehicle(-1, false) && FindPlayerVehicle(-1, false)->GetVehicleAppearance() == APR_BIKE)
            pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY;
    }

    if (pVehicle->GetMatrix().GetUp().z < -0.7f)
    {
        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_WAIT;
        pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 1000;
    }
    if (pVehicle->AutoPilot.TempAction == CAutoPilot::TEMPACT_NONE ||
        pVehicle->AutoPilot.TempAction == CAutoPilot::TEMPACT_BOOST_USE_STEERING_ANGLE)
    {
        switch (pVehicle->AutoPilot.Mission)
        {
        case CAutoPilot::MISSION_RAMPLAYER_FARAWAY:
        case CAutoPilot::MISSION_RAMPLAYER_CLOSE:
        case CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY:
        case CAutoPilot::MISSION_BLOCKPLAYER_CLOSE:
        case CAutoPilot::MISSION_APPROACHPLAYER_FARAWAY:
        case CAutoPilot::MISSION_APPROACHPLAYER_CLOSE:
            if (FindPlayerVehicle(-1, false))
            {
                CVector FrontPlayer = FindPlayerVehicle(-1, false)->GetMatrix().GetForward();
                FrontPlayer.z = 0.0f;
                FrontPlayer.Normalise();
                CVector FrontCar = pVehicle->GetForward();
                FrontCar.z = 0.0f;
                FrontCar.Normalise();

                if (FindPlayerSpeed(-1).Magnitude() > pVehicle->GetMoveSpeed().Magnitude() &&
                    FindPlayerSpeed(-1).Magnitude() > 0.1f &&
                    FindPlayerVehicle(-1, false)->GetMatrix().GetForward().x * pVehicle->GetMatrix().GetForward().x +
                            FindPlayerVehicle(-1, false)->GetMatrix().GetForward().y *
                                pVehicle->GetMatrix().GetForward().y >
                        0.0f)
                {
                    dX1 = pVehicle->GetPosition().x - FindPlayerCoors(-1).x;
                    dY1 = pVehicle->GetPosition().y - FindPlayerCoors(-1).y;
                    Length1 = CMaths::Sqrt(dX1 * dX1 + dY1 * dY1);
                    dX2 = FindPlayerSpeed(-1).x;
                    dY2 = FindPlayerSpeed(-1).y;
                    Length2 = CMaths::Sqrt(dX2 * dX2 + dY2 * dY2);

                    if (dX1 * dX2 + dY1 * dY2 > Length1 * 0.5f * Length2)
                    {
                        if ((FindPlayerCoors(-1) - pVehicle->GetPosition()).Magnitude() > 12.0f)
                        {
                            pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_WAIT;
                            pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 250;
                        }

                        if ((FindPlayerCoors(-1) - pVehicle->GetPosition()).Magnitude() < 20.0f &&
                            DotProduct(FrontPlayer, FrontCar) > 0.8f && FindPlayerSpeed(-1).Magnitude() > 0.6f &&
                            pVehicle->GetMoveSpeed().Magnitude() < FindPlayerSpeed(-1).Magnitude() - 0.2f)
                        {
                            pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_BOOST_USE_STEERING_ANGLE;
                            pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 250;

                            CVector TargetCoors = FindPlayerCoors(-1) + FindPlayerSpeed(-1) * 120.0f;
                            float TargetOrientation = CGeneral::GetATanOfXY(TargetCoors.x - pVehicle->GetPosition().x,
                                                                            TargetCoors.y - pVehicle->GetPosition().y);
                            float CarOrientation = CGeneral::GetATanOfXY(pVehicle->GetMatrix().GetForward().x,
                                                                         pVehicle->GetMatrix().GetForward().y);
                            float AngleDiff = TargetOrientation - CarOrientation;

                            while (AngleDiff < -PI)
                                AngleDiff += TWOPI;
                            while (AngleDiff > PI)
                                AngleDiff -= TWOPI;

                            float MaxSteerAngle = CCarCtrl::FindMaxSteerAngle(pVehicle);
                            if (AngleDiff < -MaxSteerAngle)
                                AngleDiff = -MaxSteerAngle;
                            if (AngleDiff > MaxSteerAngle)
                                AngleDiff = MaxSteerAngle;
                            pVehicle->SetSteerAngle(AngleDiff);
                        }
                    }
                }

                if (DotProduct(FrontPlayer, FrontCar) < -0.8f && FindPlayerSpeed(-1).Magnitude() > 0.3f &&
                    (FindPlayerCoors(-1) - pVehicle->GetPosition()).Magnitude() < 45.0f)
                {
                    float Side = DotProduct(FindPlayerCoors(-1) - pVehicle->GetPosition(), pVehicle->GetRight());

                    if (pVehicle->GetMoveSpeed().Magnitude() > 0.5f)
                    {
                        if (CMaths::Abs(Side) < 15.0f)
                        {
                            if (Side < 0.0f)
                                pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_HANDBRAKETURNLEFT;
                            else
                                pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_HANDBRAKETURNRIGHT;
                        }
                        pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 2000;
                    }
                }
            }
            break;
        }
    }

    if (pVehicle->m_nVehicleFlags.bSirenOrAlarm)
    {
        if (((CGeneral::GetRandomNumber() ^ pVehicle->RandomSeed) & 255) == 173)
            pVehicle->m_cHorn = 45;
    }

    float DesiredMultiplier = 1.0f, MaxChange;
    if (pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_CRUISE)
        DesiredMultiplier = CCarCtrl::FindSpeedMultiplierWithSpeedFromNodes(pVehicle->AutoPilot.SpeedFromNodes);

    MaxChange = CTimer::GetTimeStep() * 0.01f;
    if (ABS(pVehicle->AutoPilot.SpeedMultiplier - DesiredMultiplier) < MaxChange)
        pVehicle->AutoPilot.SpeedMultiplier = DesiredMultiplier;
    else if (pVehicle->AutoPilot.SpeedMultiplier > DesiredMultiplier)
        pVehicle->AutoPilot.SpeedMultiplier -= MaxChange;
    else
        pVehicle->AutoPilot.SpeedMultiplier += MaxChange;

    if (pVehicle->GetIsLawEnforcer() && FindPlayerPed(-1)->GetWantedLevel() > WANTED_CLEAN)
    {
        bool bOnLand = false, bOnWater = false;

        if (FindPlayerVehicle(-1, false))
        {
            if (FindPlayerVehicle(-1, false)->GetVehicleAppearance() == APR_CAR ||
                FindPlayerVehicle(-1, false)->GetVehicleAppearance() == APR_BIKE)
                bOnLand = true;
            if (FindPlayerVehicle(-1, false)->GetVehicleAppearance() == APR_BOAT)
                bOnWater = true;
        }
        else
        {
            if (FindPlayerPed(-1)->GetPedIntelligence()->GetTaskSwim())
                bOnWater = true;
            else
                bOnLand = true;
        }

        if (bOnLand)
        {
            if (pVehicle->GetVehicleAppearance() == APR_BOAT)
            {
                pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_WAIT;
                pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 1000;
            }
        }
        else if (bOnWater)
        {
            if (pVehicle->GetVehicleAppearance() == APR_CAR || pVehicle->GetVehicleAppearance() == APR_BIKE)
            {
                pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_WAIT;
                pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 1000;
            }
        }
    }

    if ((CTimer::m_FrameCounter & 15) == 14 && pVehicle->GetIsLawEnforcer() &&
        (pVehicle->GetStatus() == STATUS_SIMPLE || pVehicle->GetStatus() == STATUS_PHYSICS) &&
        pVehicle->AutoPilot.Mission == CAutoPilot::MISSION_CRUISE && pVehicle->GetVehicleType() == VEHICLE_TYPE_CAR &&
        CPopCycle::m_bCurrentZoneIsGangArea)
    {
        Int32 GangMembers = 0;
        CPedPool &pool = CPools::GetPedPool();
        CPed *pPed;
        int32 i;

        for (i = pool.GetSize(); i--;)
        {
            if ((pPed = pool.GetSlot(i)) != NULL)
            {
                if (pPed->GetPedType() >= PEDTYPE_GANG1 && pPed->GetPedType() <= PEDTYPE_DEALER)
                {
                    if ((pVehicle->GetPosition() - pPed->GetPosition()).Magnitude() < 10.0f)
                        GangMembers++;
                }
            }
        }
        pVehicle->AutoPilot.CruiseSpeed = MAX(1, 10 - GangMembers);
    }
}
