#include "carai.h"
// here, not with the other ../Core headers: UpdateCarAI (41da30) pairs its Sqrt distances' GetPosition() copies by
// FindPlayerCoors's symbol number, and under the real precompiled header it keeps its bytes with that number between
// 967 and 3862 above the empty header's (docs/symptoms/2026-11-20-0833-*). Android's carai.cpp lists its includes
// sorted by path, so its order says nothing of the original's
#include "../Core/player.h"
#include "carctrl.h"
#include "record.h"
#include "trafficlights.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Event/Events.h"
// General.h after Events.h: the original's layout places it there, as its carai.obj has CGeneral::GetRandomNumberInRange's
// copy (41bd90) after CEntity::SetStatus and CPhysical::GetMatrix (41bd60, 41bd80) and ahead of CVehicle's (41bdc0-41be10)
#include "../Core/General.h"
// after Events.h, which parses Placeable.h first: see Events.h's include of Object.h (#3751, aeh)
#include "../Core/Wanted.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
// PedIntelligence.h ahead of VehicleModelInfo.h, as the original has CPedIntelligence's copies (41be90-41bee0) ahead
// of CVehicleModelInfo::GetVehicleList (41bf00); Events.h doesn't bring it in (Events.cpp)
#include "../Peds/PedIntelligence.h"
// TaskPolice.h between them: the original's layout places it there, as its carai.obj has
// CTaskComplexCopInCar::SetArrivedAtDestination's copy (41bef0) after CPedIntelligence's (41be90-41bee0) and ahead of
// CVehicleModelInfo::GetVehicleList (41bf00)
#include "../Task/TaskPolice.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Peds/Ped.h"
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

void CCarAI::BackToCruisingIfNoWantedLevel(CVehicle *pVehicle)
{
    if (pVehicle->GetIsLawEnforcer())
    {
        if (FindPlayerWanted()->m_EverybodyBackOff ||
            (pVehicle->GetIsLawEnforcer() && (FindPlayerPed()->GetWantedLevel() == WANTED_CLEAN ||
                                              FindPlayerWanted()->PoliceBackOff() || CCullZones::NoPolice())))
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

        if (FindPlayerPed()->GetWantedLevel() > WANTED_LEVEL1)
        {
            CPed *pPolice2 = pVehicle->SetupPassenger(0, -1, false, false);

            if (FindPlayerPed()->GetWantedLevel() > WANTED_LEVEL2)
            {
                if (CGeneral::GetRandomNumberInRange(0.0f, 1.0f) < 0.25f)
                    pPolice->GiveDelayedWeapon(WEAPONTYPE_SHOTGUN, 1000);
                else if (CGeneral::GetRandomNumberInRange(0.0f, 1.0f) < 0.25f)
                    pPolice2->GiveDelayedWeapon(WEAPONTYPE_SHOTGUN, 1000);
            }

            pPolice->GetPedIntelligence()->ClearTasks(true, true);
            pPolice->GetPedIntelligence()->AddTaskPrimary(
                new CTaskComplexCopInCar(pVehicle, pPolice2, FindPlayerPed(), true), true);
            pPolice2->GetPedIntelligence()->ClearTasks(true, true);
            pPolice2->GetPedIntelligence()->AddTaskPrimary(
                new CTaskComplexCopInCar(pVehicle, pPolice, FindPlayerPed(), false), true);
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
        if (FindPlayerPed()->GetWantedLevel() > WANTED_LEVEL1)
        {
            pPolice = pVehicle->SetUpDriver(-1, false, false);
            CTaskSimpleCarSetPedOut task(pVehicle, CAR_DOOR_LF, true);
            task.ProcessPed(pPolice);
            pPolice->AttachPedToEntity(pVehicle, CVector(0.0f, 3.0f, 2.0f), 0, TWOPI, WEAPONTYPE_PISTOL);
            pPolice->m_nPedFlags.bStayInSamePlace = true;
            pPolice->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexKillPedFromBoat(FindPlayerPed()), false);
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
            if (pVehicle->GetStatus() != STATUS_GHOST) pVehicle->SetStatus(STATUS_PHYSICS);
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
        if (pVehicle->GetStatus() != STATUS_GHOST) pVehicle->SetStatus(STATUS_PHYSICS);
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
        if (pVehicle->GetStatus() != STATUS_GHOST) pVehicle->SetStatus(STATUS_PHYSICS);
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
        if (pVehicle->GetStatus() != STATUS_GHOST) pVehicle->SetStatus(STATUS_PHYSICS);
        pVehicle->AutoPilot.TargetCoors = *pTargetCoors;
        pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_GOTOCOORDINATES_RACING;
        CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, *pTargetCoors, false, false);
    }
    return CMaths::Sqrt((pVehicle->GetPosition().x - pTargetCoors->x) * (pVehicle->GetPosition().x - pTargetCoors->x) +
                        (pVehicle->GetPosition().y - pTargetCoors->y) * (pVehicle->GetPosition().y - pTargetCoors->y));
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

    if (FindPlayerWanted()->m_WantedLevel == WANTED_LEVEL1)
    {
        Distance = (pVehicle->GetPosition() - FindPlayerCoors()).Magnitude();
        if (FindPlayerVehicle())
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
    else if (FindPlayerWanted()->m_WantedLevel == WANTED_LEVEL2)
    {
        Distance = (pVehicle->GetPosition() - FindPlayerCoors()).Magnitude();
        if (FindPlayerVehicle())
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

    if (!FindPlayerVehicle() && FindPlayerPed()->m_vecMoveSpeed.Magnitude() < 0.07f)
    {
        if ((FindPlayerCoors() - pVehicle->GetPosition()).Magnitude() < 30.0f)
            pVehicle->AutoPilot.CruiseSpeed = MIN(pVehicle->AutoPilot.CruiseSpeed, 10);
    }
}

void CCarAI::TellCarToRamOtherCar(CVehicle *pOurVehicle, CVehicle *pTargetVehicle)
{
    pOurVehicle->AutoPilot.pTargetEntity = pTargetVehicle;
    REGISTER_REFERENCE(pTargetVehicle, &pOurVehicle->AutoPilot.pTargetEntity);

    CCarCtrl::JoinCarWithRoadSystem(pOurVehicle);
    pOurVehicle->AutoPilot.Mission = CAutoPilot::MISSION_RAMCAR_FARAWAY;

    pOurVehicle->SetEngineOn(true);
    pOurVehicle->AutoPilot.CruiseSpeed = MAX(pOurVehicle->AutoPilot.CruiseSpeed, 6);
}

void CCarAI::TellCarToBlockOtherCar(CVehicle *pOurVehicle, CVehicle *pTargetVehicle)
{
    pOurVehicle->AutoPilot.pTargetEntity = pTargetVehicle;
    REGISTER_REFERENCE(pTargetVehicle, &pOurVehicle->AutoPilot.pTargetEntity);

    CCarCtrl::JoinCarWithRoadSystem(pOurVehicle);
    pOurVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKCAR_FARAWAY;

    pOurVehicle->SetEngineOn(true);
    pOurVehicle->AutoPilot.CruiseSpeed = MAX(pOurVehicle->AutoPilot.CruiseSpeed, 6);
}

void CCarAI::TellCarToFollowOtherCar(CVehicle *pOurVehicle, CVehicle *pTargetVehicle, float FollowDistance)
{
    pOurVehicle->AutoPilot.pTargetEntity = pTargetVehicle;
    REGISTER_REFERENCE(pTargetVehicle, &pOurVehicle->AutoPilot.pTargetEntity);

    CCarCtrl::JoinCarWithRoadSystem(pOurVehicle);
    pOurVehicle->AutoPilot.Mission = CAutoPilot::MISSION_FOLLOWCAR_FARAWAY;

    pOurVehicle->SetEngineOn(true);
    pOurVehicle->AutoPilot.CruiseSpeed = MAX(pOurVehicle->AutoPilot.CruiseSpeed, 6);
    pOurVehicle->AutoPilot.FollowCarDistance = FollowDistance;
}

Int8 CCarAI::FindPoliceCarMissionForWantedLevel()
{
    switch (FindPlayerWanted()->m_WantedLevel)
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
    switch (FindPlayerWanted()->m_WantedLevel)
    {
    default:
        if (FindPlayerVehicle())
            return CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY;
        return CAutoPilot::MISSION_BOAT_CIRCLEPLAYER;
    case WANTED_LEVEL2:
    case WANTED_LEVEL3:
    case WANTED_LEVEL4:
    case WANTED_LEVEL5:
    case WANTED_LEVEL6:
        if (FindPlayerVehicle())
            return CAutoPilot::MISSION_BOAT_ATTACKPLAYER;
        return CAutoPilot::MISSION_BOAT_CIRCLEPLAYER;
    }
}

Int32 CCarAI::FindPoliceCarSpeedForWantedLevel(CVehicle *pVehicle)
{
    switch (FindPlayerWanted()->m_WantedLevel)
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
    switch (FindPlayerWanted()->m_WantedLevel)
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

void CCarAI::MakeWayForCarWithSiren(CVehicle *pVehicleWithSiren)
{
    CVehiclePool &VehiclePool = CPools::GetVehiclePool();
    CVehicle *pVehicle;
    Int32 i = VehiclePool.GetSize();
    float Distance, SirenCarSpeed, DotProd, DotProd2;
    float SirenCarForwardX, SirenCarForwardY;
    float DeltaX, DeltaY, CarSpeedX, CarSpeedY, CarSpeed;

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
                                if (pVehicle->GetStatus() != STATUS_GHOST) pVehicle->SetStatus(STATUS_PHYSICS);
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

// Android's text, with no probes (carai, 2026-11-20, #2674). Its Sqrt distances pair their GetPosition() copies by
// commute ranks whose low 16 bits add FindPlayerCoors's symbol number, so in the FindPlayerCoors cases (41ebc3,
// 41f137, 41f788) the order depends on how many symbols the unit has ahead of player.h's declaration: this text keeps
// its bytes with 967 to 3862 more than the empty precompiled header gave, except 1594 to 1660. Under the empty header
// it took #2674's five KeepIt probes; under the real one it has 2254 more with player.h right after carai.h, and none
// of them (docs/symptoms/2026-11-20-0833-*). Earlier notes, from the empty header:
// (top9, 2026-11-14) The x term's two `(sub ...)` trees are ranked by their GetPosition() return temporaries' C2
// numbers mod 4 (the top two bits of the commute rank), so the higher rank goes first unless the pair wraps.
// (ddiff, 2026-11-13) Android declares the same locals (it only leaves StuckDur and DesiredMultiplier uninitialised,
// the same code for scalars). `CVector TargetCoors; TargetCoors = ...;` gives 42 but more stack offsets (95 -> 182).
// A draft, compiled outside NONMATCHING as it is what emits this file's copies at 41bd20-41bf50 and 41cc30.
// (clangcol, 2026-11-14) The original's columns show the Sqrt distances written out as here, one column per operator,
// in our operand order: line 167 has FindPlayerCoors() at :32, its .x at :50, the `-` at :52, GetPosition().x at :78
// and the `*` at :81 (the y terms on 168).
// (steamw, 2026-11-14) Steam's VC10 build (41ea40, certain): fStaticTimeToGetOut is set to 2500 and then to 20000 in
// an `if` (both exes store the default first; VC10 if-converts a ternary either way round, cl 13 doesn't care).
// (dead, 2026-11-18) Android's `?:` for fStaticTimeToGetOut (libGTASA's columns at 786 are its text's, not this if)
// moves another site, so it isn't kept. Android's MAX(Sqrt(...), 0.001f) in BLOCKPLAYER_FORWARDANDBACK changes the
// code (4483 bytes under the real header, carai).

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
        if (FindPlayerPed()->GetWantedLevel() < WANTED_LEVEL3 || !FindPlayerVehicle())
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
            Distance = CMaths::Sqrt((FindPlayerCoors().x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors().x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors().y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors().y - pVehicle->GetPosition().y));
            if (Distance < FindSwitchDistanceClose(pVehicle) ||
                (EntitiesGoHeadOn(FindPlayerEntity(), pVehicle) && Distance < 40.0f))
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_RAMPLAYER_CLOSE;
                if (pVehicle->UsesSiren())
                    pVehicle->m_nVehicleFlags.bSirenOrAlarm = true;
            }
            BackToCruisingIfNoWantedLevel(pVehicle);
            break;
        case CAutoPilot::MISSION_RAMPLAYER_CLOSE:
            Distance = CMaths::Sqrt((FindPlayerCoors().x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors().x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors().y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors().y - pVehicle->GetPosition().y));
            if (Distance > FindSwitchDistanceFar(pVehicle))
            {
                if (!CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, FindPlayerCoors(), true, false))
                {
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_RAMPLAYER_FARAWAY;
                    pVehicle->m_nVehicleFlags.bSirenOrAlarm = false;
                    pVehicle->m_cHorn = 0;
                }
            }
            else
            {
                if (FindPlayerVehicle() && pVehicle->GetHasCollidedWith(FindPlayerVehicle()))
                {
                    if (pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_TURNLEFT &&
                        pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_TURNRIGHT)
                    {
                        if (FindPlayerVehicle()->GetMoveSpeed().Magnitude() < 0.05f)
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

                if (FindPlayerVehicle() && FindPlayerVehicle()->GetMoveSpeed().Magnitude() < 0.05f)
                    pVehicle->GetOutOfCarTimer += CTimer::GetTimeStep() * (1000.0f / 60.0f);
                else
                    pVehicle->GetOutOfCarTimer = 0;

                if (!FindPlayerVehicle() || FindPlayerVehicle()->IsUpsideDown() ||
                    (FindPlayerVehicle()->GetMoveSpeed().Magnitude() < 0.05f &&
                     pVehicle->GetOutOfCarTimer > 2500))
                {
                    if (pVehicle->GetIsLawEnforcer() &&
                        (pVehicle->GetModelIndex() != MODEL_RHINO || pVehicle->RandomSeed > 10000) && Distance < 10.0f)
                    {
                        TellOccupantsToLeaveCar(pVehicle);
                        pVehicle->AutoPilot.CruiseSpeed = 0;
                        pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                        if (FindPlayerPed()->GetWantedLevel() <= WANTED_LEVEL1)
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
            Distance = CMaths::Sqrt((FindPlayerCoors().x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors().x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors().y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors().y - pVehicle->GetPosition().y));
            if (Distance < FindSwitchDistanceClose(pVehicle) ||
                (EntitiesGoHeadOn(FindPlayerEntity(), pVehicle) && Distance < 40.0f))
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKPLAYER_CLOSE;
                if (pVehicle->UsesSiren())
                    pVehicle->m_nVehicleFlags.bSirenOrAlarm = true;
            }
            BackToCruisingIfNoWantedLevel(pVehicle);
            break;
        case CAutoPilot::MISSION_BLOCKPLAYER_CLOSE:
            Distance = CMaths::Sqrt((FindPlayerCoors().x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors().x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors().y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors().y - pVehicle->GetPosition().y));
            if (Distance > FindSwitchDistanceFar(pVehicle))
            {
                if (!CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, FindPlayerCoors(), true, false))
                {
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY;
                    pVehicle->m_nVehicleFlags.bSirenOrAlarm = false;
                    pVehicle->m_cHorn = 0;
                }
            }
            else
            {
                if (FindPlayerVehicle() && FindPlayerVehicle()->GetMoveSpeed().Magnitude() < 0.04f)
                    pVehicle->GetOutOfCarTimer += CTimer::GetTimeStep() * (1000.0f / 60.0f);
                else
                    pVehicle->GetOutOfCarTimer = 0;

                if (!FindPlayerVehicle() || FindPlayerVehicle()->IsUpsideDown() ||
                    (FindPlayerVehicle()->GetMoveSpeed().Magnitude() < 0.04f &&
                     pVehicle->GetOutOfCarTimer > 2500))
                {
                    if (pVehicle->GetIsLawEnforcer() &&
                        (pVehicle->GetModelIndex() != MODEL_RHINO || pVehicle->RandomSeed > 10000) && Distance < 10.0f)
                    {
                        TellOccupantsToLeaveCar(pVehicle);
                        pVehicle->AutoPilot.CruiseSpeed = 0;
                        pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                        if (FindPlayerPed()->GetWantedLevel() <= WANTED_LEVEL1)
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
                if (pVehicle->AutoPilot.pTargetEntity == FindPlayerVehicle())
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
            Distance = CMaths::Sqrt((FindPlayerCoors().x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors().x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors().y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors().y - pVehicle->GetPosition().y));
            if (Distance < 13.0f)
            {
                TellOccupantsToLeaveCar(pVehicle);
                pVehicle->AutoPilot.CruiseSpeed = 0;
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_STOP_FOREVER;
            }
            if (Distance > 70.0f || FindPlayerWanted()->m_EverybodyBackOff ||
                (pVehicle->GetIsLawEnforcer() && (FindPlayerPed()->GetWantedLevel() == WANTED_CLEAN ||
                                                  FindPlayerWanted()->PoliceBackOff() || CCullZones::NoPolice())))
            {
                TellOccupantsToLeaveCar(pVehicle);
                pVehicle->AutoPilot.CruiseSpeed = 0;
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_STOP_FOREVER;
            }
            break;
        case CAutoPilot::MISSION_BLOCKPLAYER_FORWARDANDBACK:
            DeltaX = FindPlayerCoors().x - pVehicle->GetPosition().x;
            DeltaY = FindPlayerCoors().y - pVehicle->GetPosition().y;

            Length = MAX(0.001f, CMaths::Sqrt(DeltaX * DeltaX + DeltaY * DeltaY));
            DeltaX /= Length;
            DeltaY /= Length;

            if (!FindPlayerVehicle() ||
                DeltaX * FindPlayerSpeed().x + DeltaY * FindPlayerSpeed().y > 0.05f)
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKPLAYER_CLOSE;
            }
            BackToCruisingIfNoWantedLevel(pVehicle);
            break;
        case CAutoPilot::MISSION_BOAT_ATTACKPLAYER:
            if (pVehicle->GetIsLawEnforcer())
            {
                if (!FindPlayerVehicle())
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BOAT_CIRCLEPLAYER;
                MellowOutChaseSpeedBoat(pVehicle);
                BackToCruisingIfNoWantedLevel(pVehicle);
            }
            break;
        case CAutoPilot::MISSION_BOAT_CIRCLEPLAYER:
            if (pVehicle->GetIsLawEnforcer())
            {
                if (FindPlayerVehicle())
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
            Distance = CMaths::Sqrt((FindPlayerCoors().x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors().x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors().y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors().y - pVehicle->GetPosition().y));
            if (Distance < FindSwitchDistanceClose(pVehicle))
            {
                pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_APPROACHPLAYER_CLOSE;
                if (pVehicle->UsesSiren())
                    pVehicle->m_nVehicleFlags.bSirenOrAlarm = true;
            }
            BackToCruisingIfNoWantedLevel(pVehicle);
            break;
        case CAutoPilot::MISSION_APPROACHPLAYER_CLOSE:
        {
            Distance = CMaths::Sqrt((FindPlayerCoors().x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors().x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors().y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors().y - pVehicle->GetPosition().y));
            if (Distance > FindSwitchDistanceFar(pVehicle))
            {
                if (!CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, FindPlayerCoors(), true, false))
                {
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_APPROACHPLAYER_FARAWAY;
                    pVehicle->m_nVehicleFlags.bSirenOrAlarm = false;
                    pVehicle->m_cHorn = 0;
                }
            }
            else
            {
                if (FindPlayerVehicle() && FindPlayerVehicle()->GetMoveSpeed().Magnitude() < 0.05f)
                    pVehicle->GetOutOfCarTimer += CTimer::GetTimeElapsedInMilliseconds();
                else
                    pVehicle->GetOutOfCarTimer = 0;

                float fStaticTimeToGetOut = 2500.0f;
                if (pVehicle->GetModelIndex() == MODEL_COPBIKE)
                    fStaticTimeToGetOut = 20000.0f;

                if ((!FindPlayerVehicle() || FindPlayerVehicle()->IsUpsideDown() ||
                     pVehicle->GetOutOfCarTimer > fStaticTimeToGetOut) &&
                    pVehicle->GetIsLawEnforcer() && Distance < 10.0f)
                {
                    TellOccupantsToLeaveCar(pVehicle);
                    pVehicle->AutoPilot.CruiseSpeed = 0;
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                    if (FindPlayerPed()->GetWantedLevel() <= WANTED_LEVEL1)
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
                            pTaskSeq->AddTask(new CTaskSimpleGangDriveBy(FindPlayerPed(), NULL, 50.0f, 50,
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
            if (pVehicle->AutoPilot.pTargetEntity)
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
            Distance = CMaths::Sqrt((FindPlayerCoors().x - pVehicle->GetPosition().x) *
                                        (FindPlayerCoors().x - pVehicle->GetPosition().x) +
                                    (FindPlayerCoors().y - pVehicle->GetPosition().y) *
                                        (FindPlayerCoors().y - pVehicle->GetPosition().y));
            // the four _FARAWAY escorts follow the four close ones in the same order
            if (Distance < FindSwitchDistanceClose(pVehicle))
                pVehicle->AutoPilot.Mission -=
                    CAutoPilot::MISSION_ESCORT_LEFT_FARAWAY - CAutoPilot::MISSION_ESCORT_LEFT;
            break;
        case CAutoPilot::MISSION_ESCORT_LEFT:
        case CAutoPilot::MISSION_ESCORT_RIGHT:
        case CAutoPilot::MISSION_ESCORT_REAR:
        case CAutoPilot::MISSION_ESCORT_FRONT:
            if (pVehicle->AutoPilot.AISwitchToStraightLineDistance < 240)
            {
                Distance = CMaths::Sqrt((FindPlayerCoors().x - pVehicle->GetPosition().x) *
                                            (FindPlayerCoors().x - pVehicle->GetPosition().x) +
                                        (FindPlayerCoors().y - pVehicle->GetPosition().y) *
                                            (FindPlayerCoors().y - pVehicle->GetPosition().y));
                if (Distance > FindSwitchDistanceFar(pVehicle))
                {
                    if (!CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, FindPlayerCoors(), true, false))
                        pVehicle->AutoPilot.Mission +=
                            CAutoPilot::MISSION_ESCORT_LEFT_FARAWAY - CAutoPilot::MISSION_ESCORT_LEFT;
                }
            }
            break;
        default:
            if (pVehicle->GetIsLawEnforcer() && FindPlayerPed()->GetWantedLevel() > WANTED_CLEAN &&
                !CCullZones::NoPolice())
            {
                if (ABS(FindPlayerCoors().x - pVehicle->GetPosition().x) > 10.0f ||
                    ABS(FindPlayerCoors().y - pVehicle->GetPosition().y) > 10.0f)
                {
                    pVehicle->AutoPilot.CruiseSpeed = FindPoliceCarSpeedForWantedLevel(pVehicle);
                    if (pVehicle->GetStatus() != STATUS_GHOST) pVehicle->SetStatus(STATUS_PHYSICS);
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
                    if (pVehicle->GetStatus() != STATUS_GHOST) pVehicle->SetStatus(STATUS_PHYSICS);
                    TellOccupantsToLeaveCar(pVehicle);
                    pVehicle->AutoPilot.CruiseSpeed = 0;
                    pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_NONE;
                    if (FindPlayerPed()->GetWantedLevel() <= WANTED_LEVEL1)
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

    if (pVehicle->GetIsLawEnforcer() && FindPlayerPed()->GetWantedLevel() >= WANTED_LEVEL1 &&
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
        if (FindPlayerVehicle() && FindPlayerVehicle()->GetVehicleAppearance() == APR_BIKE)
            pVehicle->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKPLAYER_FARAWAY;
    }

    // the up vector's z read in place, where Android has GetUp().z: carai.cpp's run of copies has no
    // CMatrix::GetUp (the original's first is carctrl.cpp's, 420880), so the original's didn't call it (#3751)
    if (pVehicle->GetMatrix().zz < -0.7f)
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
            if (FindPlayerVehicle())
            {
                CVector FrontPlayer = FindPlayerVehicle()->GetMatrix().GetForward();
                FrontPlayer.z = 0.0f;
                FrontPlayer.Normalise();
                CVector FrontCar = pVehicle->GetForward();
                FrontCar.z = 0.0f;
                FrontCar.Normalise();

                if (FindPlayerSpeed().Magnitude() > pVehicle->GetMoveSpeed().Magnitude() &&
                    FindPlayerSpeed().Magnitude() > 0.1f &&
                    FindPlayerVehicle()->GetMatrix().GetForward().x * pVehicle->GetMatrix().GetForward().x +
                            FindPlayerVehicle()->GetMatrix().GetForward().y *
                                pVehicle->GetMatrix().GetForward().y >
                        0.0f)
                {
                    dX1 = pVehicle->GetPosition().x - FindPlayerCoors().x;
                    dY1 = pVehicle->GetPosition().y - FindPlayerCoors().y;
                    Length1 = CMaths::Sqrt(dX1 * dX1 + dY1 * dY1);
                    dX2 = FindPlayerSpeed().x;
                    dY2 = FindPlayerSpeed().y;
                    Length2 = CMaths::Sqrt(dX2 * dX2 + dY2 * dY2);

                    if (dX1 * dX2 + dY1 * dY2 > Length1 * 0.5f * Length2)
                    {
                        if ((FindPlayerCoors() - pVehicle->GetPosition()).Magnitude() > 12.0f)
                        {
                            pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_WAIT;
                            pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 250;
                        }

                        if ((FindPlayerCoors() - pVehicle->GetPosition()).Magnitude() < 20.0f &&
                            DotProduct(FrontPlayer, FrontCar) > 0.8f && FindPlayerSpeed().Magnitude() > 0.6f &&
                            pVehicle->GetMoveSpeed().Magnitude() < FindPlayerSpeed().Magnitude() - 0.2f)
                        {
                            pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_BOOST_USE_STEERING_ANGLE;
                            pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 250;

                            CVector TargetCoors = FindPlayerCoors() + FindPlayerSpeed() * 120.0f;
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

                if (DotProduct(FrontPlayer, FrontCar) < -0.8f && FindPlayerSpeed().Magnitude() > 0.3f &&
                    (FindPlayerCoors() - pVehicle->GetPosition()).Magnitude() < 45.0f)
                {
                    float Side = DotProduct(FindPlayerCoors() - pVehicle->GetPosition(), pVehicle->GetRight());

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

    if (pVehicle->GetIsLawEnforcer() && FindPlayerPed()->GetWantedLevel() > WANTED_CLEAN)
    {
        bool bOnLand = false, bOnWater = false;

        if (FindPlayerVehicle())
        {
            if (FindPlayerVehicle()->GetVehicleAppearance() == APR_CAR ||
                FindPlayerVehicle()->GetVehicleAppearance() == APR_BIKE)
                bOnLand = true;
            if (FindPlayerVehicle()->GetVehicleAppearance() == APR_BOAT)
                bOnWater = true;
        }
        else
        {
            if (FindPlayerPed()->GetPedIntelligence()->GetTaskSwim())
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
        int32 i = pool.GetSize();

        while (i--)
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
